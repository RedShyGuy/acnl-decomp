#pragma once

#include "decomp.h"
#include "Change/dChangeStockLetter.h"
#include "Item/dItemSelectNameWindow.h"
#include "Letter/dLetterDragStockWindow.h"
#include "Other/dDragIconControl.h"
#include "Other/dMenuBase.h"
#include "script/dChoiceStandardItem.h"
#include "script/dWordFix.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

struct SvMail;

// The letter stock (the letters of the player in ltr_win and the stored letters of ChangeStockLetter): letters are
// dragged onto each other (swapped), read or thrown away. Class name from the RTTI, the state names from the table, all
// other names are ours.
// RTTI 17BsMenuLetterStock @ 0x008CC480
// vtable 0x008F34F0 (vptr 0x008F34F8), offset_to_top 0, 25 entries
// vtable 0x008F355C (vptr 0x008F3564), offset_to_top -40, 3 entries
class BsMenuLetterStock : public ::MenuBase, public ::state::Mode<BsMenuLetterStock>
{
public:
    typedef void (BsMenuLetterStock::*ActionFunc)();

    BsMenuLetterStock(); // 0x002C89F4 (name after the RTTI)
    // 0x002C8B78 (deleting dtor)
    // 0x002C8B78 (deleting dtor)
    // 0x00777774 (thunk)
    // 0x00777760 (deleting thunk)
    virtual ~BsMenuLetterStock() // 0x002C8B88 slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x002C8338 slot 0x0C
    oml::framework::Result Finalize(); // 0x002C8904 slot 0x18
    oml::framework::Result Calc(); // 0x002C8680 slot 0x24
    oml::framework::Result Draw(); // 0x002C82DC slot 0x30

private:
    // the letter of a node index (stored or of the player; NULL: none)
    SvMail* GetLetter(s32 index); // 0x002C8974
    // the icon of a node index
    void UpdateIcon(s32 index);
    // two letters are swapped
    void SwapLetters(s32 a, s32 b); // 0x002C77B8
    // DragIconControl::m_pCanDrop: no letter is dropped
    static bool CanDrop(s32 src, s32 dst); // 0x002C7F60
    // the stock and the window rest
    bool IsIdle();

    // the actions of the choices (s_Actions)
    void Action_Read(); // 0x002C80E4
    void Action_Discard(); // 0x002C822C
    void Action_Cancel(); // 0x002C7F34

    // the states (names from the table)
    void State_In(); // 0x002C76AC 入場
    void Trans_In(); // 0x002C778C 入場
    void State_Out(); // 0x002C7AA4 退場
    void Trans_Out(); // 0x002C7B80 退場
    void State_Main(); // 0x002C7BE0 監視処理
    void Trans_Main(); // 0x002C7EDC 監視処理
    void State_UpperWatch(); // 0x002C8000 上部基底監視
    void Trans_UpperWatch(); // 0x002C80E0 上部基底監視
    void State_LetterChoice(); // 0x002C7F68 手紙選択肢
    void Trans_LetterChoice(); // 0x002C8080 手紙選択肢
    void State_ChildWait(); // 0x002C81A8 子供終了待機
    void Trans_ChildWait(); // 0x002C8218 子供終了待機
    void State_None(); // 0x002C7BDC 何もしない
    void Trans_None(); // 0x002C7ED8 何もしない

    static const Info s_StateInfos[7]; // 0x0084BD84
    static ActionFunc s_Actions[3];

public:
    ssys::ma::lyt::ArcResAccReader m_Reader;      // 0x004C Layout/Letter/ltr_win.arc
    ChangeStockLetter m_Stock;                    // 0x0294
    LetterDragStockWindow m_Window;               // 0x37B8
    DragIconControl m_Control;                    // 0x5968
    script::ChoiceStandardItem m_Choice;          // 0x5A80
    ItemSelectNameWindow m_NameWindow;            // 0x66E4
    script::WordFix<40> m_NameWord;               // 0x6BD4 the sender of the letter of the name window
    s32 m_NameIndex;                              // 0x6C3C
    s32 m_PendingNameIndex;                       // 0x6C40
    s32 m_SelectedIndex;                          // 0x6C44 the letter of the choices
    bool m_IsChanged;                             // 0x6C48 the stock changed (the menu result)
    bool m_IsBusy;                                // 0x6C49 the icons do not take input
    u32 m_InitStep;                               // 0x6C4C
    bool m_IsChildOpen;                           // 0x6C50 the letter manager is open
};
ASSERT_OFFSET(BsMenuLetterStock, m_Reader, 0x4C);
ASSERT_OFFSET(BsMenuLetterStock, m_Stock, 0x294);
ASSERT_OFFSET(BsMenuLetterStock, m_Window, 0x37B8);
ASSERT_OFFSET(BsMenuLetterStock, m_Control, 0x5968);
ASSERT_OFFSET(BsMenuLetterStock, m_Choice, 0x5A80);
ASSERT_OFFSET(BsMenuLetterStock, m_NameWindow, 0x66E4);
ASSERT_OFFSET(BsMenuLetterStock, m_NameWord, 0x6BD4);
ASSERT_OFFSET(BsMenuLetterStock, m_NameIndex, 0x6C3C);
ASSERT_OFFSET(BsMenuLetterStock, m_InitStep, 0x6C4C);
ASSERT_SIZE(BsMenuLetterStock, 0x6C54);
