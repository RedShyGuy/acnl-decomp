#include "Ac/dAcInsectFieldRestless.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Sv/dSvFgName.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/dFieldTypes.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Extern.h"
#include <math.h>
#include "script/dScriptExtern.h"

namespace {
// SetNextTarget: the least move further along the line
const f32 MIN_FURTHER = 32.0f;
} // namespace

// 0x00323AB4 slot 0xE0 (name is ours)
void AcInsectFieldRestless::UpdateFall(f32 distance, bool always)
{
    ssys::ma::Vec3 behind(0.0f, 0.0f, distance);
    math::Angle16 angle;
    angle.value = m_PrevRotation.y.value + 0x8000;
    ssys::ma::RotateY(&behind, angle);
    behind.x += m_BasePosition.x;
    behind.y += m_BasePosition.y;
    behind.z += m_BasePosition.z;
    const f32 y = m_BasePosition.y;
    const f32 drop = y - FdInfo::GetHeight(behind);
    if (!always && drop > FdInfo::UNIT_WORLD_SIZE_ZF && !m_IsEscaping) {
        m_FallSpeed = 0.0f;
    } else {
        const f32 speed = m_FallSpeed + m_FallAcceleration;
        const f32 maxSpeed = g_pInsectEscapeParam->dropMaxSpeed;
        m_FallSpeed = speed < maxSpeed ? maxSpeed : speed;
        if (!always && fabsf(drop) < 1e-6f) {
            m_FallSpeed = 0.0f;
        }
    }
    m_BasePosition.y += m_FallSpeed;
}

// 0x00323BD4 (name is ours)
bool AcInsectFieldRestless::IsOnPartUnit()
{
    s32 x, z;
    FdInfo::ToUnit(x, z, m_BasePosition);
    return FdInfo::HasPartIn891697(x, z, FIELD_NAME_CURRENT);
}

// 0x00323C00 slot 0xC8
bool AcInsectFieldRestless::UpdateGround()
{
    const f32 height = GetFieldHeight();
    if ((m_Flags & FLAG_TEST_WATER) &&
        FdInfo::IsPart95E93ENonZero(static_cast<const ssys::ma::Vec3&>(m_Position), FIELD_NAME_CURRENT)) {
        const f32 half = FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
        bool isInWater;
        if (height > half) {
            isInWater = !(m_Position.y > height + half);
        } else {
            isInWater = !(m_Position.y > half);
        }
        if (isInWater) {
            SplashDown();
            Leave();
            return true;
        }
    }

    s32 x, z;
    FdInfo::ToUnit(x, z, static_cast<const ssys::ma::Vec3&>(m_Position));
    bool isLanded = false;
    const bool isControlled = IsControlledHere();
    const bool isSpecial = FdInfo::IsAttribute02_03_04_A2_A5_F8(x, z, FIELD_NAME_CURRENT);
    if ((isControlled || !isSpecial) && m_Position.y < height) {
        if (m_GroundHeight >= height ||
            (!FdInfo::IsFlat(x, z, FIELD_NAME_CURRENT) &&
             m_GroundHeight + (m_Velocity.x < m_Velocity.z ? m_Velocity.z : m_Velocity.x) * 0.5f >= height)) {
            m_Position.y = height;
            isLanded = true;
        } else {
            // blocked: it stays where it may walk, else back to the last position (on x / z)
            const bool canStay = FdInfo::HasPartIn891697(x, z, FIELD_NAME_CURRENT)
                                     ? IsPartUnitFree(x, z, m_Position.y)
                                     : m_UnitTest(x, z, m_Position.y);
            if (!canStay) {
                m_Position.x = m_BackupPosition.x;
                m_Position.z = m_BackupPosition.z;
            }
            const f32 ground = FdInfo::GetHeight(static_cast<const ssys::ma::Vec3&>(m_Position));
            if (m_Position.y < ground) {
                m_Position.y = ground;
                m_GroundHeight = ground;
            } else {
                m_Position.y = m_Position.y < m_GroundHeight ? m_GroundHeight : m_Position.y;
            }
            m_IsOnGround = m_Position.y == m_GroundHeight;
            return true;
        }
    }
    m_UnitX = x;
    m_UnitZ = z;
    m_GroundHeight = (isSpecial && !isControlled)
                         ? FdInfo::GetBgHeight(static_cast<const ssys::ma::Vec3&>(m_Position), FIELD_NAME_CURRENT)
                         : height;
    m_IsOnGround = m_Position.y == height;
    return isLanded;
}

// 0x00323F44 (name is ours)
void AcInsectFieldRestless::UpdateTargetHeight()
{
    s32 x, z;
    FdInfo::ToUnit(x, z, m_TargetPosition);
    if (FdInfo::HasPartIn891697(x, z, FIELD_NAME_CURRENT)) {
        m_TargetPosition.y = FdInfo::GetHeight(m_TargetPosition);
        return;
    }
    m_TargetPosition.y = m_UnitTest(x, z, m_BasePosition.y) ? FdInfo::GetHeight(m_TargetPosition) : m_BasePosition.y;
}

// 0x00323FB4 (name is ours)
bool AcInsectFieldRestless::SetNextTarget(const ssys::ma::Vec3* threat, f32 distance, bool away)
{
    s32 x, z;
    FdInfo::ToUnit(x, z, m_BasePosition);
    const bool isOnPart = FdInfo::HasPartIn891697(x, z, FIELD_NAME_CURRENT);
    NeighborUnits8 neighbors(isOnPart ? IsPartUnitFree : m_UnitTest);
    neighbors.Setup(static_cast<const ssys::ma::Vec3&>(m_Position), true);
    if (neighbors.IsAllSidesBlocked()) {
        return false;
    }

    ssys::ma::Vec3 target;
    if (away) {
        f32 maxDistanceSq = 0.0f;
        for (s32 i = 0; i < NeighborUnits8::NUM; i++) {
            if (!neighbors.m_IsFree[static_cast<u8>(i)]) {
                continue;
            }
            ssys::ma::Vec3 world;
            neighbors.GetWorld(&world, static_cast<u8>(i));
            const f32 dx = threat->x - world.x;
            const f32 dz = threat->z - world.z;
            const f32 distanceSq = dx * dx + dz * dz;
            if (distanceSq > maxDistanceSq) {
                maxDistanceSq = distanceSq;
                target = world;
            }
        }
    } else {
        u32 i;
        do {
            i = GetRandom(NeighborUnits8::NUM);
        } while (!neighbors.m_IsFree[static_cast<u8>(i)]);
        neighbors.GetWorld(&target, static_cast<u8>(i));
    }
    const ssys::ma::Vec3 neighbor = target;

    // with even chance further along the line, by up to distance
    bool isFurther = false;
    if (GetRandomF01() < 0.5f) {
        isFurther = true;
        ssys::ma::Vec3 offset(0.0f, 0.0f, GetRandomF(distance - MIN_FURTHER) + MIN_FURTHER);
        ssys::ma::RotateY(&offset, math::GetAngleY(&m_Position, &target));
        target = static_cast<const ssys::ma::Vec3&>(m_Position) + offset;
    }
    if (!isOnPart && !FdInfo::HasPartIn891697(target, FIELD_NAME_CURRENT)) {
        // somewhere in the unit, unless the ground there is more than a unit below the base
        const f32 offsetX = netgame::Func56671C(FdInfo::UNIT_WORLD_SIZE_HALF_XF);
        const f32 offsetZ = netgame::Func56671C(FdInfo::UNIT_WORLD_SIZE_HALF_XF);
        target.x += offsetX;
        target.y += 0.0f;
        target.z += offsetZ;
        if (FdInfo::GetHeight(target) + FdInfo::UNIT_WORLD_SIZE_ZF < m_BasePosition.y) {
            target.x -= offsetX;
            target.y -= 0.0f;
            target.z -= offsetZ;
        }
    }
    if (isFurther) {
        if (!(TraceUnitLine(&target, static_cast<const ssys::ma::Vec3*>(&m_Position), isOnPart ? IsPartUnitFree
                            : m_UnitTest) & UNIT_LINE_MOVED)) {
            m_TargetPosition = neighbor;
            UpdateTargetHeight();
            return true;
        }
        if (FdInfo::HasPartIn891697(target, FIELD_NAME_CURRENT)) {
            FdInfo::ToCenterWorld(&m_TargetPosition, target);
            UpdateTargetHeight();
            return true;
        }
    }
    m_TargetPosition = target;
    UpdateTargetHeight();
    return true;
}

// 0x00324348 (name is ours)
bool AcInsectFieldRestless::IsPartUnitFree(s32 x, s32 z, f32)
{
    if (FdInfo::HasPart95E93E(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (!HasAttributeFlag02At(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    const SvFgName* fg = field->GetFg(x, z, 0);
    if (fg != NULL && fg->IsName(SvFgName::NAME_HOLE)) {
        return false;
    }
    return true;
}

// 0x003243C0 (name is ours)
AcInsectFieldRestless::UnitKind AcInsectFieldRestless::GetUnitKind(s32 x, s32 z)
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return UNIT_KIND_BLOCKED;
    }
    const SvFgName* fg = field->GetFg(x, z, 0);
    if (fg == NULL) {
        return UNIT_KIND_FREE;
    }
    if (!fg->IsName(SvFgName::NAME_HOLE) && !fg->IsGrownTree() && !fg->IsBush() && !fg->Func769DE0(false) &&
        fg->GetFgKind() != SvFgName::FG_KIND_ROCK) {
        return UNIT_KIND_FREE;
    }
    ssys::ma::Vec3 center;
    FdInfo::ToCenterWorld(&center, x, z);
    const ssys::ma::Vec3 offset = center - m_BasePosition;
    if (offset.x * offset.x + offset.z * offset.z >= m_BlockRadius * m_BlockRadius) {
        return UNIT_KIND_BLOCKED_FAR;
    }
    return UNIT_KIND_BLOCKED;
}

// 0x003244BC (name is ours)
bool AcInsectFieldRestless::IsBaseUnitBlocked()
{
    s32 x, z;
    FdInfo::ToUnit(x, z, m_BasePosition);
    const UnitKind kind = GetUnitKind(x, z);
    if (kind == UNIT_KIND_BLOCKED) {
        return true;
    }
    const bool isPassable = m_UnitTest(x, z, m_BasePosition.y);
    return kind == UNIT_KIND_FREE && !isPassable;
}

// 0x0032452C (name is ours)
bool AcInsectFieldRestless::IsBaseUnitSurrounded()
{
    NeighborUnits4 neighbors(m_UnitTest);
    neighbors.Setup(m_BasePosition);
    return neighbors.IsAllBlocked();
}

// 0x00324570 (name is ours)
bool AcInsectFieldRestless::IsStuck()
{
    s32 x, z;
    FdInfo::ToUnit(x, z, m_BasePosition);
    if (FdInfo::HasPartIn891697(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (FdInfo::IsPart95E93ENonZero(m_BasePosition, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (IsBaseUnitBlocked()) {
        return true;
    }
    return IsBaseUnitSurrounded();
}

// 0x00324654 (name is ours)
AcInsectFieldRestless::AcInsectFieldRestless(NeighborUnitTest unitTest)
    : m_UnitTest(unitTest), m_BlockRadius(10.0f), m_FallAcceleration(g_pInsectEscapeParam->dropAcceleration)
{
}

// 0x003246BC slot 0x00
// 0x003246A4 slot 0x04 (deleting dtor)
AcInsectFieldRestless::~AcInsectFieldRestless()
{
    // (only the bases are destroyed)
}
