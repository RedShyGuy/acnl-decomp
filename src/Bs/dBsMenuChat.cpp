#include "Bs/dBsMenuChat.h"
#include "Bs/dBsBalloonChat.h"

#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsMenuTab.h"
#include "Bs/dBsSkb.h"
#include "netgame/dGameGlobals.h"
#include "netgame/netgame_Api.h"
#include "Other/dProcMgr.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordCPtr.h"
#include "sys/dSwkbd.h"
#include "sys/dTextManager.h"

// 0x00849D40
const BsMenuChat::Info BsMenuChat::s_StateInfos[6] = {
    {"window In", &BsMenuChat::Trans_WindowIn, &BsMenuChat::State_WindowIn},
    {"window Out", &BsMenuChat::Trans_WindowOut, &BsMenuChat::State_WindowOut},
    {"Wait", &BsMenuChat::Trans_Wait, &BsMenuChat::State_Wait},
    {"send", &BsMenuChat::Trans_Send, &BsMenuChat::State_Send},
    {"send Wait", &BsMenuChat::Trans_SendWait, &BsMenuChat::State_SendWait},
    {"window Out wait", &BsMenuChat::Trans_WindowOutWait, &BsMenuChat::State_WindowOutWait},
};

// 0x001938DC Wait
void BsMenuChat::Trans_Wait()
{
    // empty (in the original too)
}

// 0x001938E0 window In
void BsMenuChat::State_WindowIn()
{
    if ((BsMenuTab::s_Flags & BsMenuTab::FLAG_80) != 0) {
        m_pSkb->SetInputEnabled(false);
        Change(&BsMenuChat::State_Wait);
    }
}

// 0x00193920 window In
void BsMenuChat::Trans_WindowIn()
{
    m_pSkb = static_cast<BsSkb*>(ProcMgr::Create(PROC_BS_SKB, this, 0, PROC_TYPE_BASE));
    BsMenuTab::s_Flags &= ~BsMenuTab::FLAG_80;
}

// 0x00193960 window Out
void BsMenuChat::State_WindowOut()
{
    if (BsSkb::s_pInstance == NULL) {
        Stop();
    }
}

// 0x00193A18 window Out
void BsMenuChat::Trans_WindowOut()
{
    if (m_pSkb != NULL && BsSkb::s_pInstance != NULL) {
        m_pSkb->OnClose();
    }
}

// 0x00193A48 window Out wait
void BsMenuChat::State_WindowOutWait()
{
    if (m_pSkb != NULL && BsSkb::s_pInstance != NULL) {
        Change(&BsMenuChat::State_WindowOut);
    }
}

// 0x001937F4 Wait
void BsMenuChat::State_Wait()
{
    if ((BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) != 0) {
        if (m_pSkb == NULL || BsSkb::s_pInstance == NULL) {
            Change(&BsMenuChat::State_WindowOutWait);
            return;
        }
        Change(&BsMenuChat::State_WindowOut);
        return;
    }
    // the buttons of the menu follow the input of the keyboard
    if ((BsMenuTab::s_Flags & BsMenuTab::DO_NOT_UPDATE_BUTTONS) != 0) {
        if (BsSkb::s_pInstance->m_IsInputEnabled == false) {
            BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        }
    } else if (BsSkb::s_pInstance->m_IsInputEnabled == true) {
        BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    }
    if (!sys::g_IsFinished) {
        return;
    }
    switch (sys::g_KeyboardParam.result) {
    case sys::KEYBOARD_RESULT_CANCEL:
        Change(&BsMenuChat::State_WindowOut);
        break;
    case sys::KEYBOARD_RESULT_OK:
        Change(&BsMenuChat::State_Send);
        break;
    }
}

// 0x0019397C send
void BsMenuChat::State_Send()
{
    if (!m_pSkb->IsTextOutDone()) {
        return;
    }
    if (BsBalloonChat::s_pInstance != NULL) {
        const script::WordCPtr text(reinterpret_cast<const char16*>(m_Text.getCString()), TEXT_SIZE);
        BsBalloonChat::s_pInstance->ShowChat(&text);
    }
    sys::g_pTextManager->SetText(NULL, -1);
    Change(&BsMenuChat::State_SendWait);
}

// 0x00193A84 send Wait
void BsMenuChat::State_SendWait()
{
    if (m_pSkb->IsTextInDone()) {
        m_pSkb->SetInputEnabled(false);
        sys::SetFinished(false, sys::KEYBOARD_RESULT_NONE);
        Change(&BsMenuChat::State_Wait);
    }
}

// 0x00193ACC window Out wait
void BsMenuChat::Trans_WindowOutWait()
{
    // empty (in the original too)
}

// 0x00193AD0 slot 0x0C
oml::framework::Result BsMenuChat::Initialize()
{
    sys::KeyboardParam& param = sys::g_KeyboardParam;
    param._unknown0x004 = 1;
    param._unknown0x115[5] = 0;
    param._unknown0x115[7] = 1;
    param.acceptMode = 2;
    param.flags = 0;
    param.maxLength = TEXT_LENGTH_MAX;
    param.isNewlineAllowed = false;
    param.isFullWidthMask = false;
    if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH) {
        param.flags = sys::KeyboardParam::FLAG_CHECK_NUMBERS;
    }
    sys::g_KeyboardKind = sys::KEYBOARD_KIND_CHAT;
    BsMenuMgr::Func6D32A0();
    g_Unknown98D508[0] = SYS_2D_UI_BUTTON_CLOSE;
    g_Unknown98D508[1] = SYS_2D_UI_BUTTON_CHAT_SEND;
    g_Unknown95F320 = 0;
    m_Text.clear();
    sys::g_pInitialText = NULL;
    sys::g_pTextBuffer = const_cast<wchar_t*>(m_Text.getCString());
    sys::g_IsBufferOwned = false;
    Start("BsMenuChat", s_StateInfos, 6);
    BsMenuMgr::s_pInstance->m_pBsMenuChat = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00193C3C slot 0x24
oml::framework::Result BsMenuChat::Calc()
{
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00193CCC slot 0x18
oml::framework::Result BsMenuChat::Finalize()
{
    BsMenuMgr::s_pInstance->m_pBsMenuChat = NULL;
    g_Unknown95F320 = 1;
    m_pSkb = NULL;
    sys::g_KeyboardKind = sys::KEYBOARD_KIND_NONE;
    BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00193D20
BsMenuChat::BsMenuChat() : m_pSkb(NULL)
{
}

// 0x00193DF0 slot 0x00
// 0x00193DCC (deleting dtor)
// 0x00776E1C (thunk)
// 0x00776DF8 (deleting thunk)
BsMenuChat::~BsMenuChat()
{
    // (only the members are destroyed)
}

// 0x0057FC78 send Wait
void BsMenuChat::Trans_SendWait()
{
    m_pSkb->StartTextIn();
}

// 0x00580F58 send
void BsMenuChat::Trans_Send()
{
    m_pSkb->StartTextOut();
    m_pSkb->SetInputEnabled(true);
}
