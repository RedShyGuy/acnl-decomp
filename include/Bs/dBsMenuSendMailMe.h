#pragma once

#include "decomp.h"
#include "Item/dItemSelectNameWindow.h"
#include "Letter/dLetterDragPostWindow.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dComTitle.h"
#include "Other/dDragIconControl.h"
#include "Other/dMenuBase.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The choice of one of the letters the player carries, like BsMenuMailSelect (title "Give what?" with another icon), but
// only letters that are not empty and are sendable (see Initialize) can be chosen, and the menu tab may close it. Confirm
// hands the slot to the game (SetChosenLetter, BsMenuMgr::s_SelectedSlot, BsMenuMgr::s_Result 1), Quit gives s_Result 0.
// Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 16BsMenuSendMailMe @ 0x008CC274
// vtable 0x008F279C (vptr 0x008F27A4), offset_to_top 0, 25 entries
// vtable 0x008F2808 (vptr 0x008F2810), offset_to_top -40, 3 entries
class BsMenuSendMailMe : public ::MenuBase, public ::state::Mode<BsMenuSendMailMe>
{
public:
    static const u32 LETTER_NUM = 10;

    BsMenuSendMailMe(); // 0x002B4B94 (name after the RTTI)
    // 0x002B4D64 (deleting dtor)
    // 0x0077772C (thunk)
    // 0x00777718 (deleting thunk)
    ~BsMenuSendMailMe() // 0x002B4D74 slot 0x00
    {
        // (only the members are destroyed)
    }
    // 0x002B4D64 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize(); // 0x002B4600 slot 0x0C
    oml::framework::Result Finalize(); // 0x002B4AF4 slot 0x18
    oml::framework::Result Calc(); // 0x002B48F4 slot 0x24
    oml::framework::Result Draw(); // 0x002B45B8 slot 0x30

private:
    // (inline) the title is not busy and the letters wait (name is ours)
    bool IsIdle()
    {
        return !m_Title.IsBusy() &&
               m_LetterWindow.::state::Mode<LetterDragPostWindow>::IsState(&LetterDragPostWindow::State_Wait);
    }

    // the states (names from the table)
    void State_In(); // 0x002B4170 入場
    void Trans_In(); // 0x002B41E8 入場
    void State_Out(); // 0x002B4208 退場
    void Trans_Out(); // 0x002B429C 退場
    void State_ButtonIn(); // 0x002B44EC ボタン入場
    void Trans_ButtonIn(); // 0x002B4520 ボタン入場
    void State_ButtonOut(); // 0x002B4548 ボタン退場
    void Trans_ButtonOut(); // 0x002B457C ボタン退場
    void State_Main(); // 0x002B42C0 監視処理
    void Trans_Main(); // 0x002B44CC 監視処理
    void State_None(); // 0x002B42BC 何もしない
    void Trans_None(); // 0x002B44C8 何もしない

    static const Info s_StateInfos[6]; // 0x008541B8

public:
    LetterDragPostWindow m_LetterWindow;      // 0x004C the letters of the player
    ComTitle m_Title;                         // 0x2228
    DragIconControl m_Control;                // 0x2B78
    ComButton2Lyt m_Button;                   // 0x2C90 quit / confirm
    ItemSelectNameWindow m_NameWindow;        // 0x3B70 the sender of a letter
    ssys::ma::lyt::ArcResAccReader m_Reader;  // 0x4060 Layout/Letter/ltr_win.arc
    s32 m_NameIndex;                          // 0x42A8
    s32 m_PendingNameIndex;                   // 0x42AC
    s32 m_SelectedIndex;                      // 0x42B0 the chosen letter (-1: none)
    u32 m_InitStep;                           // 0x42B4
    bool m_IsDecided;                         // 0x42B8 a button was chosen (the icons take no input)
    u8 _padding42B9[3];                       // 0x42B9
    u32 m_Unused0x42BC;                       // 0x42BC (never used)
};
ASSERT_OFFSET(BsMenuSendMailMe, m_Title, 0x2228);
ASSERT_OFFSET(BsMenuSendMailMe, m_Control, 0x2B78);
ASSERT_OFFSET(BsMenuSendMailMe, m_Button, 0x2C90);
ASSERT_OFFSET(BsMenuSendMailMe, m_NameWindow, 0x3B70);
ASSERT_OFFSET(BsMenuSendMailMe, m_Reader, 0x4060);
ASSERT_OFFSET(BsMenuSendMailMe, m_NameIndex, 0x42A8);
ASSERT_OFFSET(BsMenuSendMailMe, m_IsDecided, 0x42B8);
ASSERT_SIZE(BsMenuSendMailMe, 0x42C0);
