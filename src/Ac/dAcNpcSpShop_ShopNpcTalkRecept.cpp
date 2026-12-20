#include "Ac/dAcNpcSpShop_ShopNpcTalkRecept.h"
#include "libms/FlowNodeBranch.h"
#include "libms/FlowNodeEvent.h"
#include "Ac/dAcNpcSp.h"
#include "Ac/dAcNpcSpShopExtern.h"
#include "Bs/dBsShadowExtern.h"
#include "Camera/camera_Api.h"
#include "field/dFdInfo.h"
#include "field/field_Extern.h"
#include "Item/item_Api.h"
#include "Other/dOrderList.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvShopZakkaExtern.h"

// 0x0094EDCC
f32 g_Unknown94EDCC = 0.0f;

namespace {

// the camera settings at a wallpaper / a carpet that ShowItem puts into the room, after GetShopIndex
// 0x00843744
const u8 s_WallpaperCameraSettings[] = {33, 35, 37, 39, 41, 46};
// 0x0084374A
const u8 s_CarpetCameraSettings[] = {34, 36, 38, 40, 42, 47};

// the shop of the current stage for the camera tables: 0 T&T Mart (and the rest), 1 Super T&T, 2 TIY, 3 T&T Emporium
// (floor 1, and GracieGrace in one state of Func302940), 4 GracieGrace, 5 Retail
DECOMP_ALWAYS_INLINE u32 GetShopIndex()
{
    switch (stage::GetCurrent()) {
    case stage::NAME_HOME_CENTER:
        return 2;
    case stage::NAME_RECYCLE_SHOP:
        return 5;
    case stage::NAME_SUPERMARKET:
        return 1;
    case stage::NAME_DEPARTMENT_STORE_2F:
        return 3;
    case stage::NAME_DEPARTMENT_STORE_3F:
        return GetGardenPlus()->data.townData.shops.gracie.Func302940() ? 3 : 4;
    case stage::NAME_CONVENIENCE_STORE:
    default:
        return 0;
    }
}

} // namespace

// (placeholder: the constructor is in the modules)
AcNpcSpShop::ShopNpcTalkRecept::ShopNpcTalkRecept()
{
}

// 0x001C0770 slot 0x00 | slot vf_0x00 of script::ITalkRecept
// 0x001C06C0 slot 0x04 | slot vf_0x04 of script::ITalkRecept (deleting dtor)
// 0x007734EC (thunk)
// 0x0077343C (deleting thunk)
AcNpcSpShop::ShopNpcTalkRecept::~ShopNpcTalkRecept()
{
    // (only the members are destroyed)
}

// 0x001BF850 slot 0x11C
// 0x001BF848 (thunk)
s32 AcNpcSpShop::ShopNpcTalkRecept::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = NpcSpTalkRecept::OnEvent(flow, node);
    if (result != RESULT_NONE) {
        return result;
    }
    switch (node.GetId()) {
    case EVENT_RECEIVE_MONEY: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && player->playerInfo.IsValid()) {
            Func2C00A8(&player->inventory, m_Price);
            GetCensus()->AddBellsEarned(m_Price);
        }
        break;
    }
    case EVENT_PAY_MONEY: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && player->playerInfo.IsValid()) {
            Func2C02C8(&player->inventory, m_Price);
            GetCensus()->AddBellsSpent(m_Price);
        }
        break;
    }
    case EVENT_CAMERA:
        switch (node.GetParam()) {
        case CAMERA_EVENT_FOCUS_ITEM:
            FocusOnItem();
            break;
        case CAMERA_EVENT_START:
            StartCamera(true);
            break;
        case CAMERA_EVENT_LOOK_AT_ITEM:
            m_IsLookAtItem = true;
            m_Unknown2DC = false;
            FocusOnItem();
            break;
        case CAMERA_EVENT_STOP_LOOK_AT_ITEM:
            m_IsLookAtItem = false;
            m_Unknown2DC = false;
            StartCamera(true);
            break;
        case CAMERA_EVENT_STOP_LOOK_AT_ITEM_UNKNOWN:
            m_IsLookAtItem = false;
            m_Unknown2DC = false;
            StartCamera(true);
            static_cast<AcNpcSp*>(m_pNpc)->Func605B94();
            break;
        }
        break;
    default:
        return result;
    }
    return RESULT_DONE;
}

// 0x001BFA00 slot 0x120
// 0x007733A4 (thunk)
s32 AcNpcSpShop::ShopNpcTalkRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = NpcSpTalkRecept::OnBranch(index, node);
    if (result != RESULT_NONE) {
        return result;
    }
    switch (node.GetId()) {
    case BRANCH_NOT_ENOUGH_MONEY:
        *index = GetBellsInPockets(&SvGetCurrentPlayer()->inventory) < m_Price ? 1 : 0;
        break;
    case BRANCH_NO_FREE_SLOT:
        *index = CountFreeSlotsAfterPaying(m_Price) < 1 ? 1 : 0;
        break;
    default:
        return result;
    }
    return RESULT_DONE;
}

// 0x001BFA94 slot 0x110
void AcNpcSpShop::ShopNpcTalkRecept::vf_0x110()
{
    NpcTalkRecept::vf_0x110();
    if (m_IsWallpaperShown && Func285104() != NULL) {
        if (Func769264(&m_Item) == item::GROUP_CARD_SERIES) {
            Func14FDC8(Func285104());
        } else {
            Func14FDB8(Func285104());
        }
        m_IsWallpaperShown = false;
    }
    if (m_IsCarpetShown && Func285104() != NULL && Func285104() != NULL) {
        if (Func769264(&m_Item) == item::GROUP_CARD_SERIES) {
            Func14FDD0(Func285104());
        } else {
            Func14FDC0(Func285104());
        }
        m_IsCarpetShown = false;
    }
    m_IsLookAtItem = false;
    m_Unknown2DC = false;
    m_TalkCtrl.m_IsCameraKept = false;
    m_Unknown2E0 = false;
}

// 0x001BFB8C slot 0x140
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x140(u16 param0, u16 param1)
{
    switch (m_State) {
    case 0:
        return vf_0x170(param0, param1);
    case 1:
        return vf_0x174(param0, param1);
    case 2:
        return vf_0x178(param0, param1);
    case 3:
        return vf_0x17C(param0, param1);
    case 4:
        return vf_0x180(param0, param1);
    case 5:
        return vf_0x184(param0, param1);
    }
    return RESULT_NONE;
}

// 0x001C0094 slot 0x144
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x144(u32* index, u32 param)
{
    switch (m_State) {
    case 0:
        return vf_0x188(index, param);
    case 1:
        return vf_0x1B0(index, param);
    case 2:
        return vf_0x1D8(index, param);
    case 3:
        return vf_0x200(index, param);
    case 5:
        return vf_0x208(index, param);
    }
    return RESULT_NONE;
}

// 0x001C0100 slot 0x148
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x148(u32* index, u32 param)
{
    switch (m_State) {
    case 0:
        return vf_0x18C(index, param);
    case 1:
        return vf_0x1B4(index, param);
    case 2:
        return vf_0x1DC(index, param);
    case 3:
        return vf_0x204(index, param);
    case 5:
        return vf_0x20C(index, param);
    }
    return RESULT_NONE;
}

// 0x001C016C slot 0x14C
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x14C(u32* index, u32 param)
{
    switch (m_State) {
    case 0:
        return vf_0x190(index, param);
    case 1:
        return vf_0x1B8(index, param);
    case 2:
        return vf_0x1E0(index, param);
    }
    return RESULT_NONE;
}

// 0x001C01B4 slot 0x150
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x150(u32* index, u32 param)
{
    switch (m_State) {
    case 0:
        return vf_0x194(index, param);
    case 1:
        return vf_0x1BC(index, param);
    case 2:
        return vf_0x1E4(index, param);
    }
    return RESULT_NONE;
}

// 0x001C01FC slot 0x154
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x154(u32* index, u32 param)
{
    switch (m_State) {
    case 0:
        return vf_0x198(index, param);
    case 1:
        return vf_0x1C0(index, param);
    case 2:
        return vf_0x1E8(index, param);
    }
    return RESULT_NONE;
}

// 0x001C0244 slot 0x158
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x158(u32* index, u32 param)
{
    switch (m_State) {
    case 0:
        return vf_0x19C(index, param);
    case 1:
        return vf_0x1C4(index, param);
    case 2:
        return vf_0x1EC(index, param);
    }
    return RESULT_NONE;
}

// 0x001C028C slot 0x15C
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x15C(u32* index, u32 param)
{
    switch (m_State) {
    case 0:
        return vf_0x1A0(index, param);
    case 1:
        return vf_0x1C8(index, param);
    case 2:
        return vf_0x1F0(index, param);
    }
    return RESULT_NONE;
}

// 0x001C02D4 slot 0x160
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x160(u32* index, u32 param)
{
    switch (m_State) {
    case 0:
        return vf_0x1A4(index, param);
    case 1:
        return vf_0x1CC(index, param);
    case 2:
        return vf_0x1F4(index, param);
    }
    return RESULT_NONE;
}

// 0x001C031C slot 0x164
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x164(u32* index, u32 param)
{
    switch (m_State) {
    case 0:
        return vf_0x1A8(index, param);
    case 1:
        return vf_0x1D0(index, param);
    case 2:
        return vf_0x1F8(index, param);
    }
    return RESULT_NONE;
}

// 0x001C0364 slot 0x168
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x168(u32* index, u32 param)
{
    switch (m_State) {
    case 0:
        return vf_0x1AC(index, param);
    case 1:
        return vf_0x1D4(index, param);
    case 2:
        return vf_0x1FC(index, param);
    }
    return RESULT_NONE;
}

// 0x001BFC04 slot 0x100
void AcNpcSpShop::ShopNpcTalkRecept::vf_0x100()
{
    m_Unknown2DC = false;
    m_IsWallpaperShown = false;
    m_IsCarpetShown = false;
}

// 0x001BFC18
bool AcNpcSpShop::ShopNpcTalkRecept::Func1BFC18(const SvFgName* item)
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL && player->playerInfo.IsValid() && Func2BFED8(&player->inventory, item, 0) != 0) {
        return true;
    }
    return false;
}

// 0x001BFC68
void AcNpcSpShop::ShopNpcTalkRecept::SetState(u8 state)
{
    m_State = state;
}

// 0x001BFC70 slot 0x9C
void AcNpcSpShop::ShopNpcTalkRecept::OnMessageStart(script::TalkLabel* message)
{
    NpcTalkRecept::OnMessageStart(message);
    SvPlayer* player = SvGetCurrentPlayer();
    m_PlayerOutfit = player->playerAppearance.playerOutfit;
    m_PlayerOutfitCopy = player->playerAppearance.playerOutfit;
    if (!m_Item.IsEmpty()) {
        SetItemWord(&m_Item, 0);
    }
}

// 0x001BFD98
void AcNpcSpShop::ShopNpcTalkRecept::ShowItem()
{
    if (Func285104() == NULL) {
        return;
    }
    nn::math::VEC3 position;
    FdInfo::ToCenterWorld(&position, 8, 8);
    if (m_Item.GetKind() == item::KIND_DUMMY_WALL) {
        if (m_IsWallpaperShown) {
            return;
        }
        if (Func769264(&m_Item) == item::GROUP_CARD_SERIES) {
            Func14FDE8(Func285104(), &m_Item, 1);
            camera::SetSettingAt(&position, 41, 0, 0);
        } else {
            Func14FDE0(Func285104(), &m_Item, 1);
            camera::SetSettingAt(&position, s_WallpaperCameraSettings[GetShopIndex()], 0, 0);
        }
        m_IsWallpaperShown = true;
    } else if (m_Item.GetKind() == item::KIND_CARPET) {
        if (m_IsCarpetShown) {
            return;
        }
        if (Func769264(&m_Item) == item::GROUP_CARD_SERIES) {
            Func14FDF0(Func285104(), &m_Item, 1);
            camera::SetSettingAt(&position, 42, 0, 0);
        } else {
            Func14FDD8(Func285104(), &m_Item, 1);
            camera::SetSettingAt(&position, s_CarpetCameraSettings[GetShopIndex()], 0, 0);
        }
        m_IsCarpetShown = true;
    }
}

// 0x001C0004
void AcNpcSpShop::ShopNpcTalkRecept::FocusOnItem()
{
    nn::math::VEC3 position;
    const u32 stage = stage::GetCurrent();
    if (stage == stage::NAME_POLICE_BOX_A || stage == stage::NAME_POLICE_BOX_B) {
        FdInfo::ToCenterWorldWithUnitHeight(&position, m_ItemX, m_ItemZ);
    } else {
        Func53615C(&position, m_ItemX, m_ItemZ);
    }
    if (m_Item.Func303BD4()) {
        position.y += g_Unknown94EDCC;
    }
    camera::FocusOnWith(&position, m_pNpc != NULL ? static_cast<const nn::math::VEC3*>(&m_pNpc->m_Position) : NULL);
}

// 0x001C03B4
void AcNpcSpShop::ShopNpcTalkRecept::HideItem(bool focus)
{
    if (m_IsWallpaperShown && Func285104() != NULL) {
        if (Func769264(&m_Item) == item::GROUP_CARD_SERIES) {
            Func14FDC8(Func285104());
        } else {
            Func14FDB8(Func285104());
        }
        m_IsWallpaperShown = false;
        if (focus) {
            FocusOnItem();
        }
    }
    if (m_IsCarpetShown && Func285104() != NULL && Func285104() != NULL) {
        if (Func769264(&m_Item) == item::GROUP_CARD_SERIES) {
            Func14FDD0(Func285104());
        } else {
            Func14FDC0(Func285104());
        }
        m_IsCarpetShown = false;
        if (focus) {
            FocusOnItem();
        }
    }
}

// 0x001C05F4 slot 0x16C
void AcNpcSpShop::ShopNpcTalkRecept::SetItem(const SvFgName* item, s32 x, s32 z, u32 price)
{
    m_Item = *item;
    m_Price = price;
    m_ItemX = x;
    m_ItemZ = z;
    m_ItemIndex = FindShopItemIndex(x, z);
    const u32 stage = stage::GetCurrent();
    if (stage == stage::NAME_POLICE_BOX_A || stage == stage::NAME_POLICE_BOX_B) {
        FdInfo::ToCenterWorldWithUnitHeight(&m_ItemPosition, x, z);
    } else {
        Func53615C(&m_ItemPosition, x, z);
    }
    if (m_Item.Func303BD4()) {
        m_ItemPosition.y += g_Unknown94EDCC;
    }
    m_ItemPosition.y = m_ItemPosition.y > 12.0f ? m_ItemPosition.y : 12.0f;
}

// the empty slots of the states (the classes of the modules override them)
// 0x001C04C4 slot 0x170
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x170(u16, u16)
{
    return RESULT_NONE;
}

// 0x001C03AC slot 0x174
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x174(u16, u16)
{
    return RESULT_NONE;
}

// 0x001C0514 slot 0x178
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x178(u16, u16)
{
    return RESULT_NONE;
}

// 0x001C04BC slot 0x17C
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x17C(u16, u16)
{
    return RESULT_NONE;
}

// 0x001C050C slot 0x180
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x180(u16, u16)
{
    return RESULT_NONE;
}

// 0x001C051C slot 0x184
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x184(u16, u16)
{
    return RESULT_NONE;
}

// 0x001C0544 slot 0x188
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x188(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C054C slot 0x18C
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x18C(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C0554 slot 0x190
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x190(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C055C slot 0x194
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x194(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C0564 slot 0x198
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x198(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C056C slot 0x19C
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x19C(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C0574 slot 0x1A0
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1A0(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C057C slot 0x1A4
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1A4(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C05D4 slot 0x1A8
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1A8(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C05DC slot 0x1AC
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1AC(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C04CC slot 0x1B0
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1B0(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C04D4 slot 0x1B4
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1B4(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C04DC slot 0x1B8
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1B8(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C04E4 slot 0x1BC
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1BC(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C04EC slot 0x1C0
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1C0(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C04F4 slot 0x1C4
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1C4(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C04FC slot 0x1C8
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1C8(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C0504 slot 0x1CC
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1CC(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C0524 slot 0x1D0
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1D0(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C052C slot 0x1D4
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1D4(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C0584 slot 0x1D8
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1D8(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C058C slot 0x1DC
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1DC(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C0594 slot 0x1E0
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1E0(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C059C slot 0x1E4
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1E4(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C05A4 slot 0x1E8
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1E8(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C05AC slot 0x1EC
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1EC(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C05B4 slot 0x1F0
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1F0(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C05BC slot 0x1F4
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1F4(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C05E4 slot 0x1F8
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1F8(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C05EC slot 0x1FC
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x1FC(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C0534 slot 0x200
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x200(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C053C slot 0x204
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x204(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C05C4 slot 0x208
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x208(u32*, u32)
{
    return RESULT_NONE;
}

// 0x001C05CC slot 0x20C
s32 AcNpcSpShop::ShopNpcTalkRecept::vf_0x20C(u32*, u32)
{
    return RESULT_NONE;
}

// 0x0071C7EC (name is ours)
DECOMP_NOINLINE s32 AcNpcSpShop::ShopNpcTalkRecept::CountFreeSlotsAfterPaying(u32 price) const
{
    const SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    s32 count = 0;
    for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
        if (inventory->GetItem(i)->IsEmpty()) {
            count++;
        } else if (inventory->GetAppearance(i) == SvPlayerInventory::ITEM_APPEARANCE_DEFAULT &&
                   inventory->GetItem(i)->GetKind() == item::KIND_MONEY) {
            count++;
        }
    }
    const SvFgName bag(SvFgName::NAME_99_000_BELLS);
    const s32 bagBells = bag.GetItemPrice();
    const u32 MAX_POCKET_MONEY = 99999;
    for (s32 rest = GetBellsInPockets(inventory) - price - MAX_POCKET_MONEY; rest > 0; rest -= bagBells) {
        count--;
    }
    return count;
}
