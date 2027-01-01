// The main-program part of AcInsectFieldSwim (the class and its virtual functions are in ModuleOutdoor, which imports
// these functions).
#include "Ac/dAcInsectFieldSwim.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include "field/dFdInfo.h"
#include "math/dAngle16.h"
#include "netgame/dGameFunctions.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Extern.h"
#include <math.h>

namespace {
// SetNextTarget: the insect heads back home when it is farther than this many units from m_HomePosition
const f32 HOME_UNITS = 5.0f;
// SetNextTarget: the most the direction turns at random (degrees)
const f32 RANDOM_TURN = 60.0f;
// TurnAround: the range of the tries behind the insect and to its sides (degrees)
const f32 BACK_RANGE = 60.0f;
const f32 SIDE_RANGE = 30.0f;
// TurnAround: the turn added for each failed try of SetNextTarget (10 degrees in Angle16)
const s32 TURN_STEP = 1820;
// TrySwimTarget: the step of the directions (degrees)
const f32 ANGLE_STEP = 10.0f;
// SetSwimTarget: the water must go on this far around the target
const f32 TARGET_CLEARANCE = 16.0f;
// SetSwimTarget: the target is moved towards the position by keeping this much of the way, at most TARGET_TRIES times
const f32 TARGET_SHRINK = 0.8f;
const s32 TARGET_TRIES = 10;

// an Angle16 of a 16-bit value
math::Angle16 ToAngle(s16 value)
{
    math::Angle16 angle;
    angle.value = value;
    return angle;
}
} // namespace

// 0x002C4A5C
AcInsectFieldSwim::AcInsectFieldSwim() : m_TurnCount(0)
{
}

// 0x002C4204 (name is ours)
void AcInsectFieldSwim::SetSpeedToTarget(f32 deceleration)
{
    const ssys::ma::Vec3 offset = m_TargetPosition - m_Position;
    m_Speed = sqrtf(sqrtf(offset.x * offset.x + offset.z * offset.z) * 2.0f * deceleration);
}

// 0x002C4274 (name is ours)
bool AcInsectFieldSwim::SetNextTarget(f32 minDistance, f32 maxDistance, f32 lookAhead)
{
    if (CanSwim(static_cast<const ssys::ma::Vec3*>(&m_Position), m_PrevRotation.y.value, lookAhead, 0.0f)) {
        const ssys::ma::Vec3 home = m_HomePosition - m_Position;
        const f32 homeDistanceSq = home.x * home.x + home.z * home.z;
        const f32 homeLimit = FdInfo::UNIT_WORLD_SIZE_XF * HOME_UNITS;
        if (homeDistanceSq > homeLimit * homeLimit) {
            ssys::ma::Vec3 target = m_HomePosition;
            if (maxDistance * maxDistance < homeDistanceSq) {
                target = ssys::ma::Vec3(0.0f, 0.0f, maxDistance);
                ssys::ma::RotateY(&target, math::GetAngleY(&m_Position, &m_HomePosition));
                target += m_Position;
            }
            if (TraceUnitLine(&target, static_cast<const ssys::ma::Vec3*>(&m_Position),
                              IsInsectSwimUnit) & UNIT_LINE_MOVED) {
                m_TargetPosition = target;
                m_Unknown11C = 0;
                m_TurnCount = 0;
                return true;
            }
        }

        const s16 angle =
            static_cast<s16>(m_PrevRotation.y.value + static_cast<s32>(netgame::Func56671C(RANDOM_TURN) * math::DEG_TO_ANGLE16));
        SetSwimTarget(angle, GetRandomF(maxDistance - minDistance) + minDistance);
        const ssys::ma::Vec3 way = static_cast<const ssys::ma::Vec3&>(m_Position) - m_TargetPosition;
        if (!(minDistance * minDistance > way.x * way.x + way.z * way.z)) {
            m_Unknown11C = 0;
            m_TurnCount = 0;
            return true;
        }
    }

    if (TurnAround(minDistance, maxDistance)) {
        m_Unknown11C = 0;
        m_TurnCount = 0;
        return true;
    }
    m_TurnCount++;
    return false;
}

// 0x002C45C0 (name is ours)
bool AcInsectFieldSwim::TurnAround(f32 minDistance, f32 maxDistance)
{
    const s16 angle = static_cast<s16>(m_PrevRotation.y.value + 0x8000 + m_TurnCount * TURN_STEP);
    if (TrySwimTarget(angle, BACK_RANGE, minDistance, maxDistance) ||
        TrySwimTarget(static_cast<s16>(angle + 0x4000), SIDE_RANGE, minDistance, maxDistance) ||
        TrySwimTarget(static_cast<s16>(angle - 0x4000), SIDE_RANGE, minDistance, maxDistance)) {
        m_Unknown11C = 0;
        m_TurnCount = 0;
        return true;
    }
    return false;
}

// 0x002C4680 (name is ours)
bool AcInsectFieldSwim::TrySwimTarget(s16 angle, f32 range, f32 minDistance, f32 maxDistance)
{
    for (f32 offset = -range; offset <= range; offset += ANGLE_STEP) {
        const s16 direction =
            static_cast<s16>(angle + static_cast<s16>(static_cast<s32>(offset * math::DEG_TO_ANGLE16)));
        SetSwimTarget(direction, GetRandomF(maxDistance - minDistance) + minDistance);
        const f32 dx = m_TargetPosition.x - m_Position.x;
        const f32 dz = m_TargetPosition.z - m_Position.z;
        if (!(minDistance * minDistance > dx * dx + dz * dz)) {
            return true;
        }
    }
    return false;
}

// 0x002C4744 (name is ours)
void AcInsectFieldSwim::SetSwimTarget(s16 angle, f32 distance)
{
    ssys::ma::Vec3 target(0.0f, 0.0f, distance);
    ssys::ma::RotateY(&target, ToAngle(angle));
    target += m_Position;
    if (TraceUnitLine(&target, static_cast<const ssys::ma::Vec3*>(&m_Position), IsInsectSwimUnit) & UNIT_LINE_BLOCKED) {
        target = static_cast<const ssys::ma::Vec3&>(m_Position);
    } else {
        const s16 direction = math::GetAngleY(&m_Position, &target).value;
        for (s32 i = 0; i < TARGET_TRIES; i++) {
            if (CanSwim(&target, direction, TARGET_CLEARANCE, TARGET_CLEARANCE)) {
                break;
            }
            target =
                (target - static_cast<const ssys::ma::Vec3&>(m_Position)) * TARGET_SHRINK +
                    static_cast<const ssys::ma::Vec3&>(m_Position);
        }
    }
    m_TargetPosition = target;
}

// 0x002C48BC (name is ours)
bool AcInsectFieldSwim::CanSwim(const ssys::ma::Vec3* from, s16 angle, f32 distance, f32 sideDistance) const
{
    if (IsNearWaterFall(from)) {
        return false;
    }

    ssys::ma::Vec3 to(0.0f, 0.0f, distance);
    ssys::ma::RotateY(&to, ToAngle(angle));
    to += *from;
    if (!(TraceUnitLine(&to, from, IsInsectSwimUnit) & UNIT_LINE_MOVED)) {
        return false;
    }
    if (sideDistance == 0.0f) {
        return true;
    }

    to = ssys::ma::Vec3(0.0f, 0.0f, sideDistance);
    ssys::ma::RotateY(&to, ToAngle(static_cast<s16>(angle + 0x4000)));
    to += *from;
    if (!(TraceUnitLine(&to, from, IsInsectSwimUnit) & UNIT_LINE_MOVED)) {
        return false;
    }

    to = ssys::ma::Vec3(0.0f, 0.0f, sideDistance);
    ssys::ma::RotateY(&to, ToAngle(static_cast<s16>(angle - 0x4000)));
    to += *from;
    if (!(TraceUnitLine(&to, from, IsInsectSwimUnit) & UNIT_LINE_MOVED)) {
        return false;
    }
    return true;
}
