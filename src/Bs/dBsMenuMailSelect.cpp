#include "Bs/dBsMenuMailSelect.h"

#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuSendMailLand.h"
#include "Bs/dBsMenuTab.h"
#include "Other/dControl2Button.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordFix.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvMail.h"

namespace {
// the icon frame of the title
const s32 TITLE_ICON_FRAME = 25;
} // namespace

// 0x0084BE94
const BsMenuMailSelect::Info BsMenuMailSelect::s_StateInfos[6] = {
    {"入場", &BsMenuMailSelect::Trans_In, &BsMenuMailSelect::State_In},
    {"退場", &BsMenuMailSelect::Trans_Out, &BsMenuMailSelect::State_Out},
    {"ボタン入場", &BsMenuMailSelect::Trans_ButtonIn, &BsMenuMailSelect::State_ButtonIn},
    {"ボタン退場", &BsMenuMailSelect::Trans_ButtonOut, &BsMenuMailSelect::State_ButtonOut},
    {"監視処理", &BsMenuMailSelect::Trans_Main, &BsMenuMailSelect::State_Main},
    {"何もしない", &BsMenuMailSelect::Trans_None, &BsMenuMailSelect::State_None},
};

// 0x007F0228
template oml::framework::Process* oml::framework::Process::Create<BsMenuMailSelect>();

// 0x0031FFE0 入場
void BsMenuMailSelect::Trans_In()
{
    m_Title.StartIn();
    m_LetterWindow.RequestIn();
}

// 0x003200C0 退場
void BsMenuMailSelect::Trans_Out()
{
    m_Title.StartOut();
    m_LetterWindow.RequestOut();
}

// 0x002B172C 入場
void BsMenuMailSelect::State_In()
{
    if (!m_Title.IsBusy() &&
        m_LetterWindow.::state::Mode<LetterDragPostWindow>::GetState() == &LetterDragPostWindow::State_Wait) {
        Change(&BsMenuMailSelect::State_ButtonIn);
    }
}

// 0x002B17A4 退場
void BsMenuMailSelect::State_Out()
{
    if (!m_Title.IsBusy() &&
        m_LetterWindow.::state::Mode<LetterDragPostWindow>::GetState() == &LetterDragPostWindow::State_Wait) {
        Stop();
        BsMenuTab::s_Flags &= ~BsMenuTab::MENU_IN_DONE;
        Change(&BsMenuMailSelect::State_None);
    }
}

// 0x002B1838 何もしない
void BsMenuMailSelect::State_None()
{
    // empty (in the original too)
}

// 0x002B183C 監視処理
void BsMenuMailSelect::State_Main()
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
        Change(&BsMenuMailSelect::State_ButtonOut);
    }
}

// 0x002B1A44 何もしない
void BsMenuMailSelect::Trans_None()
{
    // empty (in the original too)
}

// 0x002B1A48 監視処理
void BsMenuMailSelect::Trans_Main()
{
    m_IsDecided = false;
    m_PendingNameIndex = -1;
    m_SelectedIndex = -1;
    m_NameIndex = -1;
}

// 0x002B1A68 ボタン入場
void BsMenuMailSelect::State_ButtonIn()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuMailSelect::State_Main);
    }
}

// 0x002B1A9C ボタン入場
void BsMenuMailSelect::Trans_ButtonIn()
{
    ControlButtonBase& buttons = m_Button.m_Control;
    buttons.StartIn();
    buttons.SetButtonDisabled(Control2Button::BUTTON_RIGHT, true);
}

// 0x002B1AC4 ボタン退場
void BsMenuMailSelect::State_ButtonOut()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuMailSelect::State_Out);
    }
}

// 0x002B1AF8 ボタン退場
void BsMenuMailSelect::Trans_ButtonOut()
{
    m_Button.m_Control.StartOut();
}

// 0x002B1B04 (name after the RTTI)
oml::framework::Result BsMenuMailSelect::Draw()
{
    m_LetterWindow.LetterDragPostWindow::Draw();
    m_Title.Draw();
    m_Button.Draw();
    m_NameWindow.Draw();
    m_Control.DrawDraggedIcons();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B1B4C (name after the RTTI)
oml::framework::Result BsMenuMailSelect::Initialize()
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
        m_Title.Setup();
        m_Title.Set(m_Kind, TITLE_ICON_FRAME, SYS_2D_UI_TITLE_GIVE_WHAT);
        break;
    }
    case 2:
        m_Control.InitializeDrag();
        m_Control.m_IsDragEnabled = false;
        m_Control.AddGroup(&m_LetterWindow.m_Group);
        // the letters of the disabled pocket slots cannot be chosen
        for (u32 i = 0; i < LETTER_NUM; i++) {
            const u16 disabled = BsMenuMgr::s_DisabledPocketSlots;
            m_LetterWindow.SetLetterDisabled(i, (disabled & (1 << i)) != 0);
            m_LetterWindow.SetLetterSounds(i, false);
        }
        Start("BsMenuMailSelect", s_StateInfos, 6);
        break;
    default:
        return oml::framework::RESULT_SUCCESS;
    }
    m_InitStep++;
    return oml::framework::RESULT_RETRY;
}

// 0x002B1DBC (name after the RTTI)
oml::framework::Result BsMenuMailSelect::Calc()
{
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

// 0x002B1F54 (name after the RTTI)
oml::framework::Result BsMenuMailSelect::Finalize()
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

// 0x002B1FF4 (name after the RTTI)
BsMenuMailSelect::BsMenuMailSelect()
    : m_NameIndex(-1), m_PendingNameIndex(-1), m_SelectedIndex(-1), m_InitStep(0), m_IsDecided(true)
{
}

// 0x002B21D4 (name after the RTTI)
// 0x002B21C4 (deleting dtor)
// 0x00777708 (thunk)
// 0x007776F4 (deleting thunk)
BsMenuMailSelect::~BsMenuMailSelect()
{
    // (only the members are destroyed)
}
