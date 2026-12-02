#pragma once

#include "decomp.h"
#include "Other/dDragIconNode.h"
#include "Other/dLayout.h"
#include "nw/lyt/lyt_Pane.h"
#include "Sv/dSvFgName.h"
#include "script/dRenderGarden.h"

namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
}
}
}

// The icon of an item in a slot of the item windows (pocket, chests, mailbox ...): its own layout item_icon with the
// picture of the item (P_itemIcon, texture "<icon>.bclim" from the archive of the window), a number (T_number_00: the
// amount of a money bag, the turnip price class, the signatures, the mountain fruit, the papers) and the animations of the
// window for disabling and for the present wrap. Class name from the RTTI, the slot names after DragIconNode, the others
// are ours.
// RTTI 16ItemDragIconNode @ 0x008CC32C
// vtable 0x008F29F4 (vptr 0x008F29FC), offset_to_top 0, 30 entries
class ItemDragIconNode : public ::DragIconNode
{
public:
    // the icon of SetItem (mode)
    enum IconMode
    {
        ICON_MODE_ITEM = 0,               // the icon of the item with its number
        ICON_MODE_PRESENT = 1,            // the icon of NAME_PRESENT
        ICON_MODE_VILLAGER_PRESENT_IF = 2, // ... of NAME_PRESENT_FOR_ANOTHER_VILLAGER_SPRITE if the item is the one the player
                                          // keeps at +0x8DF0 (unk_0x8D84.unk_0x6C), else the item
        ICON_MODE_VILLAGER_PRESENT = 3,   // the icon of NAME_PRESENT_FOR_ANOTHER_VILLAGER_SPRITE
    };
    // the states of the animation (m_AnimState)
    enum AnimState : u8
    {
        ANIM_STATE_CHANGE_IN = 0,
        ANIM_STATE_MAIN_IN = 1,
        ANIM_STATE_MAIN_OUT = 2,
        ANIM_STATE_MAIN_BACK = 3,
        ANIM_STATE_CHANGE_OUT = 4,
        ANIM_STATE_NONE = 5,
    };

    DECOMP_NOINLINE ItemDragIconNode(); // 0x002B9A0C
    // 0x002B9A80 (deleting dtor)
    ~ItemDragIconNode() override; // 0x002B9AD8 slot 0x00
    void FUN_002b72e0() override; // 0x002B972C slot 0x10 (name after libgarden)
    void SetSounds(bool isOn) override; // 0x002B99D8 slot 0x50
    // the layout of the icon is built from the archive of the window; the button gets index
    virtual void Setup(s32 index, ssys::ma::lyt::ArcResAccReader* reader); // 0x002B95F0 slot 0x74

    // the item of the icon (empty: the icon is hidden)
    void SetItem(const SvFgName& item, s32 mode); // 0x002B8FB8
    // the number on the icon
    void SetNumber(s32 number); // 0x002B9450
    // the change animation index of the window starts (with the sound of the present wrap)
    void StartChangeAnimation(s32 index); // 0x002B94BC
    // the icon looks disabled and takes neither touches nor drops (or is usable again)
    void SetDisabled(bool disabled); // 0x002B957C
    // the icon is shown and usable (or hidden and unusable; name is ours)
    void SetIconVisible(bool visible); // 0x002B8F24
    // (game code, not decompiled yet; name after the address) the icon changes to item with an animation (kind 0: a
    // present opens, 1: a wrapped item opens, 2: an item is unwrapped)
    void Func2B8E78(u32 kind, const SvFgName* item); // 0x002B8E78
    // (inline, copies in the shared area; names are ours) the icon is shown; no animation runs
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsIconVisible() { return GetIconPane()->IsVisible(); } // 0x0071DD48
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsAnimationDone() const { return m_AnimState == ANIM_STATE_NONE; } // 0x0071DD34

    ssys::ma::lyt::ArcResAccReader* m_pReader;    // 0x130 the archive of the window (the textures)
    ::Layout m_IconLayout;                       // 0x134 item_icon.bclyt
    ssys::ma::lyt::Animation* m_pDisableAnim;    // 0x280 (the animations belong to the window)
    ssys::ma::lyt::Animation* m_pChangeAnims[3]; // 0x284
    ssys::ma::lyt::Animation* m_pMainAnim;       // 0x290
    ssys::ma::lyt::Animation* m_pChangeAnim;     // 0x294 the one of m_pChangeAnims that runs
    nw::lyt::Pane* m_pNumberPane;                // 0x298 T_number_00
    nw::lyt::Pane* m_pSelectCircle;              // 0x29C im_slctCircle_00
    SvFgName m_Item;                             // 0x2A0
    script::RenderGarden m_Render;               // 0x2A4 the number
    bool m_IsMarked;                             // 0x368 the select circle is shown (ItemMultiDragIconNode)
    u8 m_AnimState;                              // 0x369 AnimState
    u8 _padding36A[2];                           // 0x36A
};
ASSERT_OFFSET(ItemDragIconNode, m_IconLayout, 0x134);
ASSERT_OFFSET(ItemDragIconNode, m_pDisableAnim, 0x280);
ASSERT_OFFSET(ItemDragIconNode, m_Item, 0x2A0);
ASSERT_OFFSET(ItemDragIconNode, m_Render, 0x2A4);
ASSERT_OFFSET(ItemDragIconNode, m_AnimState, 0x369);
ASSERT_SIZE(ItemDragIconNode, 0x36C);

// the icons of the special items of SetItem (icn_391, icn_392, icn_427; meaning of the item tests unknown)
extern const char* g_ItemDragIconNames[3];
