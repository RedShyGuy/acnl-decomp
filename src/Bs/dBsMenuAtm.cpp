#include "Bs/dBsMenuAtm.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "Other/dControl2Button.h"
#include "script/dSys2DUiLabel.h"
#include "Sound/dSoundLabel.h"

// 0x008485D0
const BsMenuAtm::Info BsMenuAtm::s_StateInfos[6] = {
    {"window In", &BsMenuAtm::Trans_WindowIn, &BsMenuAtm::State_WindowIn},
    {"window Out", &BsMenuAtm::Trans_WindowOut, &BsMenuAtm::State_WindowOut},
    {"button In", &BsMenuAtm::Trans_ButtonIn, &BsMenuAtm::State_ButtonIn},
    {"button Out", &BsMenuAtm::Trans_ButtonOut, &BsMenuAtm::State_ButtonOut},
    {"Wait", &BsMenuAtm::Trans_Wait, &BsMenuAtm::State_Wait},
    {"待機", &BsMenuAtm::Trans_Idle, &BsMenuAtm::State_Idle},
};

// 0x007F37D4
template oml::framework::Process* oml::framework::Process::Create<BsMenuAtm>();

// 0x006D192C 待機
void BsMenuAtm::State_Idle()
{
    // empty (in the original too)
}

// 0x006D1930 待機
void BsMenuAtm::Trans_Idle()
{
    // empty (in the original too)
}

// 0x006D1934 button In
void BsMenuAtm::State_ButtonIn()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuAtm::State_Wait);
    }
}

// 0x006D1968 window In
void BsMenuAtm::State_WindowIn()
{
    if (!m_Tenkey.IsBusy() && !m_Window.IsBusy()) {
        Change(&BsMenuAtm::State_ButtonIn);
    }
}

// 0x006D19AC button In
void BsMenuAtm::Trans_ButtonIn()
{
    m_Button.m_Control.StartIn();
}

// 0x006D19B8 button Out
void BsMenuAtm::State_ButtonOut()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuAtm::State_WindowOut);
    }
}

// 0x006D19EC window Out
void BsMenuAtm::State_WindowOut()
{
    if (!m_Tenkey.IsBusy() && !m_Window.IsBusy()) {
        Change(&BsMenuAtm::State_Idle);
        StopSelf();
    }
}

// 0x006D1A3C button Out
void BsMenuAtm::Trans_ButtonOut()
{
    m_Button.m_Control.StartOut();
}

// 0x006D1A48 Wait
void BsMenuAtm::State_Wait()
{
    ControlButtonBase& control = m_Button.m_Control;
    if (!control.IsSelectOkDone()) {
        m_Window.SetInput(m_Tenkey.m_Value);
        return;
    }
    BsMenuMgr::s_Result = control.GetDecidedIndex();
    if (control.GetDecidedIndex() == Control2Button::BUTTON_RIGHT) {
        m_Window.Apply();
        // nothing to give: as quit
        if ((m_Kind == AtmWindow::KIND_DONATION || m_Kind == AtmWindow::KIND_60) && m_Tenkey.m_Value == 0) {
            BsMenuMgr::s_Result = Control2Button::BUTTON_LEFT;
        }
    }
    Change(&BsMenuAtm::State_ButtonOut);
}

// 0x006D1AE4 Wait
void BsMenuAtm::Trans_Wait()
{
    // empty (in the original too)
}

// 0x006D1AE8 slot 0x30
oml::framework::Result BsMenuAtm::Draw()
{
    m_Window.Draw();
    m_Tenkey.Draw();
    m_Button.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D1B18 slot 0x0C
oml::framework::Result BsMenuAtm::Initialize()
{
    bool isReady = m_Button.ReadArchive();
    if (!isReady) {
        return oml::framework::RESULT_RETRY;
    }
    isReady &= m_Tenkey.ReadArchive();
    if (!isReady) {
        return oml::framework::RESULT_RETRY;
    }
    isReady &= m_Window.ReadArchive();
    if (!isReady) {
        return oml::framework::RESULT_RETRY;
    }
    isReady &= m_Window.Setup(m_Kind);
    if (!isReady) {
        return oml::framework::RESULT_RETRY;
    }
    m_Tenkey.m_Mode = TenkeyPad::MODE_ATM;
    if (!(m_Tenkey.Setup() & isReady)) {
        return oml::framework::RESULT_RETRY;
    }
    m_Button.Setup();
    Control2Button& control = m_Button.m_Control;
    control.SetDecide(false, true);
    control.SetText(SYS_2D_UI_BUTTON_QUIT, BsMenuMgr::s_MenuArg, "SYS_2D_UI");
    control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR |
                       ButtonActionControl::ENABLE_NODE_SHORTCUT;
    if (m_Kind == AtmWindow::KIND_DONATION) {
        control.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
    } else {
        control.SetSeOk(SE_SYS_WIN_ATM_BTN_CANCEL, SE_SYS_WIN_ATM_BTN_DECIDE);
        control.SetSe(SE_SYS_WIN_ATM_BTN_ACTIVE, SE_SYS_WIN_ATM_BTN_ACTIVE);
    }
    m_Tenkey.m_Max = m_Window.m_Max;
    Start("BsMenuAtm", s_StateInfos, 6);
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D1CE4 slot 0x24
oml::framework::Result BsMenuAtm::Calc()
{
    m_Button.Update();
    if (m_Button.m_Control.IsSelectingOk()) {
        // the button was chosen: no more digits
        m_Tenkey.Disable();
        BsHandCursor* cursor = BsMenuMgr::Get()->m_pBsHandCursor;
        cursor->m_Unknown0x4D7 = true;
        cursor->Disable();
    }
    m_Tenkey.Update();
    m_Window.Update();
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D1DD0 slot 0x18
oml::framework::Result BsMenuAtm::Finalize()
{
    m_Window.Finalize();
    m_Tenkey.Finalize();
    m_Button.Finalize();
    BsMenuMgr::Get()->m_pBsHandCursor->m_Unknown0x4D7 = false;
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D1E20 slot 0x00
// 0x006D1E10 (deleting dtor)
// 0x00778048 (thunk)
// 0x00778034 (deleting thunk)
BsMenuAtm::~BsMenuAtm()
{
    // (only the members are destroyed)
}
