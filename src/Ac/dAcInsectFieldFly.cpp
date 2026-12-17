#include "Ac/dAcInsectFieldFly.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgr_NpcPosGetCB.h"
#include "Player/dPlayerApi.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_MTX34.h"

// 0x008409A0
const s8 AcInsectFieldFly::s_NeighborX[8] = {0, 1, 1, 1, 0, -1, -1, -1};
// 0x008409A8
const s8 AcInsectFieldFly::s_NeighborZ[8] = {1, 1, 0, -1, -1, -1, 0, 1};
// 0x008409B0
const s8 AcInsectFieldFly::s_NeighborX2[8] = {0, 2, 2, 2, 0, -2, -2, -2};
// 0x008409B8
const s8 AcInsectFieldFly::s_NeighborZ2[8] = {2, 2, 0, -2, -2, -2, 0, 2};

// 0x002A83E0 (name is ours)
bool AcInsectFieldFly::IsUnitFree(s32 x, s32 z, f32 height) const
{
    if (!IsInsectFlyUnit(x, z, height)) {
        return false;
    }
    if (FdInfo::Get95E93E(x, z, FIELD_NAME_CURRENT) == 2) {
        return false;
    }
    if (netgame::IsMultiPlayerEntry()) {
        for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
            const nn::math::VEC3* position = PlayerGetActorPosition(static_cast<u8>(i), true);
            if (position != NULL) {
                s32 playerX, playerZ;
                FdInfo::ToUnit(playerX, playerZ, *position);
                if (x == playerX && z == playerZ) {
                    return false;
                }
            }
        }
    } else {
        const nn::math::VEC3* position = PlayerGetActorPosition(4, true);
        if (position != NULL) {
            s32 playerX, playerZ;
            FdInfo::ToUnit(playerX, playerZ, *position);
            if (x == playerX && z == playerZ) {
                return false;
            }
        }
    }
    BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
    if (mgr != NULL) {
        BsNpcMgr::NpcPosGetCB positions(NULL);
        mgr->ForeachImpl(positions);
        const s32 num = positions.GetNum();
        for (s32 i = 0; i < num; i++) {
            const nn::math::VEC3 position = positions.GetPosition(i);
            s32 npcX, npcZ;
            FdInfo::ToUnit(npcX, npcZ, position);
            if (x == npcX && z == npcZ) {
                return false;
            }
        }
    }
    return true;
}

// 0x002A85C0 (name is ours)
bool AcInsectFieldFly::SetEscapeTarget()
{
    math::Angle16 angle;
    angle.value = GetEscapeAngle(true);
    return SetTargetNeighbor(angle);
}

// 0x002A85E0 (name is ours)
bool AcInsectFieldFly::SetTargetNeighbor(math::Angle16 angle)
{
    u8 freeMask = 0;
    Field* field = FdInfo::GetCurrentField();
    for (u32 i = 0; i < 8; i++) {
        const s32 x = m_UnitX + s_NeighborX[i];
        const s32 z = m_UnitZ + s_NeighborZ[i];
        const s32 x2 = m_UnitX + s_NeighborX2[i];
        const s32 z2 = m_UnitZ + s_NeighborZ2[i];
        if (field->IsInside(x, z)) {
            freeMask |= IsUnitFree(x, z, m_Position.y) && IsUnitFree(x2, z2, m_Position.y) ? 1 << i : 0;
        }
    }
    if (freeMask == 0) {
        return false;
    }
    u32 direction = ((angle.value + 0x1000) & 0xE000) >> 13;
    u32 target = static_cast<u32>(-1);
    m_IsDirectionBlocked = (freeMask & (1 << direction)) == 0;
    if (m_IsDirectionBlocked) {
        // the nearest free direction, on a random side first
        const s32 side = netgame::Func2FF63C(2) != 0 ? 1 : -1;
        for (s32 i = 1; i <= 4; i++) {
            u32 d = (direction + side * i) & 7;
            if (freeMask & (1 << d)) {
                target = d;
                break;
            }
            d = (direction - side * i) & 7;
            if (freeMask & (1 << d)) {
                target = d;
                break;
            }
        }
    } else {
        // turns by one or two to a random side, if free
        const s32 side = netgame::Func2FF63C(2) != 0 ? 1 : -1;
        target = (direction + side) & 7;
        if (freeMask & (1 << target)) {
            const u32 next = (target + side) & 7;
            if ((freeMask & (1 << next)) && netgame::Func2FF63C(2) != 0) {
                target = next;
            }
        } else {
            target = (direction - side) & 7;
            if (freeMask & (1 << target)) {
                const u32 next = (target - side) & 7;
                if ((freeMask & (1 << next)) && netgame::Func2FF63C(2) != 0) {
                    target = next;
                }
            } else {
                target = direction;
            }
        }
    }
    FdInfo::ToCenterWorld(&m_TargetPosition, m_UnitX + s_NeighborX[target], m_UnitZ + s_NeighborZ[target]);
    m_Unknown11C = 0;
    return true;
}

// 0x002A89D8 (name is ours)
AcInsectFieldFly::AcInsectFieldFly() : m_IsDirectionBlocked(false), m_IsGroundReached(false)
{
}

// 0x002A8A24 slot 0x00
// 0x002A8A0C slot 0x04 (deleting dtor)
AcInsectFieldFly::~AcInsectFieldFly()
{
    // (only the bases are destroyed)
}

// 0x002A8860 slot 0x64
void AcInsectFieldFly::Move()
{
    UpdateVelocity();
    m_BasePosition.x += m_Velocity.x;
    m_BasePosition.y += m_Velocity.y;
    m_BasePosition.z += m_Velocity.z;
    m_Position = m_BasePosition;
    m_Position.x += m_PositionOffset.x;
    m_Position.y += m_PositionOffset.y;
    m_Position.z += m_PositionOffset.z;
    const bool isGroundReached = UpdateGround();
    m_IsGroundReached = isGroundReached;
    if (isGroundReached) {
        m_BasePosition = m_Position;
        m_BasePosition.x -= m_PositionOffset.x;
        m_BasePosition.y -= m_PositionOffset.y;
        m_BasePosition.z -= m_PositionOffset.z;
    }
    UpdateWorldCurve();
    UpdateVisibility();
    if (m_IsVisible) {
        nn::math::MTX34 matrix;
        GetModelMatrix(&matrix);
        Update(matrix);
    } else if (m_IsUpdateFramesHidden) {
        UpdateFrames();
    }
}
