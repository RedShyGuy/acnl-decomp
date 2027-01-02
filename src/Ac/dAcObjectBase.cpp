#include "Ac/dAcObjectBase.h"
#include "math/dAngle16.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsFishFieldMgr.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include "Ac/dAcFsFdShadow.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Camera/dCameraBase.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/field_Extern.h"
#include "graphic/dShadow.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_Api.h"
#include "nn/math/math_MTX34.h"
#include "Other/dTourData.h"
#include "Other/dWorldCurve.h"
#include "Player/dPlayerApi.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include <math.h>
#include "script/dScriptExtern.h"

// (the static initializer builds s_Random and the view area)
// 0x00796E20 (static initializer)

// 0x0098661C
AcObjectBase::SeededRandom AcObjectBase::s_Random;
// 0x0094EE70
f32 AcObjectBase::s_ViewAreaMinZ = FdInfo::UNIT_WORLD_SIZE_ZF * -14.5f;
// 0x0094EE74
f32 AcObjectBase::s_ViewAreaMaxZ = FdInfo::UNIT_WORLD_SIZE_ZF * 6.5f;
// 0x0094EE78
f32 AcObjectBase::s_ViewAreaMaxX = FdInfo::UNIT_WORLD_SIZE_XF * 6.0f;

// 0x008437D8
const u32 AcObjectBase::s_JunkCategories[3] = {0, 2, 3};
// 0x008437D0
const u8 AcObjectBase::s_IslandBlocksX[4] = {1, 2, 1, 2};
// 0x008437D4
const u8 AcObjectBase::s_IslandBlocksZ[4] = {1, 1, 2, 2};

namespace {

// the block (and unit) of a search; the tests get the whole array
enum UnitIndex
{
    UNIT_BLOCK_X = 0,
    UNIT_BLOCK_Z = 1,
    UNIT_X = 2,
    UNIT_Z = 3,
    UNIT_NUM = 4,
};

// the number of units of a block (side) and in all
const s32 UNIT_SIDE = 16;
const s32 UNITS_PER_BLOCK = UNIT_SIDE * UNIT_SIDE;

} // namespace

// 0x001F4278 slot 0x7C (name is ours)
void AcObjectBase::UpdateVisibility()
{
    m_IsVisible = IsVisible();
}

// 0x001F4298 slot 0x4C (name is ours)
void AcObjectBase::OnInitialized()
{
    // empty (in the original too)
}

// 0x001F429C slot 0x54 (name is ours)
bool AcObjectBase::IsVisible()
{
    return IsInViewArea(&m_Position, &m_CurvedPosition, &m_ViewSphere, m_ViewRadius);
}

// 0x001F42B0 (name is ours)
bool AcObjectBase::IsInViewArea(const nn::math::VEC3_* position, const ssys::ma::Vec3* curved,
                                nw::math::SPHERE* sphere, f32 radius)
{
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera == NULL) {
        return true;
    }
    if (stage::HasWorldCurve(stage::GetCurrent())) {
        bool isNoPlayer = true;
        for (s32 i = 0; i < 4; i++) {
            const ssys::ma::Vec3* player = PlayerGetActorPosition(i, true);
            if (player == NULL) {
                continue;
            }
            // (the own player: the target of the camera)
            const nn::math::VEC3_* reference = player;
            if (netgame::GetMyPlayerNo() == i) {
                reference = &camera->m_pCamera->m_Target;
            }
            isNoPlayer = false;
            const f32 dz = position->z - reference->z;
            if (dz > s_ViewAreaMinZ && dz < s_ViewAreaMaxZ &&
                s_ViewAreaMaxX + radius > fabsf(position->x - reference->x)) {
                return true;
            }
        }
        if (!isNoPlayer || sphere == NULL) {
            return false;
        }
    } else if (sphere == NULL) {
        return false;
    }
    sphere->center = *curved;
    return camera->m_Frustum.IntersectSphere(*sphere);
}

// 0x001F43DC slot 0x50 (name is ours)
void AcObjectBase::OnCalc()
{
    // empty (in the original too)
}

// 0x001F3E8C (name is ours)
u32 AcObjectBase::MakeMuseumCreateArg(u32 id)
{
    return static_cast<u8>(id);
}

// 0x001F3E94 (name is ours)
bool AcObjectBase::FindFishUnit(s32* unit, FishUnitTest isUnit, u8 id, u32 mode, s32 tries)
{
    // the blocks next to the edge of the field (the side of the sea) are left out; on a tour only before it starts
    s32 offsetZ = 0;
    s32 offsetX = 0;
    if (stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent())) {
        TourData* tour = TourData::s_pInstance;
        if (tour->m_State == 0) {
            offsetZ = 1;
            if (tour->m_OceanSide == 1) {
                offsetX = 1;
            }
        }
    } else {
        offsetZ = 1;
        if (GetGardenPlus()->data.townData.townMap.oceanSide == 1) {
            offsetX = 1;
        }
    }
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    u32 width;
    u32 height;
    if (offsetZ != 0) {
        width = field->GetBlockWidth() - 1;
        height = field->GetBlockHeight() - 1;
    } else {
        width = field->GetBlockWidth();
        height = field->GetBlockHeight();
    }
    // (read but not used)
    const ssys::ma::Vec3* players[4];
    for (s32 i = 0; i < 4; i++) {
        players[i] = PlayerGetActorPosition(i, true);
    }
    s32 index = 0;
    item::Kind kind = item::KIND_FISH;
    Func617740(&index, &kind, id);
    u32 category = g_FishParams[id].category;
    if (kind == item::KIND_DUST || kind == item::KIND_FISH_EGG) {
        if (mode == 1) {
            category = s_JunkCategories[GetRandom(3)];
        } else {
            category = 5;
        }
    }
    const bool isIsland = stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent());
    for (; tries != 0; tries--) {
        s32 units[UNIT_NUM];
        units[UNIT_BLOCK_X] = s_Random.getU32(width) + offsetX;
        units[UNIT_BLOCK_Z] = s_Random.getU32(height) + offsetZ;
        if (!isIsland) {
            BsFishFieldMgr* mgr = BsFishFieldMgr::s_pInstance;
            bool isTaken = false;
            for (u32 i = 0; i < 8; i++) {
                AcFsFdShadow* fish = mgr->GetFish(i);
                if (fish != NULL && fish->m_BlockX == units[UNIT_BLOCK_X] &&
                    fish->m_BlockZ == units[UNIT_BLOCK_Z]) {
                    isTaken = true;
                    break;
                }
            }
            if (isTaken) {
                continue;
            }
        }
        bool isSuited;
        switch (category) {
        case 0:
            isSuited = Func6D0004(units[UNIT_BLOCK_X], units[UNIT_BLOCK_Z], FIELD_NAME_CURRENT);
            break;
        case 1:
            isSuited = Func6CFF9C(units[UNIT_BLOCK_X], units[UNIT_BLOCK_Z], FIELD_NAME_CURRENT);
            break;
        case 2:
            isSuited = Func6D010C(units[UNIT_BLOCK_X], units[UNIT_BLOCK_Z], FIELD_NAME_CURRENT);
            break;
        case 3:
            isSuited = Func6CFF40(units[UNIT_BLOCK_X], units[UNIT_BLOCK_Z], FIELD_NAME_CURRENT);
            break;
        case 4:
            isSuited = Func6D00C8(units[UNIT_BLOCK_X], units[UNIT_BLOCK_Z], FIELD_NAME_CURRENT);
            break;
        case 5:
        case 6:
        case 7:
            isSuited = Func6CFE10(units[UNIT_BLOCK_X], units[UNIT_BLOCK_Z], FIELD_NAME_CURRENT);
            break;
        default:
            isSuited = true;
            break;
        }
        if (!isSuited) {
            continue;
        }
        Field* current = FdInfo::GetCurrentField();
        if (current == NULL) {
            continue;
        }
        if (current->GetBg(units[UNIT_BLOCK_X], units[UNIT_BLOCK_Z]) == NULL) {
            continue;
        }
        const u32 start = s_Random.getU32(UNITS_PER_BLOCK);
        u32 i = start;
        do {
            units[UNIT_X] = i / UNIT_SIDE;
            units[UNIT_Z] = i % UNIT_SIDE;
            if (isUnit(units, id, category)) {
                unit[0] = units[UNIT_X] + units[UNIT_BLOCK_X] * UNIT_SIDE;
                unit[1] = units[UNIT_Z] + units[UNIT_BLOCK_Z] * UNIT_SIDE;
                if (!isIsland) {
                    return true;
                }
                ssys::ma::Vec3 position;
                FdInfo::ToCenterWorld(&position, unit[0], unit[1]);
                if (!IsNearOtherCreature(&position, false)) {
                    return true;
                }
                break;
            }
            if (++i >= UNITS_PER_BLOCK) {
                i = 0;
            }
        } while (i != start);
    }
    return false;
}

// 0x001F43E0 (name is ours)
bool AcObjectBase::FindInsectUnit(s32* unit, InsectUnitTest isUnit, u8 id, s32 tries)
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    const s32 width = field->GetBlockWidth() - 2;
    const s32 height = field->GetBlockHeight() - 2;
    const ssys::ma::Vec3* players[4];
    for (s32 i = 0; i < 4; i++) {
        players[i] = PlayerGetActorPosition(i, true);
    }
    bool isReady = false;
    BsInsectFieldMgr* mgr = BsInsectFieldMgr::s_pInstance;
    if (mgr != NULL && mgr->m_InitState == BsInsectFieldMgr::INIT_STATE_DONE) {
        isReady = true;
    } else {
        tries = 5;
    }
    const bool isKotobuki = stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent());
    const bool isIsland = stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent());
    if (isIsland) {
        tries = 4;
    }
    for (; tries != 0; tries--) {
        s32 units[UNIT_NUM];
        if (isIsland) {
            units[UNIT_BLOCK_X] = s_IslandBlocksX[tries - 1];
            units[UNIT_BLOCK_Z] = s_IslandBlocksZ[tries - 1];
        } else {
            units[UNIT_BLOCK_X] = s_Random.getU32(width) + 1;
            units[UNIT_BLOCK_Z] = s_Random.getU32(height) + 1;
            // (not a block with an insect)
            bool isTaken = false;
            for (u32 i = 0; i < BsInsectFieldMgr::MAX_ENTRY; i++) {
                AcInsectFieldBase* insect = BsInsectFieldMgr::s_pInstance->m_ListInsects[i].actor;
                if (insect != NULL && insect->m_BlockX == units[UNIT_BLOCK_X] &&
                    insect->m_BlockZ == units[UNIT_BLOCK_Z]) {
                    isTaken = true;
                    break;
                }
            }
            if (isTaken) {
                continue;
            }
        }
        if (!isKotobuki && isReady) {
            // (not a block near a player: the nearer it is in front of the player, the wider)
            // 0x0094EE38 (guard 0x0094EE34)
            static f32 s_InsectNearMinZ = FdInfo::UNIT_WORLD_SIZE_ZF * -16.0f;
            // 0x0094EE3C (guard 0x0094EE30)
            static f32 s_InsectNearMaxZ = FdInfo::UNIT_WORLD_SIZE_ZF * 5.0f;
            const f32 minX = FdInfo::BLOCK_WORLD_SIZE_XF * units[UNIT_BLOCK_X];
            const f32 minZ = FdInfo::BLOCK_WORLD_SIZE_ZF * units[UNIT_BLOCK_Z];
            const f32 maxX = minX + FdInfo::BLOCK_WORLD_SIZE_XF;
            const f32 maxZ = minZ + FdInfo::BLOCK_WORLD_SIZE_ZF;
            bool isNear = false;
            for (s32 i = 0; i < 4; i++) {
                const ssys::ma::Vec3* player = players[i];
                if (player == NULL) {
                    continue;
                }
                if (maxZ > player->z + s_InsectNearMinZ && s_InsectNearMaxZ > minZ - player->z) {
                    f32 t = 1.0f - ((minZ - player->z) - s_InsectNearMinZ) / (s_InsectNearMaxZ - s_InsectNearMinZ);
                    if (t < 0.0f) {
                        t = 0.0f;
                    } else if (t > 1.0f) {
                        t = 1.0f;
                    }
                    const f32 halfWidth = (13.0f + t * -7.0f) * FdInfo::UNIT_WORLD_SIZE_XF;
                    if (player->x - halfWidth < maxX && player->x + halfWidth >= minX) {
                        isNear = true;
                        break;
                    }
                }
            }
            if (isNear) {
                continue;
            }
        }
        Field* current = FdInfo::GetCurrentField();
        if (current == NULL) {
            continue;
        }
        const BgInfo* bg = current->GetBg(units[UNIT_BLOCK_X], units[UNIT_BLOCK_Z]);
        if (bg == NULL) {
            continue;
        }
        const u32 start = s_Random.getU32(UNITS_PER_BLOCK);
        u32 i = start;
        bool isFound = false;
        do {
            units[UNIT_X] = i / UNIT_SIDE;
            units[UNIT_Z] = i % UNIT_SIDE;
            const SvFgName* item = bg->GetFg(units[UNIT_X], units[UNIT_Z], 0);
            if (item != NULL && isUnit(item, units, id)) {
                unit[0] = units[UNIT_X] + units[UNIT_BLOCK_X] * UNIT_SIDE;
                unit[1] = units[UNIT_Z] + units[UNIT_BLOCK_Z] * UNIT_SIDE;
                isFound = true;
                break;
            }
            if (++i >= UNITS_PER_BLOCK) {
                i = 0;
            }
        } while (i != start);
        if (!isFound) {
            continue;
        }
        if (isIsland) {
            ssys::ma::Vec3 position;
            FdInfo::ToCenterWorld(&position, unit[0], unit[1]);
            if (IsNearOtherCreature(&position, true)) {
                continue;
            }
        }
        if (isKotobuki) {
            ssys::ma::Vec3 position;
            FdInfo::ToCenterWorld(&position, unit[0], unit[1]);
            ssys::ma::Vec3 curved;
            GetWorldCurvePositionFromCamera(&curved, position);
            if (IsInViewArea(&position, &curved, NULL, 50.0f)) {
                continue;
            }
            return true;
        }
        if (isReady && IsUnitInView(unit, id, true)) {
            continue;
        }
        return true;
    }
    return false;
}

// 0x001F491C (name is ours)
u32 AcObjectBase::MakeCreateArg(u32 id, u8 serial, u8 index, s32 value3, s32 value4)
{
    return (id & 0xFF) | serial << 8 | (index & 0xF) << 16 | value3 << 20 | value4 << 20;
}

// 0x001F493C (name is ours)
bool AcObjectBase::FindDiveUnit(s32* unit, FishUnitTest isUnit, u8 id, s32 tries)
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    const u32 width = field->GetBlockWidth();
    const u32 height = field->GetBlockHeight();
    const ssys::ma::Vec3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
    if (player == NULL) {
        return false;
    }
    // (on the stages of the tours only the island checks the distance)
    bool isCheckNear;
    if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
        isCheckNear = true;
    } else if (stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent())) {
        isCheckNear = false;
    } else {
        isCheckNear = true;
    }
    if (tries == 0) {
        return false;
    }
    const FishParam* param = &g_FishParams[id];
    do {
        s32 units[UNIT_NUM];
        units[UNIT_BLOCK_X] = s_Random.getU32(width);
        units[UNIT_BLOCK_Z] = s_Random.getU32(height);
        // (not a block with a sea creature)
        BsFishFieldMgr* mgr = BsFishFieldMgr::s_pInstance;
        const u32 num = BsFishFieldMgr::GetWaterItemNum();
        bool isTaken = false;
        for (u32 i = 0; i < num; i++) {
            s32 x = 0;
            s32 z = 0;
            if (mgr->GetWaterItemUnit(&x, &z, i) && units[UNIT_BLOCK_X] == x && units[UNIT_BLOCK_Z] == z) {
                isTaken = true;
                break;
            }
        }
        if (isTaken) {
            continue;
        }
        if (isCheckNear) {
            // (a block next to the player)
            // 0x0094EE48 (guard 0x0094EE44)
            static f32 s_DiveNearZ = FdInfo::BLOCK_WORLD_SIZE_ZF;
            // 0x0094EE4C (guard 0x0094EE40)
            static f32 s_DiveNearX = FdInfo::BLOCK_WORLD_SIZE_XF;
            const f32 minZ = FdInfo::BLOCK_WORLD_SIZE_ZF * units[UNIT_BLOCK_Z];
            const f32 minX = FdInfo::BLOCK_WORLD_SIZE_XF * units[UNIT_BLOCK_X];
            const f32 maxZ = minZ + FdInfo::BLOCK_WORLD_SIZE_ZF;
            const f32 maxX = minX + FdInfo::BLOCK_WORLD_SIZE_XF;
            if (player->z - s_DiveNearZ >= maxZ || player->z + s_DiveNearZ <= minZ ||
                player->x - s_DiveNearX >= maxX || player->x + s_DiveNearX <= minX) {
                continue;
            }
        }
        if (!Func6CFE10(units[UNIT_BLOCK_X], units[UNIT_BLOCK_Z], FIELD_NAME_CURRENT)) {
            continue;
        }
        const u8 category = param->category;
        Field* current = FdInfo::GetCurrentField();
        if (current == NULL) {
            continue;
        }
        if (current->GetBg(units[UNIT_BLOCK_X], units[UNIT_BLOCK_Z]) == NULL) {
            continue;
        }
        const u32 start = s_Random.getU32(UNITS_PER_BLOCK);
        u32 i = start;
        do {
            units[UNIT_X] = i / UNIT_SIDE;
            units[UNIT_Z] = i % UNIT_SIDE;
            if (isUnit(units, id, category)) {
                unit[0] = units[UNIT_X] + units[UNIT_BLOCK_X] * UNIT_SIDE;
                unit[1] = units[UNIT_Z] + units[UNIT_BLOCK_Z] * UNIT_SIDE;
                return true;
            }
            if (++i >= UNITS_PER_BLOCK) {
                i = 0;
            }
        } while (i != start);
    } while (--tries != 0);
    return false;
}

// 0x001F4C88 slot 0x88 (name is ours)
bool AcObjectBase::HasModel() const
{
    return true;
}

// 0x001F4C90 (name is ours)
bool AcObjectBase::FindFoodUnits(s32* antUnit, s32* flyUnit, bool* hasFly, InsectUnitTest isAntFood,
                                 InsectUnitTest isFlyFood, u8 antId, u8 flyId)
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    const u32 width = field->GetBlockWidth() - 2;
    const u32 height = field->GetBlockHeight() - 2;
    const u32 num = width * height;
    const u32 start = s_Random.getU32(num);
    u32 block = start;
    bool isAntFound = false;
    bool isFlyDone = isFlyFood == NULL;
    do {
        // (the blocks inside the border of the field)
        s32 units[UNIT_NUM];
        units[UNIT_BLOCK_X] = block / height + 1;
        units[UNIT_BLOCK_Z] = block % height + 1;
        if (units[UNIT_BLOCK_X] >= 1 && static_cast<u32>(units[UNIT_BLOCK_X]) <= width && units[UNIT_BLOCK_Z] >= 1 &&
            static_cast<u32>(units[UNIT_BLOCK_Z]) <= height) {
            if (!isAntFound) {
                Field* current = FdInfo::GetCurrentField();
                const BgInfo* bg;
                if (current != NULL && (bg = current->GetBg(units[UNIT_BLOCK_X], units[UNIT_BLOCK_Z])) != NULL) {
                    const u32 unitStart = s_Random.getU32(UNITS_PER_BLOCK);
                    u32 i = unitStart;
                    do {
                        units[UNIT_X] = i / UNIT_SIDE;
                        units[UNIT_Z] = i % UNIT_SIDE;
                        const SvFgName* item = bg->GetFg(units[UNIT_X], units[UNIT_Z], 0);
                        if (item != NULL && isAntFood(item, units, antId)) {
                            antUnit[0] = units[UNIT_X] + units[UNIT_BLOCK_X] * UNIT_SIDE;
                            antUnit[1] = units[UNIT_Z] + units[UNIT_BLOCK_Z] * UNIT_SIDE;
                            isAntFound = true;
                            break;
                        }
                        if (++i >= UNITS_PER_BLOCK) {
                            i = 0;
                        }
                    } while (i != unitStart);
                }
            }
            if (!isFlyDone) {
                Field* current = FdInfo::GetCurrentField();
                const BgInfo* bg;
                if (current != NULL && (bg = current->GetBg(units[UNIT_BLOCK_X], units[UNIT_BLOCK_Z])) != NULL) {
                    const u32 unitStart = s_Random.getU32(UNITS_PER_BLOCK);
                    u32 i = unitStart;
                    do {
                        units[UNIT_X] = i / UNIT_SIDE;
                        units[UNIT_Z] = i % UNIT_SIDE;
                        const SvFgName* item = bg->GetFg(units[UNIT_X], units[UNIT_Z], 0);
                        if (item != NULL && isFlyFood(item, units, flyId)) {
                            if (hasFly != NULL) {
                                *hasFly = true;
                            }
                            flyUnit[0] = units[UNIT_X] + units[UNIT_BLOCK_X] * UNIT_SIDE;
                            flyUnit[1] = units[UNIT_Z] + units[UNIT_BLOCK_Z] * UNIT_SIDE;
                            isFlyDone = true;
                            break;
                        }
                        if (++i >= UNITS_PER_BLOCK) {
                            i = 0;
                        }
                    } while (i != unitStart);
                }
            }
            if (isAntFound && isFlyDone) {
                return isAntFound;
            }
        }
        if (++block >= num) {
            block = 0;
        }
    } while (block != start);
    return isAntFound;
}

// 0x001F4F58 (name is ours)
bool AcObjectBase::IsUnitInView(const s32* unit, u8 id, bool useParamRadius)
{
    BsInsectFieldMgr* mgr = BsInsectFieldMgr::s_pInstance;
    if (mgr != NULL && mgr->m_InitState != BsInsectFieldMgr::INIT_STATE_DONE) {
        return false;
    }
    ssys::ma::Vec3 position;
    FdInfo::ToCenterWorld(&position, unit[0], unit[1]);
    position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
    ssys::ma::Vec3 curved;
    GetWorldCurvePositionFromCamera(&curved, position);
    nw::math::SPHERE sphere;
    sphere.center = curved;
    if (!useParamRadius) {
        sphere.radius = 16.0f;
    } else {
        sphere.radius = g_InsectParams[id].viewRadius;
    }
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera == NULL) {
        return false;
    }
    return camera->m_Frustum.IntersectSphere(sphere);
}

// 0x001F5020 slot 0x6C (name is ours)
void AcObjectBase::OnModelCreated()
{
    // empty (in the original too)
}

// 0x001F5024 slot 0x80 (name is ours)
void AcObjectBase::UpdateVelocity()
{
    m_Velocity.x = 0.0f;
    m_Velocity.y = 0.0f;
    m_Velocity.z = 0.0f;
    m_Speed += m_Acceleration;
    m_Sin = math::SinIdx(m_PrevRotation.y.value);
    m_Cos = math::CosIdx(m_PrevRotation.y.value);
    if (m_Speed != 0.0f) {
        m_Velocity.x = m_Sin * m_Speed;
        m_Velocity.z = m_Cos * m_Speed;
    }
}

// 0x001F50A0 slot 0x30
oml::framework::Result AcObjectBase::Draw()
{
    if (m_IsVisible) {
        AddToScene();
    }
    if (m_ShadowSize > 0.0f) {
        graphic::PutTurnedShadow(&m_CurvedPosition, m_CurveAngle, false, 0, m_ShadowRotateY, m_ShadowSize, m_ShadowSize2,
                   GetShadowOffset(), m_ShadowOpacity);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F5128 slot 0x64 (name is ours)
void AcObjectBase::Move()
{
    UpdateVelocity();
    m_BasePosition.x += m_Velocity.x;
    m_BasePosition.y += m_Velocity.y;
    m_BasePosition.z += m_Velocity.z;
    m_Position = m_BasePosition;
    m_Position.x += m_PositionOffset.x;
    m_Position.y += m_PositionOffset.y;
    m_Position.z += m_PositionOffset.z;
    m_GroundHeight = GetGroundHeight();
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

// 0x001F5254 slot 0x60 (name is ours)
void AcObjectBase::PreMove()
{
    // empty (in the original too)
}

// 0x001F5258 slot 0x0C
oml::framework::Result AcObjectBase::Initialize()
{
    if (m_InitState == INIT_STATE_NONE) {
        m_InitState = INIT_STATE_STARTED;
        m_PrevRotation = m_Rotation;
        m_Sin = math::SinIdx(m_PrevRotation.y.value);
        m_Cos = math::CosIdx(m_PrevRotation.y.value);
        Setup();
        m_BackupPosition = m_BasePosition;
        CreateHeap();
    }
    if (HasModel()) {
        if (!static_cast<ObjectResource*>(this)->Create(GetModelPath())) {
            return oml::framework::RESULT_RETRY;
        }
        OnModelCreated();
        SetupModel();
    }
    OnInitialized();
    m_InitState = INIT_STATE_DONE;
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F537C slot 0x24
oml::framework::Result AcObjectBase::Calc()
{
    if (m_IsResetOffsets) {
        ssys::ma::Vec3& positionOffset = m_PositionOffset;
        positionOffset.x = 0.0f;
        positionOffset.y = 0.0f;
        positionOffset.z = 0.0f;
        m_RotationOffset.x.value = 0;
        m_RotationOffset.y.value = 0;
        m_RotationOffset.z.value = 0;
    }
    PreMove();
    Move();
    OnCalc();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F53EC slot 0x2C
bool AcObjectBase::CanDraw() const
{
    if (Actor::CanDraw()) {
        return true;
    }
    return false;
}

// 0x001F5400 slot 0x18
oml::framework::Result AcObjectBase::Finalize()
{
    Cleanup();
    static_cast<ObjectResource*>(this)->Destroy();
    DestroyHeap();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F5450 slot 0x74 (name is ours)
void AcObjectBase::GetModelMatrix(nn::math::MTX34* matrix)
{
    m_Rotation = m_PrevRotation;
    m_Rotation.x.value += m_RotationOffset.x.value;
    m_Rotation.y.value += m_RotationOffset.y.value;
    m_Rotation.z.value += m_RotationOffset.z.value;
    *matrix = nn::math::MTX34(1.0f, 0.0f, 0.0f, m_CurvedPosition.x, 0.0f, 1.0f, 0.0f, m_CurvedPosition.y, 0.0f, 0.0f,
                              1.0f, m_CurvedPosition.z);
    if (m_CurveAngle != 0) {
        ssys::ma::RotateX(matrix, math::Angle16(static_cast<u16>(m_CurveAngle)));
    }
    if (m_Rotation.y.value != 0) {
        ssys::ma::RotateY(matrix, m_Rotation.y);
    }
    if (m_Rotation.x.value != 0) {
        ssys::ma::RotateX(matrix, m_Rotation.x);
    }
    if (m_Rotation.z.value != 0) {
        ssys::ma::RotateZ(matrix, m_Rotation.z);
    }
}

// 0x001F5584 slot 0x78 (name is ours)
void AcObjectBase::UpdateWorldCurve()
{
    m_CurveAngle =
        GetWorldCurvePositionFromCamera(&m_CurvedPosition, static_cast<const ssys::ma::Vec3&>(m_Position)).value;
}

// 0x001F55A8 (name is ours)
AcObjectBase::AcObjectBase()
{
    m_TargetPosition.x = 0.0f;
    m_TargetPosition.y = 0.0f;
    m_TargetPosition.z = 0.0f;
    m_Velocity.x = 0.0f;
    m_Velocity.y = 0.0f;
    m_Velocity.z = 0.0f;
    m_PositionOffset.x = 0.0f;
    m_PositionOffset.y = 0.0f;
    m_PositionOffset.z = 0.0f;
    m_RotationOffset.x.value = 0;
    m_RotationOffset.y.value = 0;
    m_RotationOffset.z.value = 0;
    m_CurveAngle = 0;
    m_ShadowSize = 0.0f;
    m_ShadowSize2 = 0.0f;
    m_ShadowOpacity = 1.0f;
    m_ShadowRotateY = 0;
    m_Acceleration = 0.0f;
    m_GroundHeight = 0.0f;
    m_ViewRadius = 0.0f;
    m_IsVisible = true;
    m_Sin = 0.0f;
    m_Cos = 0.0f;
    m_ItemUnique = 0;
    m_InitState = INIT_STATE_NONE;
    m_IsResetOffsets = true;
    m_IsUpdateFramesHidden = false;
}

// 0x0071272C (name is ours)
f32 AcObjectBase::GetGroundHeight() const
{
    return FdInfo::GetHeight(m_BasePosition, FIELD_NAME_CURRENT);
}

// 0x00712738 slot 0x84 (name is ours)
f32 AcObjectBase::GetShadowOffset() const
{
    return 0.0f;
}

// 0x00525440 (name is ours)
bool AcObjectBase::IsNearOtherCreature(const ssys::ma::Vec3* position, bool isInsect)
{
    if (isInsect) {
        // 0x0094EE58 (guard 0x0094EE54)
        static f32 s_InsectNearDistance = FdInfo::UNIT_WORLD_SIZE_XF * 3.0f;
        // 0x0094EE5C (guard 0x0094EE50)
        static f32 s_InsectNearDistanceSq = s_InsectNearDistance * s_InsectNearDistance;
        for (u32 i = 0; i < BsInsectFieldMgr::MAX_ENTRY; i++) {
            AcInsectFieldBase* insect = BsInsectFieldMgr::s_pInstance->m_ListInsects[i].actor;
            if (insect != NULL) {
                const f32 dx = insect->m_Position.x - position->x;
                const f32 dz = insect->m_Position.z - position->z;
                if (s_InsectNearDistanceSq > dx * dx + dz * dz) {
                    return true;
                }
            }
        }
    } else {
        // 0x0094EE68 (guard 0x0094EE64)
        static f32 s_FishNearDistance = FdInfo::UNIT_WORLD_SIZE_XF * 7.0f;
        // 0x0094EE6C (guard 0x0094EE60)
        static f32 s_FishNearDistanceSq = s_FishNearDistance * s_FishNearDistance;
        BsFishFieldMgr* mgr = BsFishFieldMgr::s_pInstance;
        for (u32 i = 0; i < 8; i++) {
            AcFsFdShadow* fish = mgr->GetFish(i);
            if (fish != NULL) {
                const f32 dx = fish->m_Position.x - position->x;
                const f32 dz = fish->m_Position.z - position->z;
                if (s_FishNearDistanceSq > dx * dx + dz * dz) {
                    return true;
                }
            }
        }
    }
    return false;
}

namespace netgame {

// a second entry into IsStageControl (only a nop in front of it)
// 0x0061B274 (name is ours)
bool IsStageControlEntry(const AcObjectBase* /* object */)
{
    return IsStageControl();
}

} // namespace netgame
