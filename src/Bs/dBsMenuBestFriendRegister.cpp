#include "Bs/dBsMenuBestFriendRegister.h"
#include "Bs/dBsBalloonChat.h"

#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "font/dMgr.h"
#include "net/dNet.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dGameGlobals.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/netgame_Api.h"
#include "nn/friends/CTR/detail/detail_Api.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dComDialogA.h"
#include "Other/dControl2Button.h"
#include "Other/dFormatBuffer.h"
#include "Other/dFriendList.h"
#include "Other/dPaneVisible.h"
#include "Other/dPassportProfile.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DDialogTextLabel.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordCPtrSv.h"
#include "script/dWordFix.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvBestFriendList.h"
#include "Sv/dSvPlayer.h"

namespace nn {
namespace cfg {
namespace CTR {
bool IsRestrictFriendRegistration(); // 0x00350D64
} // namespace CTR
} // namespace cfg
} // namespace nn

namespace {
// the players of a netgame
const u32 NETGAME_PLAYER_NUM = 4;
// the layer of the layout
const u8 LAYOUT_LAYER = 133;
// the size of the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x7000;
// the flag of Mgr8B8::Player: the player is a friend (the profile came from the friend list)
const u8 PLAYER_FLAG_FRIEND = 1 << 3;
// the flags of the profile of a player (Mgr8B8::Player): a friend request was sent / accepted
const u8 PLAYER_FLAG_REQUEST_SENT = 1 << 0;
const u8 PLAYER_FLAG_REQUEST_DONE = 1 << 1;
// the friend list of the system is full
const u32 FRIEND_LIST_SIZE = 100;
// the offset of the hand cursor from the buttons
const f32 CURSOR_OFFSET_Y = -60.0f;
// the cursor timer of the controls
const s32 CONTROL_CURSOR_TIMER = 9;

// (inline) the control decides a button or plays its ok animations
DECOMP_ALWAYS_INLINE bool IsControlBusy(const ButtonActionControl& control)
{
    return control.IsSelectOkDone() || control.IsSelectOkOngoing();
}

// (inline) a common dialog of SYS_2D_UI with one button
DECOMP_ALWAYS_INLINE void SetUiDialog(s32 label, s32 button)
{
    g_CommonDialogArg.kind = ComDialogA::KIND_ONE_BUTTON;
    g_CommonDialogArg.labels[0] = label;
    g_CommonDialogArg.pFile = "SYS_2D_UI";
    g_CommonDialogArg.labels[3] = button;
    g_CommonDialogArg.isCentered = true;
    g_CommonDialogArg.isLast = true;
    g_CommonDialogArg.isIconShown = false;
}

// (inline) the same with the selected player as the word
DECOMP_ALWAYS_INLINE void SetUiDialogPerson(s32 label, s32 button, const SvPlayer* player)
{
    SetUiDialog(label, button);
    g_CommonDialogArg.wordKind = CommonDialogArg::WORD_KIND_PERSON;
    g_CommonDialogArg.pPerson = &player->playerInfo;
}

// (inline) a common dialog of SYS_2D_UI with two buttons
DECOMP_ALWAYS_INLINE void SetUiDialog2(s32 label, s32 left, s32 right)
{
    g_CommonDialogArg.kind = ComDialogA::KIND_TWO_BUTTONS;
    g_CommonDialogArg.pFile = "SYS_2D_UI";
    g_CommonDialogArg.labels[3] = right;
    g_CommonDialogArg.labels[0] = label;
    g_CommonDialogArg.labels[1] = left;
    g_CommonDialogArg.isCentered = true;
    g_CommonDialogArg.isLast = true;
    g_CommonDialogArg.isIconShown = false;
}

// (inline) a dialog text
DECOMP_ALWAYS_INLINE void SetDialogText(s32 index)
{
    BsMenuMgr::Func6D32D0();
    DialogTextRequest request;
    request.Clear();
    request.index = index;
    g_DialogTextRequest = request;
}

// (inline) the flags of the profile of a player
DECOMP_ALWAYS_INLINE u8 GetPlayerFlags(s32 playerNo)
{
    return netgame::NetGameMgr::s_pInstance->m_Mgr8B8.m_Players[static_cast<u8>(playerNo)].flags;
}

// (inline) the principal id of the avatar of a player (0: none)
DECOMP_ALWAYS_INLINE u32 GetPrincipalId(s32 playerNo)
{
    const netgame::AvatarMgr::AvatarInfo* avatar = netgame::GetAvatar(static_cast<netgame::PlayerNo>(playerNo));
    if (avatar == NULL || avatar->principalId == 0) {
        return 0;
    }
    return avatar->principalId;
}
} // namespace

// 0x00950714
const char* BsMenuBestFriendRegister::s_pRowPaneName = "N_cntnt";

// 0x00848F78
const BsMenuBestFriendRegister::Info BsMenuBestFriendRegister::s_StateInfos[19] = {
    {"In", &BsMenuBestFriendRegister::Trans_In, &BsMenuBestFriendRegister::State_In},
    {"Neutral", &BsMenuBestFriendRegister::Trans_Neutral, &BsMenuBestFriendRegister::State_Neutral},
    {"Out", &BsMenuBestFriendRegister::Trans_Out, &BsMenuBestFriendRegister::State_Out},
    {"DialogIn", &BsMenuBestFriendRegister::Trans_DialogIn, &BsMenuBestFriendRegister::State_DialogIn},
    {"Dialog", &BsMenuBestFriendRegister::Trans_Dialog, &BsMenuBestFriendRegister::State_Dialog},
    {"NewDialog", &BsMenuBestFriendRegister::Trans_NewDialog, &BsMenuBestFriendRegister::State_NewDialog},
    {"RegisterBestFriend", &BsMenuBestFriendRegister::Trans_RegisterBestFriend,
     &BsMenuBestFriendRegister::State_RegisterBestFriend},
    {"ReRegisterBestFriend", &BsMenuBestFriendRegister::Trans_ReRegisterBestFriend,
     &BsMenuBestFriendRegister::State_ReRegisterBestFriend},
    {"RegisterFriend", &BsMenuBestFriendRegister::Trans_RegisterFriend, &BsMenuBestFriendRegister::State_RegisterFriend},
    {"RegisterBlackList", &BsMenuBestFriendRegister::Trans_RegisterBlackList,
     &BsMenuBestFriendRegister::State_RegisterBlackList},
    {"CommonButtonIn", &BsMenuBestFriendRegister::Trans_CommonButtonIn, &BsMenuBestFriendRegister::State_CommonButtonIn},
    {"CommonButtonOut", &BsMenuBestFriendRegister::Trans_CommonButtonOut, &BsMenuBestFriendRegister::State_CommonButtonOut},
    {"PassportDataSet", &BsMenuBestFriendRegister::Trans_PassportDataSet, &BsMenuBestFriendRegister::State_PassportDataSet},
    {"PassportIn", &BsMenuBestFriendRegister::Trans_PassportIn, &BsMenuBestFriendRegister::State_PassportIn},
    {"PassportNeutral", &BsMenuBestFriendRegister::Trans_PassportNeutral, &BsMenuBestFriendRegister::State_PassportNeutral},
    {"PassportOut", &BsMenuBestFriendRegister::Trans_PassportOut, &BsMenuBestFriendRegister::State_PassportOut},
    {"ChatOff", &BsMenuBestFriendRegister::Trans_ChatOff, &BsMenuBestFriendRegister::State_ChatOff},
    {"ChatOn", &BsMenuBestFriendRegister::Trans_ChatOn, &BsMenuBestFriendRegister::State_ChatOn},
    {"Idle", &BsMenuBestFriendRegister::Trans_Idle, &BsMenuBestFriendRegister::State_Idle},
};

// 0x007F291C
template oml::framework::Process* oml::framework::Process::Create<BsMenuBestFriendRegister>();

// 0x00336AC4 (name is ours)
void BsMenuBestFriendRegister::SetupLayout()
{
    m_Layout.m_Layer = LAYOUT_LAYER;
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                    fonts->GetFont(font::GARDEN_MSG_16));
    m_Layout.m_pArcReader = &m_Reader;
    m_Layout.Build("map_bestFrnd.bclyt", NULL, CMD_CACHE_SIZE);
    m_InAnim.Initialize("map_bestFrnd_in.bclan", &m_Reader);
    m_OutAnim.Initialize("map_bestFrnd_out.bclan", &m_Reader);
    m_KindAnim.Initialize("map_bestFrnd_kind.bclan", &m_Reader);
    for (u32 i = 0; i < ROW_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", "P_heart", i);
        m_HeartPanes[i] = m_Layout.FindPane(g_FormatBuffer.getCString());
        g_FormatBuffer.format("%s_%02d", "P_frame", i);
        m_FramePanes[i] = m_Layout.FindPane(g_FormatBuffer.getCString());
        g_FormatBuffer.format("%s_%02d", "P_ng", i);
        m_NgPanes[i] = m_Layout.FindPane(g_FormatBuffer.getCString());
    }
    for (u32 i = 0; i < ROW_NUM; i++) {
        VisitedPlayerData* row = &m_Rows[i];
        g_FormatBuffer.format("%s_%02d", "T_name", i);
        row->m_Name.SetTextBoxes(m_Layout.FindTextBox(g_FormatBuffer.getCString()), NULL);
        g_FormatBuffer.format("%s_%02d", "T_menu", i);
        row->m_Town.SetTextBoxes(m_Layout.FindTextBox(g_FormatBuffer.getCString()), NULL);
        g_FormatBuffer.format("%s_%02d", "T_chat", i);
        row->m_OnOff.SetTextBoxes(m_Layout.FindTextBox(g_FormatBuffer.getCString()), NULL);
    }
    m_Title.SetTextBoxes(m_Layout.FindTextBox("T_title"), NULL);
}

// 0x00336DEC (name is ours)
void BsMenuBestFriendRegister::OpenCheckBestFriendsDialog()
{
    SetUiDialog(SYS_2D_UI_PEOPLE_HERE_CHECK_BEST_FRIENDS, SYS_2D_UI_BUTTON_OK);
    ClearActions();
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x00336E58 (name is ours)
void BsMenuBestFriendRegister::OpenIntroDialog1()
{
    SetUiDialog(SYS_2D_UI_PEOPLE_HERE_INTRO_1, SYS_2D_UI_BUTTON_NEXT);
    ClearActions();
    m_pYesAction = &BsMenuBestFriendRegister::OpenIntroDialog2;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x00336ED8 (name is ours)
void BsMenuBestFriendRegister::OpenIntroDialog2()
{
    SetUiDialog(SYS_2D_UI_PEOPLE_HERE_INTRO_2, SYS_2D_UI_BUTTON_NEXT);
    ClearActions();
    m_pYesAction = &BsMenuBestFriendRegister::OpenIntroDialog3;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x00336F58 (name is ours)
void BsMenuBestFriendRegister::OpenIntroDialog3()
{
    SetUiDialog(SYS_2D_UI_PEOPLE_HERE_INTRO_3, SYS_2D_UI_BUTTON_NEXT);
    ClearActions();
    m_pYesAction = &BsMenuBestFriendRegister::OpenIntroDialog4;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x00336FD4 (name is ours)
void BsMenuBestFriendRegister::OpenIntroDialog4()
{
    SetUiDialog(SYS_2D_UI_PEOPLE_HERE_INTRO_4, SYS_2D_UI_BUTTON_OK);
    g_CommonDialogArg.okSe = SE_SYS_DECIDE_L;
    ClearActions();
    m_pYesState = &BsMenuBestFriendRegister::State_Neutral;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
    m_IsIntroDone = true;
}

// 0x00337068 (name is ours)
void BsMenuBestFriendRegister::OpenBlockIntroDialog1()
{
    SetUiDialog(SYS_2D_UI_PEOPLE_HERE_BLOCK_INTRO_1, SYS_2D_UI_BUTTON_NEXT);
    ClearActions();
    m_pYesAction = &BsMenuBestFriendRegister::OpenBlockIntroDialog2;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x003370E4 (name is ours)
void BsMenuBestFriendRegister::OpenBlockIntroDialog2()
{
    SetUiDialog(SYS_2D_UI_PEOPLE_HERE_BLOCK_INTRO_2, SYS_2D_UI_BUTTON_OK);
    g_CommonDialogArg.okSe = SE_SYS_DECIDE_L;
    ClearActions();
    m_pYesState = &BsMenuBestFriendRegister::State_Neutral;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
    m_IsBlockIntroDone = true;
}

// 0x0033717C (name is ours)
void BsMenuBestFriendRegister::OpenBlockExplainDialog()
{
    SetUiDialog(SYS_2D_UI_PEOPLE_HERE_BLOCK_EXPLAIN_2, SYS_2D_UI_BUTTON_NEXT);
    ClearActions();
    m_pYesAction = &BsMenuBestFriendRegister::OpenBlockAskDialog;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x003371F8 (name is ours)
void BsMenuBestFriendRegister::OpenBlockAskDialog()
{
    SetUiDialog2(SYS_2D_UI_PEOPLE_HERE_BLOCK_ASK, SYS_2D_UI_BUTTON_QUIT, SYS_2D_UI_YES);
    g_CommonDialogArg.wordKind = CommonDialogArg::WORD_KIND_PERSON;
    g_CommonDialogArg.pPerson = &m_pSelected->playerInfo;
    ClearActions();
    m_pYesAction = &BsMenuBestFriendRegister::OpenBlockConfirmDialog;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x0033729C (name is ours)
void BsMenuBestFriendRegister::OpenBlockConfirmDialog()
{
    SetUiDialog2(SYS_2D_UI_PEOPLE_HERE_BLOCK_CONFIRM, SYS_2D_UI_CANCEL, SYS_2D_UI_YES);
    g_CommonDialogArg.okSe = SE_SYS_ERASE_L;
    g_CommonDialogArg.wordKind = CommonDialogArg::WORD_KIND_PERSON;
    g_CommonDialogArg.pPerson = &m_pSelected->playerInfo;
    ClearActions();
    m_pYesAction = NULL;
    m_pYesState = &BsMenuBestFriendRegister::State_RegisterBlackList;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x00337354 (name is ours)
void BsMenuBestFriendRegister::OpenFriendCardIntroDialog()
{
    SetUiDialog(SYS_2D_UI_PEOPLE_HERE_INTRO_1, SYS_2D_UI_BUTTON_NEXT);
    ClearActions();
    m_pYesAction = &BsMenuBestFriendRegister::OpenFriendCardDialog;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x003373D4 (name is ours)
void BsMenuBestFriendRegister::OpenFriendCardDialog()
{
    SetUiDialog(SYS_2D_UI_PEOPLE_HERE_FRIEND_CARD_SETUP, SYS_2D_UI_BUTTON_OK);
    g_CommonDialogArg.okSe = SE_SYS_DECIDE_L;
    ClearActions();
    m_pYesAction = NULL;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
    m_IsFriendCardDone = true;
}

// 0x00337468 (name is ours)
void BsMenuBestFriendRegister::OpenUpdateSystemDialog()
{
    SetUiDialog2(SYS_2D_UI_PEOPLE_HERE_UPDATE_SYSTEM_ASK, SYS_2D_UI_PEOPLE_HERE_BUTTON_NO_UPDATE,
                 SYS_2D_UI_PEOPLE_HERE_BUTTON_UPDATE);
    g_CommonDialogArg.wordKind = CommonDialogArg::WORD_KIND_PERSON;
    g_CommonDialogArg.pPerson = &m_pSelected->playerInfo;
    ClearActions();
    m_pNoAction = &BsMenuBestFriendRegister::OpenNotUpdatedDialog;
    m_pYesState = &BsMenuBestFriendRegister::State_ReRegisterBestFriend;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x00337514 (name is ours)
void BsMenuBestFriendRegister::OpenNotUpdatedDialog()
{
    SetUiDialogPerson(SYS_2D_UI_PEOPLE_HERE_NOT_UPDATED, SYS_2D_UI_BUTTON_OK, m_pSelected);
    ClearActions();
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x003375A4 Idle
void BsMenuBestFriendRegister::State_Idle()
{
    // empty (in the original too)
}

// 0x003375A8 Idle
void BsMenuBestFriendRegister::Trans_Idle()
{
    // empty (in the original too)
}

// 0x003375AC (name is ours)
void BsMenuBestFriendRegister::ChooseName()
{
    const s32 playerNo = m_SelectedPlayer;
    netgame::NetGameMgr* mgr = netgame::NetGameMgr::s_pInstance;
    if ((GetPlayerFlags(playerNo) & PLAYER_FLAG_FRIEND) &&
        mgr->m_FriendListMgr.IsBestFriend(static_cast<netgame::PlayerNo>(playerNo))) {
        // already a best friend
        SetUiDialogPerson(SYS_2D_UI_PEOPLE_HERE_IS_BEST_FRIEND, SYS_2D_UI_BUTTON_OK, m_pSelected);
        ClearActions();
        Change(&BsMenuBestFriendRegister::State_DialogIn);
        return;
    }
    if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH) {
        // on the island: block the player for the next visit
        if (GetPlayerFlags(m_SelectedPlayer) & PLAYER_FLAG_FRIEND) {
            SetUiDialogPerson(SYS_2D_UI_PEOPLE_HERE_NOW_FRIEND, SYS_2D_UI_BUTTON_OK, m_pSelected);
            ClearActions();
            Change(&BsMenuBestFriendRegister::State_DialogIn);
            return;
        }
        const u32 principalId = GetPrincipalId(m_SelectedPlayer);
        if (netgame::NetGameMgr::s_pInstance->m_MatchingState.IsInvited(&principalId)) {
            SetUiDialogPerson(SYS_2D_UI_PEOPLE_HERE_ALREADY_BLOCKED, SYS_2D_UI_BUTTON_OK, m_pSelected);
            ClearActions();
            m_pYesAction = NULL;
            Change(&BsMenuBestFriendRegister::State_DialogIn);
            return;
        }
        SetUiDialogPerson(SYS_2D_UI_PEOPLE_HERE_BLOCK_EXPLAIN_1, SYS_2D_UI_BUTTON_NEXT, m_pSelected);
        ClearActions();
        m_pYesAction = &BsMenuBestFriendRegister::OpenBlockExplainDialog;
        Change(&BsMenuBestFriendRegister::State_DialogIn);
        return;
    }
    const u8 flags = GetPlayerFlags(m_SelectedPlayer);
    if (flags & PLAYER_FLAG_FRIEND) {
        // a friend: a best friend on another system?
        if (m_pSelected != NULL) {
            GetSharedData();
            SvBestFriendList* list = SvGetBestFriendList();
            if (list != NULL && list->Contains(&m_pSelected->playerInfo)) {
                SetUiDialogPerson(SYS_2D_UI_PEOPLE_HERE_OTHER_SYSTEM, SYS_2D_UI_BUTTON_NEXT, m_pSelected);
                ClearActions();
                m_pYesAction = &BsMenuBestFriendRegister::OpenUpdateSystemDialog;
                Change(&BsMenuBestFriendRegister::State_DialogIn);
                return;
            }
        }
        // make the friend a best friend
        GetSharedData();
        SvBestFriendList* list = SvGetBestFriendList();
        if (list != NULL && list->HasFreeEntry()) {
            SetUiDialog2(SYS_2D_UI_PEOPLE_HERE_MAKE_BEST_FRIEND, SYS_2D_UI_NO, SYS_2D_UI_YES);
            g_CommonDialogArg.okSe = SE_SYS_PARTY_ADD_BEST;
            g_CommonDialogArg.wordKind = CommonDialogArg::WORD_KIND_PERSON;
            g_CommonDialogArg.pPerson = &m_pSelected->playerInfo;
            ClearActions();
            m_pYesState = &BsMenuBestFriendRegister::State_RegisterBestFriend;
            Change(&BsMenuBestFriendRegister::State_DialogIn);
            return;
        }
        SetUiDialog(SYS_2D_UI_PEOPLE_HERE_BEST_FRIENDS_FULL, SYS_2D_UI_BUTTON_OK);
        g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
        ClearActions();
        Change(&BsMenuBestFriendRegister::State_DialogIn);
        return;
    }
    if ((flags & PLAYER_FLAG_REQUEST_SENT) && !(flags & PLAYER_FLAG_REQUEST_DONE)) {
        SetUiDialogPerson(SYS_2D_UI_PEOPLE_HERE_FRIEND_BEING_ADDED, SYS_2D_UI_BUTTON_OK, m_pSelected);
        ClearActions();
        Change(&BsMenuBestFriendRegister::State_DialogIn);
        return;
    }
    if (nn::cfg::CTR::IsRestrictFriendRegistration()) {
        SetUiDialog(SYS_2D_UI_PEOPLE_HERE_FRIEND_RESTRICTED, SYS_2D_UI_BUTTON_OK);
        g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
        ClearActions();
        Change(&BsMenuBestFriendRegister::State_DialogIn);
        return;
    }
    if (!nn::friends::CTR::detail::IsPlayedGameHidden()) {
        SetUiDialog(SYS_2D_UI_PEOPLE_HERE_FRIEND_CARD_FIRST, SYS_2D_UI_BUTTON_OK);
        g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
        ClearActions();
        Change(&BsMenuBestFriendRegister::State_DialogIn);
        return;
    }
    if (FriendList::s_pInstance->m_FriendNum >= FRIEND_LIST_SIZE) {
        SetUiDialog(SYS_2D_UI_PEOPLE_HERE_FRIEND_LIST_FULL, SYS_2D_UI_BUTTON_OK);
        g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
        ClearActions();
        Change(&BsMenuBestFriendRegister::State_DialogIn);
        return;
    }
    SetUiDialog2(SYS_2D_UI_PEOPLE_HERE_REGISTER_FRIEND, SYS_2D_UI_NO, SYS_2D_UI_YES);
    g_CommonDialogArg.okSe = SE_SYS_PARTY_PUT_IN_FRIEND;
    g_CommonDialogArg.wordKind = CommonDialogArg::WORD_KIND_PERSON;
    g_CommonDialogArg.pPerson = &m_pSelected->playerInfo;
    ClearActions();
    m_pYesState = &BsMenuBestFriendRegister::State_RegisterFriend;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x00337BF0 (name is ours)
void BsMenuBestFriendRegister::SetRow(SvPlayer* player, u32 row, s32 playerNo)
{
    if (player == NULL || row >= ROW_NUM) {
        return;
    }
    VisitedPlayerData* data = &m_Rows[row];
    script::WordFix<9> name;
    Func56DE5C(&name, 4);
    MakePlayerName(&name, player->playerInfo.playerData.playerName, player->playerInfo.playerData.gender & 1);
    data->SetName(&name);
    script::WordFix<9> town;
    MakeTownName(&town, &player->playerInfo.townData);
    data->SetTown(&town);
    data->SetOnOff((netgame::g_PlayerFlags & (1 << playerNo)) != 0);
    g_FormatBuffer.format("%s_%02d", "G_chat", row);
    nw::lyt::Group* group = m_Layout.FindGroup(g_FormatBuffer.getCString());
    m_Layout.BindAnimation(&m_KindAnim, group, false);
    m_KindAnim.SetFrame(static_cast<f32>(static_cast<u32>(playerNo)));
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_KindAnim, group, false);
    const bool isMale = !player->playerInfo.playerData.gender;
    g_FormatBuffer.format("%s_%02d", "P_pspo_M", row);
    SetFlagVisible(m_Layout.FindPane(g_FormatBuffer.getCString()), isMale);
    m_RowPlayers[row] = playerNo;
    g_FormatBuffer.format("%s_%02d", s_pRowPaneName, row);
    SetFlagVisible(m_Layout.FindPane(g_FormatBuffer.getCString()), true);
    m_NameNodes[row].m_IsActive = true;
    m_PassportNodes[row].m_IsActive = true;
    m_ChatNodes[row].m_IsActive = true;
    if (netgame::GetNetgameType() != netgame::TYPE_RANDOM_MATCH) {
        // no chat button outside the island
        g_FormatBuffer.format("%s_%02d", "N_chat", row);
        SetFlagVisible(m_Layout.FindPane(g_FormatBuffer.getCString()), false);
        m_ChatNodes[row].m_IsActive = false;
    }
}

// 0x00337F64 ChatOn
void BsMenuBestFriendRegister::State_ChatOn()
{
    netgame::g_PlayerFlags |= 1 << m_SelectedPlayer;
    BsBalloonChat::s_pInstance->UpdateChatFlags();
    m_Rows[m_SelectedRow].SetOnOff(true);
    Change(&BsMenuBestFriendRegister::State_Neutral);
}

// 0x00337FE0 Dialog
void BsMenuBestFriendRegister::State_Dialog()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        return;
    }
    if (m_IsIntroDone == true) {
        m_IsIntroDone = false;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && !BsMenuMgr::Func6D520C()) {
            player->playerFlags.peopleHereExplained = true;
        }
    } else if (m_IsBlockIntroDone == true) {
        m_IsBlockIntroDone = false;
        SvPlayer* player = SvGetCurrentPlayer();
        BsMenuMgr* mgr = BsMenuMgr::Get();
        if (player != NULL && !BsMenuMgr::Func6D520C() && !mgr->m_IsCancel) {
            player->playerFlags.peopleHereIslandExplained = true;
        }
    } else if (m_IsFriendCardDone == true) {
        m_IsFriendCardDone = false;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && !BsMenuMgr::Func6D520C()) {
            player->playerFlags.friendCardExplained = true;
        }
    }
    const u8 result = BsMenuMgr::s_Result;
    if (result == Control2Button::BUTTON_LEFT) {
        if (m_pNoAction != NULL) {
            (this->*m_pNoAction)();
            return;
        }
        if (m_pNoState != NULL) {
            Change(m_pNoState);
        }
    } else if (result == Control2Button::BUTTON_RIGHT) {
        if (m_pYesAction != NULL) {
            (this->*m_pYesAction)();
            return;
        }
        if (m_pYesState != NULL) {
            Change(m_pYesState);
        }
    }
    if (m_pYesState == NULL && m_pNoState == NULL) {
        Change(&BsMenuBestFriendRegister::State_Neutral);
    }
    ClearActions();
}

// 0x00338298 ChatOn
void BsMenuBestFriendRegister::Trans_ChatOn()
{
    // empty (in the original too)
}

// 0x0033829C Dialog
void BsMenuBestFriendRegister::Trans_Dialog()
{
    // empty (in the original too)
}

// 0x003382A0 ChatOff
void BsMenuBestFriendRegister::State_ChatOff()
{
    netgame::g_PlayerFlags &= ~(1 << m_SelectedPlayer);
    BsBalloonChat::s_pInstance->UpdateChatFlags();
    m_Rows[m_SelectedRow].SetOnOff(false);
    Change(&BsMenuBestFriendRegister::State_Neutral);
}

// 0x0033831C Neutral
void BsMenuBestFriendRegister::State_Neutral()
{
    m_Layout.Animate();
    Control1Button* buttons = &m_Buttons.m_Control;
    // the passport buttons
    bool isBusy = IsControlBusy(*buttons) | IsControlBusy(m_NameControl) | IsControlBusy(m_ChatControl);
    if (isBusy) {
        m_PassportControl.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_PassportControl.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_PassportControl.ButtonActionControl::Update();
    if (m_PassportControl.IsSelectOkDone()) {
        const s32 index = m_PassportControl.GetPressedIndex();
        m_SelectedRow = index;
        m_SelectedPlayer = m_RowPlayers[index];
        m_pSelected = netgame::GetSvPlayer(static_cast<netgame::PlayerNo>(m_SelectedPlayer));
        if (m_pSelected == NULL) {
            Change(&BsMenuBestFriendRegister::State_Neutral);
            return;
        }
        m_PassportControl.UnselectCurrent();
        Change(&BsMenuBestFriendRegister::State_CommonButtonOut);
        return;
    }
    // the names
    isBusy = IsControlBusy(*buttons) | IsControlBusy(m_PassportControl) | IsControlBusy(m_ChatControl);
    if (isBusy) {
        m_NameControl.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_NameControl.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_NameControl.ButtonActionControl::Update();
    if (m_NameControl.IsSelectOkDone()) {
        const s32 index = m_NameControl.GetPressedIndex();
        m_SelectedRow = index;
        m_SelectedPlayer = m_RowPlayers[index];
        m_pSelected = netgame::GetSvPlayer(static_cast<netgame::PlayerNo>(m_SelectedPlayer));
        if (m_pSelected == NULL) {
            Change(&BsMenuBestFriendRegister::State_Neutral);
            return;
        }
        ChooseName();
        return;
    }
    // the chat buttons
    isBusy = IsControlBusy(*buttons) | IsControlBusy(m_NameControl) | IsControlBusy(m_PassportControl);
    if (isBusy) {
        m_ChatControl.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_ChatControl.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_ChatControl.ButtonActionControl::Update();
    if (m_ChatControl.IsSelectOkDone()) {
        const s32 index = m_ChatControl.GetPressedIndex();
        m_SelectedRow = index;
        m_SelectedPlayer = m_RowPlayers[index];
        m_pSelected = netgame::GetSvPlayer(static_cast<netgame::PlayerNo>(m_SelectedPlayer));
        if (m_pSelected == NULL) {
            Change(&BsMenuBestFriendRegister::State_Neutral);
            return;
        }
        const SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && !player->playerFlags.chatButtonExplained) {
            // the chat button is explained once
            SetDialogText(SYS_2D_DIALOG_TEXT_CHAT_BUTTON);
            ClearActions();
            Change(&BsMenuBestFriendRegister::State_NewDialog);
            return;
        }
        if (GetPlayerFlags(m_SelectedPlayer) & PLAYER_FLAG_FRIEND) {
            SetDialogText(SYS_2D_DIALOG_TEXT_CHAT_FRIENDS_ALWAYS_ON);
            ClearActions();
            Change(&BsMenuBestFriendRegister::State_NewDialog);
            return;
        }
        if (netgame::g_PlayerFlags & (1 << m_SelectedPlayer)) {
            g_CommonDialogArg.kind = ComDialogA::KIND_TWO_BUTTONS;
            g_CommonDialogArg.okSe = SE_SYS_DECIDE;
            g_CommonDialogArg.labels[3] = SYS_2D_UI_OFF;
            g_CommonDialogArg.labels[1] = SYS_2D_UI_ON;
            g_CommonDialogArg.labels[0] = SYS_2D_UI_PEOPLE_HERE_MESSAGES_OFF_ASK;
            g_CommonDialogArg.pFile = "SYS_2D_UI";
            g_CommonDialogArg.cancelSe = SE_SYS_DECIDE;
            g_CommonDialogArg.isCentered = true;
            g_CommonDialogArg.isLast = true;
            g_CommonDialogArg.isIconShown = false;
            g_CommonDialogArg.wordKind = CommonDialogArg::WORD_KIND_PERSON;
            g_CommonDialogArg.pPerson = &m_pSelected->playerInfo;
            ClearActions();
            m_pYesState = &BsMenuBestFriendRegister::State_ChatOff;
        } else {
            g_CommonDialogArg.kind = ComDialogA::KIND_TWO_BUTTONS;
            g_CommonDialogArg.okSe = SE_SYS_DECIDE;
            g_CommonDialogArg.labels[1] = SYS_2D_UI_OFF;
            g_CommonDialogArg.labels[3] = SYS_2D_UI_ON;
            g_CommonDialogArg.labels[0] = SYS_2D_UI_PEOPLE_HERE_MESSAGES_ON_ASK;
            g_CommonDialogArg.pFile = "SYS_2D_UI";
            g_CommonDialogArg.cancelSe = SE_SYS_DECIDE;
            g_CommonDialogArg.isCentered = true;
            g_CommonDialogArg.isLast = true;
            g_CommonDialogArg.isIconShown = false;
            g_CommonDialogArg.wordKind = CommonDialogArg::WORD_KIND_PERSON;
            g_CommonDialogArg.pPerson = &m_pSelected->playerInfo;
            ClearActions();
            m_pYesState = &BsMenuBestFriendRegister::State_ChatOn;
        }
        Change(&BsMenuBestFriendRegister::State_DialogIn);
        return;
    }
    // the Close button
    isBusy = IsControlBusy(m_NameControl) | IsControlBusy(m_PassportControl) | IsControlBusy(m_ChatControl);
    if (isBusy) {
        buttons->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        buttons->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Buttons.Update();
    if (buttons->IsSelectOkDone()) {
        BsMenuMgr::s_Result = buttons->GetDecidedIndex();
        Change(&BsMenuBestFriendRegister::State_CommonButtonOut);
        return;
    }
    // the rows of players that left
    netgame::NetGameMgr* mgr = netgame::NetGameMgr::s_pInstance;
    for (u32 i = 0; i < ROW_NUM; i++) {
        const s32 playerNo = m_RowPlayers[i];
        if (!mgr->IsInSession(static_cast<netgame::PlayerNo>(playerNo), true)) {
            g_FormatBuffer.format("%s_%02d", s_pRowPaneName, i);
            SetFlagVisible(m_Layout.FindPane(g_FormatBuffer.getCString()), false);
            m_NameNodes[i].m_IsActive = false;
            m_PassportNodes[i].m_IsActive = false;
            m_ChatNodes[i].m_IsActive = false;
        } else if (GetPlayerFlags(playerNo) & PLAYER_FLAG_FRIEND) {
            SetFlagVisible(m_HeartPanes[i], false);
            SetFlagVisible(m_FramePanes[i], true);
            if (mgr->m_FriendListMgr.IsBestFriend(static_cast<netgame::PlayerNo>(playerNo))) {
                SetFlagVisible(m_HeartPanes[i], true);
            }
        } else {
            SetFlagVisible(m_HeartPanes[i], false);
            SetFlagVisible(m_FramePanes[i], false);
            if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH) {
                const u32 principalId = GetPrincipalId(playerNo);
                if (mgr->m_MatchingState.IsInvited(&principalId)) {
                    SetFlagVisible(m_NgPanes[i], true);
                }
            }
        }
    }
    m_Layout.Animate();
}

// 0x00338C10 ChatOff
void BsMenuBestFriendRegister::Trans_ChatOff()
{
    // empty (in the original too)
}

// 0x00338C14 Neutral
void BsMenuBestFriendRegister::Trans_Neutral()
{
    m_SelectedPlayer = -1;
    m_Buttons.m_Control.Reset();
    m_PassportControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_PassportControl.UnselectActive();
    m_PassportControl.ButtonActionControl::Reset();
    m_NameControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_NameControl.UnselectActive();
    m_NameControl.ButtonActionControl::Reset();
    m_ChatControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_ChatControl.UnselectActive();
    m_ChatControl.ButtonActionControl::Reset();
}

// 0x00338CB0 DialogIn
void BsMenuBestFriendRegister::State_DialogIn()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        Change(&BsMenuBestFriendRegister::State_Dialog);
    }
}

// 0x00338CDC In
void BsMenuBestFriendRegister::State_In()
{
    if (!m_InAnim.IsDone()) {
        m_InAnim.IncreaseFrame();
        m_Layout.Animate();
        return;
    }
    m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE;
    Change(&BsMenuBestFriendRegister::State_CommonButtonIn);
}

// 0x00338D60 DialogIn
void BsMenuBestFriendRegister::Trans_DialogIn()
{
    if (BsCommonDialog::GetInstance() == NULL) {
        BsMenuMgr::Func6D406C(true);
    }
}

// 0x00338D80 In
void BsMenuBestFriendRegister::Trans_In()
{
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::MENU_IN_DONE) | BsMenuTab::MENU_IN;
    SetTitle();
    SetupRows();
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    m_InAnim.SetFrame(0.0f);
    m_PassportControl.m_Flags |= ButtonActionControl::DISABLED;
    m_NameControl.m_Flags |= ButtonActionControl::DISABLED;
    m_ChatControl.m_Flags |= ButtonActionControl::DISABLED;
}

// (inline) the marks of a row
DECOMP_ALWAYS_INLINE static void UpdateMarks(netgame::NetGameMgr* mgr, nw::lyt::Pane* heart, nw::lyt::Pane* frame,
                                             nw::lyt::Pane* ng, s32 playerNo)
{
    if (GetPlayerFlags(playerNo) & PLAYER_FLAG_FRIEND) {
        SetFlagVisible(heart, false);
        SetFlagVisible(frame, true);
        if (mgr->m_FriendListMgr.IsBestFriend(static_cast<netgame::PlayerNo>(playerNo))) {
            SetFlagVisible(heart, true);
        }
        return;
    }
    SetFlagVisible(heart, false);
    SetFlagVisible(frame, false);
    if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH) {
        const u32 principalId = GetPrincipalId(playerNo);
        if (mgr->m_MatchingState.IsInvited(&principalId)) {
            SetFlagVisible(ng, true);
        }
    }
}

// 0x00338E1C (name is ours)
void BsMenuBestFriendRegister::SetupRows()
{
    for (u32 i = 0; i < ROW_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", s_pRowPaneName, i);
        SetFlagVisible(m_Layout.FindPane(g_FormatBuffer.getCString()), false);
        m_NameNodes[i].m_IsActive = false;
        m_PassportNodes[i].m_IsActive = false;
        m_ChatNodes[i].m_IsActive = false;
        SetFlagVisible(m_HeartPanes[i], false);
        SetFlagVisible(m_FramePanes[i], false);
        SetFlagVisible(m_NgPanes[i], false);
    }
    const netgame::PlayerNo myNo = netgame::GetMyPlayerNo();
    u32 row = 0;
    for (u32 i = 0; i < NETGAME_PLAYER_NUM; i++) {
        if (myNo == i || !netgame::ExistsPlayer(static_cast<netgame::PlayerNo>(i))) {
            continue;
        }
        SvPlayer* player = netgame::GetSvPlayer(static_cast<netgame::PlayerNo>(i));
        if (player != NULL) {
            SetRow(player, row, i);
            row++;
        }
    }
    UpdateRowMarks();
}

// 0x00338F60 (name is ours)
void BsMenuBestFriendRegister::UpdateRowMarks()
{
    const netgame::PlayerNo myNo = netgame::GetMyPlayerNo();
    netgame::NetGameMgr* mgr = netgame::NetGameMgr::s_pInstance;
    u32 row = 0;
    for (u32 i = 0; i < NETGAME_PLAYER_NUM; i++) {
        if (myNo == i || !netgame::ExistsPlayer(static_cast<netgame::PlayerNo>(i))) {
            continue;
        }
        UpdateMarks(mgr, m_HeartPanes[row], m_FramePanes[row], m_NgPanes[row], i);
        row++;
    }
}

// 0x003390C8 NewDialog
void BsMenuBestFriendRegister::State_NewDialog()
{
    if (BsCommonDialog::GetInstance() != NULL || BsMenuMgr::s_Result == BsMenuMgr::RESULT_NONE) {
        return;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    BsMenuMgr* mgr = BsMenuMgr::Get();
    if (player != NULL && !BsMenuMgr::Func6D520C() && !mgr->m_IsCancel) {
        player->playerFlags.chatButtonExplained = true;
    }
    if (m_pYesAction != NULL) {
        (this->*m_pYesAction)();
        return;
    }
    Change(&BsMenuBestFriendRegister::State_Neutral);
}

// 0x006D43BC (folded) NewDialog
void BsMenuBestFriendRegister::Trans_NewDialog()
{
    BsMenuMgr::OpenCommonDialogForResult(true);
}

// 0x003391A0 Out
void BsMenuBestFriendRegister::State_Out()
{
    if (!m_OutAnim.IsDone()) {
        m_OutAnim.IncreaseFrame();
        m_Layout.Animate();
        return;
    }
    m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
    if (m_PassportControl.IsSelectOkDone()) {
        // the passport of the chosen player
        m_PassportControl.ButtonActionControl::Reset();
        Change(&BsMenuBestFriendRegister::State_PassportDataSet);
        return;
    }
    BsMenuTab::s_Flags &= ~(BsMenuTab::MENU_IN | BsMenuTab::MENU_IN_DONE);
    StopSelf();
    Change(&BsMenuBestFriendRegister::State_Idle);
}

// 0x0033926C Out
void BsMenuBestFriendRegister::Trans_Out()
{
    m_PassportControl.m_Flags |= ButtonActionControl::DISABLED;
    m_NameControl.m_Flags |= ButtonActionControl::DISABLED;
    m_ChatControl.m_Flags |= ButtonActionControl::DISABLED;
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
    m_OutAnim.SetFrame(0.0f);
    BsMenuTab::s_Flags &= ~BsMenuTab::MENU_OUT;
}

// 0x003392FC (name is ours)
void BsMenuBestFriendRegister::ClearActions()
{
    m_pYesAction = NULL;
    m_pNoAction = NULL;
    m_pYesState = NULL;
    m_pNoState = NULL;
}

// 0x00339334 (name is ours)
void BsMenuBestFriendRegister::SetTitle()
{
    script::WordFix<40> title;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&title, "SYS_2D_UI", SYS_2D_UI_PEOPLE_HERE_TITLE, 0);
    script::UiMgr::s_pInstance->End();
    m_Title.SetText(&title);
    m_Title.CommitText();
}

// 0x0033941C PassportIn
void BsMenuBestFriendRegister::State_PassportIn()
{
    if (m_Passport.IsInDone()) {
        Change(&BsMenuBestFriendRegister::State_CommonButtonIn);
        return;
    }
    static_cast<SoPaCaWindowBase&>(m_Passport).Update();
}

// 0x003394C8 PassportIn
void BsMenuBestFriendRegister::Trans_PassportIn()
{
    // (Passport::StartIn, which ARMCC embedded)
    m_Passport.ChangeInline(&Passport::State_In);
    static_cast<SoPaCaWindowBase&>(m_Passport).Update();
    m_IsPassportShown = true;
    SoundMgr::PlaySound(SE_SYS_PRF_OPEN, 0.0f);
}

// 0x00339620 PassportOut
void BsMenuBestFriendRegister::State_PassportOut()
{
    if (m_Passport.IsOutDone()) {
        m_IsPassportShown = false;
        Change(&BsMenuBestFriendRegister::State_In);
        return;
    }
    static_cast<SoPaCaWindowBase&>(m_Passport).Update();
}

// 0x003396DC PassportOut
void BsMenuBestFriendRegister::Trans_PassportOut()
{
    // (Passport::StartOut, which ARMCC embedded)
    m_Passport.ChangeInline(&Passport::State_Out);
}

// (inline) the control of a button per row (the descriptions are local arrays of the setup functions)
DECOMP_ALWAYS_INLINE static void SetupRowControl(ButtonActionControl* control, ButtonActionNode* nodes,
                                                 ::Layout* layout, ssys::ma::lyt::ArcResAccReader* reader,
                                                 const char* pane, const char* group, SeID seOk, bool soundMode)
{
    ButtonActionControl::Description desc = {
        NULL, NULL, NULL, "map_bestFrnd_touch.bclan", "map_bestFrnd_select.bclan", "map_bestFrnd_touch_ok.bclan",
        "map_bestFrnd_select_ok.bclan", CONTROL_CURSOR_TIMER, NULL};
    desc.resAcc = reader;
    desc.layout = layout;
    control->Initialize(desc, NULL);
    control->m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    for (u32 i = 0; i < BsMenuBestFriendRegister::ROW_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", pane, i);
        info.pane = layout->FindPane(g_FormatBuffer.getCString());
        g_FormatBuffer.format("%s_%02d", group, i);
        info.group = layout->FindGroup(g_FormatBuffer.getCString());
        info.index = i;
        info.input = 0;
        ButtonActionNode* node = &nodes[i];
        node->Initialize(info);
        control->AddNode(node, true);
        node->m_SeOk = seOk;
        node->m_OkSoundEnabled = true;
        node->m_Se = static_cast<SeID>(seOk - 1);
        node->m_SoundEnabled = true;
        node->m_SoundMode = soundMode;
    }
    control->SetCursor(false);
    control->m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
}

// 0x003397FC (name is ours)
void BsMenuBestFriendRegister::SetupChatControl()
{
    SetupRowControl(&m_ChatControl, m_ChatNodes, &m_Layout, &m_Reader, "B_chat", "G_chat",
                    SE_SYS_PARTY_CHAT_BTN_SELECTED, true);
}

// 0x003399B8 CommonButtonIn
void BsMenuBestFriendRegister::State_CommonButtonIn()
{
    if (m_Buttons.m_Control.IsBusy()) {
        m_Buttons.Update();
        return;
    }
    if (m_IsPassportShown == true) {
        Change(&BsMenuBestFriendRegister::State_PassportNeutral);
        return;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        Change(&BsMenuBestFriendRegister::State_Neutral);
        return;
    }
    if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH) {
        // the window and the blocking are explained once on the island
        if (player->playerFlags.peopleHereIslandExplained) {
            Change(&BsMenuBestFriendRegister::State_Neutral);
            return;
        }
        SetUiDialog(SYS_2D_UI_PEOPLE_HERE_ISLAND, SYS_2D_UI_BUTTON_NEXT);
        ClearActions();
        m_pYesAction = &BsMenuBestFriendRegister::OpenBlockIntroDialog1;
        Change(&BsMenuBestFriendRegister::State_DialogIn);
        return;
    }
    if (player->playerFlags.peopleHereExplained) {
        Change(&BsMenuBestFriendRegister::State_Neutral);
        return;
    }
    if (net::Net::Get()->IsLocal()) {
        const bool isCardSet = nn::friends::CTR::detail::IsPlayedGameHidden();
        const bool isCardExplained = player->playerFlags.friendCardExplained;
        if (isCardSet) {
            if (isCardExplained) {
                SetUiDialog(SYS_2D_UI_PEOPLE_HERE_FRIEND_CARD_DONE, SYS_2D_UI_BUTTON_NEXT);
                ClearActions();
                m_pYesAction = &BsMenuBestFriendRegister::OpenIntroDialog2;
                Change(&BsMenuBestFriendRegister::State_DialogIn);
                return;
            }
        } else {
            if (isCardExplained) {
                Change(&BsMenuBestFriendRegister::State_Neutral);
                return;
            }
            SetUiDialog(SYS_2D_UI_PEOPLE_HERE_TOWN, SYS_2D_UI_BUTTON_NEXT);
            ClearActions();
            m_pYesAction = &BsMenuBestFriendRegister::OpenFriendCardIntroDialog;
            Change(&BsMenuBestFriendRegister::State_DialogIn);
            return;
        }
    }
    SetUiDialog(SYS_2D_UI_PEOPLE_HERE_TOWN, SYS_2D_UI_BUTTON_NEXT);
    ClearActions();
    m_pYesAction = &BsMenuBestFriendRegister::OpenIntroDialog1;
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x00339BF0 RegisterFriend
void BsMenuBestFriendRegister::State_RegisterFriend()
{
    netgame::NetGameMgr::s_pInstance->m_Mgr8B8.SendProfile(static_cast<netgame::PlayerNo>(m_SelectedPlayer));
    Change(&BsMenuBestFriendRegister::State_Neutral);
}

// 0x00339C38 CommonButtonIn
void BsMenuBestFriendRegister::Trans_CommonButtonIn()
{
    m_Buttons.m_Control.StartIn();
}

// 0x00339C44 RegisterFriend
void BsMenuBestFriendRegister::Trans_RegisterFriend()
{
    // empty (in the original too)
}

// 0x00339C48 (name is ours)
void BsMenuBestFriendRegister::SetupNameControl()
{
    SetupRowControl(&m_NameControl, m_NameNodes, &m_Layout, &m_Reader, "B_cntnts", "G_list",
                    SE_SYS_PARTY_NAME_SELECTED, false);
}

// 0x00339DF8 CommonButtonOut
void BsMenuBestFriendRegister::State_CommonButtonOut()
{
    if (m_Buttons.m_Control.IsBusy()) {
        m_Buttons.Update();
        return;
    }
    if (m_IsPassportShown == true) {
        Change(&BsMenuBestFriendRegister::State_PassportOut);
        return;
    }
    Change(&BsMenuBestFriendRegister::State_Out);
}

// 0x00339E68 PassportDataSet
void BsMenuBestFriendRegister::State_PassportDataSet()
{
    static_cast<SoPaCaWindowBase&>(m_Passport).Update();
    // the comment is shown
    if (m_Passport.m_Comment.m_IsTextChecked == true) {
        Change(&BsMenuBestFriendRegister::State_PassportIn);
    }
}

// 0x00339EB0 PassportNeutral
void BsMenuBestFriendRegister::State_PassportNeutral()
{
    static_cast<SoPaCaWindowBase&>(m_Passport).Update();
    if (IsControlBusy(m_Passport.m_ProfileControl) || IsControlBusy(m_Passport.m_Comment.m_Control) ||
        IsControlBusy(m_Passport.m_BadgeControl)) {
        return;
    }
    if (m_Passport.IsBadgeSelected()) {
        return;
    }
    if (m_Passport.GetState() != &Passport::State_NeutralProfile &&
        m_Passport.GetState() != &Passport::State_NeutralBadge) {
        return;
    }
    m_Buttons.Update();
    Control1Button* control = &m_Buttons.m_Control;
    if (control->IsSelectingOk()) {
        m_Passport.m_IsSideLocked = true;
        return;
    }
    if (control->IsSelectOkDone()) {
        BsMenuMgr::s_Result = control->GetDecidedIndex();
        Change(&BsMenuBestFriendRegister::State_CommonButtonOut);
    }
}

// 0x0033A05C CommonButtonOut
void BsMenuBestFriendRegister::Trans_CommonButtonOut()
{
    m_Buttons.m_Control.StartOut();
}

// 0x0033A068 PassportDataSet
void BsMenuBestFriendRegister::Trans_PassportDataSet()
{
    SetPassportProfile(m_Passport, m_pSelected, 0.0f);
    script::WordFix<33> comment;
    const script::WordCPtrSv text(m_pSelected->tpcText, 33);
    static_cast<script::IWord&>(comment).Copy(text);
    m_Passport.SetComment(&comment, false);
}

// 0x0033A270 PassportNeutral
void BsMenuBestFriendRegister::Trans_PassportNeutral()
{
    m_Buttons.m_Control.Reset();
    m_Passport.m_IsSideLocked = false;
}

// 0x0033A2A0 (name is ours)
void BsMenuBestFriendRegister::SetupPassportControl()
{
    SetupRowControl(&m_PassportControl, m_PassportNodes, &m_Layout, &m_Reader, "B_pspo", "G_pspo",
                    SE_SYS_FRIEND_PRF_SELECTED, true);
}

// 0x0033A44C RegisterBlackList
void BsMenuBestFriendRegister::State_RegisterBlackList()
{
    const u32 principalId = GetPrincipalId(m_SelectedPlayer);
    if (netgame::NetGameMgr::s_pInstance->m_MatchingState.Invite(&principalId, m_BlockText.getCString())) {
        SetUiDialogPerson(SYS_2D_UI_PEOPLE_HERE_BLOCKED, SYS_2D_UI_BUTTON_OK, m_pSelected);
        ClearActions();
        m_pYesAction = NULL;
        Change(&BsMenuBestFriendRegister::State_DialogIn);
        return;
    }
    if (net::Net::Get()->IsError()) {
        Change(&BsMenuBestFriendRegister::State_Neutral);
    }
}

// 0x0033A57C RegisterBlackList
void BsMenuBestFriendRegister::Trans_RegisterBlackList()
{
    m_BlockText.clear();
    const script::WordCPtrSv name(m_pSelected->playerInfo.playerData.playerName, 9);
    m_BlockText.append(sead::SafeStringBase<wchar_t>(reinterpret_cast<const wchar_t*>(name.GetWord())), -1);
    m_BlockText.append(sead::SafeStringBase<wchar_t>(L"@"), -1);
    const script::WordCPtrSv town(m_pSelected->playerInfo.townData.dataTownName, 9);
    m_BlockText.append(sead::SafeStringBase<wchar_t>(reinterpret_cast<const wchar_t*>(town.GetWord())), -1);
}

// 0x0033A680 RegisterBestFriend
void BsMenuBestFriendRegister::State_RegisterBestFriend()
{
    if (!netgame::NetGameMgr::s_pInstance->m_FriendListMgr.ProcessAddBestFriend()) {
        return;
    }
    SetUiDialogPerson(SYS_2D_UI_PEOPLE_HERE_BEST_FRIEND_ADDED, SYS_2D_UI_BUTTON_OK, m_pSelected);
    g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_PARTY_ADD_BEST;
    g_CommonDialogArg.okSe = SE_SYS_DECIDE_L;
    ClearActions();
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL && !player->playerFlags.hasFirstBestFriend) {
        // the first best friend: how to check on them
        player->playerFlags.hasFirstBestFriend = true;
        m_pYesAction = &BsMenuBestFriendRegister::OpenCheckBestFriendsDialog;
    }
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x0033A774 RegisterBestFriend
void BsMenuBestFriendRegister::Trans_RegisterBestFriend()
{
    netgame::NetGameMgr::s_pInstance->m_FriendListMgr.StartAddBestFriend(
        static_cast<netgame::PlayerNo>(m_SelectedPlayer));
}

// 0x0033A7A0 ReRegisterBestFriend
void BsMenuBestFriendRegister::State_ReRegisterBestFriend()
{
    if (!netgame::NetGameMgr::s_pInstance->m_FriendListMgr.ProcessAddBestFriend()) {
        return;
    }
    SetUiDialogPerson(SYS_2D_UI_PEOPLE_HERE_SYSTEM_UPDATED, SYS_2D_UI_BUTTON_OK, m_pSelected);
    g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_PARTY_ADD_BEST;
    g_CommonDialogArg.okSe = SE_SYS_DECIDE_L;
    ClearActions();
    Change(&BsMenuBestFriendRegister::State_DialogIn);
}

// 0x0033A858 ReRegisterBestFriend
void BsMenuBestFriendRegister::Trans_ReRegisterBestFriend()
{
    netgame::NetGameMgr::s_pInstance->m_FriendListMgr.StartAddBestFriend(
        static_cast<netgame::PlayerNo>(m_SelectedPlayer));
}

// 0x0033A884 slot 0x30
oml::framework::Result BsMenuBestFriendRegister::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    m_Buttons.Draw();
    if (m_IsPassportShown == true) {
        static_cast<SoPaCaWindowBase&>(m_Passport).Draw();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0033A8D8 slot 0x0C
oml::framework::Result BsMenuBestFriendRegister::Initialize()
{
    if (!m_Reader.ReadArc("Layout/Friend/map_bestFrnd.arc") || !m_Passport.ReadArchive() || !m_Buttons.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    SetupLayout();
    m_Buttons.Setup(1);
    Control1Button* control = &m_Buttons.m_Control;
    control->SetDecide(false);
    control->SetText(SYS_2D_UI_BUTTON_CLOSE, "SYS_2D_UI");
    BsMenuMgr::s_Result = BsMenuMgr::RESULT_NONE;
    static_cast<SoPaCaWindowBase&>(m_Passport).Setup();
    SetupNameControl();
    SetupPassportControl();
    SetupChatControl();
    BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE;
    Start("BsMenuBestFriendRegister", s_StateInfos, 19);
    return oml::framework::RESULT_SUCCESS;
}

// 0x0033AA5C slot 0x24
oml::framework::Result BsMenuBestFriendRegister::Calc()
{
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0033AAEC slot 0x18
oml::framework::Result BsMenuBestFriendRegister::Finalize()
{
    m_Reader.Clear();
    m_Layout.UnbindAllAnimation();
    m_Buttons.Finalize();
    static_cast<SoPaCaWindowBase&>(m_Passport).Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0033AB2C (name after the RTTI)
BsMenuBestFriendRegister::BsMenuBestFriendRegister()
    : m_IsPassportShown(false), m_IsBlockIntroDone(false), m_IsIntroDone(false), m_IsFriendCardDone(false),
      m_SelectedPlayer(-1), m_SelectedRow(-1), m_pSelected(NULL), m_Unknown0x8AB4(0), m_Title(40), m_pYesState(NULL),
      m_pNoState(NULL), m_pYesAction(NULL), m_pNoAction(NULL)
{
}

// 0x0033AD90 slot 0x00
// 0x0033AD80 (deleting dtor)
// 0x00777E80 (thunk)
// 0x00777E6C (deleting thunk)
BsMenuBestFriendRegister::~BsMenuBestFriendRegister()
{
    // (only the members are destroyed)
}
