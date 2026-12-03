#include "Bs/dBsMenuPassport.h"

#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsMenuInputComment.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "netgame/netgame_Api.h"
#include "Other/dComDialogA.h"
#include "Other/dController.h"
#include "Other/dPassportProfile.h"
#include "script/dSys2DDialogTextLabel.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordFix.h"
#include "script/dWordPtrSv.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"

namespace {
// the frame of the passport position for the menu
const f32 PASSPORT_POSITION = 2.0f;
// the size of the command cache of the tabs
const u32 CHANGE_WINDOW_CMD_CACHE_SIZE = 0x1000;

// (inline) the tab looks chosen and takes no input
DECOMP_ALWAYS_INLINE void ShowChosen(ButtonActionNode& node)
{
    node.m_IsPressed = true;
    node.Animate(node.m_TouchOk, true);
    node.Animate(node.m_SelectOk, node.m_IsPressed);
    node.m_IsActive = false;
}

// (inline) a common dialog of SYS_2D_UI with one button
DECOMP_ALWAYS_INLINE void SetUiDialog(s32 label, s32 button)
{
    g_CommonDialogArg.kind = ComDialogA::KIND_ONE_BUTTON;
    g_CommonDialogArg.labels[0] = label;
    g_CommonDialogArg.pFile = "SYS_2D_UI";
    g_CommonDialogArg.labels[3] = button;
    g_CommonDialogArg.isCentered = true;
    g_CommonDialogArg.isLast = true;
    g_CommonDialogArg.isIconShown = false;
}

// (inline) a dialog text
DECOMP_ALWAYS_INLINE void SetDialogText(s32 index)
{
    BsMenuMgr::Func6D32D0();
    DialogTextRequest request;
    request.Clear();
    request.index = index;
    g_DialogTextRequest = request;
}
} // namespace

// 0x0095100C
const char* BsMenuPassport::s_pChangeWindowName = "pset_base_00";
// 0x00951010
BsMenuPassport* BsMenuPassport::s_pInstance;

// 0x00853664
const BsMenuPassport::Info BsMenuPassport::s_StateInfos[11] = {
    {"In", &BsMenuPassport::Trans_In, &BsMenuPassport::State_In},
    {"Neutral", &BsMenuPassport::Trans_Neutral, &BsMenuPassport::State_Neutral},
    {"Out", &BsMenuPassport::Trans_Out, &BsMenuPassport::State_Out},
    {"ChangeWindowDelete", &BsMenuPassport::Trans_ChangeWindowDelete, &BsMenuPassport::State_ChangeWindowDelete},
    {"ChangeWindowCreate", &BsMenuPassport::Trans_ChangeWindowCreate, &BsMenuPassport::State_ChangeWindowCreate},
    {"CommentIn", &BsMenuPassport::Trans_CommentIn, &BsMenuPassport::State_CommentIn},
    {"Comment", &BsMenuPassport::Trans_Comment, &BsMenuPassport::State_Comment},
    {"DialogIn", &BsMenuPassport::Trans_DialogIn, &BsMenuPassport::State_DialogIn},
    {"Dialog", &BsMenuPassport::Trans_Dialog, &BsMenuPassport::State_Dialog},
    {"PlusDialog", &BsMenuPassport::Trans_PlusDialog, &BsMenuPassport::State_PlusDialog},
    {"Idle", &BsMenuPassport::Trans_Idle, &BsMenuPassport::State_Idle},
};

// 0x007EEB14
template oml::framework::Process* oml::framework::Process::Create<BsMenuPassport>();

// 0x0025B8C0 (name is ours)
void BsMenuPassport::OpenTpcPage2()
{
    SetUiDialog(SYS_2D_UI_TPC_EXPLAIN_2, SYS_2D_UI_BUTTON_NEXT);
    m_pNextDialog = &BsMenuPassport::OpenTpcPage3;
    Change(&BsMenuPassport::State_DialogIn);
}

// 0x0025B938 (name is ours)
void BsMenuPassport::OpenTpcPage3()
{
    SetUiDialog(SYS_2D_UI_TPC_EXPLAIN_3, SYS_2D_UI_BUTTON_OK);
    g_CommonDialogArg.okSe = SE_SYS_DECIDE_L;
    m_pNextDialog = NULL;
    Change(&BsMenuPassport::State_DialogIn);
    m_IsTpcExplained = true;
}

// 0x0025B9C4 Idle
void BsMenuPassport::State_Idle()
{
    // empty (in the original too)
}

// 0x0025B9C8 Idle
void BsMenuPassport::Trans_Idle()
{
    // empty (in the original too)
}

// 0x0025B9CC (name is ours)
bool BsMenuPassport::SetupPassport()
{
    if (!m_Passport.ReadArchive()) {
        return false;
    }
    static_cast<SoPaCaWindowBase&>(m_Passport).Setup();
    SetPassportProfile(m_Passport, SvGetCurrentPlayer(), PASSPORT_POSITION);
    script::WordFix<33> comment;
    const script::WordPtrSv text(SvGetCurrentPlayer()->tpcText, 33);
    static_cast<script::IWord&>(comment).Copy(text);
    m_Passport.SetComment(&comment, true);
    return true;
}

// 0x0025BBCC Dialog
void BsMenuPassport::State_Dialog()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        return;
    }
    if (m_IsTpcExplained == true) {
        m_IsTpcExplained = false;
        SvPlayer* player = SvGetCurrentPlayer();
        BsMenuMgr* mgr = BsMenuMgr::Get();
        if (player != NULL && !BsMenuMgr::Func6D520C() && !mgr->m_IsCancel) {
            player->playerFlags.tpcExplained = true;
        }
    }
    if (m_pNextDialog != NULL) {
        (this->*m_pNextDialog)();
        return;
    }
    Change(&BsMenuPassport::State_Neutral);
}

// 0x0025BCA0 Dialog
void BsMenuPassport::Trans_Dialog()
{
    // empty (in the original too)
}

// 0x0025BCA4 Neutral
void BsMenuPassport::State_Neutral()
{
    if (BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) {
        Change(&BsMenuPassport::State_Out);
        return;
    }
    UpdateTabs();
    if (!m_Passport.m_Comment.m_Control.IsSelectOkDone()) {
        return;
    }
    m_Passport.ResetCommentControl();
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        SetUiDialog(SYS_2D_UI_TPC_COMMENT_NG_DREAM, SYS_2D_UI_BUTTON_OK);
        g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
        Change(&BsMenuPassport::State_DialogIn);
        return;
    }
    if (!netgame::IsMultiplePlayer() && netgame::GetNetgameType() != netgame::TYPE_RANDOM_MATCH) {
        Change(&BsMenuPassport::State_CommentIn);
        return;
    }
    SetUiDialog(SYS_2D_UI_TPC_COMMENT_NG_ONLINE, SYS_2D_UI_BUTTON_OK);
    g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
    Change(&BsMenuPassport::State_DialogIn);
}

// 0x0025BDE4 Neutral
void BsMenuPassport::Trans_Neutral()
{
    m_ChangeWindow.m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
    if (m_pWindow != NULL) {
        m_pWindow->m_IsDecided = false;
        m_pWindow->m_IsLocked = false;
    }
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::DO_NOT_UPDATE_BUTTONS) | BsMenuTab::MENU_IN_DONE;
}

// 0x0025BE2C DialogIn
void BsMenuPassport::State_DialogIn()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        Change(&BsMenuPassport::State_Dialog);
    }
}

// 0x0025BE58 In
void BsMenuPassport::State_In()
{
    bool isDone = m_ChangeWindow.UpdateAnimation();
    if (m_pWindow != NULL) {
        isDone &= m_pWindow->IsInDone();
    }
    if (!isDone) {
        return;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        Change(&BsMenuPassport::State_Neutral);
        return;
    }
    SvPlayerFlags* flags = &player->playerFlags;
    const SvPlayer* current = SvGetCurrentPlayer();
    if (current == NULL || !current->playerFlags.unk_0x2B_5) {
        // the TPC is explained once (three pages)
        if (!flags->tpcExplained) {
            SetUiDialog(SYS_2D_UI_TPC_EXPLAIN_1, SYS_2D_UI_BUTTON_NEXT);
            m_pNextDialog = &BsMenuPassport::OpenTpcPage2;
            Change(&BsMenuPassport::State_DialogIn);
            return;
        }
    } else if (flags->unk_0x2B_5 && !flags->tpcInitiativesExplained) {
        // the TPC with the initiatives is explained once
        BsMenuMgr::Func6D32D0();
        DialogTextRequest request;
        request.Clear();
        request.index = SYS_2D_DIALOG_TEXT_TPC;
        const SvPlayer* explained = SvGetCurrentPlayer();
        if (explained != NULL && explained->playerFlags.tpcExplained) {
            request.index = SYS_2D_DIALOG_TEXT_TPC_UPDATED;
        }
        g_DialogTextRequest = request;
        Change(&BsMenuPassport::State_PlusDialog);
        return;
    }
    if (g_Unknown951014 == WINDOW_LIFE_SUPPORT && !flags->tpcExplained && !flags->initiativesExplained) {
        SetDialogText(SYS_2D_DIALOG_TEXT_INITIATIVES);
        m_IsInitiativesDialog = true;
        Change(&BsMenuPassport::State_PlusDialog);
        return;
    }
    Change(&BsMenuPassport::State_Neutral);
}

// 0x0025C054 DialogIn
void BsMenuPassport::Trans_DialogIn()
{
    BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    BsMenuMgr::Func6D406C(true);
}

// 0x0025C070 In
void BsMenuPassport::Trans_In()
{
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::MENU_IN_DONE) | BsMenuTab::MENU_IN;
    m_ChangeWindow.StartAnimation(InOutWindow::ANIM_IN);
    if (m_pWindow != NULL) {
        m_pWindow->StartIn();
    }
    m_ChangeWindow.m_Control.m_Flags |= ButtonActionControl::DISABLED;
    BsMenuMgr::s_Unknown950D2B = 0;
}

// 0x0025C0DC Out
void BsMenuPassport::State_Out()
{
    bool isDone = m_ChangeWindow.UpdateAnimation();
    if (m_pWindow != NULL) {
        isDone &= m_pWindow->IsOutDone();
    }
    if (!isDone) {
        return;
    }
    BsMenuTab::s_Flags &= ~(BsMenuTab::MENU_IN | BsMenuTab::MENU_IN_DONE);
    BsMenuMgr::s_Unknown950D2B = 1;
    Change(&BsMenuPassport::State_Idle);
    StopSelf();
    const SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL || !player->playerFlags.unk_0x2B_5) {
        g_Unknown951014 = WINDOW_LIFE_SUPPORT;
    }
}

// 0x0025C19C Out
void BsMenuPassport::Trans_Out()
{
    BsMenuTab::s_Flags &= ~BsMenuTab::MENU_OUT;
    if (m_pWindow != NULL) {
        m_pWindow->StartOut();
    }
    m_ChangeWindow.StartAnimation(InOutWindow::ANIM_OUT);
    m_ChangeWindow.m_Control.m_Flags |= ButtonActionControl::DISABLED;
}

// 0x0025C1F4 PlusDialog
void BsMenuPassport::State_PlusDialog()
{
    if (BsCommonDialog::GetInstance() != NULL || BsMenuMgr::s_Result == BsMenuMgr::RESULT_NONE) {
        return;
    }
    BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE;
    Change(&BsMenuPassport::State_Neutral);
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        BsMenuMgr* mgr = BsMenuMgr::Get();
        if (!BsMenuMgr::Func6D520C() && !mgr->m_IsCancel) {
            SvPlayerFlags* flags = &player->playerFlags;
            flags->tpcInitiativesExplained = true;
            if (m_IsIntroDialog) {
                flags->initiativeIntroExplained = true;
            } else if (m_IsStampDialog) {
                flags->stampExplained = true;
            } else if (m_IsKickoffDialog) {
                flags->couponKickoffExplained = true;
            } else if (m_IsInitiativesDialog) {
                flags->initiativesExplained = true;
            }
        }
    }
    m_IsIntroDialog = false;
    m_IsStampDialog = false;
    m_IsKickoffDialog = false;
    m_IsInitiativesDialog = false;
}

// 0x0025C30C PlusDialog
void BsMenuPassport::Trans_PlusDialog()
{
    BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    BsMenuMgr::OpenCommonDialogForResult(true);
}

// 0x0025C328 (name is ours)
bool BsMenuPassport::SetupWindow()
{
    SoPaCaWindowBase* window = NULL;
    switch (g_Unknown951014) {
    case WINDOW_LIFE_SUPPORT:
        window = &m_LifeSupport;
        if (!window->Setup()) {
            return false;
        }
        break;
    case WINDOW_CENSUS:
        window = &m_Census;
        if (!window->Setup()) {
            return false;
        }
        break;
    case WINDOW_PASSPORT:
        if (!SetupPassport()) {
            return false;
        }
        window = &m_Passport;
        break;
    }
    m_pWindow = window;
    const u32 index = g_Unknown951014;
    if (static_cast<u32>(m_ChangeWindow.GetButtonNum()) > index) {
        ShowChosen(m_ChangeWindow.m_Buttons[index]);
        m_ChangeWindow.m_Layout.Animate();
    }
    return true;
}

// 0x0025C450 (name is ours)
void BsMenuPassport::UpdateTabs()
{
    if (!m_ChangeWindow.m_IsShown) {
        return;
    }
    ButtonActionControl* tabs = &BsMenuMgr::s_pInstance->m_pBsMenuTab->m_ButtonControl1;
    if (tabs->IsSelectOkDone() || tabs->IsSelectOkOngoing()) {
        return;
    }
    if (m_pWindow != NULL && m_pWindow->m_IsDecided) {
        return;
    }
    ButtonActionControl* control = &m_ChangeWindow.m_Control;
    control->ButtonActionControl::Update();
    if (control->m_pCurrent != NULL) {
        m_ChangeWindow.m_Layout.Animate();
    }
    s32 index;
    if (control->IsSelectOkDone()) {
        index = control->GetPressedIndex();
    } else {
        if (control->IsSelectOkDone() || control->IsSelectOkOngoing()) {
            if (m_pWindow != NULL) {
                m_pWindow->m_IsLocked = true;
            }
            BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
            return;
        }
        if (Controller::IsHold(Controller::TOUCH)) {
            return;
        }
        index = g_Unknown951014;
        if (BsMenuMgr::Get()->IsPressed(BsMenuMgr::INPUT_DPAD_RIGHT)) {
            index++;
        }
        if (BsMenuMgr::Get()->IsPressed(BsMenuMgr::INPUT_DPAD_LEFT)) {
            index--;
        }
        if (g_Unknown951014 == index) {
            return;
        }
        if (m_ChangeWindow.m_CanUseCensus) {
            if (index > WINDOW_PASSPORT) {
                index = WINDOW_LIFE_SUPPORT;
            } else if (index < WINDOW_LIFE_SUPPORT) {
                index = WINDOW_PASSPORT;
            }
        } else {
            index = g_Unknown951014 == WINDOW_LIFE_SUPPORT ? WINDOW_PASSPORT : WINDOW_LIFE_SUPPORT;
        }
        SoundMgr::PlaySound(SE_SYS_BOOK_TAB_SELECTED, m_ChangeWindow.m_SoundPans[index]);
        if (index == -1) {
            return;
        }
        if (m_pWindow != NULL) {
            m_pWindow->m_IsLocked = true;
        }
        BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    }
    const u32 previous = g_Unknown951014;
    if (previous < static_cast<u32>(m_ChangeWindow.GetButtonNum())) {
        m_ChangeWindow.m_Buttons[previous].m_IsActive = true;
    }
    control->UnselectActive();
    control->ButtonActionControl::Reset();
    if (static_cast<u32>(index) < static_cast<u32>(m_ChangeWindow.GetButtonNum())) {
        ShowChosen(m_ChangeWindow.m_Buttons[index]);
        m_ChangeWindow.m_Layout.Animate();
    }
    g_Unknown951014 = index;
    Change(&BsMenuPassport::State_ChangeWindowDelete);
}

// 0x0025C7B8 (name is ours)
void BsMenuPassport::UpdateWindow()
{
    if (m_IsWindowUpdateSkipped) {
        m_IsWindowUpdateSkipped = false;
        return;
    }
    if (state::Mode<BsMenuPassport>::GetState() == &BsMenuPassport::State_DialogIn || state::Mode<BsMenuPassport>::GetState() == &BsMenuPassport::State_Dialog ||
        state::Mode<BsMenuPassport>::GetState() == &BsMenuPassport::State_PlusDialog) {
        return;
    }
    if (m_pWindow == NULL) {
        return;
    }
    ButtonActionControl* tabs = &BsMenuMgr::s_pInstance->m_pBsMenuTab->m_ButtonControl1;
    if (tabs->IsSelectOkDone() || tabs->IsSelectOkOngoing()) {
        m_pWindow->m_IsLocked = true;
    }
    m_pWindow->Update();
}

// 0x0025C900 Comment
void BsMenuPassport::State_Comment()
{
    if (BsMenuInputComment::s_IsOpen) {
        return;
    }
    if (!SetupWindow()) {
        return;
    }
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_ALL_TOP_TABS_IN;
    Change(&BsMenuPassport::State_In);
    m_IsWindowUpdateSkipped = true;
}

// 0x0025C964 Comment
void BsMenuPassport::Trans_Comment()
{
    // empty (in the original too)
}

// 0x0025C968 (name is ours)
void BsMenuPassport::OpenIntroDialog(bool isFashionForward)
{
    SetDialogText(isFashionForward ? SYS_2D_DIALOG_TEXT_INTRO_FASHION_FORWARD : SYS_2D_DIALOG_TEXT_INTRO_SMALL_TALK);
    Change(&BsMenuPassport::State_PlusDialog);
    m_IsIntroDialog = true;
}

// 0x0025C9D4 (name is ours)
void BsMenuPassport::OpenStampDialog(bool isFashionForward)
{
    SetDialogText(isFashionForward ? SYS_2D_DIALOG_TEXT_STAMP_FASHION_FORWARD : SYS_2D_DIALOG_TEXT_STAMP_SMALL_TALK);
    Change(&BsMenuPassport::State_PlusDialog);
    m_IsStampDialog = true;
}

// 0x0025CA40 (name is ours)
void BsMenuPassport::OpenKickoffDialog()
{
    SetDialogText(SYS_2D_DIALOG_TEXT_FIRST_COUPONS);
    Change(&BsMenuPassport::State_PlusDialog);
    m_IsKickoffDialog = true;
}

// 0x0025CAA0 CommentIn
void BsMenuPassport::State_CommentIn()
{
    if (BsMenuInputComment::s_IsOpen) {
        Change(&BsMenuPassport::State_Comment);
        return;
    }
    bool isDone = m_ChangeWindow.UpdateAnimation();
    if (m_pWindow != NULL) {
        isDone &= m_pWindow->IsOutDone();
    }
    if (!isDone) {
        return;
    }
    if (m_pWindow != NULL && !m_pWindow->Finalize()) {
        return;
    }
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_ALL_TOP_TABS_OUT;
    BsMenuMgr::CreateNextMenuProcess(BsMenuMgr::MENU_INPUT_COMMENT);
}

// 0x001CBD74 CommentIn
void BsMenuPassport::Trans_CommentIn()
{
    if (m_pWindow != NULL) {
        m_pWindow->StartOut();
    }
    m_ChangeWindow.StartAnimation(InOutWindow::ANIM_OUT);
}

// 0x0025CB44 ChangeWindowCreate
void BsMenuPassport::State_ChangeWindowCreate()
{
    if (m_pWindow == NULL) {
        if (SetupWindow()) {
            m_pWindow->StartIn();
        }
        return;
    }
    if (!m_pWindow->IsInDone()) {
        return;
    }
    g_Unknown954378 = false;
    SvPlayerFlags* flags = &SvGetCurrentPlayer()->playerFlags;
    if (!flags->tpcInitiativesExplained) {
        BsMenuMgr::Func6D32D0();
        DialogTextRequest request;
        request.Clear();
        request.index = SYS_2D_DIALOG_TEXT_TPC;
        const SvPlayer* explained = SvGetCurrentPlayer();
        if (explained != NULL && explained->playerFlags.tpcExplained) {
            request.index = SYS_2D_DIALOG_TEXT_TPC_UPDATED;
        }
        g_DialogTextRequest = request;
        Change(&BsMenuPassport::State_PlusDialog);
        return;
    }
    if (g_Unknown951014 == WINDOW_LIFE_SUPPORT && !flags->tpcExplained && !flags->initiativesExplained) {
        SetDialogText(SYS_2D_DIALOG_TEXT_INITIATIVES);
        m_IsInitiativesDialog = true;
        Change(&BsMenuPassport::State_PlusDialog);
        return;
    }
    Change(&BsMenuPassport::State_Neutral);
}

// 0x0025CCC0 ChangeWindowDelete
void BsMenuPassport::State_ChangeWindowDelete()
{
    if (m_pWindow != NULL && !m_pWindow->IsOutDone()) {
        return;
    }
    if (m_pWindow != NULL && !m_pWindow->Finalize()) {
        return;
    }
    Change(&BsMenuPassport::State_ChangeWindowCreate);
}

// 0x0025CD24 ChangeWindowCreate
void BsMenuPassport::Trans_ChangeWindowCreate()
{
    m_pWindow = NULL;
}

// 0x0025CD34 ChangeWindowDelete
void BsMenuPassport::Trans_ChangeWindowDelete()
{
    if (m_pWindow != NULL) {
        g_Unknown954378 = true;
        m_pWindow->StartOut();
    }
    SoundMgr::PlaySound(SE_SYS_PRF_TAB_CHANGE, 0.0f);
}

// 0x0025CD7C slot 0x30
oml::framework::Result BsMenuPassport::Draw()
{
    if (m_ChangeWindow.m_IsShown) {
        m_ChangeWindow.InOutWindow::Draw();
    }
    if (m_pWindow != NULL) {
        m_pWindow->Draw();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0025CDBC slot 0x0C
oml::framework::Result BsMenuPassport::Initialize()
{
    InOutWindow::InitArg arg;
    arg.reader = NULL;
    arg.name = s_pChangeWindowName;
    arg.cmdCacheSize = CHANGE_WINDOW_CMD_CACHE_SIZE;
    arg.isUpper = false;
    const bool isTabsDone = m_ChangeWindow.Initialize(arg);
    const SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL || !player->playerFlags.unk_0x2B_5) {
        // without the initiatives only the passport
        g_Unknown951014 = WINDOW_PASSPORT;
        m_ChangeWindow.m_IsShown = false;
    } else {
        const SvPlayer* current = SvGetCurrentPlayer();
        if (current != NULL && !current->playerFlags.tpcInitiativesExplained) {
            g_Unknown951014 = current->playerFlags.tpcExplained ? WINDOW_LIFE_SUPPORT : WINDOW_PASSPORT;
        }
    }
    if (!(SetupWindow() & isTabsDone)) {
        return oml::framework::RESULT_RETRY;
    }
    Start("BsMenuPassport", s_StateInfos, 11);
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0025CEFC slot 0x24
oml::framework::Result BsMenuPassport::Calc()
{
    Call();
    UpdateWindow();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0025CF98 slot 0x18
oml::framework::Result BsMenuPassport::Finalize()
{
    const bool isTabsDone = m_ChangeWindow.InOutWindowInButton<3>::Finalize();
    if (m_pWindow != NULL) {
        if (!(m_pWindow->Finalize() & isTabsDone)) {
            return oml::framework::RESULT_RETRY;
        }
    } else if (!isTabsDone) {
        return oml::framework::RESULT_RETRY;
    }
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0025D018 (name is ours)
void BsMenuPassport::ResetWindows()
{
    g_LifeSupportSetting.selected = -1;
    g_CensusSetting.scroll = 0;
    g_Unknown951014 = WINDOW_LIFE_SUPPORT;
}

// 0x0025D048 (name after the RTTI)
BsMenuPassport::BsMenuPassport()
    : m_pWindow(NULL), m_IsTpcExplained(false), m_IsIntroDialog(false), m_IsStampDialog(false),
      m_IsKickoffDialog(false), m_IsInitiativesDialog(false), m_IsWindowUpdateSkipped(false), m_pNextDialog(NULL)
{
}

// 0x0025D1F0 slot 0x00
// 0x0025D150 (deleting dtor)
// 0x007772F8 (thunk)
// 0x0077725C (deleting thunk)
BsMenuPassport::~BsMenuPassport()
{
    // (only the members are destroyed)
}
