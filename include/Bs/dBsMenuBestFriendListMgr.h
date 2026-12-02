#pragma once

#include "decomp.h"
#include "Other/dMenuBase.h"
#include "state/dMode.h"

// The flow of the best friends menu: it opens BsMenuBestFriendList and, after what was chosen in it (s_Request), the chat
// log, the passport of the friend, the chat or the PIN input (a wrong PIN shows a dialog and asks again), then the list
// again. Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 23BsMenuBestFriendListMgr @ 0x008CCE98
// vtable 0x008F7090 (vptr 0x008F7098), offset_to_top 0, 25 entries
// vtable 0x008F70FC (vptr 0x008F7104), offset_to_top -40, 3 entries
class BsMenuBestFriendListMgr : public ::MenuBase, public ::state::Mode<BsMenuBestFriendListMgr>
{
public:
    // what BsMenuBestFriendList asks for when it closes (s_Request)
    enum Request : u8
    {
        REQUEST_NONE = 0,
        REQUEST_CHAT_LOG = 1,
        REQUEST_PASSPORT = 2,
        REQUEST_CHAT = 3,
        REQUEST_INPUT_PIN = 4,
    };

    BsMenuBestFriendListMgr(); // 0x00333F84 (name after the RTTI)
    // 0x00333FD4 (deleting dtor)
    // 0x00777D28 (thunk)
    // 0x00777D14 (deleting thunk)
    virtual ~BsMenuBestFriendListMgr(); // 0x006AB504 slot 0x00
    oml::framework::Result Initialize() override; // 0x00333E2C slot 0x0C
    oml::framework::Result Finalize() override; // 0x00333F6C slot 0x18
    oml::framework::Result Calc() override; // 0x00333EDC slot 0x24
    oml::framework::Result Draw() override; // 0x00333E24 slot 0x30

    // the states (names from the table)
    void State_RequestBestFriendList(); // 0x00333D8C RequestBestFriendList
    void Trans_RequestBestFriendList(); // 0x00333DE8 RequestBestFriendList
    void State_WaitOpenBestFriendList(); // 0x00333DF0 WaitOpenBestFriendList
    void Trans_WaitOpenBestFriendList(); // 0x00333E20 WaitOpenBestFriendList
    void State_BestFriendList(); // 0x00333B3C BestFriendList
    void Trans_BestFriendList(); // 0x00333C0C BestFriendList
    void State_RequestFriendChatLog(); // 0x00333D5C RequestFriendChatLog
    void Trans_RequestFriendChatLog(); // 0x00333D88 RequestFriendChatLog
    void State_WaitOpenFriendChatLog(); // 0x00333DB8 WaitOpenFriendChatLog
    void Trans_WaitOpenFriendChatLog(); // 0x00333DEC WaitOpenFriendChatLog
    void State_FriendChatLog(); // 0x00333A70 FriendChatLog
    void Trans_FriendChatLog(); // 0x00333AE0 FriendChatLog
    void State_RequestPassport(); // 0x00333C5C RequestPassport
    void Trans_RequestPassport(); // 0x00333C8C RequestPassport
    void State_WaitOpenPassport(); // 0x00333CC0 WaitOpenPassport
    void Trans_WaitOpenPassport(); // 0x00333CF4 WaitOpenPassport
    void State_Passport(); // 0x003339E4 Passport
    void Trans_Passport(); // 0x00333A28 Passport
    void State_RequestFriendChat(); // 0x00333CF8 RequestFriendChat
    void Trans_RequestFriendChat(); // 0x00333D24 RequestFriendChat
    void State_WaitOpenFriendChat(); // 0x00333D28 WaitOpenFriendChat
    void Trans_WaitOpenFriendChat(); // 0x00333D58 WaitOpenFriendChat
    void State_FriendChat(); // 0x00333A2C FriendChat
    void Trans_FriendChat(); // 0x00333A6C FriendChat
    void State_RequestInputPIN(); // 0x00333C24 RequestInputPIN
    void Trans_RequestInputPIN(); // 0x00333C88 RequestInputPIN
    void State_WaitOpenInputPIN(); // 0x00333C90 WaitOpenInputPIN
    void Trans_WaitOpenInputPIN(); // 0x00333CF0 WaitOpenInputPIN
    void State_InputPIN(); // 0x00333950 InputPIN
    void Trans_InputPIN(); // 0x00333A24 InputPIN
    void State_RequestDialog(); // 0x00333AB0 RequestDialog
    void Trans_RequestDialog(); // 0x00333AE4 RequestDialog
    void State_WaitOpenDialog(); // 0x00333BE0 WaitOpenDialog
    void Trans_WaitOpenDialog(); // 0x00333C20 WaitOpenDialog
    void State_Dialog(); // 0x00333920 Dialog
    void Trans_Dialog(); // 0x0033394C Dialog
    void State_Idle(); // 0x00333918 Idle
    void Trans_Idle(); // 0x0033391C Idle

    static const Info s_StateInfos[19]; // 0x00848C1C
    // the menu is open
    static u8 s_IsOpen; // 0x00950708
    static u8 s_Request; // 0x00950709 Request
    static u32 s_Unknown95070C; // 0x0095070C (cleared by Initialize)
};
ASSERT_SIZE(BsMenuBestFriendListMgr, 0x4C);
