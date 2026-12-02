#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "List/dCommonScrollBar.h"
#include "List/dContentNode.h"
#include "Other/dFriendListText.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "Other/dWaitIcon.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class Group;
class Pane;
} // namespace lyt
} // namespace nw

// The list of the best friends (Layout/Friend/friend.arc): the switch of the best-friend message exchange (On/Off), the
// chat log, "Send to all" and per friend the name (chat with the friend) and the passport. The friends that are online
// blink (friend_cntnt_loop). Turning the exchange on goes through the checks of the system (local wireless, parental
// controls, the Child Online Privacy Protection restrictions with the PIN, the user agreement); every step is a common
// dialog that names what follows it (a state or an action per button, m_pNextAction for the next page). What was chosen
// goes to BsMenuBestFriendListMgr::s_Request when the menu closes. Class name from the RTTI, the state names from the
// table, all other names are ours.
// RTTI 20BsMenuBestFriendList @ 0x008CCAAC
// vtable 0x008F53F4 (vptr 0x008F53FC), offset_to_top 0, 25 entries
// vtable 0x008F5460 (vptr 0x008F5468), offset_to_top -40, 3 entries
class BsMenuBestFriendList : public ::MenuBase, public ::state::Mode<BsMenuBestFriendList>
{
public:
    static const s32 ROW_NUM = 7;
    static const s32 TOP_BUTTON_NUM = 4;
    typedef void (BsMenuBestFriendList::*Action)();

    // the buttons at the top
    enum TopButton
    {
        TOP_BUTTON_ON = 0,
        TOP_BUTTON_OFF = 1,
        TOP_BUTTON_LOG = 2,
        TOP_BUTTON_SEND_TO_ALL = 3,
    };

    BsMenuBestFriendList(); // 0x00313574 (name after the RTTI)
    // 0x00313888 (deleting dtor)
    // 0x00777A2C (thunk)
    // 0x00777A18 (deleting thunk)
    virtual ~BsMenuBestFriendList(); // 0x00313898 slot 0x00
    oml::framework::Result Initialize() override; // 0x00312D7C slot 0x0C
    oml::framework::Result Finalize() override; // 0x00313524 slot 0x18
    oml::framework::Result Calc() override; // 0x003133E0 slot 0x24
    oml::framework::Result Draw() override; // 0x00312D4C slot 0x30

    // the states (names from the table)
    void State_In(); // 0x0030DC94 In
    void Trans_In(); // 0x0030E0BC In
    void State_Neutral(); // 0x0030C634 Neutral
    void Trans_Neutral(); // 0x0030C6B4 Neutral
    void State_Out(); // 0x0030F78C Out
    void Trans_Out(); // 0x0030F908 Out
    // no best friend is registered: only the switch
    void State_Unregistration(); // 0x0030E4F0 Unregistration
    void Trans_Unregistration(); // 0x00311FF8 Unregistration
    // the exchange is on
    void State_Logon(); // 0x00309E58 Logon
    void Trans_Logon(); // 0x0030A884 Logon
    // the exchange is off
    void State_Logoff(); // 0x0030B2E0 Logoff
    void Trans_Logoff(); // 0x0030B548 Logoff
    void State_LogonWait(); // 0x0030F404 LogonWait
    void Trans_LogonWait(); // 0x0030F8D8 LogonWait
    void State_LogoffWait(); // 0x00310BAC LogoffWait
    // (armlink folded it into a nop entry of netgame::StopConnectBestFriend)
    void Trans_LogoffWait(); // 0x00627404 (folded) LogoffWait
    // the checks of the system before the exchange is turned on
    void State_CheckSequenceLogon(); // 0x003128BC CheckSequenceLogon
    void Trans_CheckSequenceLogon(); // 0x00312D48 CheckSequenceLogon
    void State_DialogRequest(); // 0x00311B94 DialogRequest
    void Trans_DialogRequest(); // 0x00311C74 DialogRequest
    void State_DialogIn(); // 0x0030DC30 DialogIn
    void Trans_DialogIn(); // 0x0030E0B4 DialogIn
    void State_Dialog(); // 0x0030AF98 Dialog
    void Trans_Dialog(); // 0x0030B468 Dialog
    void State_DialogOut(); // 0x0030EFAC DialogOut
    void Trans_DialogOut(); // 0x0030F8D4 DialogOut
    void State_FadeIn(); // 0x0030B158 FadeIn
    void Trans_FadeIn(); // 0x0030B46C FadeIn
    void State_FadeOut(); // 0x0030C3E8 FadeOut
    void Trans_FadeOut(); // 0x0030C638 FadeOut
    // the menu closes for the PIN input of BsMenuBestFriendListMgr
    void State_InputPin(); // 0x0030DC5C InputPin
    void Trans_InputPin(); // 0x0030E0B8 InputPin
    void State_Idle(); // 0x00309820 Idle
    void Trans_Idle(); // 0x00309824 Idle

    // the layouts
    DECOMP_NOINLINE void SetupPanes(); // 0x00311670
    DECOMP_NOINLINE void SetupTexts(); // 0x00305F00
    DECOMP_NOINLINE void SetupScrollBar(); // 0x00309878
    // the rows are cut at the frame N_frame_pos_00
    DECOMP_NOINLINE void UpdateScissor(); // 0x00305E34
    DECOMP_NOINLINE void SetOnText(); // 0x0030C06C
    DECOMP_NOINLINE void SetOffText(); // 0x0030CF50
    DECOMP_NOINLINE void SetSendToAllText(); // 0x0030EE10
    DECOMP_NOINLINE void SetupTopControl(); // 0x00311D88
    DECOMP_NOINLINE void SetupNameControl(); // 0x00312258
    DECOMP_NOINLINE void SetupPassportControl(); // 0x0031267C

    // the rows from the scroll (the callback of the scroll bar falls into UpdateRows)
    static void OnScrollCallback(void* container); // 0x0030FD10
    DECOMP_NOINLINE void UpdateRows(); // 0x0030FD14
    // the rows of the friends that are online blink
    DECOMP_NOINLINE void UpdateRowLoops(); // 0x00311958
    // the name button of a row (the friend is not online: disabled)
    DECOMP_NOINLINE void SetRowDisabled(bool isDisabled, s32 row); // 0x00310FDC
    // the buttons at the top (disabled: gray)
    DECOMP_NOINLINE void SetLogDisabled(bool isDisabled); // 0x0030BAC8
    DECOMP_NOINLINE void SetSendToAllDisabled(bool isDisabled); // 0x0030C6B8
    // On or Off is chosen (the chosen button cannot be pressed)
    DECOMP_NOINLINE void SelectOnOff(bool isOn); // 0x0030CEE8
    // the list is gray
    DECOMP_NOINLINE void SetListOff(bool isOff); // 0x00306128
    // the controls finish their ok animations and are reset
    DECOMP_NOINLINE void ResetControls(); // 0x0030B6C8

    // the input; true while a control is busy
    DECOMP_NOINLINE bool ProcessTopButtons(); // 0x0030E4F4
    DECOMP_NOINLINE bool ProcessNameButtons(); // 0x003108B8
    DECOMP_NOINLINE bool ProcessPassportButtons(); // 0x003114A0
    DECOMP_NOINLINE void ProcessScroll(); // 0x0030A8E4

    // the views of the list
    DECOMP_NOINLINE void ShowLogon(); // 0x0030BBA0
    DECOMP_NOINLINE void ShowOffline(); // 0x0030CB60
    DECOMP_NOINLINE void ShowConnecting(); // 0x00311214
    DECOMP_NOINLINE void ShowDisconnecting(); // 0x003118D4
    DECOMP_NOINLINE void ShowNoFriends(); // 0x0030FABC

    // the common dialogs (each opens one and sets what follows it)
    void OpenEulaRetryDialog(); // 0x00305D4C
    void OpenCheckSettingsDialog(); // 0x00306248
    void OpenIntroDialog2(); // 0x003062F4
    void OpenIntroDialog3(); // 0x00306424
    void OpenTurnOnAskDialog(); // 0x00306C94
    void OpenSeeParentalControlsDialog(); // 0x00306DBC
    void OpenEnterPinDialog(); // 0x00307030
    // the restriction can be lifted for the game (three ways after the checks in State_CheckSequenceLogon)
    void OpenRestrictedDialogA(); // 0x003073E0
    void OpenFeatureExplainDialogA(); // 0x00307484
    void OpenFeatureRestrictedDialogA(); // 0x00307500
    void OpenRestrictionExplain1DialogA(); // 0x003075F4
    void OpenRestrictionExplain2DialogA(); // 0x00307700
    void OpenRestrictionAskDialogA(); // 0x003077E0
    void OpenRestrictedDialogB(); // 0x003078E0
    void OpenFeatureExplainDialogB(); // 0x00307A24
    void OpenFeatureRestrictedDialogB(); // 0x00307A9C
    void OpenRestrictionExplain1DialogB(); // 0x00307B20
    void OpenRestrictionExplain2DialogB(); // 0x00307B98
    void OpenRestrictionsActiveDialogB(); // 0x00307C10
    void OpenRestrictionAskDialogB(); // 0x00307D08
    void OpenRestrictedDialogC(); // 0x00307FA4
    void OpenFeatureExplainDialogC(); // 0x003082F8
    void OpenFeatureRestrictedDialogC(); // 0x00308624
    void OpenRestrictionDisabledDialogC(); // 0x00308880
    void OpenOtherSystemDialogC(); // 0x00308E04
    void OpenRestrictionsActiveDialogC(); // 0x00309090
    void OpenRestrictionsDisableAskDialogC(); // 0x003091F8

    static const Info s_StateInfos[17]; // 0x008488D0
    // the menu is open
    static u8 s_IsOpen; // 0x00950704

    ssys::ma::lyt::ArcResAccReader m_Reader;      // 0x004C friend.arc
    ::Layout m_Layout;                            // 0x0294 friend
    ssys::ma::lyt::Animation m_InAnim;            // 0x03E0 friend_in
    ssys::ma::lyt::Animation m_OutAnim;           // 0x0408 friend_out
    ssys::ma::lyt::Animation m_OffAnim;           // 0x0430 friend_off (the list is gray)
    ssys::ma::lyt::Animation m_NgAnim;            // 0x0458 friend_ng (a button is gray)
    ssys::ma::lyt::Animation m_LoopAnim;          // 0x0480 friend_loop (Send to all)
    ssys::ma::lyt::Animation m_LogAnim;           // 0x04A8 friend_log (the log blinks)
    ::Layout m_ListLayout;                        // 0x04D0 friend_cntnt
    ssys::ma::lyt::Animation m_ListInAnim;        // 0x061C friend_cntnt_in
    ssys::ma::lyt::Animation m_ListOutAnim;       // 0x0644 friend_cntnt_out
    ssys::ma::lyt::Animation m_ListFadeInAnim;    // 0x066C friend_cntnt_fade_in
    ssys::ma::lyt::Animation m_ListFadeOutAnim;   // 0x0694 friend_cntnt_fade_out
    ssys::ma::lyt::Animation m_ListOffAnim;       // 0x06BC friend_cntnt_off
    ssys::ma::lyt::Animation m_ListNgAnim;        // 0x06E4 friend_cntnt_ng
    ssys::ma::lyt::Animation m_RowLoopAnims[ROW_NUM]; // 0x070C friend_cntnt_loop (the friend is online)
    ssys::ma::lyt::Animation m_SelectOkAnim;      // 0x0824 friend_cntnt_select_ok
    ButtonActionNode m_TopNodes[TOP_BUTTON_NUM];  // 0x084C B_on / B_off / B_log / B_sent
    ButtonActionControl m_TopControl;             // 0x0BCC
    ButtonActionNode m_NameNodes[ROW_NUM];        // 0x0CB0 B_text
    ButtonActionControl m_NameControl;            // 0x12D0
    ButtonActionNode m_PassportNodes[ROW_NUM];    // 0x13B4 B_pspo
    ButtonActionControl m_PassportControl;        // 0x19D4
    CommonScrollBar m_ScrollBar;                  // 0x1AB8
    ContentNode m_ContentNodes[ROW_NUM];          // 0x2250 N_list
    WaitIcon m_WaitIcon;                          // 0x2314 (at N_wait_pos_00)
    nw::lyt::Pane* m_pListPane;                   // 0x2750 N_list (the rows)
    nw::lyt::Pane* m_pMessagePane;                // 0x2754 N_msg (instead of the rows)
    nw::lyt::Pane* m_pMarkPane;                   // 0x2758 P_mark (on the log button)
    nw::lyt::Group* m_pScreenGroup;               // 0x275C G_scrn
    nw::lyt::Group* m_pOnGroup;                   // 0x2760 G_on
    nw::lyt::Group* m_pOffGroup;                  // 0x2764 G_off
    nw::lyt::Group* m_pLogGroup;                  // 0x2768 G_log
    nw::lyt::Group* m_pSendGroup;                 // 0x276C G_sent
    nw::lyt::Group* m_pLineGroups[ROW_NUM];       // 0x2770 G_line
    nw::lyt::Group* m_pTextGroups[ROW_NUM];       // 0x278C G_text
    // what follows the common dialog: an action for the right (yes) / the left (no) button (State_Dialog), a state for
    // them (State_DialogOut) and the next dialog after the right button (State_DialogOut; also the state after In)
    Action m_pYesAction;                          // 0x27A8
    Action m_pNoAction;                           // 0x27B0
    Func m_pYesState;                             // 0x27B8
    Func m_pNoState;                              // 0x27C0
    Action m_pNextAction;                         // 0x27C8
    script::RenderGarden m_OnText;                // 0x27D0 T_on
    script::RenderGarden m_OffText;               // 0x2894 T_off
    script::RenderGarden m_SendToAllText;         // 0x2958 T_sent
    FriendListText m_Rows[ROW_NUM];               // 0x2A1C
    script::RenderGarden m_Message;               // 0x34F0 T_msg_00 (instead of the rows)
    // the exchange is being turned on or off (the list shows a message)
    u8 m_IsSwitching;                             // 0x35B4
    // the introduction was shown: the player flag is set when the dialog closes
    u8 m_IsIntroDone;                             // 0x35B5
};
ASSERT_OFFSET(BsMenuBestFriendList, m_Reader, 0x4C);
ASSERT_OFFSET(BsMenuBestFriendList, m_Layout, 0x294);
ASSERT_OFFSET(BsMenuBestFriendList, m_ListLayout, 0x4D0);
ASSERT_OFFSET(BsMenuBestFriendList, m_RowLoopAnims, 0x70C);
ASSERT_OFFSET(BsMenuBestFriendList, m_TopNodes, 0x84C);
ASSERT_OFFSET(BsMenuBestFriendList, m_TopControl, 0xBCC);
ASSERT_OFFSET(BsMenuBestFriendList, m_NameControl, 0x12D0);
ASSERT_OFFSET(BsMenuBestFriendList, m_PassportControl, 0x19D4);
ASSERT_OFFSET(BsMenuBestFriendList, m_ScrollBar, 0x1AB8);
ASSERT_OFFSET(BsMenuBestFriendList, m_ContentNodes, 0x2250);
ASSERT_OFFSET(BsMenuBestFriendList, m_WaitIcon, 0x2314);
ASSERT_OFFSET(BsMenuBestFriendList, m_pListPane, 0x2750);
ASSERT_OFFSET(BsMenuBestFriendList, m_pYesAction, 0x27A8);
ASSERT_OFFSET(BsMenuBestFriendList, m_OnText, 0x27D0);
ASSERT_OFFSET(BsMenuBestFriendList, m_Rows, 0x2A1C);
ASSERT_OFFSET(BsMenuBestFriendList, m_Message, 0x34F0);
ASSERT_OFFSET(BsMenuBestFriendList, m_IsSwitching, 0x35B4);
ASSERT_SIZE(BsMenuBestFriendList, 0x35B8);
