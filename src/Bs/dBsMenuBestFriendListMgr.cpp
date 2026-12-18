#include "Bs/dBsMenuBestFriendListMgr.h"

#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsMenuBestFriendList.h"
#include "Bs/dBsMenuFriendChat.h"
#include "Bs/dBsMenuFriendChatLog.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuNumberInput.h"
#include "Bs/dBsMenuPassportForFriend.h"
#include "Bs/dBsMenuTab.h"
#include "Other/dComDialogA.h"
#include "Other/dControl2Button.h"
#include "Sv/dSvShared.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"

namespace {
// the argument of the PIN input
const u32 INPUT_PIN_ARG = 79;
} // namespace

// 0x00950708
u8 BsMenuBestFriendListMgr::s_IsOpen;
// 0x00950709
u8 BsMenuBestFriendListMgr::s_Request;
// 0x0095070C
u32 BsMenuBestFriendListMgr::s_Unknown95070C;

// 0x00848C1C
const BsMenuBestFriendListMgr::Info BsMenuBestFriendListMgr::s_StateInfos[19] = {
    {"RequestBestFriendList", &BsMenuBestFriendListMgr::Trans_RequestBestFriendList,
     &BsMenuBestFriendListMgr::State_RequestBestFriendList},
    {"WaitOpenBestFriendList", &BsMenuBestFriendListMgr::Trans_WaitOpenBestFriendList,
     &BsMenuBestFriendListMgr::State_WaitOpenBestFriendList},
    {"BestFriendList", &BsMenuBestFriendListMgr::Trans_BestFriendList, &BsMenuBestFriendListMgr::State_BestFriendList},
    {"RequestFriendChatLog", &BsMenuBestFriendListMgr::Trans_RequestFriendChatLog,
     &BsMenuBestFriendListMgr::State_RequestFriendChatLog},
    {"WaitOpenFriendChatLog", &BsMenuBestFriendListMgr::Trans_WaitOpenFriendChatLog,
     &BsMenuBestFriendListMgr::State_WaitOpenFriendChatLog},
    {"FriendChatLog", &BsMenuBestFriendListMgr::Trans_FriendChatLog, &BsMenuBestFriendListMgr::State_FriendChatLog},
    {"RequestPassport", &BsMenuBestFriendListMgr::Trans_RequestPassport, &BsMenuBestFriendListMgr::State_RequestPassport},
    {"WaitOpenPassport", &BsMenuBestFriendListMgr::Trans_WaitOpenPassport,
     &BsMenuBestFriendListMgr::State_WaitOpenPassport},
    {"Passport", &BsMenuBestFriendListMgr::Trans_Passport, &BsMenuBestFriendListMgr::State_Passport},
    {"RequestFriendChat", &BsMenuBestFriendListMgr::Trans_RequestFriendChat,
     &BsMenuBestFriendListMgr::State_RequestFriendChat},
    {"WaitOpenFriendChat", &BsMenuBestFriendListMgr::Trans_WaitOpenFriendChat,
     &BsMenuBestFriendListMgr::State_WaitOpenFriendChat},
    {"FriendChat", &BsMenuBestFriendListMgr::Trans_FriendChat, &BsMenuBestFriendListMgr::State_FriendChat},
    {"RequestInputPIN", &BsMenuBestFriendListMgr::Trans_RequestInputPIN, &BsMenuBestFriendListMgr::State_RequestInputPIN},
    {"WaitOpenInputPIN", &BsMenuBestFriendListMgr::Trans_WaitOpenInputPIN,
     &BsMenuBestFriendListMgr::State_WaitOpenInputPIN},
    {"InputPIN", &BsMenuBestFriendListMgr::Trans_InputPIN, &BsMenuBestFriendListMgr::State_InputPIN},
    {"RequestDialog", &BsMenuBestFriendListMgr::Trans_RequestDialog, &BsMenuBestFriendListMgr::State_RequestDialog},
    {"WaitOpenDialog", &BsMenuBestFriendListMgr::Trans_WaitOpenDialog, &BsMenuBestFriendListMgr::State_WaitOpenDialog},
    {"Dialog", &BsMenuBestFriendListMgr::Trans_Dialog, &BsMenuBestFriendListMgr::State_Dialog},
    {"Idle", &BsMenuBestFriendListMgr::Trans_Idle, &BsMenuBestFriendListMgr::State_Idle},
};

// 0x007F2678
template oml::framework::Process* oml::framework::Process::Create<BsMenuBestFriendListMgr>();

// 0x00333918 Idle
void BsMenuBestFriendListMgr::State_Idle()
{
    // empty (in the original too)
}

// 0x0033391C Idle
void BsMenuBestFriendListMgr::Trans_Idle()
{
    // empty (in the original too)
}

// 0x00333920 Dialog
void BsMenuBestFriendListMgr::State_Dialog()
{
    // the PIN is asked again
    if (BsCommonDialog::GetInstance() == NULL) {
        Change(&BsMenuBestFriendListMgr::State_RequestInputPIN);
    }
}

// 0x0033394C Dialog
void BsMenuBestFriendListMgr::Trans_Dialog()
{
    // empty (in the original too)
}

// 0x00333950 InputPIN
void BsMenuBestFriendListMgr::State_InputPIN()
{
    if (BsMenuNumberInput::s_IsOpen) {
        return;
    }
    if (BsMenuMgr::s_Result != Control2Button::BUTTON_LEFT) {
        if (!Func23CB14(&BsMenuMgr::s_Unknown950D70)) {
            // a wrong PIN
            Change(&BsMenuBestFriendListMgr::State_RequestDialog);
            return;
        }
        SetSharedUnk_0x1_0(1);
        SetSharedTransferableId(1);
    }
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_ALL_TOP_TABS_IN;
    Change(&BsMenuBestFriendListMgr::State_RequestBestFriendList);
}

// 0x003339E4 Passport
void BsMenuBestFriendListMgr::State_Passport()
{
    if (BsMenuPassportForFriend::s_IsOpen) {
        return;
    }
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_ALL_TOP_TABS_IN;
    Change(&BsMenuBestFriendListMgr::State_RequestBestFriendList);
}

// 0x00333A24 InputPIN
void BsMenuBestFriendListMgr::Trans_InputPIN()
{
    // empty (in the original too)
}

// 0x00333A28 Passport
void BsMenuBestFriendListMgr::Trans_Passport()
{
    // empty (in the original too)
}

// 0x00333A2C FriendChat
void BsMenuBestFriendListMgr::State_FriendChat()
{
    if (BsMenuFriendChat::s_IsOpen) {
        return;
    }
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_ALL_TOP_TABS_IN;
    Change(&BsMenuBestFriendListMgr::State_RequestBestFriendList);
}

// 0x00333A6C FriendChat
void BsMenuBestFriendListMgr::Trans_FriendChat()
{
    // empty (in the original too)
}

// 0x00333A70 FriendChatLog
void BsMenuBestFriendListMgr::State_FriendChatLog()
{
    if (BsMenuFriendChatLog::s_IsOpen) {
        return;
    }
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_ALL_TOP_TABS_IN;
    Change(&BsMenuBestFriendListMgr::State_RequestBestFriendList);
}

// 0x00333AB0 RequestDialog
void BsMenuBestFriendListMgr::State_RequestDialog()
{
    if (BsMenuMgr::Func6D406C(true)) {
        Change(&BsMenuBestFriendListMgr::State_WaitOpenDialog);
    }
}

// 0x00333AE0 FriendChatLog
void BsMenuBestFriendListMgr::Trans_FriendChatLog()
{
    // empty (in the original too)
}

// 0x00333AE4 RequestDialog
void BsMenuBestFriendListMgr::Trans_RequestDialog()
{
    g_CommonDialogArg.kind = ComDialogA::KIND_ONE_BUTTON;
    g_CommonDialogArg.labels[3] = SYS_2D_UI_BUTTON_OK;
    g_CommonDialogArg.pFile = "SYS_2D_UI";
    g_CommonDialogArg.labels[0] = SYS_2D_UI_BEST_FRIEND_PIN_WRONG;
    g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
    g_CommonDialogArg.isCentered = true;
    g_CommonDialogArg.isLast = true;
    g_CommonDialogArg.isIconShown = false;
}

// 0x00333B3C BestFriendList
void BsMenuBestFriendListMgr::State_BestFriendList()
{
    if (BsMenuBestFriendList::s_IsOpen) {
        return;
    }
    switch (s_Request) {
    case REQUEST_CHAT_LOG:
        Change(&BsMenuBestFriendListMgr::State_RequestFriendChatLog);
        break;
    case REQUEST_PASSPORT:
        Change(&BsMenuBestFriendListMgr::State_RequestPassport);
        break;
    case REQUEST_CHAT:
        Change(&BsMenuBestFriendListMgr::State_RequestFriendChat);
        break;
    case REQUEST_INPUT_PIN:
        Change(&BsMenuBestFriendListMgr::State_RequestInputPIN);
        break;
    default:
        StopSelf();
        break;
    }
}

// 0x00333BE0 WaitOpenDialog
void BsMenuBestFriendListMgr::State_WaitOpenDialog()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        Change(&BsMenuBestFriendListMgr::State_Dialog);
    }
}

// 0x00333C0C BestFriendList
void BsMenuBestFriendListMgr::Trans_BestFriendList()
{
    s_Request = REQUEST_NONE;
}

// 0x00333C20 WaitOpenDialog
void BsMenuBestFriendListMgr::Trans_WaitOpenDialog()
{
    // empty (in the original too)
}

// 0x00333C24 RequestInputPIN
void BsMenuBestFriendListMgr::State_RequestInputPIN()
{
    if (BsMenuMgr::Func6D3F8C(BsMenuMgr::MENU_NUMBER_INPUT_PIN, INPUT_PIN_ARG, true)) {
        Change(&BsMenuBestFriendListMgr::State_WaitOpenInputPIN);
    }
}

// 0x00333C5C RequestPassport
void BsMenuBestFriendListMgr::State_RequestPassport()
{
    if (BsMenuMgr::OpenNextPassportForFriend()) {
        Change(&BsMenuBestFriendListMgr::State_WaitOpenPassport);
    }
}

// 0x00333C88 RequestInputPIN
void BsMenuBestFriendListMgr::Trans_RequestInputPIN()
{
    // empty (in the original too)
}

// 0x00333C8C RequestPassport
void BsMenuBestFriendListMgr::Trans_RequestPassport()
{
    // empty (in the original too)
}

// 0x00333C90 WaitOpenInputPIN
void BsMenuBestFriendListMgr::State_WaitOpenInputPIN()
{
    if (BsMenuNumberInput::s_IsOpen) {
        Change(&BsMenuBestFriendListMgr::State_InputPIN);
    }
}

// 0x00333CC0 WaitOpenPassport
void BsMenuBestFriendListMgr::State_WaitOpenPassport()
{
    if (BsMenuPassportForFriend::s_IsOpen) {
        Change(&BsMenuBestFriendListMgr::State_Passport);
    }
}

// 0x00333CF0 WaitOpenInputPIN
void BsMenuBestFriendListMgr::Trans_WaitOpenInputPIN()
{
    // empty (in the original too)
}

// 0x00333CF4 WaitOpenPassport
void BsMenuBestFriendListMgr::Trans_WaitOpenPassport()
{
    // empty (in the original too)
}

// 0x00333CF8 RequestFriendChat
void BsMenuBestFriendListMgr::State_RequestFriendChat()
{
    if (BsMenuMgr::OpenNextFriendChat()) {
        Change(&BsMenuBestFriendListMgr::State_WaitOpenFriendChat);
    }
}

// 0x00333D24 RequestFriendChat
void BsMenuBestFriendListMgr::Trans_RequestFriendChat()
{
    // empty (in the original too)
}

// 0x00333D28 WaitOpenFriendChat
void BsMenuBestFriendListMgr::State_WaitOpenFriendChat()
{
    if (BsMenuFriendChat::s_IsOpen) {
        Change(&BsMenuBestFriendListMgr::State_FriendChat);
    }
}

// 0x00333D58 WaitOpenFriendChat
void BsMenuBestFriendListMgr::Trans_WaitOpenFriendChat()
{
    // empty (in the original too)
}

// 0x00333D5C RequestFriendChatLog
void BsMenuBestFriendListMgr::State_RequestFriendChatLog()
{
    if (BsMenuMgr::OpenNextFriendChatLog()) {
        Change(&BsMenuBestFriendListMgr::State_WaitOpenFriendChatLog);
    }
}

// 0x00333D88 RequestFriendChatLog
void BsMenuBestFriendListMgr::Trans_RequestFriendChatLog()
{
    // empty (in the original too)
}

// 0x00333D8C RequestBestFriendList
void BsMenuBestFriendListMgr::State_RequestBestFriendList()
{
    if (BsMenuMgr::OpenNextBestFriendList()) {
        Change(&BsMenuBestFriendListMgr::State_WaitOpenBestFriendList);
    }
}

// 0x00333DB8 WaitOpenFriendChatLog
void BsMenuBestFriendListMgr::State_WaitOpenFriendChatLog()
{
    if (BsMenuFriendChatLog::s_IsOpen) {
        Change(&BsMenuBestFriendListMgr::State_FriendChatLog);
    }
}

// 0x00333DE8 RequestBestFriendList
void BsMenuBestFriendListMgr::Trans_RequestBestFriendList()
{
    // empty (in the original too)
}

// 0x00333DEC WaitOpenFriendChatLog
void BsMenuBestFriendListMgr::Trans_WaitOpenFriendChatLog()
{
    // empty (in the original too)
}

// 0x00333DF0 WaitOpenBestFriendList
void BsMenuBestFriendListMgr::State_WaitOpenBestFriendList()
{
    if (BsMenuBestFriendList::s_IsOpen) {
        Change(&BsMenuBestFriendListMgr::State_BestFriendList);
    }
}

// 0x00333E20 WaitOpenBestFriendList
void BsMenuBestFriendListMgr::Trans_WaitOpenBestFriendList()
{
    // empty (in the original too)
}

// 0x00333E24 slot 0x30
oml::framework::Result BsMenuBestFriendListMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00333E2C slot 0x0C
oml::framework::Result BsMenuBestFriendListMgr::Initialize()
{
    s_Unknown95070C = 0;
    Start("BsMenuBestFriendListMgr", s_StateInfos, 19);
    s_IsOpen = true;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00333EDC slot 0x24
oml::framework::Result BsMenuBestFriendListMgr::Calc()
{
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00333F6C slot 0x18
oml::framework::Result BsMenuBestFriendListMgr::Finalize()
{
    s_IsOpen = false;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00333F84 (name after the RTTI)
BsMenuBestFriendListMgr::BsMenuBestFriendListMgr()
{
    // (only the bases are constructed)
}

// 0x006AB504 slot 0x00
// 0x00333FD4 (deleting dtor)
// 0x00777D28 (thunk)
// 0x00777D14 (deleting thunk)
BsMenuBestFriendListMgr::~BsMenuBestFriendListMgr()
{
    // (only the members are destroyed)
}
