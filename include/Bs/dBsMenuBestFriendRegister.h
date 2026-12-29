#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Other/dComButton1Lyt.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "Other/dPassport.h"
#include "Other/dVisitedPlayerData.h"
#include "script/dRenderGarden.h"
#include "sead/seadWFixedSafeString.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw
struct SvPlayer;

// The "People Here" window of the map (Layout/Friend/map_bestFrnd.arc): the other players in the town, each with its name,
// town and chat setting, and three buttons per player: the name (register as a friend or a best friend, or update a best
// friend for another system), the passport and the chat (turn the messages of the player on or off). On the island the
// name blocks the player for the next visit. The menu explains itself with common dialogs the first time. Class name from
// the RTTI, the state names from the table, all other names are ours.
// RTTI 24BsMenuBestFriendRegister @ 0x008CCF90
// vtable 0x008F7750 (vptr 0x008F7758), offset_to_top 0, 25 entries
// vtable 0x008F77BC (vptr 0x008F77C4), offset_to_top -40, 3 entries
class BsMenuBestFriendRegister : public ::MenuBase, public ::state::Mode<BsMenuBestFriendRegister>
{
public:
    static const s32 ROW_NUM = 3;
    typedef void (BsMenuBestFriendRegister::*Action)();

    BsMenuBestFriendRegister(); // 0x0033AB2C (name after the RTTI)
    // 0x0033AD80 (deleting dtor)
    // 0x00777E80 (thunk)
    // 0x00777E6C (deleting thunk)
    // 0x0033AD80 (deleting dtor)
    // 0x00777E80 (thunk)
    // 0x00777E6C (deleting thunk)
    virtual ~BsMenuBestFriendRegister() // 0x0033AD90 slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x0033A8D8 slot 0x0C
    oml::framework::Result Finalize(); // 0x0033AAEC slot 0x18
    oml::framework::Result Calc(); // 0x0033AA5C slot 0x24
    oml::framework::Result Draw(); // 0x0033A884 slot 0x30

    // the states (names from the table)
    void State_In(); // 0x00338CDC In
    void Trans_In(); // 0x00338D80 In
    void State_Neutral(); // 0x0033831C Neutral
    void Trans_Neutral(); // 0x00338C14 Neutral
    void State_Out(); // 0x003391A0 Out
    void Trans_Out(); // 0x0033926C Out
    void State_DialogIn(); // 0x00338CB0 DialogIn
    void Trans_DialogIn(); // 0x00338D60 DialogIn
    void State_Dialog(); // 0x00337FE0 Dialog
    void Trans_Dialog(); // 0x0033829C Dialog
    void State_NewDialog(); // 0x003390C8 NewDialog
    // (armlink folded it with BsMenuMgr::OpenNextCommonDialogForResult)
    void Trans_NewDialog(); // 0x006D43BC (folded) NewDialog
    void State_RegisterBestFriend(); // 0x0033A680 RegisterBestFriend
    void Trans_RegisterBestFriend(); // 0x0033A774 RegisterBestFriend
    void State_ReRegisterBestFriend(); // 0x0033A7A0 ReRegisterBestFriend
    void Trans_ReRegisterBestFriend(); // 0x0033A858 ReRegisterBestFriend
    void State_RegisterFriend(); // 0x00339BF0 RegisterFriend
    void Trans_RegisterFriend(); // 0x00339C44 RegisterFriend
    void State_RegisterBlackList(); // 0x0033A44C RegisterBlackList
    void Trans_RegisterBlackList(); // 0x0033A57C RegisterBlackList
    void State_CommonButtonIn(); // 0x003399B8 CommonButtonIn
    void Trans_CommonButtonIn(); // 0x00339C38 CommonButtonIn
    void State_CommonButtonOut(); // 0x00339DF8 CommonButtonOut
    void Trans_CommonButtonOut(); // 0x0033A05C CommonButtonOut
    void State_PassportDataSet(); // 0x00339E68 PassportDataSet
    void Trans_PassportDataSet(); // 0x0033A068 PassportDataSet
    void State_PassportIn(); // 0x0033941C PassportIn
    void Trans_PassportIn(); // 0x003394C8 PassportIn
    void State_PassportNeutral(); // 0x00339EB0 PassportNeutral
    void Trans_PassportNeutral(); // 0x0033A270 PassportNeutral
    void State_PassportOut(); // 0x00339620 PassportOut
    void Trans_PassportOut(); // 0x003396DC PassportOut
    void State_ChatOff(); // 0x003382A0 ChatOff
    void Trans_ChatOff(); // 0x00338C10 ChatOff
    void State_ChatOn(); // 0x00337F64 ChatOn
    void Trans_ChatOn(); // 0x00338298 ChatOn
    void State_Idle(); // 0x003375A4 Idle
    void Trans_Idle(); // 0x003375A8 Idle

    // the common dialogs (each opens one and sets what follows it)
    void OpenCheckBestFriendsDialog(); // 0x00336DEC
    void OpenIntroDialog1(); // 0x00336E58
    void OpenIntroDialog2(); // 0x00336ED8
    void OpenIntroDialog3(); // 0x00336F58
    void OpenIntroDialog4(); // 0x00336FD4
    void OpenBlockIntroDialog1(); // 0x00337068
    void OpenBlockIntroDialog2(); // 0x003370E4
    void OpenBlockExplainDialog(); // 0x0033717C
    void OpenBlockAskDialog(); // 0x003371F8
    void OpenBlockConfirmDialog(); // 0x0033729C
    void OpenFriendCardIntroDialog(); // 0x00337354
    void OpenFriendCardDialog(); // 0x003373D4
    void OpenUpdateSystemDialog(); // 0x00337468
    void OpenNotUpdatedDialog(); // 0x00337514

    // the layout, its animations, panes and text boxes
    void SetupLayout(); // 0x00336AC4
    // the name of a player was chosen
    void ChooseName(); // 0x003375AC
    // a row for a player
    void SetRow(SvPlayer* player, u32 row, s32 playerNo); // 0x00337BF0
    // the rows of the other players
    void SetupRows(); // 0x00338E1C
    // the marks of the rows (best friend, friend, blocked)
    void UpdateRowMarks(); // 0x00338F60
    // what follows the common dialog is reset
    void ClearActions(); // 0x003392FC
    // the title
    void SetTitle(); // 0x00339334
    // the controls of the chat buttons, the names and the passport buttons
    void SetupChatControl(); // 0x003397FC
    void SetupNameControl(); // 0x00339C48
    void SetupPassportControl(); // 0x0033A2A0

    static const Info s_StateInfos[19]; // 0x00848F78
    // the panes of the rows
    static const char* s_pRowPaneName; // 0x00950714

    ssys::ma::lyt::ArcResAccReader m_Reader;   // 0x004C map_bestFrnd.arc
    ::Layout m_Layout;                         // 0x0294 map_bestFrnd
    ssys::ma::lyt::Animation m_InAnim;         // 0x03E0 map_bestFrnd_in
    ssys::ma::lyt::Animation m_OutAnim;        // 0x0408 map_bestFrnd_out
    ssys::ma::lyt::Animation m_KindAnim;       // 0x0430 map_bestFrnd_kind (frame: the player number)
    VisitedPlayerData m_Rows[ROW_NUM];         // 0x0458 T_name / T_menu / T_chat
    ButtonActionControl m_NameControl;         // 0x0B48
    ButtonActionNode m_NameNodes[ROW_NUM];     // 0x0C2C B_cntnts
    ButtonActionControl m_PassportControl;     // 0x0ECC
    ButtonActionNode m_PassportNodes[ROW_NUM]; // 0x0FB0 B_pspo
    ButtonActionControl m_ChatControl;         // 0x1250
    ButtonActionNode m_ChatNodes[ROW_NUM];     // 0x1334 B_chat
    ComButton1Lyt m_Buttons;                   // 0x15D4 Close
    Passport m_Passport;                       // 0x1F9C
    bool m_IsPassportShown;                    // 0x8A98
    // a dialog that sets a flag of the player when it is closed (State_Dialog)
    bool m_IsBlockIntroDone;                   // 0x8A99
    bool m_IsIntroDone;                        // 0x8A9A
    bool m_IsFriendCardDone;                   // 0x8A9B
    s32 m_RowPlayers[ROW_NUM];                 // 0x8A9C the player numbers of the rows
    s32 m_SelectedPlayer;                      // 0x8AA8 the player number (-1: none)
    s32 m_SelectedRow;                         // 0x8AAC (-1: none)
    SvPlayer* m_pSelected;                     // 0x8AB0
    u32 m_Unknown0x8AB4;                       // 0x8AB4
    sead::WFixedSafeString<64> m_BlockText;    // 0x8AB8 "name@town" of the blocked player
    script::RenderGarden m_Title;              // 0x8B44 T_title
    nw::lyt::Pane* m_HeartPanes[ROW_NUM];      // 0x8C08 P_heart (best friend)
    nw::lyt::Pane* m_FramePanes[ROW_NUM];      // 0x8C14 P_frame (friend)
    nw::lyt::Pane* m_NgPanes[ROW_NUM];         // 0x8C20 P_ng (blocked)
    // what follows the common dialog: a state or an action for the right (yes) / the left (no) button
    Func m_pYesState;                          // 0x8C2C
    Func m_pNoState;                           // 0x8C34
    Action m_pYesAction;                       // 0x8C3C
    Action m_pNoAction;                        // 0x8C44
};
ASSERT_OFFSET(BsMenuBestFriendRegister, m_Reader, 0x4C);
ASSERT_OFFSET(BsMenuBestFriendRegister, m_Layout, 0x294);
ASSERT_OFFSET(BsMenuBestFriendRegister, m_Rows, 0x458);
ASSERT_OFFSET(BsMenuBestFriendRegister, m_NameControl, 0xB48);
ASSERT_OFFSET(BsMenuBestFriendRegister, m_PassportControl, 0xECC);
ASSERT_OFFSET(BsMenuBestFriendRegister, m_ChatControl, 0x1250);
ASSERT_OFFSET(BsMenuBestFriendRegister, m_Buttons, 0x15D4);
ASSERT_OFFSET(BsMenuBestFriendRegister, m_Passport, 0x1F9C);
ASSERT_OFFSET(BsMenuBestFriendRegister, m_IsPassportShown, 0x8A98);
ASSERT_OFFSET(BsMenuBestFriendRegister, m_RowPlayers, 0x8A9C);
ASSERT_OFFSET(BsMenuBestFriendRegister, m_BlockText, 0x8AB8);
ASSERT_OFFSET(BsMenuBestFriendRegister, m_Title, 0x8B44);
ASSERT_OFFSET(BsMenuBestFriendRegister, m_HeartPanes, 0x8C08);
ASSERT_OFFSET(BsMenuBestFriendRegister, m_pYesState, 0x8C2C);
ASSERT_SIZE(BsMenuBestFriendRegister, 0x8C4C);
