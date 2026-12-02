#pragma once

#include "decomp.h"
#include "Item/dItemSelectNameWindow.h"
#include "Letter/dLetterDragPostWindow.h"
#include "Other/dDragIconControl.h"
#include "Other/dMenuBase.h"
#include "Other/dPostDragWindow.h"
#include "script/dChoiceStandardItem.h"
#include "state/dMode.h"

struct SvMail;

// (game code of another file, not decompiled yet; names are ours) the letters of the bits of mask are delivered; the
// delivery runs (true: done)
void Func1BB9E0(u32 mask); // 0x001BB9E0
bool Func1BB7A8(); // 0x001BB7A8
// (same file; name is ours) the letter slot the player chose for the menu that asked for a letter (BsMenuMailSelect,
// BsMenuSendMailMe)
void Func1BB780(u32 slot); // 0x001BB780

// Sending letters (the letters the player carries, LetterDragPostWindow, are dragged into the slots of a mailbox window,
// PostDragWindow; OK delivers the letters placed there). The letters stay in the slots of the player; the mailbox shows
// them by the entries of m_pPostEntries. Class name from the RTTI, the state names from the table, all other names are
// ours.
// RTTI 18BsMenuSendMailLand @ 0x008CC7F4
// vtable 0x008F45BC (vptr 0x008F45C4), offset_to_top 0, 25 entries
// vtable 0x008F4628 (vptr 0x008F4630), offset_to_top -40, 3 entries
class BsMenuSendMailLand : public ::MenuBase, public ::state::Mode<BsMenuSendMailLand>
{
public:
    typedef void (BsMenuSendMailLand::*ActionFunc)();
    static const u32 LETTER_NUM = 10;

    // a letter of the player and the mailbox slot it is placed in
    struct Entry
    {
        SvMail* pMail;  // 0x0
        u32 index;      // 0x4 the letter slot of the player
        s32 postSlot;   // 0x8 (-1: not placed)
    };

    BsMenuSendMailLand(); // 0x002DFF2C (name after the RTTI)
    // 0x002DFFDC (deleting dtor)
    virtual ~BsMenuSendMailLand(); // 0x002DFFEC slot 0x00
    oml::framework::Result Initialize() override; // 0x002DF4DC slot 0x0C
    oml::framework::Result Finalize() override; // 0x002DFA20 slot 0x18
    oml::framework::Result Calc() override; // 0x002DF814 slot 0x24
    oml::framework::Result Draw() override; // 0x002DF498 slot 0x30

private:
    // (inline) the letter of a slot (the mailbox or the letters of the player; NULL: none)
    SvMail* GetMail(s32 slot);
    // (inline) the letters that cannot be sent are disabled
    void DisableUnsendableLetters();
    // the icon of a slot is updated (the placed letters of the player are hidden)
    void UpdateIcon(s32 slot); // 0x002DEB34
    // a letter was dropped onto a slot (moved, swapped or placed into the mailbox)
    void MoveLetter(); // 0x002DFA64
    // DragIconControl::m_pCanDrop: no letter is dropped by the control
    static bool CanDrop(s32 src, s32 dst); // 0x002DF130

    // the actions of the choices (s_Actions)
    void Action_Read(); // 0x002DF1A0
    void Action_Discard(); // 0x002DF2B4
    void Action_Cancel(); // 0x002DF298

    // the states (names from the table)
    void State_In(); // 0x002DEAA4 入場
    void Trans_In(); // 0x002DEB18 入場
    void State_Out(); // 0x002DEC28 退場
    // (in the file of PostDragWindow: falls into PostDragWindow::StartOut)
    void Trans_Out(); // 0x0027490C 退場
    void State_ButtonIn(); // 0x002DF100 ボタン入場
    // (in the file of PostDragWindow: falls into PostDragWindow::StartButtonIn)
    void Trans_ButtonIn(); // 0x00274A14 ボタン入場
    void State_ButtonOut(); // 0x002DF138 ボタン退場
    void Trans_ButtonOut(); // 0x002DF168 ボタン退場
    void State_Main(); // 0x002DECAC 監視処理
    void Trans_Main(); // 0x002DF0A4 監視処理
    void State_DeliveryWait(); // 0x002DF45C 配送待機 (waiting for the delivery)
    // (in the file of the delivery: falls into Func1BB9E0)
    void Trans_DeliveryWait(); // 0x001BB9D4 配送待機
    void State_ChoiceCloseWait(); // 0x002DF3E0 選択肢クローズ待ち
    void Trans_ChoiceCloseWait(); // 0x002DF458 選択肢クローズ待ち
    void State_ChildRegisterWait(); // 0x002DF3B0 子供メニュー登録待ち
    void Trans_ChildRegisterWait(); // 0x002DF454 子供メニュー登録待ち
    void State_LetterEndWait(); // 0x002DF248 手紙終了待ち
    void Trans_LetterEndWait(); // 0x002DF294 手紙終了待ち
    void State_None(); // 0x002DECA8 何もしない
    void Trans_None(); // 0x002DF0A0 何もしない

    static const Info s_StateInfos[10]; // 0x00854090
    static const ActionFunc s_Actions[3]; // 0x00854158

public:
    PostDragWindow m_Post;                        // 0x004C the mailbox
    LetterDragPostWindow m_LetterWindow;          // 0x2C40 the letters of the player
    DragIconControl m_Control;                    // 0x4E18
    ItemSelectNameWindow m_NameWindow;            // 0x4F30
    script::ChoiceStandardItem m_Choice;          // 0x5420
    Entry m_Entries[LETTER_NUM];                  // 0x6084
    Entry* m_pPostEntries[LETTER_NUM];            // 0x60FC the letter in each mailbox slot (NULL: none)
    u16 m_PlacedMask;                             // 0x6124 the letters of the player placed into the mailbox
    u8 _padding6126[2];                           // 0x6126
    s32 m_NameIndex;                              // 0x6128
    s32 m_PendingNameIndex;                       // 0x612C
    s32 m_SelectedIndex;                          // 0x6130 the letter of the choices
    u32 m_InitStep;                               // 0x6134
    bool m_IsBusy;                                // 0x6138 the icons do not take input
};
ASSERT_OFFSET(BsMenuSendMailLand, m_Post, 0x4C);
ASSERT_OFFSET(BsMenuSendMailLand, m_LetterWindow, 0x2C40);
ASSERT_OFFSET(BsMenuSendMailLand, m_Control, 0x4E18);
ASSERT_OFFSET(BsMenuSendMailLand, m_NameWindow, 0x4F30);
ASSERT_OFFSET(BsMenuSendMailLand, m_Choice, 0x5420);
ASSERT_OFFSET(BsMenuSendMailLand, m_Entries, 0x6084);
ASSERT_OFFSET(BsMenuSendMailLand, m_pPostEntries, 0x60FC);
ASSERT_OFFSET(BsMenuSendMailLand, m_PlacedMask, 0x6124);
ASSERT_OFFSET(BsMenuSendMailLand, m_IsBusy, 0x6138);
ASSERT_SIZE(BsMenuSendMailLand, 0x613C);
