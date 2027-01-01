#include "Other/dMsgWindow.h"

#include "Audio/bgm/dBgmMgr.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "font/dMgr.h"
#include "nw/lyt/lyt_Pane.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

// (Open, Close, OpenSpecial and CloseSpecial come first in this file: their order fixes the order of the constants of
// the states)

// 0x006E743C (name is ours)
void MsgWindow::Open()
{
    if (IsState(&MsgWindow::State_Idle)) {
        if (m_Unknown0xAF1 == 0) {
            Change(&MsgWindow::State_In);
        } else {
            Change(&MsgWindow::State_InSquare);
        }
    }
}

// 0x006E74AC (name is ours)
void MsgWindow::Close()
{
    if (IsState(&MsgWindow::State_Idle)) {
        if (m_Unknown0xAF1 == 0) {
            Change(&MsgWindow::State_Out);
        } else {
            Change(&MsgWindow::State_OutSquare);
        }
    }
}

// 0x006E63C8 (name is ours)
void MsgWindow::OpenSpecial()
{
    if (IsState(&MsgWindow::State_Idle)) {
        Change(&MsgWindow::State_InSpecial);
    }
}

// 0x006E641C (name is ours)
void MsgWindow::CloseSpecial()
{
    if (IsState(&MsgWindow::State_Idle)) {
        Change(&MsgWindow::State_OutSpecial);
    }
}

// 0x006E751C
MsgWindow::MsgWindow()
    : m_pTextBox(NULL), m_pTextBox2(NULL), m_pRubyTextBox(NULL), m_pRubyTextBox2(NULL), m_pNameTextBox(NULL),
      m_pSpecialTextBox(NULL), m_pShakePane(NULL), m_Unknown0xAD8(), m_IsNameShown(1), m_Unknown0xAED(0),
      m_IsWaitIconVisible(0), m_Unknown0xAEF(0), m_Unknown0xAF0(7), m_Unknown0xAF1(2)
{
    for (u32 i = 0; i < EXTRA_TEXT_BOX_NUM; i++) {
        m_pSpecialTextBoxes[i] = NULL;
    }
}

// 0x0082D7B8 slot 0x08
const char* MsgWindow::GetName(Func func) const
{
    return FindName(func);
}

// 0x006E6F84 (name is ours)
bool MsgWindow::Setup()
{
    return SetupWithFonts(font::Mgr::s_pInstance->GetFontName(font::GARDEN_MSG_16)->getCString(),
                          font::Mgr::s_pInstance->GetFont(font::GARDEN_MSG_16),
                          font::Mgr::s_pInstance->GetFontName(font::GARDEN_RUBY)->getCString(),
                          font::Mgr::s_pInstance->GetFont(font::GARDEN_RUBY));
}

// 0x006E7014 (name is ours)
bool MsgWindow::Release()
{
    nw::lyt::Pane* parent = reinterpret_cast<nw::lyt::Pane*>(m_Unknown0xAD8[4]);
    if (!parent->m_ChildList.empty()) {
        // the pane goes back to the root pane of the sub layout
        parent->RemoveChild(reinterpret_cast<nw::lyt::Pane*>(m_Unknown0xAD8[2]));
        m_SubLayout.GetRootPane()->AppendChild(reinterpret_cast<nw::lyt::Pane*>(m_Unknown0xAD8[2]));
    }
    if (!(audio::bgm::GetStageOpusMgr()->m_Flags & audio::bgm::StageOpusMgr::FLAG_8)) {
        audio::bgm::GetTrackMixer()->RemoveMix(36);
    }
    m_WaitIcon.Finalize();
    m_Layout.UnbindAllAnimation();
    m_SubLayout.UnbindAllAnimation();
    return true;
}

// 0x006E6AA8 (name is ours)
void MsgWindow::SetWaitIconVisible(bool isVisible)
{
    if (m_IsWaitIconVisible != isVisible) {
        if (isVisible) {
            m_WaitIcon.Show();
        } else {
            m_WaitIcon.Hide();
        }
        m_IsWaitIconVisible = isVisible;
    }
}

// 0x00770A18 (name is ours)
bool MsgWindow::Func770A18() const
{
    return IsState(&MsgWindow::State_Out) | IsState(&MsgWindow::State_In) | IsState(&MsgWindow::State_OutSquare)
        | IsState(&MsgWindow::State_InSquare) | IsState(&MsgWindow::State_OutSpecial)
        | IsState(&MsgWindow::State_InSpecial);
}

// 0x006C97AC (name is ours)
void MsgWindow::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, false);
    m_WaitIcon.Draw();
}

// 0x006C9A80 (name is ours)
void MsgWindow::Calc()
{
    Call();
    m_Layout.Animate();
    m_WaitIcon.Calc();
}

// the copy of Change for MsgWindow
// 0x0081CD80 (name is ours)
template void state::Mode<MsgWindow>::Change(Func func);
