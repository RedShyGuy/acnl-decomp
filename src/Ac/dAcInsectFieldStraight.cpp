#include "Ac/dAcInsectFieldStraight.h"
#include "math/dAngle16.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include "Player/dPlayerApi.h"
#include "field/dFdInfo.h"
#include "field/dFieldTypes.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_Api.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Extern.h"
#include <math.h>
#include <float.h>
#include "script/dScriptExtern.h"

namespace {
// the frames per second of m_TurnTime
const f32 FRAMES_PER_SECOND = 30.0f;
// Angle16 per degree
const s32 ANGLE16_PER_DEGREE = 182;
// GetWanderAngle: six full turns over m_TurnTime
const s32 WANDER_TURN = 6 * 0x10000;
// the most m_Wobble grows to
const u16 MAX_WOBBLE = 0x4000;
// the random move of a target in the middle of a unit
const f32 TARGET_JITTER = 8.0f;
} // namespace

inline bool AcInsectFieldStraight::CountBlockedFrame()
{
    const u16 wobble = m_Wobble + ANGLE16_PER_DEGREE;
    m_Wobble = wobble > MAX_WOBBLE ? MAX_WOBBLE : wobble;
    if (m_BlockedFrameLimit > m_BlockedFrames) {
        m_BlockedFrames++;
    }
    return !(m_BlockedFrameLimit > m_BlockedFrames);
}

// 0x003246D0 (name is ours)
bool AcInsectFieldStraight::GetAwayAngle(math::Angle16* angle, f32 radius)
{
    const f32 radiusSq = radius * radius;
    if (netgame::IsMultiPlayerEntry(this)) {
        f32 sumX = 0.0f;
        f32 sumY = 0.0f;
        f32 sumZ = 0.0f;
        s32 num = 0;
        for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
            const ssys::ma::Vec3* player = PlayerGetActorPosition(static_cast<u8>(i), true);
            if (player == NULL) {
                continue;
            }
            const ssys::ma::Vec3 offset = *player - m_Position;
            if (radiusSq > offset.x * offset.x + offset.z * offset.z) {
                const ssys::ma::Vec3 add = *player - m_Position;
                num++;
                sumX += add.x;
                sumY += add.y;
                sumZ += add.z;
            }
        }
        if (num <= 0) {
            return false;
        }
        if (!(fabsf(sumX * sumX + sumY * sumY + sumZ * sumZ) > FLT_EPSILON)) {
            angle->value = GetRandom(0x10000);
            return true;
        }
        angle->value = math::Angle16::Atan2(sumX, sumZ) - 0x8000;
    } else {
        const ssys::ma::Vec3* player = PlayerGetActorPosition(4, true);
        if (player == NULL) {
            return false;
        }
        const ssys::ma::Vec3 offset = *player - m_Position;
        const f32 distanceSq = offset.x * offset.x + offset.z * offset.z;
        if (!(radiusSq > distanceSq)) {
            return false;
        }
        if (distanceSq == 0.0f) {
            angle->value = GetRandom(0x10000);
        } else {
            *angle = math::GetAngleY(player, &m_Position);
        }
    }
    const s16 turn = static_cast<s16>(
        (static_cast<s32>(m_TurnTime * FRAMES_PER_SECOND) - (m_BlockedFrameLimit - m_BlockedFrames)) * (2 * ANGLE16_PER_DEGREE));
    if (math::CosIdx(angle->value) > 0.0f) {
        angle->value -= turn;
    } else {
        angle->value += turn;
    }
    return true;
}

// 0x0032496C slot 0xE0 (name is ours)
s16 AcInsectFieldStraight::GetWanderAngle()
{
    const s32 frames = static_cast<s32>(m_TurnTime * FRAMES_PER_SECOND);
    const s16 turn = static_cast<s16>(WANDER_TURN / frames * (frames - (m_BlockedFrameLimit - m_BlockedFrames)));
    s16 offset;
    s16 wobble;
    if (turn != 0) {
        offset = m_HeadingOffset;
        wobble = 0;
    } else {
        offset = 0;
        wobble = static_cast<s16>(static_cast<s32>(netgame::Func56671C(static_cast<f32>(m_Wobble))));
    }
    return static_cast<s16>(wobble + turn + (m_PrevRotation.y.value + offset));
}

// 0x003249FC (name is ours)
bool AcInsectFieldStraight::SetEscapeTarget(f32 minDistance, f32 distance)
{
    return SetStraightTarget(GetEscapeAngle(true), minDistance, distance);
}

// 0x00324A30 (name is ours)
bool AcInsectFieldStraight::SetStraightTarget(s16, f32 minDistance, f32 distance)
{
    if (m_IsTargetSet) {
        return false;
    }
    if (!GetAwayAngle(&m_Heading, distance)) {
        m_Heading.value = GetWanderAngle();
    }
    ssys::ma::Vec3 offset(0.0f, 0.0f, distance);
    ssys::ma::RotateY(&offset, m_Heading);
    m_TargetPosition = static_cast<const ssys::ma::Vec3&>(m_Position) + offset;
    u32 result =
        TraceUnitLine(&m_TargetPosition, static_cast<const ssys::ma::Vec3*>(&m_Position), m_Fear.m_IsScared
                      ? m_ScaredUnitTest : m_UnitTest);
    if (result & UNIT_LINE_MOVED) {
        if (result & UNIT_LINE_STOPPED) {
            // not quite to where the line stops
            ssys::ma::Vec3 line = m_TargetPosition - m_Position;
            line.x *= 0.9f;
            line.y *= 0.9f;
            line.z *= 0.9f;
            m_TargetPosition = line + m_Position;
        }
        s32 x, z;
        FdInfo::ToUnit(x, z, m_TargetPosition);
        if (FdInfo::IsStoneF9(x, z, FIELD_NAME_CURRENT) ||
            FdInfo::HasPartIn891697(m_TargetPosition, FIELD_NAME_CURRENT)) {
            FdInfo::ToCenterWorld(&m_TargetPosition, m_TargetPosition);
            s32 unitX, unitZ;
            FdInfo::ToUnit(unitX, unitZ, m_Position);
            if (unitX == x && unitZ == z) {
                return CountBlockedFrame();
            }
            m_TargetPosition.x += netgame::Func56671C(TARGET_JITTER);
            m_TargetPosition.z += netgame::Func56671C(TARGET_JITTER);
            m_Heading = math::Angle16::Atan2(m_TargetPosition.x - m_Position.x, m_TargetPosition.z - m_Position.z);
        } else {
            const ssys::ma::Vec3 line = m_TargetPosition - m_Position;
            const f32 length = sqrtf(line.x * line.x + line.z * line.z);
            if (length < minDistance) {
                result = UNIT_LINE_BLOCKED;
            } else {
                // a random point between minDistance and the end of the line
                m_Distance = length;
                const f32 back = GetRandomF(length - minDistance);
                const f32 ratio = back / distance;
                offset.x *= ratio;
                offset.y *= ratio;
                offset.z *= ratio;
                m_TargetPosition.x -= offset.x;
                m_TargetPosition.y -= offset.y;
                m_TargetPosition.z -= offset.z;
                m_Distance -= back;
            }
        }
    }
    if (result & UNIT_LINE_BLOCKED) {
        return CountBlockedFrame();
    }
    m_IsTargetSet = true;
    m_BlockedFrames = 0;
    const f32 random = GetRandomF01();
    if (random < 0.25f) {
        m_HeadingOffset = 0;
    } else if (random < 0.5f) {
        m_HeadingOffset = 0x4000;
    } else if (random < 0.75f) {
        m_HeadingOffset = static_cast<s16>(0xC000);
    } else {
        m_HeadingOffset = static_cast<s16>(0x8000);
    }
    return false;
}

// 0x00324E24 (name is ours)
AcInsectFieldStraight::AcInsectFieldStraight(NeighborUnitTest unitTest, NeighborUnitTest scaredUnitTest)
    : m_UnitTest(unitTest), m_ScaredUnitTest(scaredUnitTest), m_TurnTime(5.0f), m_BlockedFrames(0),
      m_BlockedFrameLimit(150), m_IsTargetSet(false)
{
}

// 0x00324E94 slot 0x00
// 0x00324E7C slot 0x04 (deleting dtor)
AcInsectFieldStraight::~AcInsectFieldStraight()
{
    // (only the bases are destroyed)
}
