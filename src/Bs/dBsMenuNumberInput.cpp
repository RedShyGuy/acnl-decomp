#include "Bs/dBsMenuNumberInput.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Other/dControl2Button.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "Sound/dSoundLabel.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"

namespace {
// the largest values of the kinds
const u64 MAX_QUANTITY = 999;
const u64 MAX_PRICE = 999999;
const u64 MAX_PIN = 9999;
const u64 MAX_ADDRESS = 999999999999ULL;
// the digits of the PIN and the dream address
const s8 PIN_DIGITS = 4;
const s8 ADDRESS_DIGITS = 12;
// the frames of the character icon of the title (ComTitle::Set)
const s32 ICON_QUANTITY = 16;
const s32 ICON_PRICE = 11;
const s32 ICON_BELLS = 23;
const s32 ICON_PIN = 32;
const s32 ICON_ADDRESS = 17;
} // namespace

// 0x00951008
u8 BsMenuNumberInput::s_IsOpen;

// 0x0085356C
const BsMenuNumberInput::Info BsMenuNumberInput::s_StateInfos[6] = {
    {"window In", &BsMenuNumberInput::Trans_WindowIn, &BsMenuNumberInput::State_WindowIn},
    {"window Out", &BsMenuNumberInput::Trans_WindowOut, &BsMenuNumberInput::State_WindowOut},
    {"button In", &BsMenuNumberInput::Trans_ButtonIn, &BsMenuNumberInput::State_ButtonIn},
    {"button Out", &BsMenuNumberInput::Trans_ButtonOut, &BsMenuNumberInput::State_ButtonOut},
    {"Wait", &BsMenuNumberInput::Trans_Wait, &BsMenuNumberInput::State_Wait},
    {"待機", &BsMenuNumberInput::Trans_Idle, &BsMenuNumberInput::State_Idle},
};

// 0x007F09CC
template oml::framework::Process* oml::framework::Process::Create<BsMenuNumberInput>();

// 0x002C8CE8 待機
void BsMenuNumberInput::State_Idle()
{
    // empty (in the original too)
}

// 0x002C8CEC 待機
void BsMenuNumberInput::Trans_Idle()
{
    // empty (in the original too)
}

// 0x002C8CF0 button In
void BsMenuNumberInput::State_ButtonIn()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuNumberInput::State_Wait);
    }
}

// 0x002C8D24 window In
void BsMenuNumberInput::State_WindowIn()
{
    if (!m_Title.IsBusy() && !m_Tenkey.IsBusy()) {
        Change(&BsMenuNumberInput::State_ButtonIn);
    }
}

// 0x002C8D68 button In
void BsMenuNumberInput::Trans_ButtonIn()
{
    // OK waits for all digits
    if (m_Kind == ComTitle::KIND_PIN || m_Kind == ComTitle::KIND_ADDRESS) {
        m_Button.m_Control.SetButtonDisabled(Control2Button::BUTTON_RIGHT, true);
    }
    m_Button.m_Control.StartIn();
}

// 0x002C8DA0 button Out
void BsMenuNumberInput::State_ButtonOut()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuNumberInput::State_WindowOut);
    }
}

// 0x002C8DD4 window Out
void BsMenuNumberInput::State_WindowOut()
{
    if (!m_Title.IsBusy() && !m_Tenkey.IsBusy()) {
        Change(&BsMenuNumberInput::State_Idle);
        StopSelf();
    }
}

// 0x002C8E24 button Out
void BsMenuNumberInput::Trans_ButtonOut()
{
    m_Button.m_Control.StartOut();
}

// 0x002C8E30 Wait
void BsMenuNumberInput::State_Wait()
{
    const u8 kind = m_Kind;
    ControlButtonBase& control = m_Button.m_Control;
    if (control.IsSelectOkDone() || control.IsSelectOkOngoing()) {
        m_Tenkey.Disable();
    }
    if (!control.IsSelectOkDone()) {
        m_Title.SetNumber(m_Tenkey.m_Value, m_Tenkey.GetNextDigitNum());
        return;
    }
    m_Result = control.GetDecidedIndex();
    if (control.GetDecidedIndex() == Control2Button::BUTTON_RIGHT) {
        switch (kind) {
        case ComTitle::KIND_PIN:
            BsMenuMgr::SetDigits(m_Tenkey.m_Value);
            break;
        case ComTitle::KIND_ADDRESS:
            BsMenuMgr::s_InputAddress = m_Tenkey.m_Value;
            break;
        default:
            BsMenuMgr::s_InputNumber = m_Tenkey.m_Value;
            if (m_Tenkey.m_Value == 0) {
                m_Result = Control2Button::BUTTON_LEFT;
            }
            break;
        }
    }
    Change(&BsMenuNumberInput::State_ButtonOut);
}

// 0x002C8F54 Wait
void BsMenuNumberInput::Trans_Wait()
{
    // empty (in the original too)
}

// 0x002C8F58 slot 0x30
oml::framework::Result BsMenuNumberInput::Draw()
{
    m_Title.Draw();
    m_Tenkey.Draw();
    m_Button.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C8F88 slot 0x0C
oml::framework::Result BsMenuNumberInput::Initialize()
{
    bool isRead = m_Tenkey.ReadArchive();
    isRead &= m_Button.ReadArchive();
    if (!(m_Title.ReadArchive() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    m_Tenkey.Setup();
    m_Title.Setup();
    m_Button.Setup();
    m_SeOk = SE_SYS_DECIDE;
    SetupKind();
    m_Button.m_Control.SetDecide(false, true);
    m_Button.m_Control.SetText(SYS_2D_UI_BUTTON_QUIT, BsMenuMgr::s_MenuArg, "SYS_2D_UI");
    m_Button.m_Control.SetSeOk(SE_SYS_CANCEL, m_SeOk);
    m_Button.m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR |
                                  ButtonActionControl::ENABLE_NODE_SHORTCUT;
    s_IsOpen = 1;
    Start("BsMenuNumberInput", s_StateInfos, 6);
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C9104 slot 0x24
oml::framework::Result BsMenuNumberInput::Calc()
{
    ButtonActionControl& tenkeyControl = m_Tenkey.m_Control;
    if (!tenkeyControl.IsSelectOkDone() && !tenkeyControl.IsSelectOkOngoing()) {
        m_Button.Update();
    }
    if (m_Button.m_Control.IsSelectingOk()) {
        // the button was chosen: no more digits
        m_Tenkey.Disable();
        BsHandCursor* cursor = BsMenuMgr::Get()->m_pBsHandCursor;
        cursor->m_IsLocked = true;
        cursor->Disable();
    }
    m_Tenkey.Update();
    if (::state::Mode<BsMenuNumberInput>::GetState() == &BsMenuNumberInput::State_Wait &&
        (m_Kind == ComTitle::KIND_PIN || m_Kind == ComTitle::KIND_ADDRESS)) {
        // OK only with all digits
        const s8 digits = m_Kind == ComTitle::KIND_PIN ? PIN_DIGITS : ADDRESS_DIGITS;
        s8 isOkDisabled = true;
        if (m_Tenkey.GetNextDigitNum() == digits) {
            isOkDisabled = false;
        } else if (m_Button.m_Control.GetSelectedIndex() == Control2Button::BUTTON_RIGHT) {
            m_Button.m_Control.Reset();
            m_Button.m_Control.UnselectActive();
            m_Button.m_Control.ResetSelectAll();
        }
        if (m_IsOkDisabled != isOkDisabled) {
            m_IsOkDisabled = isOkDisabled;
            m_Button.m_Control.SetButtonDisabled(Control2Button::BUTTON_RIGHT, isOkDisabled);
            m_Button.Update();
        }
    }
    m_Title.Update();
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C931C slot 0x18
oml::framework::Result BsMenuNumberInput::Finalize()
{
    m_Title.Finalize();
    m_Tenkey.Finalize();
    m_Button.Finalize();
    BsMenuMgr::s_Result = m_Result;
    BsMenuMgr::Get()->m_pBsHandCursor->m_IsLocked = false;
    s_IsOpen = 0;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C9380 (name is ours)
void BsMenuNumberInput::SetupKind()
{
    const u8 kind = m_Kind;
    u64 max = 0;
    switch (kind) {
    case ComTitle::KIND_TURNIPS:
        max = MAX_QUANTITY;
        m_Title.Set(kind, ICON_QUANTITY, SYS_2D_UI_TITLE_HOW_MANY);
        m_SeOk = SE_SYS_DECIDE;
        break;
    case ComTitle::KIND_BELLS:
        max = MAX_PRICE;
        m_Title.Set(kind, ICON_PRICE, SYS_2D_UI_TITLE_SELL_PRICE);
        m_Title.SetNumber(BsMenuMgr::s_InputNumber, m_Tenkey.GetNextDigitNum());
        m_Tenkey.m_Value = static_cast<s32>(BsMenuMgr::s_InputNumber);
        m_SeOk = SE_SYS_DECIDE_L;
        break;
    case ComTitle::KIND_BELLS_2: {
        // at most the bells of the wallet
        SvPlayer* player = g_PlayerWork.own.pPlayer;
        // (the argument of a removed debug output)
        const s32 limit = NextPwpAccessor::Get()->GetRemainingBells();
        const s32 wallet = player != NULL ? GetBellsInPockets(&player->inventory) : 0;
        max = wallet > limit ? limit : wallet;
        m_Title.Set(kind, ICON_BELLS, SYS_2D_UI_NUMBER_INPUT_BELLS_2_TITLE);
        m_SeOk = SE_SYS_DECIDE_L;
        break;
    }
    case ComTitle::KIND_PIN:
        max = MAX_PIN;
        m_Title.Set(kind, ICON_PIN, SYS_2D_UI_TITLE_ENTER_PIN);
        m_Tenkey.SetDigitMode(PIN_DIGITS);
        m_Tenkey.m_IsSecret = true;
        break;
    case ComTitle::KIND_ADDRESS:
        max = MAX_ADDRESS;
        m_Title.Set(kind, ICON_ADDRESS, SYS_2D_UI_TITLE_DREAM_ADDRESS);
        m_Tenkey.SetDigitMode(ADDRESS_DIGITS);
        break;
    }
    m_Tenkey.m_Max = max;
}

// 0x002C953C slot 0x00
// 0x002C952C (deleting dtor)
// 0x00777798 (thunk)
// 0x00777784 (deleting thunk)
BsMenuNumberInput::~BsMenuNumberInput()
{
    // (only the members are destroyed)
}
