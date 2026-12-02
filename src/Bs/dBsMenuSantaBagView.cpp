#include "Bs/dBsMenuSantaBagView.h"

#include "script/dSys2DUiLabel.h"

// 0x0095103C
bool BsMenuSantaBagView::s_IsOpen;

// 0x00951040
BsMenuSantaBagView::StepFunc BsMenuSantaBagView::s_Steps[4] = {
    &BsMenuSantaBagView::Step_In,
    &BsMenuSantaBagView::Step_Main,
    &BsMenuSantaBagView::Step_Out,
    &BsMenuSantaBagView::Step_Done,
};

// 0x002DE26C (name is ours)
void BsMenuSantaBagView::Close()
{
    m_Button.m_Flags |= ButtonActionControl::DISABLED;
    m_Step = STEP_OUT;
    m_Window.StartOut();
    m_Button.StartOut();
}

// 0x002DE3B0 (name is ours)
void BsMenuSantaBagView::Step_In()
{
    if (!m_Button.IsBusy() && m_Window.GetState() != &SantaBagWindow::State_In) {
        m_Button.m_Flags &= ~ButtonActionControl::DISABLED;
        m_Step = STEP_MAIN;
        m_Window.ChangeInline(&SantaBagWindow::State_Neutral);
    }
}

// 0x002DE528 (name is ours)
void BsMenuSantaBagView::Step_Out()
{
    if (!m_Button.IsBusy() && m_Window.GetState() != &SantaBagWindow::State_Out) {
        StopSelf();
        m_Step = STEP_DONE;
    }
}

// 0x002DE598 (name is ours)
void BsMenuSantaBagView::Step_Done()
{
    // empty (in the original too)
}

// 0x002DE59C (name is ours)
void BsMenuSantaBagView::Step_Main()
{
    // empty (in the original too)
}

// 0x002DE5A0 slot 0x30
oml::framework::Result BsMenuSantaBagView::Draw()
{
    m_Window.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DE5B4 slot 0x0C
oml::framework::Result BsMenuSantaBagView::Initialize()
{
    if (!m_Window.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    m_Window.Setup(SantaBagWindow::KIND_VIEW);
    m_Button.Initialize();
    m_Button.m_pLayout = &m_Window.m_Layout;
    m_Button.SetDecide(false);
    m_Button.SetText(SYS_2D_UI_BUTTON_CLOSE, "SYS_2D_UI");
    m_Button.SetPane(m_Window.m_Layout.FindPane("N_cmn_btn_pos_00"));
    m_Button.m_Flags |= ButtonActionControl::DISABLED;
    m_Step = STEP_IN;
    m_Window.StartIn();
    m_Button.SetIn();
    s_IsOpen = true;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DE794 slot 0x24
oml::framework::Result BsMenuSantaBagView::Calc()
{
    if (m_Window.IsSelecting()) {
        m_Button.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_Button.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Button.Update();
    (this->*s_Steps[m_Step])();
    m_Window.Update();
    if (m_Step != STEP_IN && m_Step != STEP_OUT) {
        if (m_Button.IsSelectingOk()) {
            m_Window.SetIconsDisabled(true);
        }
        if (m_Button.IsSelectOkDone()) {
            Close();
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DE854 slot 0x18
oml::framework::Result BsMenuSantaBagView::Finalize()
{
    m_Window.Finalize();
    m_Button.Finalize();
    s_IsOpen = false;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DE888 (name is ours)
bool BsMenuSantaBagView::IsOpen()
{
    return s_IsOpen;
}

// 0x002DE898 (deleting dtor)
// 0x002DE9A0 slot 0x00
BsMenuSantaBagView::~BsMenuSantaBagView()
{
    // (only the members are destroyed)
}

// 0x007F13A4
template oml::framework::Process* oml::framework::Process::Create<BsMenuSantaBagView>();
