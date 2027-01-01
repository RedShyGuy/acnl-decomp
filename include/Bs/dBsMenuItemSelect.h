#pragma once

#include "decomp.h"
#include "Item/dItemDragWindow.h"
#include "Item/dItemSelectNameWindow.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dComTitle.h"
#include "Other/dMenuBase.h"
#include "state/dMode.h"

// The choice of an item of the pockets (ItemDragWindow without dragging) for a request of the game: the menu kinds 8..45
// differ by the title ("Give what?", "Sell what?", "Wrap what?" ...) and the ok sounds; BsMenuMgr::s_Unknown950D36 makes
// it a choice of several items (s_pMultiSelectCheck may refuse them with a message). Confirm puts the slot into
// BsMenuMgr::s_SelectedSlot (several: the bits into s_PocketItemMask); the menu of kind 43 wraps the item with the paper
// of slot s_Unknown950D48 itself. Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 16BsMenuItemSelect @ 0x008CC214
// vtable 0x008F2640 (vptr 0x008F2648), offset_to_top 0, 25 entries
// vtable 0x008F26AC (vptr 0x008F26B4), offset_to_top -40, 3 entries
class BsMenuItemSelect : public ::MenuBase, public ::state::Mode<BsMenuItemSelect>
{
public:
    static const u32 SLOT_NUM = 16;

    BsMenuItemSelect(); // 0x002B13FC (name after the RTTI)
    // 0x002B15D8 (deleting dtor)
    // 0x007776E4 (thunk)
    // 0x007776D0 (deleting thunk)
    ~BsMenuItemSelect() // 0x002B15E8 slot 0x00
    {
        // (only the members are destroyed)
    }
    // 0x002B15D8 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize(); // 0x002B0A74 slot 0x0C
    oml::framework::Result Finalize(); // 0x002B0E78 slot 0x18
    oml::framework::Result Calc(); // 0x002B0C8C slot 0x24
    oml::framework::Result Draw(); // 0x002B0A38 slot 0x30

private:
    // the title and the ok sounds of the menu kind
    void SetupTitle(); // 0x002B0ED0

    // the states (names from the table)
    void State_In(); // 0x002B02BC In
    void Trans_In(); // 0x002B0358 In
    void State_Out(); // 0x002B04F4 Out
    void Trans_Out(); // 0x002B0548 Out
    void State_ButtonIn(); // 0x002B0134 Btn In
    void Trans_ButtonIn(); // 0x002B0168 Btn In
    void State_ButtonOut(); // 0x002B0190 Btn Out
    void Trans_ButtonOut(); // 0x002B01C4 Btn Out
    void State_Wait(); // 0x002B058C Wait
    void Trans_Wait(); // 0x002B0A0C Wait
    void State_ErrorIn(); // 0x002B0204 error in
    void Trans_ErrorIn(); // 0x002B0250 error in
    void State_ErrorWait(); // 0x002B0484 error wait
    void Trans_ErrorWait(); // 0x002B0544 error wait
    void State_Wrapping(); // 0x002B0300 wrapping
    void Trans_Wrapping(); // 0x002B038C wrapping
    void State_Idle(); // 0x002B012C 待機
    void Trans_Idle(); // 0x002B0130 待機

    static const Info s_StateInfos[9]; // 0x0084B9F4

public:
    // the menu is open
    static u8 s_IsOpen; // 0x00950BAC

    s32 m_Selected;                       // 0x004C the chosen slot (-1: none)
    s32 m_NameIndex;                      // 0x0050
    s32 m_PendingNameIndex;               // 0x0054
    u16 m_DisabledMask;                   // 0x0058 the slots that cannot be chosen (BsMenuMgr::s_DisabledPocketSlots)
    u16 m_SelectedMask;                   // 0x005A the chosen slots of a choice of several
    s32 m_ErrorLabel;                     // 0x005C SYS_2D_UI (SYS_2D_UI_NUM: none)
    ItemDragWindow m_Window;              // 0x0060
    ItemSelectNameWindow m_NameWindow;    // 0x84C8
    ComTitle m_Title;                     // 0x89B8
    ComButton2Lyt m_Button;               // 0x9308 quit / BsMenuMgr::s_MenuArg
    bool m_IsMulti;                       // 0xA1E8 several items (BsMenuMgr::s_Unknown950D36)
    bool m_IsDecided;                     // 0xA1E9 a button was chosen
    s32 m_TitleKind;                      // 0xA1EC the menu kind (-1 until SetupTitle)
    u32 m_WrapTimer;                      // 0xA1F0 frames after the change animation of the wrapped item
    u32 m_Unused0xA1F4;                   // 0xA1F4 (never used)
};
ASSERT_OFFSET(BsMenuItemSelect, m_Selected, 0x4C);
ASSERT_OFFSET(BsMenuItemSelect, m_DisabledMask, 0x58);
ASSERT_OFFSET(BsMenuItemSelect, m_ErrorLabel, 0x5C);
ASSERT_OFFSET(BsMenuItemSelect, m_Window, 0x60);
ASSERT_OFFSET(BsMenuItemSelect, m_NameWindow, 0x84C8);
ASSERT_OFFSET(BsMenuItemSelect, m_Title, 0x89B8);
ASSERT_OFFSET(BsMenuItemSelect, m_Button, 0x9308);
ASSERT_OFFSET(BsMenuItemSelect, m_IsMulti, 0xA1E8);
ASSERT_OFFSET(BsMenuItemSelect, m_TitleKind, 0xA1EC);
ASSERT_SIZE(BsMenuItemSelect, 0xA1F8);
