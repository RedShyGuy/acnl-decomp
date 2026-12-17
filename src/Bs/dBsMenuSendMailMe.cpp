#include "Bs/dBsMenuSendMailMe.h"

#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuSendMailLand.h"
#include "Bs/dBsMenuTab.h"
#include "Other/dControl2Button.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordFix.h"
#include "stage/stage_Extern.h"
#include "Sound/dSoundLabel.h"
#include "Sv/dSvMail.h"

namespace {
// the icon frame of the title
const s32 TITLE_ICON_FRAME = 24;
} // namespace

// 0x008541B8
const BsMenuSendMailMe::Info BsMenuSendMailMe::s_StateInfos[6] = {
    {"入場", &BsMenuSendMailMe::Trans_In, &BsMenuSendMailMe::State_In},
    {"退場", &BsMenuSendMailMe::Trans_Out, &BsMenuSendMailMe::State_Out},
    {"ボタン入場", &BsMenuSendMailMe::Trans_ButtonIn, &BsMenuSendMailMe::State_ButtonIn},
    {"ボタン退場", &BsMenuSendMailMe::Trans_ButtonOut, &BsMenuSendMailMe::State_ButtonOut},
    {"監視処理", &BsMenuSendMailMe::Trans_Main, &BsMenuSendMailMe::State_Main},
    {"何もしない", &BsMenuSendMailMe::Trans_None, &BsMenuSendMailMe::State_None},
};

// 0x007F0340
template oml::framework::Process* oml::framework::Process::Create<BsMenuSendMailMe>();

// 0x002B41E8 入場
void BsMenuSendMailMe::Trans_In()
{
    m_Title.StartIn();
    m_LetterWindow.RequestIn();
}

// 0x002B429C 退場
void BsMenuSendMailMe::Trans_Out()
{
    m_Title.StartOut();
    m_LetterWindow.RequestOut();
}

// 0x002B4170 入場
void BsMenuSendMailMe::State_In()
{
    if (!m_Title.IsBusy() &&
        m_LetterWindow.::state::Mode<LetterDragPostWindow>::GetState() == &LetterDragPostWindow::State_Wait) {
        Change(&BsMenuSendMailMe::State_ButtonIn);
    }
}

// 0x002B4208 退場
void BsMenuSendMailMe::State_Out()
{
    if (!m_Title.IsBusy() &&
        m_LetterWindow.::state::Mode<LetterDragPostWindow>::GetState() == &LetterDragPostWindow::State_Wait) {
        Stop();
        BsMenuTab::s_Flags &= ~BsMenuTab::MENU_IN_DONE;
        Change(&BsMenuSendMailMe::State_None);
    }
}

// 0x002B42BC 何もしない
void BsMenuSendMailMe::State_None()
{
    // empty (in the original too)
}

// 0x002B42C0 監視処理
void BsMenuSendMailMe::State_Main()
{
    DragIconControl* control = &m_Control;
    if (control->UpdateNameWindow(&m_NameWindow, &m_NameIndex, &m_PendingNameIndex, &DragIconControl::GetNameIndex)) {
        SvMail* mail = m_LetterWindow.GetMail(m_NameIndex);
        if (mail != NULL) {
            script::WordFix<40> name;
            mail->GetSenderName(&name);
            m_NameWindow.Open(&name, m_LetterWindow.GetIconParentPane(m_NameIndex), &VEC3_ZERO);
        } else {
            m_PendingNameIndex = -1;
            m_NameIndex = -1;
        }
    }
    ControlButtonBase* buttons = &m_Button.m_Control;
    if (control->IsSelectOkDone()) {
        m_LetterWindow.SetNodeActive(m_SelectedIndex, false);
        control->DragIconControl::Reset();
        m_LetterWindow.SelectNode(m_SelectedIndex, true);
    } else if (control->IsSelectingOk()) {
        // another letter is chosen
        if (m_SelectedIndex != -1) {
            m_LetterWindow.SelectNode(m_SelectedIndex, false);
            m_LetterWindow.SetNodeActive(m_SelectedIndex, true);
        }
        m_SelectedIndex = control->GetSelectedIndex();
        m_LetterWindow.ShowDropMarker(m_SelectedIndex);
        buttons->SetButtonDisabled(Control2Button::BUTTON_RIGHT, false);
    }
    if (buttons->IsSelectOkDone()) {
        m_IsDecided = true;
        Change(&BsMenuSendMailMe::State_ButtonOut);
    }
}

// 0x002B44C8 何もしない
void BsMenuSendMailMe::Trans_None()
{
    // empty (in the original too)
}

// 0x002B44CC 監視処理
void BsMenuSendMailMe::Trans_Main()
{
    m_IsDecided = false;
    m_PendingNameIndex = -1;
    m_SelectedIndex = -1;
    m_NameIndex = -1;
}

// 0x002B44EC ボタン入場
void BsMenuSendMailMe::State_ButtonIn()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuSendMailMe::State_Main);
    }
}

// 0x002B4520 ボタン入場
void BsMenuSendMailMe::Trans_ButtonIn()
{
    ControlButtonBase& buttons = m_Button.m_Control;
    buttons.StartIn();
    buttons.SetButtonDisabled(Control2Button::BUTTON_RIGHT, true);
}

// 0x002B4548 ボタン退場
void BsMenuSendMailMe::State_ButtonOut()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuSendMailMe::State_Out);
    }
}

// 0x002B457C ボタン退場
void BsMenuSendMailMe::Trans_ButtonOut()
{
    m_Button.m_Control.StartOut();
    if (m_NameWindow.m_IsShown == true) {
        m_NameWindow.Hide();
    }
}

// 0x002B45B8 (name after the RTTI)
oml::framework::Result BsMenuSendMailMe::Draw()
{
    m_LetterWindow.LetterDragPostWindow::Draw();
    m_Title.Draw();
    m_Button.Draw();
    m_NameWindow.Draw();
    m_Control.DrawDraggedIcons();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B4600 (name after the RTTI)
oml::framework::Result BsMenuSendMailMe::Initialize()
{
    bool isRead = m_LetterWindow.LetterDragWindowBase::ReadArchive();
    isRead &= m_Title.ReadArchive();
    isRead &= m_NameWindow.ReadArchive();
    isRead &= m_Button.ReadArchive();
    if (!(m_Reader.ReadArc("Layout/Letter/ltr_win.arc") & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    switch (m_InitStep) {
    case 0:
        if (!m_LetterWindow.LetterDragPostWindow::Setup(&m_Reader, LetterDragPostWindow::KIND_TITLE)) {
            return oml::framework::RESULT_RETRY;
        }
        break;
    case 1: {
        m_NameWindow.Setup(NULL);
        m_Button.Setup();
        Control2Button& buttons = m_Button.m_Control;
        buttons.SetDecide(false, true);
        buttons.SetText(SYS_2D_UI_BUTTON_QUIT, SYS_2D_UI_BUTTON_CONFIRM, "SYS_2D_UI");
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        m_Title.Setup();
        m_Title.Set(m_Kind, TITLE_ICON_FRAME, SYS_2D_UI_TITLE_GIVE_WHAT);
        break;
    }
    case 2:
        m_Control.InitializeDrag();
        m_Control.m_IsDragEnabled = false;
        m_Control.AddGroup(&m_LetterWindow.m_Group);
        for (u32 i = 0; i < LETTER_NUM; i++) {
            const SvMail* mail = m_LetterWindow.GetMail(i);
            if (mail->Func759120()) {
                continue;
            }
            // (the original tests Func7590D4 and Func7590C0 twice)
            if (!(mail->Func7590D4() && mail->GetStatus() != SvMail::STATUS_UNREAD && mail->Func7590C0())) {
                m_LetterWindow.SetLetterDisabled(i, !(mail->Func7590D4() && mail->Func7590C0()));
            }
            m_LetterWindow.SetLetterSounds(i, false);
        }
        Start("BsMenuSendMailMe", s_StateInfos, 6);
        break;
    default:
        return oml::framework::RESULT_SUCCESS;
    }
    m_InitStep++;
    return oml::framework::RESULT_RETRY;
}

// 0x002B48F4 (name after the RTTI)
oml::framework::Result BsMenuSendMailMe::Calc()
{
    // the menu tab closes the menu
    if ((BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) && !FUN_006ab450()) {
        Change(&BsMenuSendMailMe::State_ButtonOut);
        m_IsDecided = true;
        FUN_006ab3f4(true);
    }
    ButtonActionControl* button = &m_Button.m_Control;
    const bool isBusy = m_IsDecided || button->IsSelectOkDone() || button->IsSelectOkOngoing();
    DragIconControl* control = &m_Control;
    if (isBusy) {
        control->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        control->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    control->DragIconControl::Update();
    const bool isDisabled =
        m_IsDecided || control->IsSelectOkDone() || control->IsSelectOkOngoing() || control->m_IsDragging;
    if (isDisabled) {
        button->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        button->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Button.Update();
    m_Title.Update();
    m_LetterWindow.LetterDragPostWindow::Update();
    Call();
    m_NameWindow.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B4AF4 (name after the RTTI)
oml::framework::Result BsMenuSendMailMe::Finalize()
{
    if (m_Button.m_Control.GetSelectedIndex() == Control2Button::BUTTON_RIGHT) {
        SetChosenLetter(m_SelectedIndex);
        BsMenuMgr::s_Result = true;
        BsMenuMgr::s_SelectedSlot = m_SelectedIndex;
    } else {
        BsMenuMgr::s_Result = false;
    }
    m_LetterWindow.LetterDragPostWindow::Finalize();
    m_Title.Finalize();
    m_Button.Finalize();
    m_NameWindow.Finalize();
    m_Control.Finalize();
    m_Reader.Clear();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B4B94 (name after the RTTI)
BsMenuSendMailMe::BsMenuSendMailMe()
    : m_NameIndex(-1), m_PendingNameIndex(-1), m_SelectedIndex(-1), m_InitStep(0), m_IsDecided(true)
{
}

// 0x002B4D74 (name after the RTTI)
// 0x002B4D64 (deleting dtor)
// 0x0077772C (thunk)
// 0x00777718 (deleting thunk)
BsMenuSendMailMe::~BsMenuSendMailMe()
{
    // (only the members are destroyed)
}
