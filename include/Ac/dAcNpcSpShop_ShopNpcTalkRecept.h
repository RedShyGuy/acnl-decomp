#pragma once

#include "decomp.h"
#include "ssys/ma/dVec3.h"
#include "Ac/dAcNpcSpShop.h"
#include "Npc/dNpcSpTalkRecept.h"
#include "Sv/dSvPlayer.h"

// The talk of the shop NPCs: the item that the player looks at in the shop (its unit, its price, where the camera looks),
// the money of a sale or a purchase, the wallpaper or the carpet that is shown in the room (the indoor view manager of
// ModuleIndoor), and a state 0..5 that the derived classes of the modules set (SetState) to pick their event and branch
// slots. The constructor is in the modules. (Names are ours.)
// RTTI N11AcNpcSpShop17ShopNpcTalkReceptE @ 0x008CD8B8
// vtable 0x008FABB4 (vptr 0x008FABBC), offset_to_top 0, 132 entries
// vtable 0x008FADCC (vptr 0x008FADD4), offset_to_top -124, 14 entries
class AcNpcSpShop::ShopNpcTalkRecept : public ::NpcSpTalkRecept
{
public:
    // the events and branches of the flows (ids of the flow nodes)
    static const u16 EVENT_RECEIVE_MONEY = 2; // the player gets m_Price (the census counts it as bells earned)
    static const u16 EVENT_PAY_MONEY = 3;     // the player pays m_Price (the census counts it as bells spent)
    static const u16 EVENT_CAMERA = 97;       // the camera (the parameter: CameraEvent)
    static const u16 BRANCH_NOT_ENOUGH_MONEY = 35; // 1: the money in the pockets is less than m_Price
    static const u16 BRANCH_NO_FREE_SLOT = 56;     // 1: no slot of the pockets is left (CountFreeSlotsAfterPaying)

    // the parameter of EVENT_CAMERA
    enum CameraEvent {
        CAMERA_EVENT_FOCUS_ITEM = 0,               // FocusOnItem
        CAMERA_EVENT_START = 1,                    // NpcTalkRecept::StartCamera(true)
        CAMERA_EVENT_LOOK_AT_ITEM = 2,             // m_IsLookAtItem set, FocusOnItem
        CAMERA_EVENT_STOP_LOOK_AT_ITEM = 3,        // m_IsLookAtItem cleared, StartCamera(true)
        CAMERA_EVENT_STOP_LOOK_AT_ITEM_UNKNOWN = 4, // as 3, then AcNpcSp::Func605B94 of the NPC
    };

    ShopNpcTalkRecept(); // (placeholder: the constructor is in the modules)
    // 0x001C0770 slot 0x00 | slot vf_0x00 of script::ITalkRecept
    // 0x001C06C0 slot 0x04 | slot vf_0x04 of script::ITalkRecept (deleting dtor)
    // 0x001C06C0 slot 0x04 | slot vf_0x04 of script::ITalkRecept (deleting dtor)
    // 0x007734EC (thunk)
    // 0x0077343C (deleting thunk)
    virtual ~ShopNpcTalkRecept() {} // 0x001C0770 slot 0x00 | slot vf_0x00 of script::ITalkRecept
    void OnMessageStart(script::TalkLabel* message); // 0x001BFC70 slot 0x9C
    void vf_0x100(); // 0x001BFC04 slot 0x100
    void vf_0x110(); // 0x001BFA94 slot 0x110
    // 0x001BF850 slot 0x11C
    // 0x001BF848 (thunk)
    s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node);
    s32 OnBranch(u32* index, const libms::FlowNodeBranch& node); // 0x001BFA00 slot 0x120
    // the slots of m_State: the event 7 goes to 0x170 + 4 * state, the branches 96..105 to 0x188 + 40 * state (only
    // 96 and 97 for the states 3 and 5, none for 4)
    s32 vf_0x140(u16 param0, u16 param1); // 0x001BFB8C slot 0x140
    s32 vf_0x144(u32* index, u32 param); // 0x001C0094 slot 0x144
    s32 vf_0x148(u32* index, u32 param); // 0x001C0100 slot 0x148
    s32 vf_0x14C(u32* index, u32 param); // 0x001C016C slot 0x14C
    s32 vf_0x150(u32* index, u32 param); // 0x001C01B4 slot 0x150
    s32 vf_0x154(u32* index, u32 param); // 0x001C01FC slot 0x154
    s32 vf_0x158(u32* index, u32 param); // 0x001C0244 slot 0x158
    s32 vf_0x15C(u32* index, u32 param); // 0x001C028C slot 0x15C
    s32 vf_0x160(u32* index, u32 param); // 0x001C02D4 slot 0x160
    s32 vf_0x164(u32* index, u32 param); // 0x001C031C slot 0x164
    s32 vf_0x168(u32* index, u32 param); // 0x001C0364 slot 0x168
    // the item that the player looks at, its unit and its price (AcNpcSpShop::vf_0x178)
    virtual void SetItem(const SvFgName* item, s32 x, s32 z, u32 price); // 0x001C05F4 slot 0x16C
    // the event 7 of the states 0..5
    virtual s32 vf_0x170(u16 param0, u16 param1); // 0x001C04C4 slot 0x170
    virtual s32 vf_0x174(u16 param0, u16 param1); // 0x001C03AC slot 0x174
    virtual s32 vf_0x178(u16 param0, u16 param1); // 0x001C0514 slot 0x178
    virtual s32 vf_0x17C(u16 param0, u16 param1); // 0x001C04BC slot 0x17C
    virtual s32 vf_0x180(u16 param0, u16 param1); // 0x001C050C slot 0x180
    virtual s32 vf_0x184(u16 param0, u16 param1); // 0x001C051C slot 0x184
    // the branches 96..105 of the state 0
    virtual s32 vf_0x188(u32* index, u32 param); // 0x001C0544 slot 0x188
    virtual s32 vf_0x18C(u32* index, u32 param); // 0x001C054C slot 0x18C
    virtual s32 vf_0x190(u32* index, u32 param); // 0x001C0554 slot 0x190
    virtual s32 vf_0x194(u32* index, u32 param); // 0x001C055C slot 0x194
    virtual s32 vf_0x198(u32* index, u32 param); // 0x001C0564 slot 0x198
    virtual s32 vf_0x19C(u32* index, u32 param); // 0x001C056C slot 0x19C
    virtual s32 vf_0x1A0(u32* index, u32 param); // 0x001C0574 slot 0x1A0
    virtual s32 vf_0x1A4(u32* index, u32 param); // 0x001C057C slot 0x1A4
    virtual s32 vf_0x1A8(u32* index, u32 param); // 0x001C05D4 slot 0x1A8
    virtual s32 vf_0x1AC(u32* index, u32 param); // 0x001C05DC slot 0x1AC
    // the branches 96..105 of the state 1
    virtual s32 vf_0x1B0(u32* index, u32 param); // 0x001C04CC slot 0x1B0
    virtual s32 vf_0x1B4(u32* index, u32 param); // 0x001C04D4 slot 0x1B4
    virtual s32 vf_0x1B8(u32* index, u32 param); // 0x001C04DC slot 0x1B8
    virtual s32 vf_0x1BC(u32* index, u32 param); // 0x001C04E4 slot 0x1BC
    virtual s32 vf_0x1C0(u32* index, u32 param); // 0x001C04EC slot 0x1C0
    virtual s32 vf_0x1C4(u32* index, u32 param); // 0x001C04F4 slot 0x1C4
    virtual s32 vf_0x1C8(u32* index, u32 param); // 0x001C04FC slot 0x1C8
    virtual s32 vf_0x1CC(u32* index, u32 param); // 0x001C0504 slot 0x1CC
    virtual s32 vf_0x1D0(u32* index, u32 param); // 0x001C0524 slot 0x1D0
    virtual s32 vf_0x1D4(u32* index, u32 param); // 0x001C052C slot 0x1D4
    // the branches 96..105 of the state 2
    virtual s32 vf_0x1D8(u32* index, u32 param); // 0x001C0584 slot 0x1D8
    virtual s32 vf_0x1DC(u32* index, u32 param); // 0x001C058C slot 0x1DC
    virtual s32 vf_0x1E0(u32* index, u32 param); // 0x001C0594 slot 0x1E0
    virtual s32 vf_0x1E4(u32* index, u32 param); // 0x001C059C slot 0x1E4
    virtual s32 vf_0x1E8(u32* index, u32 param); // 0x001C05A4 slot 0x1E8
    virtual s32 vf_0x1EC(u32* index, u32 param); // 0x001C05AC slot 0x1EC
    virtual s32 vf_0x1F0(u32* index, u32 param); // 0x001C05B4 slot 0x1F0
    virtual s32 vf_0x1F4(u32* index, u32 param); // 0x001C05BC slot 0x1F4
    virtual s32 vf_0x1F8(u32* index, u32 param); // 0x001C05E4 slot 0x1F8
    virtual s32 vf_0x1FC(u32* index, u32 param); // 0x001C05EC slot 0x1FC
    // the branches 96 and 97 of the state 3
    virtual s32 vf_0x200(u32* index, u32 param); // 0x001C0534 slot 0x200
    virtual s32 vf_0x204(u32* index, u32 param); // 0x001C053C slot 0x204
    // the branches 96 and 97 of the state 5
    virtual s32 vf_0x208(u32* index, u32 param); // 0x001C05C4 slot 0x208
    virtual s32 vf_0x20C(u32* index, u32 param); // 0x001C05CC slot 0x20C

    // (the modules call these)
    // whether the item can be put into the pockets of the current player (Func2BFED8)
    bool Func1BFC18(const SvFgName* item); // 0x001BFC18
    void SetState(u8 state); // 0x001BFC68
    // the item is shown on the wall (a wallpaper) or the floor (a carpet) of the room and the camera looks at it
    void ShowItem(); // 0x001BFD98
    // the camera looks at the item and the NPC
    void FocusOnItem(); // 0x001C0004
    // a wallpaper or carpet that ShowItem put into the room is taken away again (focus: FocusOnItem after each one)
    void HideItem(bool focus); // 0x001C03B4
    // (does not read this; the copy is in the collection of inline functions) the slots of the pockets of the current
    // player that are free for money: empty or holding money bags (item::KIND_MONEY) that are not wrapped, less the
    // bags of NAME_99_000_BELLS that the bells above 99999 need after the price is paid (name is ours)
    s32 CountFreeSlotsAfterPaying(u32 price) const; // 0x0071C7EC

    u8 m_State;                         // 0x275 0..5: the slots of vf_0x140..vf_0x168 (in the tail padding of the base)
    SvFgName m_Item;                    // 0x276
    ssys::ma::Vec3 m_ItemPosition;      // 0x27C (the y at least 12)
    u32 m_Price;                        // 0x288
    s32 m_ItemX;                        // 0x28C
    s32 m_ItemZ;                        // 0x290
    s32 m_ItemIndex;                    // 0x294 FindShopItemIndex of the unit (AcNpcSpShop::vf_0x178: < 0 = no item)
    SvPlayerOutfit m_PlayerOutfit;      // 0x298 the outfit of the player at the start of a message
    SvPlayerOutfit m_PlayerOutfitCopy;  // 0x2BA (the same copy)
    bool m_Unknown2DC;                  // 0x2DC set: AcNpcSpShop::vf_0x54/vf_0x5C/vf_0x60 return NULL (the modules set it)
    bool m_IsWallpaperShown;            // 0x2DD ShowItem put the wallpaper on the wall
    bool m_IsCarpetShown;               // 0x2DE ShowItem put the carpet on the floor
    bool m_IsLookAtItem;                // 0x2DF AcNpcSpShop::vf_0x5C returns m_ItemPosition
    bool m_Unknown2E0;                  // 0x2E0 AcNpcSpShop::vf_0x50/vf_0x90 set it; vf_0x54/vf_0x60 need it
};
ASSERT_OFFSET(AcNpcSpShop::ShopNpcTalkRecept, m_State, 0x275);
ASSERT_OFFSET(AcNpcSpShop::ShopNpcTalkRecept, m_Item, 0x276);
ASSERT_OFFSET(AcNpcSpShop::ShopNpcTalkRecept, m_ItemPosition, 0x27C);
ASSERT_OFFSET(AcNpcSpShop::ShopNpcTalkRecept, m_PlayerOutfit, 0x298);
ASSERT_OFFSET(AcNpcSpShop::ShopNpcTalkRecept, m_PlayerOutfitCopy, 0x2BA);
ASSERT_OFFSET(AcNpcSpShop::ShopNpcTalkRecept, m_Unknown2E0, 0x2E0);
