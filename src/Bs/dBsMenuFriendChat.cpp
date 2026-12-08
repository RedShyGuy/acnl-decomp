#include "Bs/dBsMenuFriendChat.h"
#include "Bs/dBsBalloonChat.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsSkb.h"
#include "netgame/dAvatarId.h"
#include "netgame/dGameGlobals.h"
#include "netgame/dNetGameMgr.h"
#include "Other/dProcMgr.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordCPtr.h"
#include "sys/dSwkbd.h"

namespace {
// m_Step
const s32 STEP_OUT = 1;
} // namespace

// 0x009509E8
u8 BsMenuFriendChat::s_IsOpen;
// 0x00950710
s32 g_BestFriendIndex = -1;

// 0x007F01C0
template oml::framework::Process* oml::framework::Process::Create<BsMenuFriendChat>();

// 0x002AE4C4 slot 0x0C
oml::framework::Result BsMenuFriendChat::Initialize()
{
    sys::KeyboardParam& param = sys::g_KeyboardParam;
    param._unknown0x004 = 1;
    param._unknown0x115[5] = 0;
    param._unknown0x115[7] = 1;
    param.acceptMode = 2;
    param.maxLength = TEXT_LENGTH_MAX;
    param.flags = 0;
    param.isNewlineAllowed = false;
    param.isFullWidthMask = false;
    sys::g_KeyboardKind = sys::KEYBOARD_KIND_FRIEND_CHAT;
    BsMenuMgr::Func6D32A0();
    g_Unknown98D508[0] = SYS_2D_UI_BUTTON_CLOSE;
    g_Unknown98D508[1] = SYS_2D_UI_BUTTON_CHAT_SEND;
    m_Text.clear();
    sys::g_pInitialText = NULL;
    sys::g_pTextBuffer = const_cast<wchar_t*>(m_Text.getCString());
    sys::g_IsBufferOwned = false;
    m_pSkb = static_cast<BsSkb*>(ProcMgr::Create(PROC_BS_SKB, this, 0, PROC_TYPE_BASE));
    BsHandCursor* cursor = BsMenuMgr::Get()->m_pBsHandCursor;
    cursor->m_IsLocked = true;
    cursor->Disable();
    BsMenuMgr::Get()->m_HandMode = 1;
    s_IsOpen = 1;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AE5CC slot 0x24
oml::framework::Result BsMenuFriendChat::Calc()
{
    if (m_Step == STEP_OUT) {
        if (BsSkb::s_pInstance == NULL) {
            Stop();
        }
        return oml::framework::RESULT_SUCCESS;
    }
    if (!sys::g_IsFinished) {
        return oml::framework::RESULT_SUCCESS;
    }
    switch (sys::g_KeyboardParam.result) {
    case sys::KEYBOARD_RESULT_OK: {
        const s32 index = g_BestFriendIndex;
        netgame::NetGameMgr* mgr = netgame::NetGameMgr::s_pInstance;
        if (index != -1) {
            netgame::Principal principal;
            mgr->m_FriendListMgr.GetBestFriend(&principal, index);
            netgame::NetGameMgr::s_pInstance->SendBestFriendText(m_Text, &principal);
        } else {
            mgr->SendBestFriendTextToAll(m_Text);
        }
        const script::WordCPtr text(reinterpret_cast<const char16*>(m_Text.getCString()), TEXT_SIZE);
        BsBalloonChat::s_pInstance->ShowFriendChat(&text, index != -1);
        sys::SetFinished(false, sys::KEYBOARD_RESULT_NONE);
        m_pSkb->OnClose();
        m_Step++;
        break;
    }
    case sys::KEYBOARD_RESULT_CANCEL:
        m_pSkb->OnClose();
        m_Step++;
        break;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AE758 slot 0x18
oml::framework::Result BsMenuFriendChat::Finalize()
{
    g_Unknown95F320 = 1;
    BsMenuMgr::Get()->m_pBsHandCursor->m_IsLocked = false;
    m_pSkb = NULL;
    s_IsOpen = 0;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AE798
BsMenuFriendChat::BsMenuFriendChat() : m_pSkb(NULL), m_Step(0)
{
}

// 0x002AE830 slot 0x00
// 0x002AE814 (deleting dtor)
BsMenuFriendChat::~BsMenuFriendChat()
{
    // (only the members are destroyed)
}
