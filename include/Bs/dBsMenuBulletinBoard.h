#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "List/dCommonScrollBarWidth.h"
#include "List/dContentNode.h"
#include "lyt/dTextAreaBoard.h"
#include "Other/dControl1Button.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class TextBox;
} // namespace lyt
} // namespace nw
namespace script {
class RenderGarden;
} // namespace script
struct SvBulletinBoardMessage;

// The bulletin board of the town (Layout/Board/board.arc; BsMenuMgr::MENU_BBS..., opened by BsMenuBbsMgr): the messages
// of the town (SvTownDataUnk1AE94) on two papers of board_paper that slide left/right (the arrows of the horizontal
// scroll bar, the cursor keys or the thumb), the buttons "Erase" (B_TRbtn, with a confirmation) and "Write" (B_WRbtn,
// BsMenuMgr::s_IsBoardWriteChosen) and the close button. Class name from the RTTI, the state names translated from the
// table, all other names are ours.
// RTTI 19BsMenuBulletinBoard @ 0x008CC94C
// vtable 0x008F4D90 (vptr 0x008F4D98), offset_to_top 0, 25 entries
// vtable 0x008F4DFC (vptr 0x008F4E04), offset_to_top -40, 3 entries
class BsMenuBulletinBoard : public ::MenuBase, public ::state::Mode<BsMenuBulletinBoard>
{
public:
    // the text boxes of a paper (lyt::TextAreaBoard::TEXT_BOX_NUM) and the buttons
    static const s32 TEXT_BOX_NUM = 10;
    static const s32 PAPER_NUM = 2;
    static const s32 BUTTON_NUM = 2;
    // the animations of the papers (board_paper_*)
    enum PaperAnim
    {
        PAPER_ANIM_SCROLL_RIGHT = 0,
        PAPER_ANIM_SCROLL_LEFT = 1,
        PAPER_ANIM_AFTER_RIGHT = 2,
        PAPER_ANIM_AFTER_LEFT = 3,
        PAPER_ANIM_DELETE = 4,
        PAPER_ANIM_NUM = 5,
    };

    BsMenuBulletinBoard(); // 0x002F1450 (name after the RTTI)
    ~BsMenuBulletinBoard() override; // 0x002F1680
    oml::framework::Result Initialize() override; // 0x002F0644 slot 0x0C
    oml::framework::Result Finalize() override; // 0x002F1188 slot 0x18
    oml::framework::Result Calc() override; // 0x002F0D08 slot 0x24
    oml::framework::Result Draw() override; // 0x002F05EC slot 0x30
    void OnClose() override; // 0x002EF0AC slot 0x44

private:
    // the papers move with the scroll bar
    void SetupScroll(); // 0x002EF0D0
    // the papers back to their places
    void ResetPapers(); // 0x002EF200
    // the shown message changes (the previous one counts as seen by the player); the after animation plays
    void UpdateShownMessage(); // 0x002EF784
    // the message on the first or the second paper
    void ShowMessage(SvBulletinBoardMessage* message, bool isSecond); // 0x002EF848
    // the scroll bar moved the papers (ScrollBarDescription::onSelect)
    static void OnScroll(void* container); // 0x002EFD6C
    // the number of messages and the first message; the buttons that cannot be used
    void Refresh(); // 0x002F03D8
    void SetupTexts(); // 0x002F123C

    // the states (names translated from the table)
    void State_WindowIn(); // 0x002EFB18 window in
    void Trans_WindowIn(); // 0x002EFC34 window in
    void State_WindowOut(); // 0x002EFE2C window out
    void Trans_WindowOut(); // 0x002EFF40 window out
    void State_Wait(); // 0x002F00B4 処理待ち
    void Trans_Wait(); // 0x002F02B4 処理待ち
    void State_Scroll(); // 0x002EF3B4 スクロール
    void Trans_Scroll(); // 0x002EF6B0 スクロール
    void State_DeleteDialogIn(); // 0x002F0310 消すdialog in
    void Trans_DeleteDialogIn(); // 0x002F033C 消すdialog in
    void State_DeleteDialogWait(); // 0x002F0584 消すdialog wait
    void Trans_DeleteDialogWait(); // 0x002F05E8 消すdialog wait
    void State_Delete(); // 0x002EF264 消す
    void Trans_Delete(); // 0x002EF658 消す
    void State_Idle(); // 0x002EF0C8 待機
    void Trans_Idle(); // 0x002EF0CC 待機

    static const Info s_StateInfos[8]; // 0x008498C0
    // the labels (SYS_2D_UI) of the button texts T_TR_00 and T_WR_00
    static const u16 s_TitleLabels[BUTTON_NUM]; // 0x00849854
    // the text lengths of the boxes
    static const u32 s_TextLengths[TEXT_BOX_NUM]; // 0x00849898
    // the lines of BoardMessageText in the boxes
    static const u8 s_LineOrder[TEXT_BOX_NUM]; // 0x00849960

public:
    ::Layout m_TopLayout;                           // 0x004C board_base_T
    ::Layout m_BottomLayout;                        // 0x0198 board_base_B
    ::Layout m_PaperLayout;                         // 0x02E4 board_paper
    ssys::ma::lyt::ArcResAccReader m_Reader;        // 0x0430 Layout/Board/board.arc
    ssys::ma::lyt::Animation m_TopInAnim;           // 0x0678
    ssys::ma::lyt::Animation m_TopOutAnim;          // 0x06A0
    ssys::ma::lyt::Animation m_BottomInAnim;        // 0x06C8
    ssys::ma::lyt::Animation m_BottomOutAnim;       // 0x06F0
    ssys::ma::lyt::Animation m_ButtonNgAnim;        // 0x0718 board_base_B_ng (a button that cannot be used)
    ssys::ma::lyt::Animation m_PaperAnims[PAPER_ANIM_NUM]; // 0x0740
    nw::lyt::TextBox* m_TextBoxes0[TEXT_BOX_NUM];   // 0x0808 the first paper
    nw::lyt::TextBox* m_TextBoxes1[TEXT_BOX_NUM];   // 0x0830 the second paper
    nw::lyt::TextBox* m_TitleBoxes[BUTTON_NUM];     // 0x0858
    lyt::BoardMessageText m_Message0;               // 0x0860
    lyt::BoardMessageText m_Message1;               // 0x0D1C
    script::RenderGarden* m_pTexts0[TEXT_BOX_NUM];  // 0x11D8
    script::RenderGarden* m_pTexts1[TEXT_BOX_NUM];  // 0x1200
    script::RenderGarden* m_pTitles[BUTTON_NUM];    // 0x1228
    Control1Button m_Button;                        // 0x1230 close
    ButtonActionControl m_Control;                  // 0x1860
    ButtonActionNode m_Nodes[BUTTON_NUM];           // 0x1944 erase, write
    CommonScrollBarWidth m_ScrollBar;               // 0x1B04
    ContentNode m_Contents[PAPER_NUM];              // 0x229C N_ppr_00, N_ppr_01
    u8 m_IsArrowScroll;                             // 0x22D4 the papers move by an arrow (it repeats while held)
    u8 m_IsPaperMoving;                             // 0x22D5
    u8 m_IsAfterAnim;                               // 0x22D6 the after animation of the papers plays
    u8 m_IsThumbScroll;                             // 0x22D7 the papers follow the dragged thumb
    u8 m_WasDragging;                               // 0x22D8 CommonScrollBar::m_IsDragging of the last frame
    u8 m_IsReady;                                   // 0x22D9 the window came in
    u8 _padding22DA[2];                             // 0x22DA
    s32 m_MessageNum;                               // 0x22DC
    s32 m_Current;                                  // 0x22E0 the message (-1: none)
    s32 m_LastShown;                                // 0x22E4
    s32 m_ScrollDir;                                // 0x22E8 PaperAnim of the scroll (0 right, 1 left)
    s32 m_LastScrollDir;                            // 0x22EC
    u32 m_SaveNo;                                   // 0x22F0 the player (PlayerSaveNumber)
};
ASSERT_OFFSET(BsMenuBulletinBoard, m_Reader, 0x430);
ASSERT_OFFSET(BsMenuBulletinBoard, m_PaperAnims, 0x740);
ASSERT_OFFSET(BsMenuBulletinBoard, m_TextBoxes0, 0x808);
ASSERT_OFFSET(BsMenuBulletinBoard, m_Message0, 0x860);
ASSERT_OFFSET(BsMenuBulletinBoard, m_Message1, 0xD1C);
ASSERT_OFFSET(BsMenuBulletinBoard, m_pTexts0, 0x11D8);
ASSERT_OFFSET(BsMenuBulletinBoard, m_Button, 0x1230);
ASSERT_OFFSET(BsMenuBulletinBoard, m_Control, 0x1860);
ASSERT_OFFSET(BsMenuBulletinBoard, m_Nodes, 0x1944);
ASSERT_OFFSET(BsMenuBulletinBoard, m_ScrollBar, 0x1B04);
ASSERT_OFFSET(BsMenuBulletinBoard, m_Contents, 0x229C);
ASSERT_OFFSET(BsMenuBulletinBoard, m_IsArrowScroll, 0x22D4);
ASSERT_OFFSET(BsMenuBulletinBoard, m_MessageNum, 0x22DC);
ASSERT_OFFSET(BsMenuBulletinBoard, m_SaveNo, 0x22F0);
ASSERT_SIZE(BsMenuBulletinBoard, 0x22F4);
