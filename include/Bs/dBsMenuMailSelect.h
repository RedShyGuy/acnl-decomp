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

// The choice of one of the letters the player carries (LetterDragPostWindow with the title "Give what?"): Confirm hands
// the slot to the game (SetChosenLetter, BsMenuMgr::s_SelectedSlot, BsMenuMgr::s_Result 1), Quit gives s_Result 0. Class name
// from the RTTI, the state names from the table, all other names are ours.
// RTTI 16BsMenuMailSelect @ 0x008CC234
// vtable 0x008F26C0 (vptr 0x008F26C8), offset_to_top 0, 25 entries
// vtable 0x008F272C (vptr 0x008F2734), offset_to_top -40, 3 entries
class BsMenuMailSelect : public ::MenuBase, public ::state::Mode<BsMenuMailSelect>
{
public:
    static const u32 LETTER_NUM = 10;

    BsMenuMailSelect(); // 0x002B1FF4 (name after the RTTI)
    // 0x002B21C4 (deleting dtor)
    // 0x00777708 (thunk)
    // 0x007776F4 (deleting thunk)
    ~BsMenuMailSelect() // 0x002B21D4 slot 0x00
    {
        // (only the members are destroyed)
    }
    // 0x002B21C4 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize(); // 0x002B1B4C slot 0x0C
    oml::framework::Result Finalize(); // 0x002B1F54 slot 0x18
    oml::framework::Result Calc(); // 0x002B1DBC slot 0x24
    oml::framework::Result Draw(); // 0x002B1B04 slot 0x30

private:
    // the states (names from the table)
    void State_In(); // 0x002B172C 入場
    // (in the file of LetterDragPostWindow: falls into LetterDragPostWindow::RequestIn)
    void Trans_In(); // 0x0031FFE0 入場
    void State_Out(); // 0x002B17A4 退場
    // (in the file of LetterDragPostWindow: falls into LetterDragPostWindow::RequestOut)
    void Trans_Out(); // 0x003200C0 退場
    void State_ButtonIn(); // 0x002B1A68 ボタン入場
    void Trans_ButtonIn(); // 0x002B1A9C ボタン入場
    void State_ButtonOut(); // 0x002B1AC4 ボタン退場
    void Trans_ButtonOut(); // 0x002B1AF8 ボタン退場
    void State_Main(); // 0x002B183C 監視処理
    void Trans_Main(); // 0x002B1A48 監視処理
    void State_None(); // 0x002B1838 何もしない
    void Trans_None(); // 0x002B1A44 何もしない

    static const Info s_StateInfos[6]; // 0x0084BE94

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
ASSERT_OFFSET(BsMenuMailSelect, m_Title, 0x2228);
ASSERT_OFFSET(BsMenuMailSelect, m_Control, 0x2B78);
ASSERT_OFFSET(BsMenuMailSelect, m_Button, 0x2C90);
ASSERT_OFFSET(BsMenuMailSelect, m_NameWindow, 0x3B70);
ASSERT_OFFSET(BsMenuMailSelect, m_Reader, 0x4060);
ASSERT_OFFSET(BsMenuMailSelect, m_NameIndex, 0x42A8);
ASSERT_OFFSET(BsMenuMailSelect, m_IsDecided, 0x42B8);
ASSERT_SIZE(BsMenuMailSelect, 0x42C0);
