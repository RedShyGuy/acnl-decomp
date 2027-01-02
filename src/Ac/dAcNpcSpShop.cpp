#include "Ac/dAcNpcSpShop.h"
#include "ssys/ma/dVec3.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcPlayer.h"
#include "Ac/dAcNpcSpShopExtern.h"
#include "Ac/dAcNpcSpShop_ShopNpcTalkRecept.h"
#include "Camera/camera_Extern.h"
#include "demo/demo_Api.h"
#include "demo/demo_Extern.h"
#include "fgobj/fgobj_Extern.h"
#include "Item/item_Api.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "List/dCatalogBase.h"
#include "Npc/dNpcAction.h"
#include "Npc/dNpcMove.h"
#include "Npc/npc_Extern.h"
#include "Other/dController.h"
#include "Other/dProcMgr.h"
#include "script/dScriptExtern.h"
#include "Sound/sound_Extern.h"
#include "ssys/ma/ma_Math.h"
#include "stage/dTransitionMgr.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvMail.h"
#include "netgame/netgame_Api.h"

// 0x001C0934
AcNpcSpShop::AcNpcSpShop(NpcTalkRecept* recept, NpcModel* model)
    : AcNpcSp(recept, model), m_1DE4(2), m_TransitionHandle(-1), m_IsPlayerInArea(true), m_Follower(this)
{
    // (the original writes these after the follower is constructed)
    m_1DD4 = 0;
    m_1DD5 = 1;
    m_PlayerX = -1;
    m_PlayerZ = -1;
}

// (placeholder for the derived classes that are not decompiled yet)
AcNpcSpShop::AcNpcSpShop() : AcNpcSp(), m_Follower(this)
{
}

// 0x001C0A7C slot 0x00 | slot vf_0x00 of oml::framework::Process
// 0x001C09B4 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
AcNpcSpShop::~AcNpcSpShop()
{
    // (only the members are destroyed)
}

inline bool AcNpcSpShop::IsOutsideArea(s32 x) const
{
    if (stage::GetCurrent() == stage::NAME_DEPARTMENT_STORE_1F) {
        if (GetIndex() == PROC_AC_NPC_SP_SHOP_GARDENING) {
            return x < 8;
        }
        return x >= 8;
    }
    if (stage::GetCurrent() == stage::NAME_RECYCLE_SHOP && GetIndex() == PROC_AC_NPC_SP_SHOP_RECYCLE && x >= 11) {
        return true;
    }
    return false;
}

// 0x001BF064 slot 0x80
bool AcNpcSpShop::EndInitialize()
{
    if (!AcNpcSp::EndInitialize()) {
        return false;
    }
    vf_0x170();
    m_Action.m_MoveSpeeds[0] = NpcMove::PARAM_UNKNOWN_CC.speed;
    m_Action.m_MoveSpeeds[1] = g_Unknown881B3C * 1.33f;
    m_Action.m_MoveSpeeds[2] = g_Unknown881B3C * 2.0f;
    m_IsReturning = false;
    if (stage::IsKind(stage::KIND_SCREEN, stage::GetPrevious()) ||
        stage::IsKind(stage::KIND_SCREEN, stage::GetPrevious())) {
        OffFlag(FLAG_UNKNOWN_9);
    }
    return true;
}

// 0x001BF120
bool AcNpcSpShop::Func1BF120(f32 nearDistance, f32 farDistance)
{
    if (PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true) == NULL) {
        return false;
    }
    const f32 distance = GetDistanceToPlayer(netgame::PLAYER_NO_MY_NO, NULL, true);
    m_WalkTarget = GetWalkTarget(true);
    if (distance <= farDistance) {
        return true;
    }
    if (m_WalkTarget.x == m_Position.x && m_WalkTarget.y == m_Position.y && m_WalkTarget.z == m_Position.z) {
        return true;
    }
    const ssys::ma::Vec3* position = static_cast<const ssys::ma::Vec3*>(&m_Position);
    if (ssys::ma::GetAngleDistance(m_Rotation.y.value, math::GetAngleY(position, &m_WalkTarget)) > 0x4000) {
        if (m_Action.m_State != 4) {
            const math::Angle16 angle = math::GetAngleY(position, &m_WalkTarget);
            m_Action.RequestState4(0, angle, g_Unknown9547E2, 0, g_Unknown8816A4);
        }
    } else if (distance > nearDistance) {
        if (m_Action.m_State == 2 || m_Action.m_State == 9) {
            m_Action.SetStartTarget(&m_WalkTarget);
        } else {
            m_Action.RequestState9(0, &m_WalkTarget, g_Unknown9547DE, 0, NpcAction::ARRIVE_DISTANCES[1]);
        }
    } else if (m_Action.m_State == 1 || m_Action.m_State == 8) {
        m_Action.SetStartTarget(&m_WalkTarget);
    } else {
        m_Action.RequestState8(0, &m_WalkTarget, g_Unknown9547DC, 0, NpcAction::ARRIVE_DISTANCES[0]);
    }
    return false;
}

// 0x001BF310 slot 0x8C
bool AcNpcSpShop::EndFinalize()
{
    if (!AcNpc::EndFinalize()) {
        return false;
    }
    if (stage::GetTransitionMgr()->HasHandle(m_TransitionHandle)) {
        stage::GetTransitionMgr()->RemoveHandle(m_TransitionHandle);
    }
    return true;
}

// 0x001BF350
bool AcNpcSpShop::Func1BF350()
{
    if (!vf_0x168()) {
        return false;
    }
    if (!stage::GetTransitionMgr()->HasHandle(m_TransitionHandle)) {
        return false;
    }
    const ssys::ma::Vec3* position = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
    if (position == NULL) {
        return false;
    }
    if (m_TransitionHandle >= 0 && GetAttribute95E740At(*position, FIELD_NAME_CURRENT) != m_TransitionHandle) {
        m_IsPlayerInArea = false;
        return false;
    }
    if (m_IsPlayerInArea || demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
        return false;
    }
    m_IsPlayerInArea = true;
    return true;
}

// 0x001BF408 slot 0x170
void AcNpcSpShop::vf_0x170()
{
    if (vf_0x168()) {
        m_TransitionHandle = 0;
        stage::GetTransitionMgr()->AddHandle(m_TransitionHandle);
    }
}

// 0x001BF450
ssys::ma::Vec3 AcNpcSpShop::GetWalkTarget(bool isNewSearch)
{
    if (FdInfo::GetCurrentField() == NULL) {
        return m_Position;
    }
    const ssys::ma::Vec3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
    if (player == NULL) {
        return m_Position;
    }
    s32 x = 0;
    s32 z = 0;
    FdInfo::ToUnit(x, z, *player);
    if (!IsOutsideArea(x) && FdInfo::IsUnknownFlag80(x, z, FIELD_NAME_CURRENT)) {
        FdInfo::ToUnit(m_PlayerX, m_PlayerZ, *player);
    }
    if (m_PlayerX < 0 || m_PlayerZ < 0) {
        return m_Position;
    }
    ssys::ma::Vec3 target;
    FdInfo::ToCenterWorld(&target, m_PlayerX, m_PlayerZ);
    ssys::ma::Vec3 center;
    FdInfo::ToCenterWorld(&center, m_Position);
    if (center.x == target.x && center.y == target.y && center.z == target.z) {
        return m_Position;
    }
    target.y = 0.0f;
    center.y = 0.0f;
    ssys::ma::Vec3 result = target;
    const ssys::ma::Vec3* position = static_cast<const ssys::ma::Vec3*>(&m_Position);
    s32 npcX = 0;
    s32 npcZ = 0;
    FdInfo::ToUnit(npcX, npcZ, *position);
    if (IsOutsideArea(npcX) || !FdInfo::IsUnknownFlag80(npcX, npcZ, FIELD_NAME_CURRENT)) {
        // back to the home unit
        ssys::ma::Vec3 home;
        FdInfo::ToCenterWorld(&home, m_HomeX, m_HomeZ);
        if (m_IsReturning) {
            if (isNewSearch || !m_Follower.UpdateTarget(&result, position)) {
                m_Follower.SearchTarget(position, &home, false);
                if (!m_Follower.UpdateTarget(&result, position)) {
                    result = m_Position;
                }
            }
        } else {
            m_Follower.SearchTarget(position, &home, false);
            m_IsReturning = true;
        }
    } else if (isNewSearch || !m_Follower.UpdateTarget(&result, position)) {
        // next to the player
        m_Follower.SearchTarget(position, &target, true);
        if (!m_Follower.UpdateTarget(&result, position)) {
            result = m_Position;
        }
    }
    return result;
}

// 0x001BF7E4 slot 0x148
bool AcNpcSpShop::vf_0x148()
{
    AcNpc::vf_0x148();
    if (vf_0x178() && !IsFlag(FLAG_TALK_PLAYER) && OrderTalk()) {
        GetShopRecept()->m_State = 1;
    }
    return true;
}

// 0x001C0874 slot 0x178
bool AcNpcSpShop::vf_0x178()
{
    SvFgName item;
    s32 x;
    s32 z;
    u32 price;
    if (vf_0x174(PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false), &item, &x, &z, &price)) {
        GetShopRecept()->SetItem(&item, x, z, price);
        if (GetShopRecept()->m_ItemIndex >= 0) {
            return true;
        }
    }
    return false;
}

// 0x0070D9EC slot 0x5C
void* AcNpcSpShop::vf_0x5C()
{
    const AcNpcSpShop* self = this;
    if (self->GetShopRecept()->m_Unknown2DC) {
        return NULL;
    }
    const ShopNpcTalkRecept* recept = self->GetShopRecept();
    if (recept->m_IsLookAtItem && !recept->m_Unknown2DC) {
        return const_cast<ssys::ma::Vec3*>(&self->GetShopRecept()->m_ItemPosition);
    }
    return AcNpc::vf_0x5C();
}

// 0x0070DA64 slot 0x168
bool AcNpcSpShop::vf_0x168()
{
    if (netgame::IsMultiplePlayer()) {
        return false;
    }
    return true;
}

// 0x0070DA7C slot 0x164
bool AcNpcSpShop::vf_0x164()
{
    if (netgame::IsMultiplePlayer() || stage::IsKind(stage::KIND_SCREEN, stage::GetPrevious()) ||
        stage::IsKind(stage::KIND_SCREEN, stage::GetPrevious())) {
        return false;
    }
    return true;
}

// 0x0070DAC8 slot 0x18C
bool AcNpcSpShop::vf_0x18C()
{
    if (!m_1DD4 &&
        ssys::ma::GetAngleDistance(m_Rotation.y.value, GetAngleTo(PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false)).value) >
            0x4000) {
        return true;
    }
    if (!m_1DD4) {
        return false;
    }
    if (ssys::ma::GetAngleDistance(m_Rotation.y.value, GetAngleTo(PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false)).value) <=
        0) {
        return false;
    }
    if (PlayerGetReadyActor(netgame::PLAYER_NO_MY_NO, true) == NULL) {
        return true;
    }
    s32 x = 0;
    s32 z = 0;
    FdInfo::ToUnit(x, z, static_cast<Actor*>(PlayerGetReadyActor(netgame::PLAYER_NO_MY_NO, true))->m_Position);
    if (IsOutsideArea(x)) {
        return false;
    }
    return FdInfo::IsUnknownFlag80(x, z, FIELD_NAME_CURRENT);
}

// 0x0070DC50 slot 0x188
bool AcNpcSpShop::vf_0x188()
{
    return true;
}

// 0x0070DC58 slot 0x16C
bool AcNpcSpShop::vf_0x16C()
{
    return false;
}

// 0x0070DC60 slot 0x60
const nn::math::VEC3_* AcNpcSpShop::vf_0x60()
{
    const AcNpcSpShop* self = this;
    if (!self->GetShopRecept()->m_Unknown2E0) {
        return NULL;
    }
    if (self->GetShopRecept()->m_Unknown2DC && self->GetShopRecept()->m_Unknown2DC) {
        return NULL;
    }
    const ShopNpcTalkRecept* recept = self->GetShopRecept();
    if (recept->m_IsLookAtItem && !recept->m_Unknown2DC) {
        return &self->GetShopRecept()->m_ItemPosition;
    }
    return AcNpc::vf_0x60();
}

// 0x0070DD10 slot 0x54
const nn::math::VEC3_* AcNpcSpShop::vf_0x54()
{
    const AcNpcSpShop* self = this;
    if (!self->GetShopRecept()->m_Unknown2E0) {
        return NULL;
    }
    if (self->GetShopRecept()->m_Unknown2DC && self->GetShopRecept()->m_Unknown2DC) {
        return NULL;
    }
    const ShopNpcTalkRecept* recept = self->GetShopRecept();
    if (recept->m_IsLookAtItem && !recept->m_Unknown2DC) {
        return &self->GetShopRecept()->m_ItemPosition;
    }
    return AcNpc::vf_0x58();
}

// 0x0070DDC0 slot 0x17C
bool AcNpcSpShop::vf_0x17C()
{
    if (netgame::IsMultiplePlayer() || demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
        return false;
    }
    return !GetGardenPlus()->data.townData.shops.shopZakka.IsOpen();
}

// 0x0070DE08 slot 0x174
bool AcNpcSpShop::vf_0x174(DemoActor* actor, SvFgName* item, s32* x, s32* z, u32* price)
{
    if (actor == NULL) {
        return false;
    }
    if (!Controller::IsTrigAIfAllowed() || FdInfo::GetCurrentField() == NULL) {
        return false;
    }
    if (IsFlag(FLAG_UNKNOWN_10)) {
        return false;
    }
    // the unit in front of the actor
    ssys::ma::Vec3 position(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_XF);
    RotateY(&position, actor->m_Rotation.y);
    position.x += actor->m_Position.x;
    position.y += actor->m_Position.y;
    position.z += actor->m_Position.z;
    if (FdInfo::GetAttribute(position, FIELD_NAME_CURRENT) == FIELD_ATTRIBUTE_UNKNOWN_BB) {
        return false;
    }
    s32 blockX;
    s32 blockZ;
    s32 unitX;
    s32 unitZ;
    FdInfo::ToBlockAndLocalUnit(blockX, blockZ, unitX, unitZ, position);
    if ((blockX | blockZ) != 0) {
        return false;
    }
    // from the unit in front of an item to the item
    switch (GetShopUnitKind(unitX, unitZ)) {
    case UNIT_KIND_COUNTER:
        if (!PlayerIsOwnSaveValid()) {
            return false;
        }
        break;
    case UNIT_KIND_NONE:
        return false;
    case UNIT_KIND_FRONT_FORWARD:
        if (stage::GetCurrent() != stage::NAME_TOUR_DESK) {
            unitZ++;
        }
        break;
    case UNIT_KIND_FRONT_FORWARD_LEFT:
        unitX--;
        if (stage::GetCurrent() != stage::NAME_TOUR_DESK) {
            unitZ++;
        }
        break;
    case UNIT_KIND_FRONT_BACK:
        if (stage::GetCurrent() == stage::NAME_TOUR_DESK) {
            unitZ--;
        }
        break;
    case UNIT_KIND_FRONT_BACK_LEFT:
        unitX--;
        if (stage::GetCurrent() == stage::NAME_TOUR_DESK) {
            unitZ--;
        }
        break;
    }
    const u8 kind = GetShopUnitKind(unitX, unitZ);
    SvFgName found = Func6FABF0(unitX, unitZ);
    if (kind == UNIT_KIND_COUNTER && (found.GetFgNameId() == SvFgName::NAME_RETAIL_CUSTOMISE_GIANT_ITEM_BOX ||
                                      found.GetFgNameId() == SvFgName::NAME_RETAIL_CUSTOMISE_GIANT_ITEM_SIGN)) {
        const SvTownShopsUnk13428* counter = &GetGardenPlus()->data.townData.shops.unk_0x13428;
        if (counter != NULL) {
            found = counter->GetUnk10Item(FindShopItemIndex(unitX, unitZ));
        }
    }
    if (found.IsEmpty()) {
        return false;
    }
    s32 value = 0;
    if (!found.Func769190()) {
        if (!found.IsUsual()) {
            return false;
        }
        switch (found.GetKind()) {
        case item::KIND_CLEAR_FTR:
        case item::KIND_CAN_SIT_CHAIR_IN_ALL_STAGE:
        case item::KIND_DUMMY_LOCKER:
            return false;
        default:
            break;
        }
        if (found.GetKind() != item::KIND_SOLD_OUT_RECYCLE &&
            (found.GetKind() == item::KIND_SOLD_OUT || found.GetKind() == item::KIND_SOLD_OUT_WALL ||
             found.GetKind() == item::KIND_SOLD_OUT_RECYCLE || found.GetKind() == item::KIND_SOLD_OUT_TSUNEKICHI ||
             !found.IsUsual())) {
            return false;
        }
        if (GetIndex() == PROC_AC_NPC_SP_SHOP_CAMP) {
            value = 5;
        } else {
            value = Func76AA18(&found);
            if (GetIndex() == PROC_AC_NPC_SP_SHOP_TUBUKICHI || GetIndex() == PROC_AC_NPC_SP_SHOP_MAMEKICHI ||
                (GetIndex() == PROC_AC_NPC_SP_SHOP_GARDENING &&
                 GetGardenPlus()->data.townData.shops.leif.unlockStatus >= 3)) {
                const SvShopZakka* shop = &GetGardenPlus()->data.townData.shops.shopZakka;
                if (shop != NULL && (shop->IsTimeServiceNow() || shop->IsDayBeforeRenovation())) {
                    value /= 2;
                }
            }
        }
    }
    if (item != NULL) {
        *item = found;
    }
    if (x != NULL) {
        *x = unitX;
    }
    if (z != NULL) {
        *z = unitZ;
    }
    if (price != NULL) {
        *price = value;
    }
    return true;
}

// 0x0070E2D8 slot 0x48
bool AcNpcSpShop::vf_0x48(DemoActor* actor)
{
    if (vf_0x174(actor, NULL, NULL, NULL, NULL)) {
        return false;
    }
    return AcNpc::vf_0x48(actor);
}

// 0x0057BB04 slot 0x50
void AcNpcSpShop::vf_0x50(u8 message, netgame::PlayerNo player)
{
    if (player == netgame::PLAYER_NO_MY_NO) {
        if (message == 1) {
            GetShopRecept()->m_Unknown2E0 = true;
        } else if (message == 3) {
            GetShopRecept()->m_Unknown2E0 = false;
            if (GetShopRecept()->m_State == 1) {
                GetShopRecept()->m_TalkCtrl.m_IsCameraKept = true;
                GetShopRecept()->FocusOnItem();
            }
        }
    }
    AcNpc::vf_0x50(message, player);
}

// 0x00578340 slot 0x90
void AcNpcSpShop::vf_0x90(u8 message)
{
    if (message == 1) {
        GetShopRecept()->m_Unknown2E0 = true;
        GetShopRecept()->m_IsLookAtItem = false;
        GetShopRecept()->m_State = 0;
    } else if (message == 3) {
        GetShopRecept()->m_Unknown2E0 = true;
        if (GetShopRecept()->m_State == 1) {
            GetShopRecept()->m_IsLookAtItem = true;
            GetShopRecept()->FocusOnItem();
        } else {
            GetShopRecept()->m_IsLookAtItem = false;
        }
        if (GetShopRecept()->m_State == 3) {
            OffFlag(FLAG_UNKNOWN_9);
            GetShopRecept()->m_TalkCtrl.m_IsCameraKept = true;
            GetShopRecept()->StartCamera(false);
        }
    }
    AcNpc::vf_0x90(message);
}

// 0x00605C2C slot 0x24
oml::framework::Result AcNpcSpShop::Calc()
{
    return AcNpcSp::Calc();
}

// 0x00752DB4 slot 0x58
const nn::math::VEC3_* AcNpcSpShop::vf_0x58()
{
    return AcNpc::vf_0x58();
}

// 0x006E5080 slot 0x11C
void AcNpcSpShop::vf_0x11C()
{
    AcNpc::vf_0x11C();
    ClearFlag3();
}

// The Thumb part of AcNpcSpShop (the start of the initialization: the home unit).
#pragma thumb

// 0x00106C11
bool AcNpcSpShop::StartInitialize()
{
    if (!AcNpcSp::StartInitialize()) {
        return false;
    }
    m_HomeZ = 0;
    m_HomeX = 0;
    if (GetIndex() == PROC_AC_NPC_SP_SHOP_GARDENING && Func3007BC(&m_HomeX, &m_HomeZ, UNIT_KIND_HOME_2, 0)) {
        SetPositionToUnit(m_HomeX, m_HomeZ);
    } else if (GetIndex() == PROC_AC_NPC_SP_SHOP_REMAKE) {
        if (GetGardenPlus()->data.townData.shops.unk_0x13428.IsRemakeUnlocked()) {
            if (Func3007BC(&m_HomeX, &m_HomeZ, UNIT_KIND_HOME_2, 0)) {
                SetPositionToUnit(m_HomeX, m_HomeZ);
            }
        } else if (Func3007BC(&m_HomeX, &m_HomeZ, UNIT_KIND_HOME_3, 0)) {
            SetPositionToUnit(m_HomeX, m_HomeZ);
        }
    } else if (GetIndex() == PROC_AC_NPC_SP_SHOP_MAMEKICHI && stage::GetCurrent() == stage::NAME_RECYCLE_SHOP) {
        if (Func3007BC(&m_HomeX, &m_HomeZ, UNIT_KIND_HOME_4, 0)) {
            SetPositionToUnit(m_HomeX, m_HomeZ);
        }
    } else if ((netgame::IsMultiPlayer() && Func3007BC(&m_HomeX, &m_HomeZ, UNIT_KIND_HOME_MULTIPLAYER, 0)) ||
               Func3007BC(&m_HomeX, &m_HomeZ, UNIT_KIND_HOME, 0)) {
        SetPositionToUnit(m_HomeX, m_HomeZ);
    }
    return true;
}

#pragma arm
