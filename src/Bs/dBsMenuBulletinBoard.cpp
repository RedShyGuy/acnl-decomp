#include "Bs/dBsMenuBulletinBoard.h"
#include "Player/dPlayerApi.h"

#include <new>

#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuBbsMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "font/dMgr.h"
#include "netgame/netgame_Api.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dPaneVisible.h"
#include "script/dRenderGarden.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvTown.h"

namespace {
// the command cache sizes of the layouts
const u32 BASE_CMD_CACHE_SIZE = 0x4000;
const u32 PAPER_CMD_CACHE_SIZE = 0xF000;
// the layers of the layouts
const u8 PAPER_LAYER = 136;
const u8 BOTTOM_LAYER = 145;
// the x position of the second paper
const f32 SECOND_PAPER_X = 350.0f;
// the text length of the button texts
const u32 TITLE_LENGTH = 53;
// the cursor timer of the buttons
const s32 BUTTON_CURSOR_TIMER = 7;

// (inline) the messages of the town
inline SvBulletinBoard* GetBoard()
{
    return &GetGardenData()->townData.bulletinBoard;
}
} // namespace

// the button texts
// 0x00950758
const char* g_BoardTitleNames[BsMenuBulletinBoard::BUTTON_NUM] = {"T_TR_00", "T_WR_00"};
// the buttons and their groups
// 0x00950760
const char* g_BoardButtonNames[BsMenuBulletinBoard::BUTTON_NUM] = {"B_TRbtn", "B_WRbtn"};
// 0x00950768
const char* g_BoardButtonGroupNames[BsMenuBulletinBoard::BUTTON_NUM] = {"G_TRbtn", "G_WRbtn"};
// the panes of the papers
// 0x00950770
const char* g_BoardPaperPaneNames[BsMenuBulletinBoard::PAPER_NUM] = {"N_ppr_00", "N_ppr_01"};
// the text boxes of the two papers
// 0x00950778
const char* g_BoardTextBoxNames[BsMenuBulletinBoard::PAPER_NUM * BsMenuBulletinBoard::TEXT_BOX_NUM] = {
    "T_Hnbn_00", "T_Hnbn_01", "T_Hnbn_02", "T_Hnbn_03", "T_Hnbn_04",   "T_Hnbn_05",   "T_Footer_00",
    "T_date_00", "T_page_L_00", "T_page_R_00", "T_Hnbn_06", "T_Hnbn_07", "T_Hnbn_08", "T_Hnbn_09",
    "T_Hnbn_10", "T_Hnbn_11",   "T_Footer_01", "T_date_01",  "T_page_L_01", "T_page_R_01"};
// the animations of the papers (PaperAnim) and their groups
// 0x009507C8
const char* g_BoardPaperAnimNames[BsMenuBulletinBoard::PAPER_ANIM_NUM] = {
    "board_paper_scrl_R.bclan", "board_paper_scrl_L.bclan", "board_paper_scrl_after_R.bclan",
    "board_paper_scrl_after_L.bclan", "board_paper_delete.bclan"};
// 0x009507DC
const char* g_BoardPaperAnimGroups[BsMenuBulletinBoard::PAPER_ANIM_NUM] = {"G_scrl", "G_scrl", "G_ppr_00", "G_ppr_00",
                                                                          "G_ppr_cntr_00"};

// 0x00849854
const u16 BsMenuBulletinBoard::s_TitleLabels[BUTTON_NUM] = {SYS_2D_UI_ERASE, SYS_2D_UI_BOARD_WRITE};
// 0x00849898
const u32 BsMenuBulletinBoard::s_TextLengths[TEXT_BOX_NUM] = {53, 53, 53, 53, 53, 53, 74, 11, 3, 3};
// 0x00849960
const u8 BsMenuBulletinBoard::s_LineOrder[TEXT_BOX_NUM] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

// 0x008498C0
const BsMenuBulletinBoard::Info BsMenuBulletinBoard::s_StateInfos[8] = {
    {"window in", &BsMenuBulletinBoard::Trans_WindowIn, &BsMenuBulletinBoard::State_WindowIn},
    {"window out", &BsMenuBulletinBoard::Trans_WindowOut, &BsMenuBulletinBoard::State_WindowOut},
    {"処理待ち", &BsMenuBulletinBoard::Trans_Wait, &BsMenuBulletinBoard::State_Wait},
    {"スクロール", &BsMenuBulletinBoard::Trans_Scroll, &BsMenuBulletinBoard::State_Scroll},
    {"消すdialog in", &BsMenuBulletinBoard::Trans_DeleteDialogIn, &BsMenuBulletinBoard::State_DeleteDialogIn},
    {"消すdialog wait", &BsMenuBulletinBoard::Trans_DeleteDialogWait, &BsMenuBulletinBoard::State_DeleteDialogWait},
    {"消す", &BsMenuBulletinBoard::Trans_Delete, &BsMenuBulletinBoard::State_Delete},
    {"待機", &BsMenuBulletinBoard::Trans_Idle, &BsMenuBulletinBoard::State_Idle},
};

// 0x002F0D08 slot 0x24 (name after libgarden)
oml::framework::Result BsMenuBulletinBoard::Calc()
{
    const bool isControlBusy = m_Control.IsSelectOkDone() || m_Control.IsSelectOkOngoing();
    const bool isButtonBusy = m_Button.IsSelectOkDone() || m_Button.IsSelectOkOngoing();
    if (m_IsReady == 1) {
        m_ScrollBar.SetFrozen(isButtonBusy | isControlBusy);
    }
    m_ScrollBar.Process();
    bool isScrolling = false;
    if (m_ScrollBar.m_IsPadModeEntered == 1 || m_ScrollBar.IsArrowHeld() || m_ScrollBar.m_IsDragging == 1 ||
        state::Mode<BsMenuBulletinBoard>::IsState(&BsMenuBulletinBoard::State_Scroll)) {
        // the buttons are left alone while the papers move
        m_Control.ButtonActionControl::Reset();
        m_Control.UnselectActive();
        m_Button.ButtonActionControl::Reset();
        m_Button.UnselectActive();
        isScrolling = true;
    }
    if (!(isControlBusy | isScrolling) && m_IsThumbScroll == 0) {
        m_Button.ControlButtonBase::Update();
    }
    const bool isButtonDone = m_Button.IsSelectOkDone() || m_Button.IsSelectOkOngoing();
    if (!state::Mode<BsMenuBulletinBoard>::IsState(&BsMenuBulletinBoard::State_WindowOut) &&
        m_Button.IsSelectOkDone()) {
        BsHandCursor* handCursor = BsMenuMgr::Get()->m_pBsHandCursor;
        handCursor->m_IsLocked = true;
        handCursor->Disable();
        if (m_Button.GetDecidedIndex() == 0) {
            Change(&BsMenuBulletinBoard::State_WindowOut);
        }
    }
    m_Control.SetFlags(ButtonActionControl::DISABLED, m_IsReady == 0 || (isButtonDone | isScrolling));
    if (!(isButtonDone | isScrolling) && m_IsThumbScroll == 0) {
        m_Control.ButtonActionControl::Update();
    }
    Call();
    if (m_IsThumbScroll == 1) {
        if (!m_ScrollBar.m_IsDragging) {
            // the thumb was let go
            m_ScrollDir = m_ScrollBar.m_ThumbMove < 0.0f ? PAPER_ANIM_SCROLL_LEFT : PAPER_ANIM_SCROLL_RIGHT;
            UpdateShownMessage();
            m_IsThumbScroll = 0;
        }
    } else if (m_WasDragging == 0 && m_ScrollBar.m_IsDragging) {
        // the thumb is taken
        const s32 current = m_Current;
        ShowMessage(GetBoard()->GetMessage(m_Current), false);
        if (current + 1 < SvBulletinBoard::MESSAGE_NUM) {
            m_Current++;
            ShowMessage(GetBoard()->GetMessage(m_Current), true);
            m_Current = current;
        }
        m_IsThumbScroll = 1;
    }
    m_WasDragging = m_ScrollBar.m_IsDragging;
    if (m_IsAfterAnim == 1) {
        // (tests the animation of m_ScrollDir, in the original too)
        if (m_PaperAnims[PAPER_ANIM_AFTER_RIGHT + m_ScrollDir].IsDone()) {
            m_PaperLayout.UnbindAnimation(
                &m_PaperAnims[PAPER_ANIM_AFTER_RIGHT + m_LastScrollDir],
                m_PaperLayout.FindGroup(g_BoardPaperAnimGroups[PAPER_ANIM_AFTER_RIGHT + m_LastScrollDir]), false);
            m_IsAfterAnim = 0;
        } else {
            m_PaperAnims[PAPER_ANIM_AFTER_RIGHT + m_LastScrollDir].IncreaseFrame();
        }
    }
    m_BottomLayout.Animate();
    m_PaperLayout.Animate();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002EF0AC slot 0x44 (name after libgarden)
void BsMenuBulletinBoard::OnClose()
{
    Change(&BsMenuBulletinBoard::State_WindowOut);
}

// 0x002EF0C8 (name from the state table)
void BsMenuBulletinBoard::State_Idle()
{
    // empty (in the original too)
}

// 0x002EF0CC (name from the state table)
void BsMenuBulletinBoard::Trans_Idle()
{
    // empty (in the original too)
}

// 0x002EF0D0 (name is ours)
void BsMenuBulletinBoard::SetupScroll()
{
    for (s32 i = 0; i < PAPER_NUM; i++) {
        nw::lyt::Pane* pane = m_PaperLayout.FindPane(g_BoardPaperPaneNames[i]);
        ContentNode& content = m_Contents[i];
        content.m_pPane = pane;
        content.m_BasePosition = pane->m_Translate;
        m_ScrollBar.AddContent(&content);
    }
    const f32 x1 = m_PaperLayout.FindPane(g_BoardPaperPaneNames[1])->m_Translate.x;
    const f32 x0 = m_PaperLayout.FindPane(g_BoardPaperPaneNames[0])->m_Translate.x;
    ScrollBarDescription description = {SCROLL_BAR_SIZE_LARGE, 0.0f, 2, 0, 0, NULL, &BsMenuBulletinBoard::OnScroll};
    description.scrollSpace = x1 - x0;
    description.scrollSteps2 = m_MessageNum;
    description.unk0 = m_MessageNum;
    m_ScrollBar.Initialize(description, true);
    m_ScrollBar.SetParent(m_BottomLayout.FindPane("N_scrlPos"));
    m_ScrollBar.Scroll(m_ScrollBar.m_MaxScroll);
    if (m_MessageNum <= 1) {
        SetFlagVisible(m_ScrollBar.m_pAll, false);
    }
}

// 0x002EF200 (name is ours)
void BsMenuBulletinBoard::ResetPapers()
{
    nw::lyt::Pane* pane = m_PaperLayout.FindPane(g_BoardPaperPaneNames[0]);
    pane->m_Translate.x = 0.0f;
    nw::ut::ClearBits(&pane->m_Flag, nw::lyt::Pane::FLAG_MTX_CONDITION_MASK);
    pane = m_PaperLayout.FindPane(g_BoardPaperPaneNames[1]);
    pane->m_Translate.x = SECOND_PAPER_X;
    nw::ut::ClearBits(&pane->m_Flag, nw::lyt::Pane::FLAG_MTX_CONDITION_MASK);
    m_PaperLayout.Animate();
}

// 0x002EF264 (name from the state table)
void BsMenuBulletinBoard::State_Delete()
{
    ssys::ma::lyt::Animation& anim = m_PaperAnims[PAPER_ANIM_DELETE];
    if (!anim.IsDone()) {
        anim.IncreaseFrame();
        return;
    }
    m_PaperLayout.UnbindAnimation(&anim, m_PaperLayout.FindGroup(g_BoardPaperAnimGroups[PAPER_ANIM_DELETE]), false);
    GetBoard()->RemoveMessage(m_Current);
    BsMenuBbsMgr::s_pInstance->SendPacket(false, m_Current);
    const s32 deleted = m_Current;
    Refresh();
    if (m_MessageNum <= 0) {
        m_Current = -1;
        ShowMessage(NULL, false);
        Change(&BsMenuBulletinBoard::State_Wait);
    } else {
        if (m_MessageNum > deleted) {
            // the next message comes from the right
            m_ScrollDir = PAPER_ANIM_SCROLL_LEFT;
            m_Current = deleted;
        } else {
            m_Current = m_MessageNum - 1;
            m_ScrollDir = PAPER_ANIM_SCROLL_RIGHT;
        }
        ShowMessage(GetBoard()->GetMessage(m_Current), true);
        ResetPapers();
        Change(&BsMenuBulletinBoard::State_Scroll);
    }
    m_ScrollBar.SetItemNum(m_MessageNum, true);
}

// 0x002EF3B4 (name from the state table)
void BsMenuBulletinBoard::State_Scroll()
{
    if (m_IsArrowScroll == 1) {
        m_ScrollBar.UpdateButtons();
        if (!m_ScrollBar.IsArrowHeld()) {
            m_IsArrowScroll = 0;
        }
    }
    if (!m_PaperAnims[m_ScrollDir].IsDone()) {
        m_PaperAnims[m_ScrollDir].IncreaseFrame();
        m_PaperLayout.Animate();
        return;
    }
    ShowMessage(GetBoard()->GetMessage(m_Current), false);
    m_PaperAnims[m_ScrollDir].ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    m_PaperLayout.Animate();
    m_PaperLayout.UnbindAnimation(&m_PaperAnims[m_ScrollDir],
                                  m_PaperLayout.FindGroup(g_BoardPaperAnimGroups[m_ScrollDir]), false);
    m_PaperLayout.BindAnimation(&m_PaperAnims[PAPER_ANIM_DELETE],
                                m_PaperLayout.FindGroup(g_BoardPaperAnimGroups[PAPER_ANIM_DELETE]), false);
    m_PaperAnims[PAPER_ANIM_DELETE].ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    m_PaperLayout.Animate();
    m_PaperLayout.UnbindAnimation(&m_PaperAnims[PAPER_ANIM_DELETE],
                                  m_PaperLayout.FindGroup(g_BoardPaperAnimGroups[PAPER_ANIM_DELETE]), false);
    m_ScrollBar.Scroll(m_Current);
    if (m_IsArrowScroll) {
        // the arrow is still held: the next message
        const s32 arrow = m_ScrollBar.GetHeldArrow();
        if (arrow == 0) {
            if (m_Current > 0) {
                m_Current--;
                m_ScrollDir = PAPER_ANIM_SCROLL_RIGHT;
                ShowMessage(GetBoard()->GetMessage(m_Current), true);
                m_ScrollBar.PlayUpSound(true);
                Change(&BsMenuBulletinBoard::State_Scroll);
            }
        } else if (arrow == 1) {
            if (m_Current < m_MessageNum - 1) {
                m_ScrollDir = PAPER_ANIM_SCROLL_LEFT;
                m_Current++;
                ShowMessage(GetBoard()->GetMessage(m_Current), true);
                m_ScrollBar.PlayDownSound(true);
                Change(&BsMenuBulletinBoard::State_Scroll);
            }
        }
        return;
    }
    m_LastScrollDir = m_ScrollDir;
    UpdateShownMessage();
    Change(&BsMenuBulletinBoard::State_Wait);
}

// 0x002EF658 (name from the state table)
void BsMenuBulletinBoard::Trans_Delete()
{
    m_PaperLayout.BindAnimation(&m_PaperAnims[PAPER_ANIM_DELETE],
                                m_PaperLayout.FindGroup(g_BoardPaperAnimGroups[PAPER_ANIM_DELETE]), false);
    m_PaperAnims[PAPER_ANIM_DELETE].ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    m_IsPaperMoving = 1;
}

// 0x002EF6B0 (name from the state table)
void BsMenuBulletinBoard::Trans_Scroll()
{
    if (m_IsAfterAnim == 1) {
        ssys::ma::lyt::Animation& after = m_PaperAnims[PAPER_ANIM_AFTER_RIGHT + m_LastScrollDir];
        after.SetLastFrame();
        m_PaperLayout.Animate();
        m_PaperLayout.UnbindAnimation(
            &after, m_PaperLayout.FindGroup(g_BoardPaperAnimGroups[PAPER_ANIM_AFTER_RIGHT + m_LastScrollDir]), false);
        m_IsAfterAnim = 0;
    }
    m_PaperLayout.BindAnimation(&m_PaperAnims[m_ScrollDir],
                                m_PaperLayout.FindGroup(g_BoardPaperAnimGroups[m_ScrollDir]), false);
    m_PaperAnims[m_ScrollDir].ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
}

// 0x002EF784 (name is ours)
void BsMenuBulletinBoard::UpdateShownMessage()
{
    if (PlayerIsOwnSaveValid() && m_LastShown >= 0 && m_LastShown != m_Current) {
        GetBoard()->GetMessage(m_LastShown)->Func118788(m_SaveNo);
    }
    m_IsPaperMoving = 0;
    m_IsAfterAnim = 1;
    m_LastShown = m_Current;
    ssys::ma::lyt::Animation& after = m_PaperAnims[PAPER_ANIM_AFTER_RIGHT + m_LastScrollDir];
    m_PaperLayout.BindAnimation(
        &after, m_PaperLayout.FindGroup(g_BoardPaperAnimGroups[PAPER_ANIM_AFTER_RIGHT + m_LastScrollDir]), false);
    after.ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
}

// 0x002EF848 (name is ours)
void BsMenuBulletinBoard::ShowMessage(SvBulletinBoardMessage* message, bool isSecond)
{
    if (message == NULL) {
        return;
    }
    bool isNew;
    if (isSecond) {
        m_Message1.Format(message, m_TextBoxes1, m_Current + 1, m_MessageNum, false);
        for (s32 i = 0; i < TEXT_BOX_NUM; i++) {
            m_pTexts1[i]->SetText(m_Message1.GetLine(s_LineOrder[i]));
            m_pTexts1[i]->CommitText();
        }
        isNew = PlayerIsOwnSaveValid() && !GetBoard()->GetMessage(m_Current)->Func11B554(m_SaveNo);
        SetFlagVisible(m_PaperLayout.FindPane("P_mrk_new_01"), isNew);
    } else {
        m_Message0.Format(message, m_TextBoxes0, m_Current + 1, m_MessageNum, false);
        for (s32 i = 0; i < TEXT_BOX_NUM; i++) {
            m_pTexts0[i]->SetText(m_Message0.GetLine(s_LineOrder[i]));
            m_pTexts0[i]->CommitText();
        }
        isNew = PlayerIsOwnSaveValid() && !GetBoard()->GetMessage(m_Current)->Func11B554(m_SaveNo);
        SetFlagVisible(m_PaperLayout.FindPane("P_mrk_new_00"), isNew);
    }
    const u8 position = message->Func11B582() ? 1 : 0;
    nw::lyt::TextBox** textBoxes = isSecond ? m_TextBoxes1 : m_TextBoxes0;
    for (s32 i = 0; i < lyt::TextAreaBoard::LINE_NUM; i++) {
        textBoxes[i]->SetTextPositionH(position);
    }
}

// 0x002EFB18 (name from the state table)
void BsMenuBulletinBoard::State_WindowIn()
{
    nw::lyt::Pane* board = m_TopLayout.FindPane("N_board_B");
    nw::lyt::Pane* all = m_PaperLayout.FindPane("N_All");
    if (m_TopInAnim.IsDone() && m_BottomInAnim.IsDone()) {
        BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE | BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        all->SetTranslate(board->m_Translate);
        m_ScrollBar.SetFrozen(false);
        m_IsReady = 1;
        Change(&BsMenuBulletinBoard::State_Wait);
        return;
    }
    m_TopInAnim.IncreaseFrame();
    m_BottomInAnim.IncreaseFrame();
    m_TopLayout.Animate();
    if (m_MessageNum > 0) {
        // the papers follow the board
        all->SetTranslate(board->m_Translate);
    }
}

// 0x002EFC34 (name from the state table)
void BsMenuBulletinBoard::Trans_WindowIn()
{
    m_TopLayout.BindAnimation(&m_TopInAnim, m_TopLayout.FindGroup("G_board"), false);
    m_BottomLayout.BindAnimation(&m_BottomInAnim, m_BottomLayout.FindGroup("G_inOut"), false);
    m_TopInAnim.SetFrame(0.0f);
    m_BottomInAnim.SetFrame(0.0f);
    if (m_MessageNum > 0) {
        nw::lyt::Pane* board = m_TopLayout.FindPane("N_board_B");
        m_PaperLayout.FindPane("N_All")->SetTranslate(board->m_Translate);
    }
    m_Button.StartIn();
    m_Button.SetFlags(ButtonActionControl::DISABLED);
    m_ScrollBar.SetFrozen(true);
    SoundMgr::PlaySound(SE_SYS_BBS_OPEN, 0.0f);
}

// 0x002EFD6C (name is ours)
void BsMenuBulletinBoard::OnScroll(void* container)
{
    BsMenuBulletinBoard* self = static_cast<BsMenuBulletinBoard*>(container);
    if (self->m_IsPaperMoving == 1) {
        return;
    }
    if (!(self->m_ScrollBar.m_pAll->m_Flag & nw::lyt::Pane::FLAG_VISIBLE)) {
        return;
    }
    const s32 scroll = self->m_ScrollBar.m_Scroll;
    const f32 move = self->m_ScrollBar.m_ThumbMove;
    self->m_Current = scroll;
    self->ShowMessage(GetBoard()->GetMessage(self->m_Current), false);
    if (scroll + 1 < SvBulletinBoard::MESSAGE_NUM) {
        self->m_Current = scroll + 1;
        self->ShowMessage(GetBoard()->GetMessage(self->m_Current), true);
        self->m_Current = scroll;
    }
    self->m_ScrollDir = move < 0.0f ? PAPER_ANIM_SCROLL_LEFT : PAPER_ANIM_SCROLL_RIGHT;
}

// 0x002EFE2C (name from the state table)
void BsMenuBulletinBoard::State_WindowOut()
{
    nw::lyt::Pane* board = m_TopLayout.FindPane("N_board_B");
    nw::lyt::Pane* all = m_PaperLayout.FindPane("N_All");
    if (m_TopOutAnim.IsDone() && m_BottomOutAnim.IsDone()) {
        all->SetTranslate(board->m_Translate);
        StopSelf();
        BsMenuMgr::s_pInstance->m_BoardMessage = 0;
        BsMenuTab::s_Flags &= ~(BsMenuTab::MENU_IN_DONE | BsMenuTab::DO_NOT_UPDATE_BUTTONS);
        Change(&BsMenuBulletinBoard::State_Idle);
        return;
    }
    m_TopOutAnim.IncreaseFrame();
    m_BottomOutAnim.IncreaseFrame();
    m_TopLayout.Animate();
    if (m_MessageNum > 0) {
        all->SetTranslate(board->m_Translate);
    }
}

// 0x002EFF40 (name from the state table)
void BsMenuBulletinBoard::Trans_WindowOut()
{
    m_TopLayout.BindAnimation(&m_TopOutAnim, m_TopLayout.FindGroup("G_board"), false);
    m_BottomLayout.BindAnimation(&m_BottomOutAnim, m_BottomLayout.FindGroup("G_inOut"), false);
    m_TopOutAnim.SetFrame(0.0f);
    m_BottomOutAnim.SetFrame(0.0f);
    if (m_MessageNum > 0) {
        nw::lyt::Pane* board = m_TopLayout.FindPane("N_board_B");
        m_PaperLayout.FindPane("N_All")->SetTranslate(board->m_Translate);
    }
    m_Button.SetButtonDisabled(0, true);
    m_Control.SetFlags(ButtonActionControl::DISABLED);
    m_ScrollBar.SetFrozen(true);
    m_Current = m_MessageNum;
    if (PlayerIsOwnSaveValid() && m_LastShown >= 0 && m_LastShown != m_Current) {
        GetBoard()->GetMessage(m_LastShown)->Func118788(m_SaveNo);
    }
}

// 0x002F00B4 (name from the state table)
void BsMenuBulletinBoard::State_Wait()
{
    if (m_Button.IsSelectOkDone() || m_Button.IsSelectOkOngoing()) {
        return;
    }
    if (!m_Control.IsSelectOkDone() && !m_Control.IsSelectOkOngoing() && m_ScrollBar.IsArrowHeld()) {
        const s32 arrow = m_ScrollBar.GetHeldArrow();
        if (arrow == 0) {
            if (m_Current > 0) {
                m_LastShown = m_Current;
                m_ScrollDir = PAPER_ANIM_SCROLL_RIGHT;
                m_IsArrowScroll = 1;
                m_Current--;
                m_IsPaperMoving = 1;
                ShowMessage(GetBoard()->GetMessage(m_Current), true);
                m_ScrollBar.PlayUpSound(false);
                Change(&BsMenuBulletinBoard::State_Scroll);
            }
        } else if (arrow == 1) {
            if (m_Current < m_MessageNum - 1) {
                m_LastShown = m_Current;
                m_ScrollDir = PAPER_ANIM_SCROLL_LEFT;
                m_IsArrowScroll = 1;
                m_Current++;
                m_IsPaperMoving = 1;
                ShowMessage(GetBoard()->GetMessage(m_Current), true);
                m_ScrollBar.PlayDownSound(false);
                Change(&BsMenuBulletinBoard::State_Scroll);
            }
        }
        return;
    }
    if (!m_Control.IsSelectOkDone()) {
        return;
    }
    const s32 index = m_Control.GetPressedIndex();
    BsHandCursor* handCursor = BsMenuMgr::Get()->m_pBsHandCursor;
    handCursor->m_IsLocked = true;
    handCursor->Disable();
    if (static_cast<u32>(index) >= BUTTON_NUM) {
        return;
    }
    if (index != 0) {
        // write
        BsMenuMgr::s_IsBoardWriteChosen = 1;
        Change(&BsMenuBulletinBoard::State_WindowOut);
    } else {
        // erase
        Change(&BsMenuBulletinBoard::State_DeleteDialogIn);
    }
}

// 0x002F02B4 (name from the state table)
void BsMenuBulletinBoard::Trans_Wait()
{
    m_Control.ButtonActionControl::Reset();
    m_Control.UnselectActive();
    m_Control.SetFlags(ButtonActionControl::DISABLED, false);
    m_Button.ButtonActionControl::Reset();
    m_Button.SetFlags(ButtonActionControl::DISABLED, false);
    BsMenuMgr::Get()->m_pBsHandCursor->m_IsLocked = false;
}

// 0x002F0310 (name from the state table)
void BsMenuBulletinBoard::State_DeleteDialogIn()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        Change(&BsMenuBulletinBoard::State_DeleteDialogWait);
    }
}

// 0x002F033C (name from the state table)
void BsMenuBulletinBoard::Trans_DeleteDialogIn()
{
    g_CommonDialogArg.kind = ComDialogA::KIND_TWO_BUTTONS;
    g_CommonDialogArg.pFile = "SYS_2D_UI";
    g_CommonDialogArg.labels[3] = SYS_2D_UI_SHOWCASE_ERASE_YES;
    g_CommonDialogArg.labels[0] = SYS_2D_UI_BOARD_ERASE_CONFIRM;
    g_CommonDialogArg.labels[1] = SYS_2D_UI_SHOWCASE_ERASE_NO;
    g_CommonDialogArg.isCentered = true;
    g_CommonDialogArg.isLast = true;
    g_CommonDialogArg.isIconShown = false;
    g_CommonDialogArg.okSe = SE_SYS_ERASE_L;
    g_CommonDialogArg.wordKind = CommonDialogArg::WORD_KIND_NONE;
    BsMenuMgr::Func6D406C(true);
    m_Control.SetFlags(ButtonActionControl::DISABLED);
    m_Button.SetFlags(ButtonActionControl::DISABLED);
}

// 0x002F03D8 (name is ours)
// (the original calls it; if the compiler may inline it, its string goes from the code to the data)
__declspec(noinline) void BsMenuBulletinBoard::Refresh()
{
    const s32 count = lyt::Func118B88(GetBoard()->bBoardMessages);
    m_MessageNum = count;
    m_Current = count - 1;
    m_LastShown = count - 1;
    if (count > 0) {
        ShowMessage(reinterpret_cast<SvBulletinBoardMessage*>(BsMenuMgr::s_pInstance->m_BoardMessage), false);
    } else {
        ShowMessage(NULL, false);
    }
    m_BottomLayout.BindAnimation(&m_ButtonNgAnim, m_BottomLayout.FindGroup(g_BoardButtonGroupNames[0]), false);
    f32 frame = 1.0f;
    if (!PlayerIsOwnSaveValid() || m_MessageNum <= 0) {
        // nothing to erase
        frame = 0.0f;
        m_Nodes[0].m_IsActive = false;
    }
    m_ButtonNgAnim.SetFrame(frame);
    m_BottomLayout.Animate();
    m_BottomLayout.UnbindAnimation(&m_ButtonNgAnim, m_BottomLayout.FindGroup(g_BoardButtonGroupNames[0]), false);
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        // no writing in a dream
        m_BottomLayout.BindAnimation(&m_ButtonNgAnim, m_BottomLayout.FindGroup("G_WRbtn"), false);
        m_ButtonNgAnim.SetFrame(0.0f);
        m_BottomLayout.Animate();
        m_BottomLayout.UnbindAnimation(&m_ButtonNgAnim, m_BottomLayout.FindGroup("G_WRbtn"), false);
        m_Nodes[1].m_IsActive = false;
    }
}

// 0x002F0584 (name from the state table)
void BsMenuBulletinBoard::State_DeleteDialogWait()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        return;
    }
    if (BsMenuMgr::s_Result) {
        BsMenuMgr::Get()->m_HandMode = 0;
        Change(&BsMenuBulletinBoard::State_Delete);
    } else {
        Change(&BsMenuBulletinBoard::State_Wait);
    }
}

// 0x002F05E8 (name from the state table)
void BsMenuBulletinBoard::Trans_DeleteDialogWait()
{
    // empty (in the original too)
}

// 0x002F05EC slot 0x30 (name after libgarden)
oml::framework::Result BsMenuBulletinBoard::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_TopLayout, false);
    if (m_MessageNum > 0) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_PaperLayout, false);
    }
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_BottomLayout, true);
    return oml::framework::RESULT_SUCCESS;
}

// 0x002F0644 slot 0x0C (name after libgarden)
oml::framework::Result BsMenuBulletinBoard::Initialize()
{
    if (!(BsMenuTab::s_Flags & BsMenuTab::FLAG_MAP_4)) {
        return oml::framework::RESULT_RETRY;
    }
    if (!m_Reader.ReadArc("Layout/Board/board.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    m_TopLayout.SetArcResAccReader(&m_Reader);
    m_BottomLayout.SetArcResAccReader(&m_Reader);
    m_PaperLayout.SetArcResAccReader(&m_Reader);
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                   fonts->GetFont(font::GARDEN_MSG_16));
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_RUBY)->getCString(),
                                                   fonts->GetFont(font::GARDEN_RUBY));
    m_TopLayout.Build("board_base_T.bclyt", NULL, BASE_CMD_CACHE_SIZE);
    m_BottomLayout.Build("board_base_B.bclyt", NULL, BASE_CMD_CACHE_SIZE);
    m_PaperLayout.Build("board_paper.bclyt", NULL, PAPER_CMD_CACHE_SIZE);
    m_TopInAnim.Initialize("board_base_T_in.bclan", &m_Reader);
    m_TopOutAnim.Initialize("board_base_T_out.bclan", &m_Reader);
    m_BottomInAnim.Initialize("board_base_B_in.bclan", &m_Reader);
    m_BottomOutAnim.Initialize("board_base_B_out.bclan", &m_Reader);
    m_ButtonNgAnim.Initialize("board_base_B_ng.bclan", &m_Reader);
    for (s32 i = 0; i < PAPER_ANIM_NUM; i++) {
        m_PaperAnims[i].Initialize(g_BoardPaperAnimNames[i], &m_Reader);
    }
    m_TopLayout.BindAnimation(&m_TopInAnim, m_TopLayout.FindGroup("G_board"), false);
    m_TopInAnim.SetFrame(0.0f);
    m_TopLayout.Animate();
    m_TopLayout.UnbindAnimation(&m_TopInAnim, m_TopLayout.FindGroup("G_board"), false);
    m_PaperLayout.FindPane("N_All")->SetTranslate(m_TopLayout.FindPane("N_board_B")->m_Translate);
    m_PaperLayout.BindAnimation(&m_PaperAnims[0], m_PaperLayout.FindGroup(g_BoardPaperAnimGroups[0]), false);
    m_PaperAnims[0].ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    m_PaperLayout.Animate();
    m_PaperLayout.UnbindAnimation(&m_PaperAnims[0], m_PaperLayout.FindGroup(g_BoardPaperAnimGroups[0]), false);
    ResetPapers();
    m_TopLayout.SetLayer(PAPER_LAYER);
    m_BottomLayout.SetLayer(BOTTOM_LAYER);
    m_PaperLayout.SetLayer(PAPER_LAYER);
    m_Button.Initialize();
    m_Button.m_pLayout = &m_BottomLayout;
    m_Button.SetText(SYS_2D_UI_BUTTON_CLOSE, "SYS_2D_UI");
    m_Button.SetDecide(false);
    m_Button.SetPane(m_BottomLayout.FindPane("N_setPos"));
    m_Button.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR |
                        ButtonActionControl::ENABLE_NODE_SHORTCUT;
    const ButtonActionControl::Description description = {
        &m_Reader, &m_BottomLayout, NULL, "board_base_B_touch.bclan", "board_base_B_select.bclan",
        "board_base_B_touch_ok.bclan", "board_base_B_select_ok.bclan", BUTTON_CURSOR_TIMER, NULL};
    m_Control.Initialize(description, NULL);
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        ButtonActionNode::Info info;
        info.pane = m_BottomLayout.FindPane(g_BoardButtonNames[i]);
        info.group = m_BottomLayout.FindGroup(g_BoardButtonGroupNames[i]);
        info.pos = nn::math::VEC2(0.0f, 0.0f);
        info.input = 0;
        info.index = i;
        info.cursorCallback = NULL;
        ButtonActionNode& node = m_Nodes[i];
        node.Initialize(info);
        node.m_Se = SE_SYS_BTN_ACTIVE;
        node.m_SoundEnabled = true;
        node.m_SoundMode = true;
        node.m_SeOk = SE_SYS_DECIDE;
        node.m_OkSoundEnabled = true;
        m_Control.AddNode(&node, true);
    }
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
    m_SaveNo = SvGetPlayerSaveNo();
    SetupTexts();
    m_TopLayout.Animate();
    m_PaperLayout.Animate();
    SetupScroll();
    m_IsArrowScroll = 0;
    m_IsPaperMoving = 0;
    BsHandCursor* handCursor = BsMenuMgr::Get()->m_pBsHandCursor;
    handCursor->m_IsLocked = true;
    handCursor->Disable();
    Start("BsMenuBulletinBoard", s_StateInfos, 8);
    return oml::framework::RESULT_SUCCESS;
}

// 0x002F1188 slot 0x18 (name after libgarden)
oml::framework::Result BsMenuBulletinBoard::Finalize()
{
    m_Reader.Clear();
    m_Button.Finalize();
    m_TopLayout.UnbindAllAnimation();
    m_PaperLayout.UnbindAllAnimation();
    m_BottomLayout.UnbindAllAnimation();
    for (s32 i = 0; i < TEXT_BOX_NUM; i++) {
        m_pTexts0[i]->Clear();
        m_pTexts1[i]->Clear();
    }
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        m_pTitles[i]->Clear();
    }
    m_ScrollBar.Finalize();
    BsMenuMgr::s_IsBoardClosed = 1;
    BsMenuMgr::Get()->m_pBsHandCursor->m_IsLocked = false;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002F123C (name is ours)
void BsMenuBulletinBoard::SetupTexts()
{
    for (s32 i = 0; i < TEXT_BOX_NUM; i++) {
        nw::lyt::TextBox* textBox = m_PaperLayout.FindTextBox(g_BoardTextBoxNames[i]);
        m_TextBoxes0[i] = textBox;
        m_pTexts0[i]->SetTextBoxes(textBox, NULL);
        m_pTexts0[i]->m_Main.m_IsEndAtLineFeed = 1;
        textBox = m_PaperLayout.FindTextBox(g_BoardTextBoxNames[TEXT_BOX_NUM + i]);
        m_TextBoxes1[i] = textBox;
        m_pTexts1[i]->SetTextBoxes(textBox, NULL);
        m_pTexts1[i]->m_Main.m_IsEndAtLineFeed = 1;
    }
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        nw::lyt::TextBox* textBox = m_BottomLayout.FindTextBox(g_BoardTitleNames[i]);
        m_TitleBoxes[i] = textBox;
        m_pTitles[i]->SetTextBoxes(textBox, NULL);
        m_pTitles[i]->m_Main.m_IsEndAtLineFeed = 1;
        script::WordFix<32> text;
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", s_TitleLabels[i], 0);
        script::UiMgr::s_pInstance->End(NULL);
        m_pTitles[i]->SetText(&text);
        m_pTitles[i]->CommitText();
    }
    Refresh();
    BsMenuTab::s_Flags &= ~BsMenuTab::MENU_IN_DONE;
}

// 0x002F1450 (name after the RTTI)
BsMenuBulletinBoard::BsMenuBulletinBoard()
    : m_ScrollBar(this), m_IsArrowScroll(0), m_IsPaperMoving(0), m_IsAfterAnim(0), m_IsThumbScroll(0), m_WasDragging(0),
      m_IsReady(0), m_MessageNum(0), m_Current(0), m_LastShown(0), m_ScrollDir(2), m_LastScrollDir(2), m_SaveNo(0)
{
    for (s32 i = 0; i < TEXT_BOX_NUM; i++) {
        m_pTexts0[i] = new (std::nothrow) script::RenderGarden(s_TextLengths[i]);
        m_pTexts1[i] = new (std::nothrow) script::RenderGarden(s_TextLengths[i]);
    }
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        m_pTitles[i] = new (std::nothrow) script::RenderGarden(TITLE_LENGTH);
    }
}

// 0x002F1680 (name after the RTTI)
// 0x002F1668 (deleting dtor)
// 0x002F1678 (thunk)
// 0x007779E0 (deleting thunk)
BsMenuBulletinBoard::~BsMenuBulletinBoard()
{
    for (s32 i = 0; i < TEXT_BOX_NUM; i++) {
        if (m_pTexts0[i] != NULL) {
            delete m_pTexts0[i];
        }
        m_pTexts0[i] = NULL;
        if (m_pTexts1[i] != NULL) {
            delete m_pTexts1[i];
        }
        m_pTexts1[i] = NULL;
    }
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        if (m_pTitles[i] != NULL) {
            delete m_pTitles[i];
        }
        m_pTitles[i] = NULL;
    }
}
