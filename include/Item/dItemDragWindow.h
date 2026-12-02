#pragma once

#include "decomp.h"
#include "Item/dItemDragIconGroup.h"
#include "Item/dItemDragIconNode.h"
#include "Item/dItemMultiDragIconGroup.h"
#include "Item/dItemMultiDragIconNode.h"
#include "Other/dDragIconControl.h"
#include "Other/dDragIconGroup.h"
#include "Other/dLayout.h"
#include "Other/dPartsDragIconNode.h"
#include "script/dWordPtr.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"

class OutfitAccessor;
namespace nw {
namespace lyt {
class TextBox;
} // namespace lyt
} // namespace nw
namespace script {
class IWord;
} // namespace script

// The item window of the menus (pockets, chests, mailbox, the letter and dressing menus ...): the 16 pocket slots as item
// icons (ItemDragIconNode, or ItemMultiDragIconNode when several items are marked at once) on item_scrn.bclyt (with the
// player figure item_scrn_chara.bclyt, the wallet and the stage button) or item_scrn_sel.bclyt, dragged with a
// DragIconControl. The layout is built in Setup one slot per frame. Class name from the RTTI, the state names from the
// table, all other names are ours.
// RTTI 14ItemDragWindow @ 0x008CBCF4
// vtable 0x008F03D4 (vptr 0x008F03DC), offset_to_top 0, 3 entries
class ItemDragWindow : public ::state::Mode<ItemDragWindow>
{
public:
    // the kind of the window (Setup; from the menu): the animations of item_scrn and whether the player figure shows
    // (names are ours, after the menus; 0, 1, 6, 7, 9 show the player figure; the in/out animations: 0..1 item_scrn_in,
    // 2..4 _set, 5..8 _title, 9 _with_ltr)
    enum Kind : u8
    {
        KIND_POCKETS = 0,         // the pockets (BsMenuItem)
        KIND_POCKETS_ISLAND = 1,  // the pockets on the island
        KIND_CHEST = 2,           // with a storage (BsMenuChest)
        KIND_STORAGE_3 = 3,       // with a storage: the cool box 0 (BsMenuCoolbox), the gyroids in a dream
        KIND_STORAGE_4 = 4,       // with a storage: the cool box 1, the gyroids (BsMenuRentalHaniwa)
        KIND_SELECT = 5,          // BsMenuItemSelect
        KIND_CHANGE = 6,          // BsMenuItemChange
        KIND_CHANGE_ISLAND = 7,   // BsMenuItemChange on the island
        KIND_UNKNOWN_8 = 8,
        KIND_LETTERS = 9,         // the pockets with the letters (BsMenuItem)
        KIND_NONE = 10,           // before Setup
    };

    // the indices of the parts of the window (after the 16 pocket slots)
    static const s32 SLOT_WALLET = 16;
    static const s32 SLOT_FIGURE = 17;
    static const s32 SLOT_STAGE = 18;

    ItemDragWindow(); // 0x00270208
    // 0x002703E8 (deleting dtor)
    virtual ~ItemDragWindow(); // 0x002703F8 slot 0x00

    // the name of the item in the pocket slot for the menu texts (a present, a present for a villager, a mystery item)
    void GetItemName(script::IWord* word, u32 slot); // 0x0026D494
    // the icons of all pocket slots are updated
    void UpdateIcons(); // 0x0026D8E4
    // the icon of the pocket slot is updated
    void UpdateIcon(u32 slot); // 0x0026DC00
    // the item of the pocket slot is put on (the part on the player or the mannequin goes back into the pockets); false:
    // the item cannot be put on (or there is no room: m_Message)
    bool Equip(u32 slot, OutfitAccessor* outfit, bool isMenuUpdate, bool isOtherMessage); // 0x0026DCA0
    // the parent pane of the icon of the pocket slot
    nw::lyt::Pane* GetIconParentPane(u32 slot); // 0x0026E80C
    // the icon of the pocket slot looks chosen (or normal again)
    void SetIconSelected(u32 slot, bool selected); // 0x0026E8DC
    // the window comes in while a letter is shown (the figure is hidden, item win out will use out_with_ltr)
    void StartItemWinInWithLetter(); // 0x0026E9CC
    // the pose of the player figure after the held item
    void UpdateCharaPose(); // 0x0026EA34
    void Draw(); // 0x0026F044
    // the drag of the control ends (the chosen pair is used, else the control is reset)
    void EndDrag(); // 0x0026F098
    // the icon of the pocket slot is disabled (only a shown icon)
    void SetIconDisabled(u32 slot, bool disabled); // 0x0026F128
    // the layout is built: the first call builds the window, then one slot per call; true: done
    bool Setup(u8 kind, bool isMulti); // 0x0026F190
    bool Finalize(); // 0x0026FCB8
    void Update(); // 0x0026FD10
    // whether the item could be put on with outfit (tests of the parts; name is ours)
    bool CanEquip(const SvFgName* item, OutfitAccessor* outfit); // 0x0026FDC4
    // whether the item can be ... on the outdoor field (Func76D5AC; meaning unknown)
    bool Func26FE64(const SvFgName* item); // 0x0026FE64
    // (game code in the shared area, not decompiled yet; name is ours) a test of the slot of the pockets of the current
    // player (this is not used)
    bool Func76B74C(u32 slot); // 0x0076B74C
    // whether the item can be ... (in the own room or outdoors; meaning unknown)
    bool Func26FEA0(const SvFgName* item, bool isLocked); // 0x0026FEA0
    // the archives of the window are read (item_scrn or item_scrn_sel after the kind, and item_icon)
    bool ReadArchives(u8 kind); // 0x0026FF80
    // the item is put into the pocket slot
    bool SetPocketItem(u32 slot, const SvFgName* item, u32 appearance); // 0x00270048
    // whether the item is a fish (or diving fish) on an outdoor stage
    bool IsFishOutdoors(const SvFgName* item); // 0x0026DB6C
    // whether the item is an insect on an outdoor stage
    bool IsInsectOutdoors(const SvFgName* item); // 0x0026E85C
    // in a room: Func30B658 and Func76B29C of the item (meaning unknown)
    bool Func26E894(const SvFgName* item); // 0x0026E894

    // the state changes when the window waits (Change)
    void RequestItemWinIn(); // 0x0026FC64
    void RequestItemWinOut(); // 0x0026FF2C
    void RequestLetterIn(); // 0x0026D9A0
    void RequestLetterOut(); // 0x0026DBA8
    void RequestIconChange(); // 0x0026E978

    // (inline, copies in the shared areas) the icon of the pocket slot
    // 0x00719858 (copy)
    DECOMP_EMIT_COPY ItemDragIconNode* GetIconNode(u32 slot) // 0x00270080
    {
        if (m_IsMulti) {
            return &m_MultiIcons[slot];
        }
        return &m_Icons[slot];
    }
    // (inline, copies in the shared area) the item of the pocket slot; whether slot is a pocket slot (the parts of the
    // window have the indices 16..18); whether the window waits; whether it comes in or goes out
    DECOMP_EMIT_COPY DECOMP_NOINLINE const SvFgName* GetItem(u32 slot) // 0x007250B8
    {
        return SvGetCurrentPlayer()->inventory.GetItem(slot);
    }
    // (a nop at the end falls into SvPlayerInventory::GetAppearance)
    DECOMP_EMIT_COPY DECOMP_NOINLINE SvPlayerInventory::ItemAppearance GetAppearance(u32 slot) // 0x00725210
    {
        return SvGetCurrentPlayer()->inventory.GetAppearance(slot);
    }
    // the first empty pocket slot (-1: none; a nop at the end falls into SvPlayerInventory::FindEmptySlot)
    DECOMP_EMIT_COPY DECOMP_NOINLINE s32 FindEmptySlot() // 0x00724E50
    {
        return SvGetCurrentPlayer()->inventory.FindEmptySlot();
    }
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsPocketSlot(u32 slot) const { return slot <= 15; } // 0x0071975C
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsWaiting() const { return GetState() == &ItemDragWindow::State_Wait; } // 0x0071976C
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsMoving() const // 0x007197BC
    {
        return (GetState() == &ItemDragWindow::State_ItemWinOut) | (GetState() == &ItemDragWindow::State_ItemWinIn);
    }

private:
    // the player figure, the wallet and the stage button (the window with the figure)
    void SetupChara(); // 0x0026D7A4
    // the shown bells roll to the money in the pocket
    void UpdateBells(); // 0x0026D9F4
    // the tour animation of item_scrn (on the island) and the wallet or the figure
    void SetupTour(); // 0x002700B0

    // the states (names from the table)
    void Trans_Wait(); // 0x0026DBFC 待機
    void State_Wait(); // 0x0029BCA8 待機 (armlink moved it in front of DragIconControl::Update, into which it falls)
    void Trans_ItemWinIn(); // 0x0026ECBC item win in
    void State_ItemWinIn(); // 0x0026EBD4 item win in
    void Trans_ItemWinOut(); // 0x0026EE0C item win out
    void State_ItemWinOut(); // 0x0026ED8C item win out
    void Trans_LetterIn(); // 0x0026EC40 letter in
    void State_LetterIn(); // 0x0026EB7C letter in
    void Trans_LetterOut(); // 0x0026EDDC letter out
    void State_LetterOut(); // 0x0026ECF4 letter out
    void Trans_IconChange(); // 0x0026EEA8 icon change
    void State_IconChange(); // 0x0026EE7C icon change
    void Trans_IconChange1(); // 0x0026EF9C icon change1
    void State_IconChange1(); // 0x0026EEAC icon change1
    void Trans_IconChange2(); // 0x0026EFEC icon change2
    void State_IconChange2(); // 0x0026EF24 icon change2

    // the parts of the window, the player figure and the wallet are usable (or not, while the letter is shown)
    DECOMP_ALWAYS_INLINE void SetPartsActive(bool active);

    static const Info s_StateInfos[8]; // 0x0087A1EC

public:
    ::Layout m_Layout;                             // 0x0024 item_scrn / item_scrn_sel
    ::Layout m_CharaLayout;                        // 0x0170 item_scrn_chara (the player figure)
    ssys::ma::lyt::ArcResAccReader m_Reader;       // 0x02BC item_scrn.arc / item_scrn_sel.arc
    ssys::ma::lyt::ArcResAccReader m_IconReader;   // 0x0504 item_icon.arc
    ssys::ma::lyt::Animation m_InAnim;             // 0x074C after the kind
    ssys::ma::lyt::Animation m_OutAnim;            // 0x0774 after the kind
    ssys::ma::lyt::Animation m_OutWithLetterAnim;  // 0x079C item_scrn_out_with_ltr
    ssys::ma::lyt::Animation* m_pOutAnim;          // 0x07C4 the one of item win out
    ssys::ma::lyt::Animation m_LetterInAnim;       // 0x07C8 item_scrn_in_ltr
    ssys::ma::lyt::Animation m_LetterOutAnim;      // 0x07F0 item_scrn_out_ltr
    ssys::ma::lyt::Animation m_CharaPoseAnim;      // 0x0818 item_scrn_chara_boy / _girl
    ssys::ma::lyt::Animation m_CharaSet00Anim;     // 0x0840 item_scrn_chara_set_00
    ssys::ma::lyt::Animation m_CharaSet01Anim;     // 0x0868 item_scrn_chara_set_01
    ItemDragIconNode m_Icons[16];                  // 0x0890
    PartsDragIconNode m_Parts[3];                  // 0x3F50 the wallet (B_itm_00_00), the figure (B_chara_00), the stage
                                                   //        button (B_stage_00)
    PartsDragIconNode m_ButtonIcon;                // 0x42E0 B_btn_00 of the figure
    ItemMultiDragIconNode m_MultiIcons[16];        // 0x4410
    ItemDragIconGroup m_IconGroup;                 // 0x7D50
    ItemMultiDragIconGroup m_MultiIconGroup;       // 0x7F30
    DragIconGroup m_BellGroup;                     // 0x8070 the wallet
    DragIconGroup m_CharaGroup;                    // 0x81B0 the figure, its button and the stage button
    DragIconControl m_Control;                     // 0x82F0
    nw::lyt::Pane* m_pCursorPane;                  // 0x8408 N_itm_crsl
    nw::lyt::Pane* m_pCharaPane;                   // 0x840C N_pos_chara (the figure layout hangs on it)
    nw::lyt::Pane* m_pBellPane;                    // 0x8410 N_bell
    nw::lyt::TextBox* m_pBellText;                 // 0x8414 T_bell_00
    u8 m_Kind;                                     // 0x8418 Kind (the kind of Setup)
    bool m_IsSetUp;                                // 0x8419
    u32 m_SetupSlot;                               // 0x841C the next slot of Setup
    s32 m_Message;                                 // 0x8420 why Equip failed (4, 5, 24: the menu shows it; -1: none)
    s32 m_ShownBells;                              // 0x8424
    s32 m_Bells;                                   // 0x8428 the money in the pocket
    s32 m_BellStep;                                // 0x842C the step of the rolling number
    u8 m_IsBellRolling;                            // 0x8430
    bool m_IsMulti;                                // 0x8431 m_MultiIcons
    bool m_HasChara;                               // 0x8432 the player figure (item_scrn)
    bool m_IsDragEnabled;                          // 0x8433 the icons can be dragged
    bool m_IsLetterShown;                          // 0x8434 the letter window is in (item win out with the letter)
    char16 m_BellBuffer[19];                       // 0x8436
    script::WordPtr m_BellWord;                    // 0x845C on m_BellBuffer
};
ASSERT_OFFSET(ItemDragWindow, m_Layout, 0x24);
ASSERT_OFFSET(ItemDragWindow, m_Reader, 0x2BC);
ASSERT_OFFSET(ItemDragWindow, m_pOutAnim, 0x7C4);
ASSERT_OFFSET(ItemDragWindow, m_Icons, 0x890);
ASSERT_OFFSET(ItemDragWindow, m_Parts, 0x3F50);
ASSERT_OFFSET(ItemDragWindow, m_MultiIcons, 0x4410);
ASSERT_OFFSET(ItemDragWindow, m_IconGroup, 0x7D50);
ASSERT_OFFSET(ItemDragWindow, m_Control, 0x82F0);
ASSERT_OFFSET(ItemDragWindow, m_pCursorPane, 0x8408);
ASSERT_OFFSET(ItemDragWindow, m_Message, 0x8420);
ASSERT_OFFSET(ItemDragWindow, m_IsBellRolling, 0x8430);
ASSERT_OFFSET(ItemDragWindow, m_BellBuffer, 0x8436);
ASSERT_OFFSET(ItemDragWindow, m_BellWord, 0x845C);
ASSERT_SIZE(ItemDragWindow, 0x8468);
