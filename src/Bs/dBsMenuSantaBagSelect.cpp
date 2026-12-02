#include "Bs/dBsMenuSantaBagSelect.h"

#include "Bs/dBsMenuMgr.h"
#include "Other/dControl2Button.h"
#include "script/dSys2DUiLabel.h"
#include "Sound/dSoundLabel.h"

namespace {
// the frame of the character icon of the title
const s32 TITLE_ICON_FRAME = 20;
} // namespace

// 0x00853FA0
const BsMenuSantaBagSelect::Info BsMenuSantaBagSelect::s_StateInfos[6] = {
    {"In", &BsMenuSantaBagSelect::Trans_In, &BsMenuSantaBagSelect::State_In},
    {"Neutral", &BsMenuSantaBagSelect::Trans_Neutral, &BsMenuSantaBagSelect::State_Neutral},
    {"Out", &BsMenuSantaBagSelect::Trans_Out, &BsMenuSantaBagSelect::State_Out},
    {"CommonButtonIn", &BsMenuSantaBagSelect::Trans_CommonButtonIn, &BsMenuSantaBagSelect::State_CommonButtonIn},
    {"CommonButtonOut", &BsMenuSantaBagSelect::Trans_CommonButtonOut, &BsMenuSantaBagSelect::State_CommonButtonOut},
    {"Idle", &BsMenuSantaBagSelect::Trans_Idle, &BsMenuSantaBagSelect::State_Idle},
};

// 0x0031BC40 Idle
void BsMenuSantaBagSelect::State_Idle()
{
    // empty (in the original too)
}

// 0x0031BC44 Idle
void BsMenuSantaBagSelect::Trans_Idle()
{
    // empty (in the original too)
}

// 0x0031BC48 Neutral
void BsMenuSantaBagSelect::State_Neutral()
{
    const bool isNoneChosen = m_Window.IsNoneChosen();
    if (m_IsConfirmDisabled != isNoneChosen) {
        m_IsConfirmDisabled = isNoneChosen;
        m_Buttons.m_Control.SetButtonDisabled(Control2Button::BUTTON_RIGHT, isNoneChosen);
    }
    if (m_Window.IsSelecting()) {
        m_Buttons.m_Control.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_Buttons.m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Buttons.Update();
    if (m_Buttons.m_Control.IsSelectingOk()) {
        m_Window.SetIconsDisabled(true);
    }
    if (m_Buttons.m_Control.IsSelectOkDone()) {
        BsMenuMgr::s_Result = m_Buttons.m_Control.GetDecidedIndex();
        Change(&BsMenuSantaBagSelect::State_CommonButtonOut);
    }
}

// 0x0031BD18 Neutral
void BsMenuSantaBagSelect::Trans_Neutral()
{
    m_Window.ChangeInline(&SantaBagWindow::State_Neutral);
}

// 0x0031BFC0 In
void BsMenuSantaBagSelect::State_In()
{
    if (!m_Title.IsBusy() && m_Window.GetState() != &SantaBagWindow::State_In) {
        Change(&BsMenuSantaBagSelect::State_CommonButtonIn);
    }
}

// 0x0031C02C In
void BsMenuSantaBagSelect::Trans_In()
{
    m_Window.StartIn();
    m_Title.StartIn();
}

// 0x0031C150 Out
void BsMenuSantaBagSelect::State_Out()
{
    if (!m_Title.IsBusy() && m_Window.GetState() != &SantaBagWindow::State_Out) {
        Change(&BsMenuSantaBagSelect::State_Idle);
        StopSelf();
    }
}

// 0x0031C1DC Out
void BsMenuSantaBagSelect::Trans_Out()
{
    m_Window.StartOut();
    m_Title.StartOut();
}

// 0x0031C41C CommonButtonIn
void BsMenuSantaBagSelect::State_CommonButtonIn()
{
    if (!m_Buttons.m_Control.IsBusy()) {
        Change(&BsMenuSantaBagSelect::State_Neutral);
    }
    m_Buttons.Update();
}

// 0x0031C45C CommonButtonIn
void BsMenuSantaBagSelect::Trans_CommonButtonIn()
{
    m_Buttons.m_Control.StartIn();
}

// 0x0031C468 CommonButtonOut
void BsMenuSantaBagSelect::State_CommonButtonOut()
{
    if (!m_Buttons.m_Control.IsBusy()) {
        Change(&BsMenuSantaBagSelect::State_Out);
    }
    m_Buttons.Update();
}

// 0x0031C4A8 CommonButtonOut
void BsMenuSantaBagSelect::Trans_CommonButtonOut()
{
    m_Buttons.m_Control.StartOut();
}

// 0x0031C4B4 slot 0x30
oml::framework::Result BsMenuSantaBagSelect::Draw()
{
    m_Window.Draw();
    m_Title.Draw();
    m_Buttons.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0031C56C slot 0x0C
oml::framework::Result BsMenuSantaBagSelect::Initialize()
{
    // (the results of the first two are not used)
    m_Window.ReadArchive();
    m_Buttons.ReadArchive();
    if (!m_Title.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    m_Window.Setup(SantaBagWindow::KIND_TITLE);
    m_Buttons.Setup();
    m_Buttons.m_Control.SetDecide(false, true);
    m_Buttons.m_Control.SetText(SYS_2D_UI_BUTTON_QUIT, SYS_2D_UI_BUTTON_CONFIRM, "SYS_2D_UI");
    m_Buttons.m_Control.SetInput(BsMenuMgr::INPUT_B, 0);
    m_Buttons.m_Control.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
    m_IsConfirmDisabled = true;
    m_Buttons.m_Control.SetButtonDisabled(Control2Button::BUTTON_RIGHT, true);
    m_Buttons.Update();
    m_Title.Setup();
    m_Title.Set(m_Kind, TITLE_ICON_FRAME, SYS_2D_UI_TITLE_GIVE_WHAT);
    Start("BsMenuSantaBagSelect", s_StateInfos, 6);
    return oml::framework::RESULT_SUCCESS;
}

// 0x0031C714 slot 0x24
oml::framework::Result BsMenuSantaBagSelect::Calc()
{
    Call();
    m_Title.Update();
    m_Window.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0031C7B4 slot 0x18
oml::framework::Result BsMenuSantaBagSelect::Finalize()
{
    m_Window.Finalize();
    m_Title.Finalize();
    m_Buttons.Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0031C7E0 (deleting dtor)
// 0x0031C7F0 slot 0x00
// 0x00777A84 (deleting thunk)
// 0x00777A98 (thunk)
DECOMP_NOINLINE DECOMP_NOIPA BsMenuSantaBagSelect::~BsMenuSantaBagSelect()
{
    // (only the members are destroyed)
}

// 0x007F1EAC
template oml::framework::Process* oml::framework::Process::Create<BsMenuSantaBagSelect>();
