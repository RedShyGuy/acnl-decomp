#include "Ac/dAcInsectFieldFlyPursue.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include "Other/dToolBankExtern.h"
#include "Player/dPlayerApi.h"
#include "Sv/dSvFgName.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/dNeighborUnits.h"
#include "ssys/ma/ma_Math.h"

namespace {
// 0x0032D5E8 (name is ours)
// the insect can fly over the unit at height (the test of the line and of the side units)
bool IsUnitPassable(s32 x, s32 z, f32 height)
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    if (!field->IsInside(x, z)) {
        return false;
    }
    if (FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT) > height) {
        return false;
    }
    if (FdInfo::IsNorthPart0F(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (FdInfo::IsAttribute02_03_04_A2_A5_F8(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    const SvFgName* fg = field->GetFg(x, z, 0);
    if (fg != NULL && fg->IsGrownTree()) {
        return false;
    }
    return true;
}
} // namespace

// 0x0032D6A8 slot 0xC8
bool AcInsectFieldFlyPursue::UpdateGround()
{
    const f32 height = GetFieldHeight();
    s32 x, z;
    FdInfo::ToUnit(x, z, static_cast<const nn::math::VEC3&>(m_Position));
    bool isLanded = false;
    if (m_Position.y < height) {
        if (m_GroundHeight >= height ||
            (!FdInfo::IsFlat(x, z, FIELD_NAME_CURRENT) &&
             m_GroundHeight + (m_Velocity.x < m_Velocity.z ? m_Velocity.z : m_Velocity.x) * 0.5f >= height)) {
            m_Position.y = height;
            isLanded = true;
        } else {
            // blocked: back to the last position (on x / z)
            m_Position.x = m_BackupPosition.x;
            m_Position.z = m_BackupPosition.z;
            const nn::math::VEC3* player = PlayerGetActorPosition(4, true);
            if (player != NULL && player->y > m_Position.y) {
                return true;
            }
            m_Position.y = m_Position.y < m_GroundHeight ? m_GroundHeight : m_Position.y;
            return true;
        }
    }
    m_UnitX = x;
    m_UnitZ = z;
    m_GroundHeight = height;
    return isLanded;
}

// 0x0032D7D8 (name is ours)
bool AcInsectFieldFlyPursue::UpdatePursueTarget()
{
    if (m_IsDetouring) {
        // around the object: in front of it, to its side, then behind it
        const s32 offsetsX[DETOUR_STEP_NUM] = {
            m_IsDetourAtOrigin ? 0 : 1,
            m_IsDetourAtOrigin ? -2 : 3,
            m_IsDetourAtOrigin ? -2 : 3,
        };
        const s32 offsetsZ[DETOUR_STEP_NUM] = {1, 1, -2};
        if (m_DetourStep >= DETOUR_STEP_NUM) {
            return false;
        }
        FdInfo::ToCenterWorld(&m_TargetPosition, m_DetourUnitX + offsetsX[m_DetourStep],
                              m_DetourUnitZ + offsetsZ[m_DetourStep]);
        if (++m_DetourStep >= DETOUR_STEP_NUM) {
            m_IsDetouring = false;
        }
        return true;
    }

    const nn::math::VEC3* player = PlayerGetActorPosition(4, true);
    if (player == NULL) {
        return false;
    }
    nn::math::VEC3 target = *player;
    if (TraceUnitLine(&target, &m_BasePosition, IsUnitPassable) & UNIT_LINE_MOVED) {
        m_TargetPosition = target;
        m_IsOverSide = false;
        return true;
    }

    s32 x, z;
    FdInfo::ToUnit(x, z, m_BasePosition);
    FieldItemInfo item;
    Func240240(&item, x, z, 1);
    // the two units of the object
    const s32 objectOffsetsX[2] = {0, 1};
    if (static_cast<u8>(item.unknown8) == DETOUR_ITEM_KIND &&
        ((static_cast<s32>(item.unknown0) + objectOffsetsX[0] == x && static_cast<s32>(item.unknown4) == z) ||
         (static_cast<s32>(item.unknown0) + objectOffsetsX[1] == x && static_cast<s32>(item.unknown4) == z))) {
        s32 unitX, unitZ;
        FdInfo::ToUnit(unitX, unitZ, m_BasePosition);
        FieldItemInfo origin;
        Func240240(&origin, unitX, unitZ, 1);
        m_DetourUnitX = origin.unknown0;
        m_DetourUnitZ = origin.unknown4;
        m_IsDetourAtOrigin = static_cast<s32>(origin.unknown0) == unitX && static_cast<s32>(origin.unknown4) == unitZ;
        m_DetourStep = 0;
        m_IsDetouring = true;
        target = m_Position;
    } else if (m_IsOverSide) {
        nn::math::VEC3 offset(0.0f, 0.0f, 50.0f);
        ssys::ma::RotateY(&offset, m_SideAngle);
        target = m_BasePosition + offset;
    } else {
        // the free side unit nearest to the player
        NeighborUnits4 neighbors(IsUnitPassable);
        neighbors.Setup(static_cast<const nn::math::VEC3&>(m_Position));
        if (neighbors.IsAllBlocked()) {
            return false;
        }
        f32 minDistanceSq = __builtin_huge_valf();
        for (s32 i = 0; i < NeighborUnits4::NUM; i++) {
            if (!neighbors.m_IsFree[static_cast<u8>(i)]) {
                continue;
            }
            s32 unitX, unitZ;
            neighbors.GetUnit(&unitX, &unitZ, static_cast<u8>(i));
            nn::math::VEC3 center;
            FdInfo::ToCenterWorld(&center, unitX, unitZ);
            const f32 dx = player->x - center.x;
            const f32 dz = player->z - center.z;
            const f32 distanceSq = dx * dx + dz * dz;
            if (minDistanceSq > distanceSq) {
                neighbors.GetAngle(&m_SideAngle, static_cast<u8>(i));
                minDistanceSq = distanceSq;
                target = center;
                m_IsOverSide = true;
            }
        }
    }
    m_TargetPosition = target;
    return true;
}

// 0x0032DBA8 (name is ours)
AcInsectFieldFlyPursue::AcInsectFieldFlyPursue() : m_IsOverSide(false)
{
}

// 0x0032DC10 slot 0x00
// 0x0032DBF8 slot 0x04 (deleting dtor)
AcInsectFieldFlyPursue::~AcInsectFieldFlyPursue()
{
    // (only the bases are destroyed)
}

// 0x006C6A3C slot 0xCC
f32 AcInsectFieldFlyPursue::GetFieldHeight()
{
    return FdInfo::GetSurfaceHeight(m_BasePosition, FIELD_NAME_CURRENT);
}
