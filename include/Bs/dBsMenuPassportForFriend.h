#pragma once

#include "decomp.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dMenuBase.h"
#include "Other/dPassport.h"
#include "state/dMode.h"
#include "Sv/dSvPersonalId.h"

// The passport of a best friend (g_BestFriendIndex in SvBestFriendList) with the buttons Close and Erase: Erase asks
// whether the friend is removed from the list (FriendListMgr::RemoveBestFriend) and tells it when it is done. Class name
// from the RTTI, the state names from the table, all other names are ours.
// RTTI 23BsMenuPassportForFriend @ 0x008CCEB8
// vtable 0x008F7110 (vptr 0x008F7118), offset_to_top 0, 25 entries
// vtable 0x008F717C (vptr 0x008F7184), offset_to_top -40, 3 entries
class BsMenuPassportForFriend : public ::MenuBase, public ::state::Mode<BsMenuPassportForFriend>
{
public:
    BsMenuPassportForFriend(); // 0x00334DAC (name after the RTTI)
    // 0x00334E94 (deleting dtor)
    // 0x00777DD0 (thunk)
    // 0x00777D30 (deleting thunk)
    virtual ~BsMenuPassportForFriend(); // 0x00334F3C slot 0x00
    oml::framework::Result Initialize() override; // 0x00334B94 slot 0x0C
    oml::framework::Result Finalize() override; // 0x00334D70 slot 0x18
    oml::framework::Result Calc() override; // 0x00334CD0 slot 0x24
    oml::framework::Result Draw() override; // 0x00334B68 slot 0x30

    // the states (names from the table)
    void State_PassportDataSet(); // 0x00334B2C PassportDataSet
    // (a nop entry that falls into SetPassportData)
    void Trans_PassportDataSet(); // 0x0033431C PassportDataSet
    void State_In(); // 0x0033455C In
    void Trans_In(); // 0x00334624 In
    void State_Neutral(); // 0x003340A4 Neutral
    void Trans_Neutral(); // 0x003342E0 Neutral
    void State_Out(); // 0x00334770 Out
    void Trans_Out(); // 0x0033483C Out
    void State_DialogIn(); // 0x00334530 DialogIn
    void Trans_DialogIn(); // 0x003345F8 DialogIn
    void State_Dialog(); // 0x00333FEC Dialog
    void Trans_Dialog(); // 0x003340A0 Dialog
    void State_SetNextDialog(); // 0x00334A1C SetNextDialog
    void Trans_SetNextDialog(); // 0x00334A9C SetNextDialog
    void State_DeleteFriend(); // 0x00334954 DeleteFriend
    void Trans_DeleteFriend(); // 0x003349F8 DeleteFriend
    void State_CommonButtonIn(); // 0x00334AA0 CommonButtonIn
    void Trans_CommonButtonIn(); // 0x00334AE0 CommonButtonIn
    void State_CommonButtonOut(); // 0x00334AEC CommonButtonOut
    void Trans_CommonButtonOut(); // 0x00334B5C CommonButtonOut
    void State_Idle(); // 0x00333FE4 Idle
    void Trans_Idle(); // 0x00333FE8 Idle

    // the profile and the comment of the best friend into the passport
    void SetPassportData(); // 0x00334320

    static const Info s_StateInfos[11]; // 0x008537FC
    // the menu is open
    static u8 s_IsOpen; // 0x00951019

    Passport m_Passport;                       // 0x004C
    SvPersonalId m_FriendId;                   // 0x6B48 the friend (the word of the dialogs)
    ComButton2Lyt m_Buttons;                   // 0x6B78 Close / Erase
    Func m_pYesState;                          // 0x7A58 the state after the right button of the dialog (NULL: none)
    Func m_pNoState;                           // 0x7A60 the state after the left button of the dialog (NULL: none)
};
ASSERT_OFFSET(BsMenuPassportForFriend, m_Passport, 0x4C);
ASSERT_OFFSET(BsMenuPassportForFriend, m_FriendId, 0x6B48);
ASSERT_OFFSET(BsMenuPassportForFriend, m_Buttons, 0x6B78);
ASSERT_OFFSET(BsMenuPassportForFriend, m_pYesState, 0x7A58);
ASSERT_SIZE(BsMenuPassportForFriend, 0x7A68);
