#pragma once

#include "decomp.h"
#include "Item/dItemSelectNameWindow.h"
#include "Letter/dLetterDragPostWindow.h"
#include "Other/dDragIconControl.h"
#include "Other/dMenuBase.h"
#include "Other/dPostDragWindow.h"
#include "script/dChoiceStandardItem.h"
#include "script/dITalkRecept.h"
#include "state/dMode.h"

struct SvMail;

// The mailbox of the house (the letters in the mailbox of the player, PostDragWindow, and the letters the player
// carries, LetterDragPostWindow): when the menu opens, the letters of the mailbox fly one by one into free slots of the
// player's letters (an error message when there is no room); letters are dragged onto each other (swapped) or chosen
// (read, thrown away). Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 13BsMenuMailbox @ 0x008CB90C
// vtable 0x008EEE44 (vptr 0x008EEE4C), offset_to_top 0, 25 entries
// vtable 0x008EEEB0 (vptr 0x008EEEB8), offset_to_top -40, 63 entries
// vtable 0x008EEFB4 (vptr 0x008EEFBC), offset_to_top -164, 3 entries
class BsMenuMailbox : public ::MenuBase, public ::script::ITalkRecept, public ::state::Mode<BsMenuMailbox>
{
public:
    typedef void (BsMenuMailbox::*ActionFunc)();

    BsMenuMailbox(); // 0x00220048 (name after the RTTI)
    // 0x0022010C (deleting dtor)
    // 0x0022010C (deleting dtor)
    // 0x007771D4 (thunk 40)
    // 0x007771C0 (deleting thunk 40)
    // 0x00774C40 (thunk 164)
    // 0x00774C2C (deleting thunk 164)
    virtual ~BsMenuMailbox() // 0x0022011C slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x0021FBBC slot 0x0C
    oml::framework::Result Finalize(); // 0x0021FF88 slot 0x18
    oml::framework::Result Calc(); // 0x0021FDA0 slot 0x24
    oml::framework::Result Draw(); // 0x0021FB6C slot 0x30
    void OnClose(); // 0x0021EDF8 slot 0x44

    // the menu that is open (for OnDragStart)
    static BsMenuMailbox* s_pInstance; // 0x00950C0C

private:
    // the letter of a slot (the mailbox or the letters of the player; NULL: none)
    SvMail* GetMail(s32 slot); // 0x0021FFEC
    // (inline) the icon of a slot is updated
    void UpdateIcon(s32 slot);
    // (inline) the letters wait and the mailbox is not busy (name is ours)
    bool IsIdle()
    {
        return m_LetterWindow.::state::Mode<LetterDragPostWindow>::IsState(&LetterDragPostWindow::State_Wait) &&
               !m_Post.m_IsBusy;
    }
    // the first letter of the mailbox flies into the first free slot of the letters (true); false: no letter left or no
    // room (isFull)
    bool MoveLetter(bool* isFull); // 0x0021F4C4
    // DragIconControl::m_pCanDrop: no letter is dropped by the control
    static bool CanDrop(s32 src, s32 dst); // 0x0021F7B4
    // DragIconControl::m_pOnDragStart: a letter of the mailbox can only be dropped onto an empty slot
    static void OnDragStart(s32 slot); // 0x0021FA10

    // the actions of the choices (s_Actions)
    void Action_Read(); // 0x0021F880
    void Action_Discard(); // 0x0021F974
    void Action_Cancel(); // 0x0021F958

    // the states (names from the table)
    void State_In(); // 0x0021ED24 入場
    // (in the file of PostDragWindow: falls into PostDragWindow::StartIn)
    void Trans_In(); // 0x002747FC 入場
    void State_Out(); // 0x0021EE08 退場
    void Trans_Out(); // 0x0021EE88 退場
    void State_LetterMove(); // 0x0021F6F0 手紙移動処理 (moving the letters)
    void Trans_LetterMove(); // 0x0021F7B0 手紙移動処理
    void State_Main(); // 0x0021EECC 監視処理
    void Trans_Main(); // 0x0021F474 監視処理
    void State_ChoiceCloseWait(); // 0x0021FA88 選択肢クローズ待ち (waiting for the choices to close)
    void Trans_ChoiceCloseWait(); // 0x0021FB34 選択肢クローズ待ち
    void State_ChildRegisterWait(); // 0x0021FB38 子供メニュー登録待ち (waiting for the child menu to register)
    void Trans_ChildRegisterWait(); // 0x0021FB68 子供メニュー登録待ち
    void State_LetterEndWait(); // 0x0021F924 手紙終了待ち (waiting for the letter to end)
    void Trans_LetterEndWait(); // 0x0021F954 手紙終了待ち
    void State_ErrorMessage(); // 0x0021F7BC エラーメッセージ表示 (showing the error message)
    void Trans_ErrorMessage(); // 0x0021F81C エラーメッセージ表示
    void State_None(); // 0x0021EEC8 何もしない
    void Trans_None(); // 0x0021F470 何もしない

    static const ::state::Mode<BsMenuMailbox>::Info s_StateInfos[9]; // 0x0084BF64
    static ActionFunc s_Actions[3]; // 0x00950C14

public:
    PostDragWindow m_Post;                        // 0x00C8 the mailbox
    LetterDragPostWindow m_LetterWindow;          // 0x2CBC the letters of the player
    ItemSelectNameWindow m_NameWindow;            // 0x4E94
    script::ChoiceStandardItem m_Choice;          // 0x5384
    DragIconControl m_Control;                    // 0x5FE8
    s32 m_NameIndex;                              // 0x6100
    s32 m_PendingNameIndex;                       // 0x6104
    s32 m_SelectedIndex;                          // 0x6108 the letter of the choices
    s32 m_MoveWait;                               // 0x610C the frames until the flying letter is set
    u32 m_InitStep;                               // 0x6110
    bool m_IsBusy;                                // 0x6114 the icons do not take input
    bool m_IsClosed;                              // 0x6115 set by OnClose (not read here)
};
ASSERT_OFFSET(BsMenuMailbox, m_Post, 0xC8);
ASSERT_OFFSET(BsMenuMailbox, m_LetterWindow, 0x2CBC);
ASSERT_OFFSET(BsMenuMailbox, m_NameWindow, 0x4E94);
ASSERT_OFFSET(BsMenuMailbox, m_Choice, 0x5384);
ASSERT_OFFSET(BsMenuMailbox, m_Control, 0x5FE8);
ASSERT_OFFSET(BsMenuMailbox, m_NameIndex, 0x6100);
ASSERT_OFFSET(BsMenuMailbox, m_InitStep, 0x6110);
ASSERT_OFFSET(BsMenuMailbox, m_IsClosed, 0x6115);
ASSERT_SIZE(BsMenuMailbox, 0x6118);
