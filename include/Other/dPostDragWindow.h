#pragma once

#include "decomp.h"
#include "Letter/dLetterDragIconGroup.h"
#include "Letter/dLetterDragIconNode.h"
#include "Other/dControl2Button.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

struct SvMail;
namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw

// The window of a mailbox (ltr_win_post of Layout/Letter/ltr_win.arc; the menus BsMenuMailbox and BsMenuSendMailLand):
// ten letter icons (LetterDragIconNode, the slots m_FirstSlot..), the buttons below (one "Close" for the mailbox of the
// player, else "Back" and "OK"), in/out animations and a loop animation (loop_hi while all ten slots hold a letter). The letters
// are the mailbox of the current player (m_IsPlayerMailbox) or set by the owner (SetMail). The layout is built in Setup in
// three calls. Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 14PostDragWindow @ 0x008CBD7C
// vtable 0x008F0708 (vptr 0x008F0710), offset_to_top 0, 3 entries
class PostDragWindow : public ::state::Mode<PostDragWindow>
{
public:
    static const u32 LETTER_NUM = 10;

    PostDragWindow(); // 0x00274ABC (name after the RTTI)
    // 0x00274BB8 (deleting dtor)
    virtual ~PostDragWindow(); // 0x00274BC8 slot 0x00

    // the archive ltr_win.arc is read
    bool ReadArchive(); // 0x00274940
    // the layout is built (one part per call; true: done); the icons get the slots firstSlot.., the pictures of the
    // letters come from resAcc
    bool Setup(u32 firstSlot, ssys::ma::lyt::ArcResAccReader* resAcc, bool isPlayerMailbox); // 0x00274188
    void Update(); // 0x00274834
    // (armlink moved it in front of ControlButtonBase::Finalize, into which it falls)
    void Finalize(); // 0x002CD684
    // the layout is animated and registered
    void Draw(); // 0x00274164
    // the frame of the loop animation after the structure of the mailbox (BsStrcMgr::Func6DD968)
    void UpdateLoopAnim(); // 0x00274A34
    // the parent pane of the icon of the slot
    nw::lyt::Pane* GetParentPane(u32 slot); // 0x00274058
    // the icon of the slot (the first one outside of the letters)
    LetterDragIconNode* GetNode(u32 slot); // 0x002748C8
    // the letter of the slot (no range check)
    SvMail* GetMail(u32 slot); // 0x00274950
    // the letter of the slot is set and its icon updated
    void SetMail(u32 slot, SvMail* mail); // 0x00274978
    // (inline copy) whether the slot is a letter
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsLetterSlot(u32 slot) const // 0x007198E8
    {
        return m_FirstSlot <= slot && slot < m_FirstSlot + LETTER_NUM;
    }
    // (inline copies) the index of the letter of the slot; the back button was chosen
    DECOMP_EMIT_COPY DECOMP_NOINLINE u32 GetLetterIndex(u32 slot) const { return slot - m_FirstSlot; } // 0x00719914
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsBackDecided() const { return m_Button.GetDecidedIndex() == 0; } // 0x00719928
    // the OK button is disabled (or not; armlink moved it in front of ControlButtonBase::SetButtonDisabled, into which
    // it falls)
    void SetOkDisabled(bool disabled); // 0x002CD228
    // the icon of the slot is updated (with the letter of the mailbox of the player)
    void UpdateIcon(u32 slot); // 0x002740EC

    // the window / the buttons come in or go out
    void StartIn(); // 0x0027481C
    void StartOut(); // 0x00274928
    void StartButtonIn(); // 0x00274A1C
    void StartButtonOut(); // 0x00273E74

    // the states (names from the table)
    void State_None(); // 0x00273FD4 何もしない
    void Trans_None(); // 0x00273FE4 何もしない
    void State_In(); // 0x00273E8C 入場
    void Trans_In(); // 0x00273F0C 入場
    void State_Out(); // 0x00273F44 退場
    void Trans_Out(); // 0x00273F9C 退場
    void State_ButtonIn(); // 0x00273FEC ボタン入場 (buttons in)
    void Trans_ButtonIn(); // 0x00274030 ボタン入場
    void State_ButtonOut(); // 0x00274080 ボタン退場 (buttons out)
    void Trans_ButtonOut(); // 0x002740C4 ボタン退場
    void State_Wait(); // 0x00273FD8 監視 (watching)
    void Trans_Wait(); // 0x00273FE8 監視

    static const Info s_StateInfos[6]; // 0x00887D90

    ssys::ma::lyt::ArcResAccReader m_Reader;      // 0x0024 ltr_win.arc
    ::Layout m_Layout;                            // 0x026C ltr_win_post
    ssys::ma::lyt::Animation m_InAnim;            // 0x03B8 ltr_win_post_in
    ssys::ma::lyt::Animation m_OutAnim;           // 0x03E0 ltr_win_post_out
    ssys::ma::lyt::Animation m_IconAnim;          // 0x0408 ltr_icon_letr_icon (the pictures of the letters)
    ssys::ma::lyt::Animation m_LoopAnim;          // 0x0430 ltr_win_post_loop / _loop_hi
    Control2Button m_Button;                      // 0x0458
    LetterDragIconNode m_Nodes[LETTER_NUM];       // 0x0FA0
    LetterDragIconGroup m_Group;                  // 0x2AA8
    u32 m_FirstSlot;                              // 0x2BE8
    s32 m_SetupStep;                              // 0x2BEC
    bool m_IsBusy;                                // 0x2BF0 an animation runs
    bool m_IsPlayerMailbox;                       // 0x2BF1 the letters are the mailbox of the current player
};
ASSERT_OFFSET(PostDragWindow, m_Reader, 0x24);
ASSERT_OFFSET(PostDragWindow, m_Layout, 0x26C);
ASSERT_OFFSET(PostDragWindow, m_LoopAnim, 0x430);
ASSERT_OFFSET(PostDragWindow, m_Button, 0x458);
ASSERT_OFFSET(PostDragWindow, m_Nodes, 0xFA0);
ASSERT_OFFSET(PostDragWindow, m_Group, 0x2AA8);
ASSERT_OFFSET(PostDragWindow, m_FirstSlot, 0x2BE8);
ASSERT_OFFSET(PostDragWindow, m_IsPlayerMailbox, 0x2BF1);
ASSERT_SIZE(PostDragWindow, 0x2BF4);
