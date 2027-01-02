#include "Bs/dBsMenuTab.h"
#include "ssys/ma/dVec3.h"
#include "Player/dPlayerApi.h"

#include "Audio/bgm/dBgmTrackMixer.h"
#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsDemoCancelMgr.h"
#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuMap.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Other/dComDialogA.h"
#include "Other/dControl1Button.h"
#include "Other/dControl2Button.h"
#include "Other/dPaneVisible.h"
#include "script/dSys2DUiLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvBestFriendList.h"
#include "Sv/dSvPlayer.h"
#include "demo/demo_Api.h"
#include "font/dMgr.h"
#include "net/dNetBrowser.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dGameGlobals.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/netgame_Api.h"
#include "script/dSys2DDialogTextLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "stage/stage_Api.h"

// (s_Flags 0x00950D68 is defined in dBsMenuMgr.cpp: it lies in the middle of the BsMenuMgr block)
// 0x00950D88
bool BsMenuTab::s_WasBackPressed;
// 0x00951070
SeID BsMenuTab::s_TabOpenSe[TAB_NUM] = {
    SE_SYS_MAIN_TAB_UI_OPEN, SE_SYS_MAIN_TAB_UI_OPEN, SE_SYS_MAIN_TAB_UI_OPEN, SE_SYS_MAIN_TAB_UI_OPEN,
    SE_SYS_MAIN_TAB_UI_OPEN, SE_SYS_MAIN_TAB_UI_OPEN, SE_SYS_MAIN_TAB_UI_OPEN, SE_SYS_MAIN_TAB_UI_OPEN,
    SE_SYS_MAIN_TAB_UI_OPEN, SE_SYS_MAIN_TAB_UI_OPEN, SE_SYS_MAIN_TAB_UI_OPEN,
};
// 0x00854774
const u8 BsMenuTab::s_TabMenus[TAB_NUM] = {
    BsMenuMgr::MENU_ITEM,      BsMenuMgr::MENU_MY_DESIGN,           BsMenuMgr::MENU_BOOK,
    BsMenuMgr::MENU_PASSPORT,  BsMenuMgr::MENU_BEST_FRIEND_LIST_MGR, BsMenuMgr::MENU_BEST_FRIEND_REGISTER,
    BsMenuMgr::MENU_CHAT,      BsMenuMgr::MENU_REACTION,            BsMenuMgr::MENU_BOOK,
    BsMenuMgr::MENU_BOOK,      BsMenuMgr::MENU_PASSPORT,
};
// 0x00854864
const BsMenuTab::Info BsMenuTab::s_StateInfos[27] = {
    {"待機", &BsMenuTab::Trans_Idle, &BsMenuTab::State_Idle},
    {"タブＩＮ", &BsMenuTab::Trans_TabIn, &BsMenuTab::State_TabIn},
    {"タブＯＵＴ", &BsMenuTab::Trans_TabOut, &BsMenuTab::State_TabOut},
    {"タブ選択", &BsMenuTab::Trans_TabSelection, &BsMenuTab::State_TabSelection},
    {"メニューイン", &BsMenuTab::Trans_MenuIn, &BsMenuTab::State_MenuIn},
    {"メニュー切り替え", &BsMenuTab::Trans_SwitchMenu, &BsMenuTab::State_SwitchMenu},
    {"メニューアウト", &BsMenuTab::Trans_MenuOut, &BsMenuTab::State_MenuOut},
    {"メニューアウト待ち", &BsMenuTab::Trans_MenuOutWait, &BsMenuTab::State_MenuOutWait},
    {"待機", &BsMenuTab::Trans_Wait, &BsMenuTab::State_Wait},
    {"チャット用タブ退場", &BsMenuTab::Trans_TabChatExit, &BsMenuTab::State_TabChatExit},
    {"チャット用タブ入場", &BsMenuTab::Trans_TabChatEnter, &BsMenuTab::State_TabChatEnter},
    {"タブ出現待ち", &BsMenuTab::Trans_TabAppearWait, &BsMenuTab::State_TabAppearWait},
    {"メニューアウト待ち", &BsMenuTab::Trans_MenuOutWait2, &BsMenuTab::State_MenuOutWait2},
    {"チャット終了待ち", &BsMenuTab::Trans_ChatEndWait, &BsMenuTab::State_ChatEndWait},
    {"下メニュー切り替え", &BsMenuTab::Trans_SwitchLowerMenu, &BsMenuTab::State_SwitchLowerMenu},
    {"もどる", &BsMenuTab::Trans_Back, &BsMenuTab::State_Back},
    {"Mydesign用タブ退場", &BsMenuTab::Trans_TabMyDesignExit, &BsMenuTab::State_TabMyDesignExit},
    {"Mydesign用タブ入場", &BsMenuTab::Trans_TabMyDesignEnter, &BsMenuTab::State_TabMyDesignEnter},
    {"地図同期タブ入場", &BsMenuTab::Trans_TabMapSyncEnter, &BsMenuTab::State_TabMapSyncEnter},
    {"上タブをすべてイン", &BsMenuTab::Trans_AllTopTabsIn, &BsMenuTab::State_AllTopTabsIn},
    {"上タブをすべてアウト", &BsMenuTab::Trans_AllTopTabsOut, &BsMenuTab::State_AllTopTabsOut},
    {"上タブをイン", &BsMenuTab::Trans_TopTabIn, &BsMenuTab::State_TopTabIn},
    {"上タブをアウト", &BsMenuTab::Trans_TopTabOut, &BsMenuTab::State_TopTabOut},
    {"下タブをイン", &BsMenuTab::Trans_BottomTabIn, &BsMenuTab::State_BottomTabIn},
    {"メニュー終了まで待機", &BsMenuTab::Trans_WaitMenuEnd, &BsMenuTab::State_WaitMenuEnd},
    {"画像投稿", &BsMenuTab::Trans_ImageUp, &BsMenuTab::State_ImageUp},
    {"ランダムマッチ帰還", &BsMenuTab::Trans_ExitIslandPressed, &BsMenuTab::State_ExitIslandPressed},
};

namespace {
// the size of the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x4000;
// the layer of the layout (in front of the menus)
const u8 LAYOUT_LAYER = 135;
// the presses the tab selection turns into a think order of the player (demo)
const s32 SELECTION_DELAY = 5;
// the blinks of the friend mark and of the plus tab
const s32 FRIEND_ON_BLINKS = 4;
const s32 PLUS_ON_BLINKS = 3;
// the number of entries of the online best friends (FriendListMgr::GetBestFriendFlag)
const u32 BEST_FRIEND_NUM = 32;
// the argument of demo::MakeOrderPlayerThink when a tab is pressed while the player thinks
const u8 THINK_PARAM_TAB = 139;

inline u16 TabBit(u32 tab)
{
    return 1 << tab;
}

// the post tab is shown: no local, friend or random match is connecting (in a local match only alone), and no tab
// or the post or back tab is the current one
inline bool IsPostTabShown(s8 currentTab)
{
    netgame::ConnectMgr* connect = &netgame::NetGameMgr::s_pInstance->m_ConnectMgr;
    if (connect->IsConnectingOrDisconnecting(netgame::ConnectMgr::CONNECTION_LOCAL)) {
        return false;
    }
    if (connect->IsConnectingOrDisconnecting(netgame::ConnectMgr::CONNECTION_FRIEND_MATCH)) {
        if (netgame::IsMultiplePlayer()) {
            return false;
        }
    } else if (connect->IsConnectingOrDisconnecting(netgame::ConnectMgr::CONNECTION_RANDOM_MATCH)) {
        return false;
    }
    return currentTab == BsMenuTab::TAB_BACK || currentTab == BsMenuTab::TAB_NONE || currentTab == BsMenuTab::TAB_POST;
}

// the call tab is shown: on the tour desk during a random match, unless the player is the one the tour waits for
inline bool IsCallTabShown(s8 currentTab)
{
    netgame::ConnectMgr* connect = &netgame::NetGameMgr::s_pInstance->m_ConnectMgr;
    if (stage::GetCurrent() != stage::NAME_TOUR_DESK) {
        return false;
    }
    if (!connect->IsConnectingOrDisconnecting(netgame::ConnectMgr::CONNECTION_RANDOM_MATCH)) {
        return false;
    }
    if (netgame::g_TourStatus.state == netgame::TourStatus::STATE_TOUR &&
        netgame::GetMyPlayerNo() == netgame::g_TourStatus.chooser) {
        return false;
    }
    return currentTab == BsMenuTab::TAB_BACK || currentTab == BsMenuTab::TAB_NONE || currentTab == BsMenuTab::TAB_PLUS ||
           currentTab == BsMenuTab::TAB_CALL;
}

// a text of SYS_2D_Dialog_Text in the common dialog of the kind
inline void OpenDialogText(s32 index, u8 kind)
{
    BsMenuMgr::Func6D32D0();
    DialogTextRequest request;
    request.Clear();
    request.index = index;
    g_CommonDialogArg.kind = kind;
    g_DialogTextRequest = request;
    BsMenuMgr::Func6D406C(false);
}

// the hand cursor of the menus ends
inline void EndHandMode()
{
    if (BsMenuMgr::Get()->m_HandMode == 1) {
        if (BsMenuMgr::Get()->m_pBsHandCursor != NULL) {
            BsMenuMgr::Get()->m_pBsHandCursor->Disable();
        }
        BsMenuMgr::Get()->m_HandMode = 0;
    }
}

// the button of the tab looks pressed
inline void ShowPressed(ButtonActionNodeEx& node)
{
    node.m_IsPressed = true;
    node.Animate(node.m_TouchOk, node.m_IsPressed);
    node.Animate(node.m_SelectOk, node.m_IsPressed);
}

// the x of a pane changes (y and z stay)
inline void SetPaneX(nw::lyt::Pane* pane, f32 x)
{
    pane->SetTranslate(ssys::ma::Vec3(x, pane->m_Translate.y, pane->m_Translate.z));
}
} // namespace

// 0x006D53CC (name is ours)
void BsMenuTab::Build()
{
    m_MenuTab.SetArcResAccReader(&m_ArcReader);
    m_ArcReader.GetResourceAccessorVRAM()->RegistFont(
        font::Mgr::s_pInstance->GetFontName(font::GARDEN_MSG_16)->getCString(),
        font::Mgr::s_pInstance->GetFont(font::GARDEN_MSG_16));
    m_ArcReader.GetResourceAccessorVRAM()->RegistFont(
        font::Mgr::s_pInstance->GetFontName(font::GARDEN_RUBY)->getCString(),
        font::Mgr::s_pInstance->GetFont(font::GARDEN_RUBY));
    m_MenuTab.Build("menu_tab.bclyt", NULL, CMD_CACHE_SIZE);
    m_MenuTab.SetLayer(LAYOUT_LAYER);
    m_In.Initialize("menu_tab_in.bclan", &m_ArcReader);
    m_Out.Initialize("menu_tab_out.bclan", &m_ArcReader);
    m_ChatOnly.Initialize("menu_tab_chat_only.bclan", &m_ArcReader);
    m_FriendOn.Initialize("menu_tab_friend_on.bclan", &m_ArcReader);
    m_PlusOn.Initialize("menu_tab_plus_on.bclan", &m_ArcReader);

    // (the tables are copied from the initializer images 0x00854780/0x008547AC)
    const char* const groupNames[TAB_NUM] = {
        "G_itm_scrn_00",  "G_Dsin_scrn_00", "G_rfrnc_scrn_00", "G_frnd_scrn_00", "G_list_scrn_00", "Gr_plus_00",
        "G_chat_scrn_00", "G_manp_00",      "G_post_00",       "G_call_00",      "G_back_00",
    };
    for (s32 i = 0; i < TAB_NUM; i++) {
        m_pGroups[i] = m_MenuTab.FindGroup(groupNames[i]);
    }
    const char* const paneNames[TAB_NUM] = {
        "N_itm_scrn_00",  "N_Dsin_scrn_00", "N_rfrnc_scrn_00", "N_frnd_scrn_00", "N_list_scrn_00", "N_plus_00",
        "N_chat_scrn_00", "N_manp_00",      "N_post_00",       "N_call_00",      "N_back_00",
    };
    for (s32 i = 0; i < TAB_NUM; i++) {
        m_pPanes[i] = m_MenuTab.FindPane(paneNames[i]);
    }
    m_pFriOn = m_MenuTab.FindPane("N_fri_on");
    m_pGFriOn = m_MenuTab.FindGroup("G_fri_on");
    m_pMark = m_MenuTab.FindPane("P_mark");
    m_pGPlusOn = m_MenuTab.FindGroup("G_plus_on");
    m_pImTab01 = m_MenuTab.FindPane("im_tab_01");
    m_pImTab0 = m_MenuTab.FindPane("im_tab_00");
    m_pChatScrn = m_MenuTab.FindPane("N_chat_scrn_00");
    m_pManp = m_MenuTab.FindPane("N_manp_00");
}

// 0x006D5738 (name is ours)
void BsMenuTab::ApplyRequest()
{
    const u8 request = BsMenuMgr::s_Unknown950D24;
    BsMenuMgr::s_Unknown950D24 = REQUEST_NONE;
    switch (request) {
    case REQUEST_TAB_OUT:
        if (!::state::Mode<BsMenuTab>::IsState(&BsMenuTab::State_ExitIslandPressed) &&
            !::state::Mode<BsMenuTab>::IsState(&BsMenuTab::State_TabOut)) {
            m_CurrentTab = TAB_NONE;
            Change(&BsMenuTab::State_TabOut);
        }
        break;
    case REQUEST_TAB_IN:
        Change(&BsMenuTab::State_TabIn);
        break;
    case REQUEST_MAP_SYNC:
        if (stage::IsKind(stage::KIND_MODEL_HOUSE, stage::GetCurrent()) ||
            stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage::GetCurrent())) {
            audio::bgm::GetTrackMixer()->RemoveMix(audio::bgm::TrackMixer::MIX_MENU);
            return;
        }
        if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
            s_Flags = (s_Flags & ~(FLAG_MAP_2 | FLAG_MAP_4)) | FLAG_MAP_1;
        }
        if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH &&
            (netgame::g_TourStatus.talkRequests & (1 << netgame::GetMyPlayerNo())) != 0) {
            Change(&BsMenuTab::State_ExitIslandPressed);
            return;
        }
        Change(&BsMenuTab::State_TabMapSyncEnter);
        break;
    case REQUEST_MENU_OUT:
        Change(&BsMenuTab::State_MenuOut);
        break;
    case REQUEST_MY_DESIGN_EXIT:
        Change(&BsMenuTab::State_TabMyDesignExit);
        break;
    case REQUEST_MY_DESIGN_ENTER:
        Change(&BsMenuTab::State_TabMyDesignEnter);
        break;
    case REQUEST_ALL_TOP_TABS_IN:
        Change(&BsMenuTab::State_AllTopTabsIn);
        break;
    case REQUEST_ALL_TOP_TABS_OUT:
        Change(&BsMenuTab::State_AllTopTabsOut);
        break;
    case REQUEST_TOP_TAB_IN:
        Change(&BsMenuTab::State_TopTabIn);
        break;
    case REQUEST_TOP_TAB_OUT:
        Change(&BsMenuTab::State_TopTabOut);
        break;
    case REQUEST_BOTTOM_TAB_IN:
        Change(&BsMenuTab::State_BottomTabIn);
        break;
    }
}

// 0x006D59E4 | libgarden [tier A]
void BsMenuTab::UpdateIn()
{
    if ((s_Flags & INVENTORY_TAB_ONLY) != 0) {
        m_BoundTabAnimsBits &= ~(TabBit(TAB_DESIGN) | TabBit(TAB_REFERENCE) | TabBit(TAB_TPC) | TabBit(TAB_FRIEND_LIST));
    }
    UpdateUpperTabAppearance();
    if (!BsMenuMgr::CanOpenMenuThink()) {
        for (s32 i = 0; i < TAB_NUM; i++) {
            if (i == TAB_CHAT || i == TAB_MANP) {
                continue;
            }
            if ((m_BoundTabAnimsBits & TabBit(i)) != 0) {
                m_BoundTabAnimsBits &= ~TabBit(i);
            }
        }
    }
    if (stage::GetCurrent() == stage::NAME_ISLAND_TREASURE_HUNT ||
        stage::GetCurrent() == stage::NAME_ISLAND_TREASURE_HUNT_RESULT) {
        m_BoundTabAnimsBits &= ~TabBit(TAB_DESIGN);
    }
    const SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        m_BoundTabAnimsBits &= ~TabBit(TAB_TPC);
    } else if (!player->playerFlags.finishedFirstDay) {
        if ((m_BoundTabAnimsBits & TabBit(TAB_TPC)) != 0) {
            m_BoundTabAnimsBits &= ~TabBit(TAB_TPC);
        }
    }
    SvPlayer* current = SvGetCurrentPlayer();
    if (current != NULL && !current->playerFlags.unk_0x1F_5) {
        GetSharedData();
        if (SvGetBestFriendList()->HasFriend()) {
            current->playerFlags.unk_0x1F_5 = true;
        } else if ((m_BoundTabAnimsBits & TabBit(TAB_FRIEND_LIST)) != 0) {
            m_BoundTabAnimsBits &= ~TabBit(TAB_FRIEND_LIST);
        }
    }
    if ((m_BoundTabAnimsBits & TabBit(TAB_PLUS)) != 0) {
        if (netgame::IsMultiPlayer()) {
            m_BoundTabAnimsBits |= TabBit(TAB_PLUS);
        } else {
            m_BoundTabAnimsBits &= ~TabBit(TAB_PLUS);
        }
        m_VisibleTabsBits &= ~TabBit(TAB_BACK);
    }
    UpdateLowerTabAppearance();
    m_BoundTabAnimsBits &= ~TAB_BITS_BOUND;
    for (s32 i = 0; i < TAB_NUM; i++) {
        if ((m_BoundTabAnimsBits & TabBit(i)) != 0 && (m_VisibleTabsBits & TabBit(i)) == 0) {
            SetFlagVisible(m_pPanes[i], true);
            m_MenuTab.BindAnimation(&m_In, m_pGroups[i], false);
            m_ActionNodes[i].m_IsActive = false;
            m_BoundTabAnimsBits |= TAB_BITS_BOUND;
        }
    }
    if ((m_BoundTabAnimsBits & TAB_BITS_BOUND) != 0) {
        m_In.SetFrame(0.0f);
        m_MenuTab.Animate();
    }
}

// 0x006D5C78
void BsMenuTab::State_Idle()
{
    // empty (in the original too)
}

// 0x006D5C7C
void BsMenuTab::Trans_Idle()
{
    // empty (in the original too)
}

// 0x006D5C80 (name is ours)
void BsMenuTab::UpdateButtons()
{
    if ((s_Flags & DO_NOT_UPDATE_BUTTONS) == 0) {
        m_ButtonControl1.Update();
        m_ButtonControl2.Update();
    }
    if (!::state::Mode<BsMenuTab>::IsState(&BsMenuTab::State_TabSelection) || m_CurrentTab != TAB_NONE) {
        return;
    }
    if (g_pUnknown950D98 != NULL || (!Func5C382C() && m_TabSelection != 0)) {
        const s8 index = m_ButtonControl1.GetSelectedIndex();
        if (index != -1) {
            if (static_cast<u32>(index) < TAB_NUM && m_ActionNodes[index].IsOkOngoing()) {
                m_ActionNodes[index].EndSelectOk();
            }
            m_ActionNodes[index].ButtonActionNodeEx::ResetSelect();
            m_ButtonControl1.Reset();
            m_ButtonControl1.UnselectActive();
            m_ButtonControl1.Update();
        }
        m_ButtonControl1.SetFlags(ButtonActionControl::DISABLED, true);
        if (g_pUnknown950D98 != NULL) {
            m_ActionNodes[TAB_CHAT].ButtonActionNodeEx::ResetSelect();
            m_ActionNodes[TAB_MANP].ButtonActionNodeEx::ResetSelect();
            m_ButtonControl2.Reset();
            m_ButtonControl2.UnselectActive();
            m_ButtonControl2.Update();
            m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, true);
        }
    } else {
        m_ButtonControl1.SetFlags(ButtonActionControl::DISABLED, false);
        m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, false);
    }
}

// 0x006D5E44
void BsMenuTab::State_TabIn()
{
    if (AnimateIn()) {
        if (demo::CheckOrder(demo::PLAYER_THINK, false)) {
            demo::EndPlayerThink();
        } else if (demo::CheckOrder(demo::ORDER_13, false)) {
            demo::EndOrder13();
        }
        m_CurrentTab = TAB_NONE;
        Change(&BsMenuTab::State_TabSelection);
    }
}

// 0x006D5EB4 (name is ours)
void BsMenuTab::UnselectCurrent()
{
    if (m_ButtonControl1.m_pCurrent != NULL) {
        m_ButtonControl1.UnselectCurrent();
    }
    if (m_ButtonControl2.m_pCurrent != NULL) {
        m_ButtonControl2.UnselectCurrent();
    }
}

// 0x006D5EF0 | libgarden [tier A]
bool BsMenuTab::CheckInput()
{
    if (!BsMenuMgr::s_pInstance->IsPressed(BsMenuMgr::INPUT_DPAD_DOWN) &&
        !BsMenuMgr::s_pInstance->IsPressed(BsMenuMgr::INPUT_CPAD_DOWN)) {
        return false;
    }
    BsMenuMgr::s_pInstance->m_HandGrabTimer = 0;
    return false;
}

// 0x006D5F34 | libgarden [tier A]
void BsMenuTab::State_MenuIn()
{
    if (AnimateOut() && BsMenuMgr::IsAllMenusClosed() && (s_Flags & FLAG_MAP_4) != 0) {
        Change(&BsMenuTab::State_SwitchMenu);
    }
}

// 0x006D5F80 | libgarden [tier A]
void BsMenuTab::State_TabSelection()
{
    ButtonActionControlEx& control = m_ButtonControl1;
    if (control.IsSelectOkDone() || control.IsSelectOkOngoing()) {
        const s8 selected = control.GetSelectedIndex();
        if (m_CurrentTab != TAB_BACK && m_CurrentTab != selected) {
            m_TabSelection = 0;
            if (m_Mode == MODE_NONE) {
                u8 mode;
                if (g_pUnknown950D98 != NULL) {
                    g_pUnknown950D98->invoke();
                    mode = MODE_WAIT;
                } else if (demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false) &&
                           !demo::CheckOrder(demo::PLAYER_THINK, false)) {
                    m_CurrentTab = TAB_NONE;
                    mode = MODE_TAB_SELECTION;
                } else if (demo::CheckOrder(demo::PLAYER_THINK, false) ||
                           demo::CheckOrder(demo::ISLAND_FORCE_LEAVE_THINK, false)) {
                    if (BsMenuMgr::s_pInstance->m_pBsMenuMap == NULL || BsMenuMap::s_IsLoaded != 0) {
                        mode = MODE_MENU_IN;
                    } else {
                        mode = MODE_NONE;
                    }
                } else if (m_SelectionDelay == 0) {
                    m_CurrentTab = TAB_NONE;
                    mode = MODE_TAB_SELECTION;
                } else {
                    m_SelectionDelay--;
                    if (selected == TAB_CALL) {
                        demo::MakeOrderIslandForceLeaveThink();
                    } else {
                        demo::MakeOrderPlayerThink(THINK_PARAM_TAB);
                    }
                    mode = MODE_NONE;
                }
                m_Mode = mode;
                if (!BsMenuMgr::CanOpenMenuThink()) {
                    m_Mode = MODE_TOP_TAB_OUT;
                }
            }
        }
        if (selected == TAB_BACK || (m_CurrentTab != TAB_NONE && selected == TAB_ITEM)) {
            s_WasBackPressed = true;
        }
    }
    if (control.IsSelectOkDone() && ((m_TabSelection == 0 && m_Mode != MODE_NONE) || m_TabSelection == 1)) {
        if (m_CurrentTab != TAB_NONE) {
            m_ActionNodes[m_CurrentTab].m_SeOk = SE_SYS_MAIN_TAB_SELECTED_ON;
            m_ActionNodes[m_CurrentTab].m_OkSoundEnabled = true;
            m_ActionNodes[m_CurrentTab].m_IsBack = 0;
            m_ActionNodes[m_CurrentTab].m_IsOkBack = 0;
            m_ActionNodes[m_CurrentTab].ButtonActionNodeEx::ResetSelect();
        }
        m_ButtonControl1.SetFlags(ButtonActionControl::DISABLED, true);
        m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, true);
        const s8 current = m_CurrentTab;
        const s8 selected = control.GetSelectedIndex();
        m_CurrentTab = selected;
        if (selected == TAB_BACK || selected == current) {
            m_CurrentTab = TAB_BACK;
            Change(&BsMenuTab::State_MenuOut);
        } else if (selected == TAB_POST) {
            Change(&BsMenuTab::State_ImageUp);
        } else if (selected == TAB_CALL) {
            Change(&BsMenuTab::State_ExitIslandPressed);
        } else if (m_Mode == MODE_WAIT) {
            Change(&BsMenuTab::State_Wait);
        } else if (m_Mode == MODE_MENU_IN) {
            Change(&BsMenuTab::State_MenuIn);
        } else {
            m_CurrentTab = TAB_NONE;
            if (m_Mode == MODE_TOP_TAB_OUT) {
                Change(&BsMenuTab::State_TopTabOut);
            } else {
                Change(&BsMenuTab::State_TabSelection);
            }
        }
        control.Reset();
        m_TabSelection = 0;
    } else if (m_ButtonControl2.IsSelectOkDone()) {
        if (m_CurrentTab != TAB_NONE) {
            m_ActionNodes[m_CurrentTab].m_IsActive = true;
        }
        m_ButtonControl1.SetFlags(ButtonActionControl::DISABLED, true);
        m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, true);
        m_CurrentTab = m_ButtonControl2.GetPressedIndex();
        Change(&BsMenuTab::State_TabChatExit);
        m_TabSelection = 0;
    }
    if (m_ButtonControl1.m_pCurrent != NULL || m_ButtonControl2.m_pCurrent != NULL) {
        m_MenuTab.Animate();
        if (m_FriendOn.m_IsBound == 1) {
            m_FriendOn.SetFrame(0.0f);
            m_MenuTab.Animate();
            m_MenuTab.UnbindAnimation(&m_FriendOn, m_pGFriOn, false);
            m_NewFriendOnline = false;
            m_FriendOnTime = 0;
        }
        if (m_PlusOn.m_IsBound == 1) {
            m_PlusOn.SetFrame(0.0f);
            m_MenuTab.Animate();
            m_MenuTab.UnbindAnimation(&m_PlusOn, m_pGPlusOn, false);
            m_PlusOnTime = 0;
        }
    }
    CheckFriendOnline();
    UpdatePlusOn();
}

// 0x006D64BC
void BsMenuTab::State_TabOut()
{
    if (AnimateOut()) {
        Change(&BsMenuTab::State_Idle);
    }
}

// 0x006D64E8
void BsMenuTab::Trans_MenuIn()
{
    s_Flags &= ~MENU_OUT;
    m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, true);
    m_BoundTabAnimsBits |= TabBit(TAB_CHAT) | TabBit(TAB_MANP);
    if (static_cast<u8>(m_CurrentTab) == TAB_PLUS) {
        m_BoundTabAnimsBits |= TabBit(TAB_ITEM) | TabBit(TAB_DESIGN) | TabBit(TAB_REFERENCE) | TabBit(TAB_TPC) |
                               TabBit(TAB_FRIEND_LIST);
    }
    m_BoundTabAnimsBits |= TabBit(TAB_PLUS) | TabBit(TAB_POST) | TabBit(TAB_CALL);
    BindOut();
    if (BsMenuMgr::IsAllMenusClosed()) {
        if (BsMenuMgr::s_pInstance->m_pBsMenuMap == NULL) {
            s_Flags = (s_Flags & ~FLAG_MAP_2) | FLAG_MAP_4;
        } else {
            BsMenuMgr::s_Unknown950D25 = 0;
        }
        if (BsMenuMgr::s_pInstance->m_pRoomMgr != NULL) {
            BsMenuMgr::s_RoomMgrState = 0;
        }
    } else {
        s_Flags |= MENU_OUT;
    }
}

// 0x006D65C0
void BsMenuTab::Trans_TabSelection()
{
    m_ButtonControl1.UnselectActive();
    m_ButtonControl1.Reset();
    m_ButtonControl1.SetFlags(ButtonActionControl::DISABLED, false);
    m_ButtonControl1.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_NODE_SHORTCUT;
    if (static_cast<u32>(m_CurrentTab) <= TAB_FRIEND_LIST) {
        m_ButtonControl1.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR |
                                    ButtonActionControl::ENABLE_NODE_SHORTCUT;
    }
    m_ButtonControl2.Reset();
    if ((m_VisibleTabsBits & TabBit(TAB_CHAT)) != 0 || (m_VisibleTabsBits & TabBit(TAB_MANP)) != 0) {
        m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, false);
        m_ButtonControl2.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_NODE_SHORTCUT;
    }
    m_SelectionDelay = SELECTION_DELAY;
    m_Mode = MODE_NONE;
    m_TabSelection = 1;
    s_WasBackPressed = false;
}

// 0x006D6690 | libgarden [tier A]
void BsMenuTab::State_MenuOut()
{
    if (AnimateTabOut(TAB_BACK) && BsMenuMgr::IsAllMenusClosed()) {
        s_WasBackPressed = false;
        BsMenuBg::s_pInstance->ChangeBg(TAB_BACK);
        Change(&BsMenuTab::State_TabMapSyncEnter);
    }
}

// 0x006D66F0
void BsMenuTab::State_TopTabIn()
{
    if (AnimateIn()) {
        Change(&BsMenuTab::State_TabSelection);
    }
}

// 0x006D671C | libgarden [tier A]
void BsMenuTab::Trans_MenuOut()
{
    if (m_CurrentTab > TAB_NONE) {
        m_ActionNodes[m_CurrentTab].m_IsActive = true;
        m_ActionNodes[m_CurrentTab].ButtonActionNodeEx::ResetSelect();
    }
    m_CurrentTab = TAB_BACK;
    EndHandMode();
    s_Flags |= MENU_OUT;
    if ((m_VisibleTabsBits & TabBit(TAB_BACK)) != 0) {
        m_MenuTab.BindAnimation(&m_Out, m_pGroups[TAB_BACK], false);
        m_ActionNodes[TAB_BACK].m_IsActive = false;
        m_Out.SetFrame(0.0f);
    }
    m_DisableBits |= 1;
    m_TabSelection = 0;
}

// 0x006D682C
void BsMenuTab::Trans_TopTabIn()
{
    m_TopTabMode = 1;
    m_ActionNodes[TAB_CHAT].ButtonActionNodeEx::ResetSelect();
    m_ActionNodes[TAB_MANP].ButtonActionNodeEx::ResetSelect();
    m_ButtonControl2.Reset();
    m_ButtonControl2.UnselectActive();
    m_ButtonControl2.ResetSelectAll();
    m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, true);
    m_ButtonControl2.Update();
    for (s32 i = 0; i < TAB_NUM; i++) {
        if (i == TAB_BACK) {
            break;
        }
        if (i == TAB_CHAT || i == TAB_MANP) {
            continue;
        }
        m_BoundTabAnimsBits |= TabBit(i);
    }
    BindIn();
    if (m_CurrentTab != TAB_NONE) {
        ShowPressed(m_ActionNodes[m_CurrentTab]);
    }
}

// 0x006D6944 (name is ours)
bool BsMenuTab::AnimateTabOut(u32 tab)
{
    const u16 bit = TabBit(tab);
    if ((m_VisibleTabsBits & bit) != 0) {
        if (!m_Out.IsDone()) {
            m_Out.IncreaseFrame();
            m_MenuTab.Animate();
            return false;
        }
        m_MenuTab.UnbindAnimation(&m_Out, m_pGroups[tab], false);
        m_ActionNodes[tab].ButtonActionNodeEx::ResetSelect();
        SetFlagVisible(m_pPanes[tab], false);
        m_VisibleTabsBits &= ~bit;
        UpdateBackDisabled();
    }
    return true;
}

// 0x006D6A28 (name is ours)
void BsMenuTab::SetupButtons()
{
    // (the tables are copied from the initializer images 0x008547D8.. in the constant pool of the file)
    const char* const buttonNames[TAB_NUM] = {
        "B_itm_00",  "B_Dsin_00", "B_rfrnc_00", "B_frnd_00", "B_list_00", "B_plus_00",
        "B_chat_00", "B_manp_00", "B_post_00",  "B_call_00", "B_back_00",
    };
    ButtonActionControlEx::Description desc = {
        &m_ArcReader,
        &m_MenuTab,
        NULL,
        "menu_tab_touch.bclan",
        "menu_tab_select.bclan",
        "menu_tab_touch_ok.bclan",
        "menu_tab_select_ok.bclan",
        "menu_tab_touch.bclan",
        "menu_tab_select_back.bclan",
        "menu_tab_touch_ok.bclan",
        "menu_tab_select_ok_back.bclan",
        3,
        &BsMenuTab::CheckInput,
    };
    m_ButtonControl1.Initialize(desc);
    m_ButtonControl1.SetFlags(ButtonActionControl::ENABLE_BUTTON_SHORTCUT | ButtonActionControl::FLAG_80, true);
    m_ButtonControl2.Initialize(desc);
    m_ButtonControl2.m_Flags =
        (m_ButtonControl2.m_Flags & ~ButtonActionControl::ENABLE_BUTTON_SHORTCUT) | ButtonActionControl::FLAG_80;

    ButtonActionNode::Info info = {0};
    info.pos.x = 0.0f;
    info.pos.y = -60.0f;
    const u32 inputs[TAB_NUM] = {BsMenuMgr::INPUT_X, 0, 0, 0, 0, 0, 0, 0, 0, 0, BsMenuMgr::INPUT_B};
    for (s32 i = 0; i < TAB_NUM; i++) {
        info.pane = m_MenuTab.FindPane(buttonNames[i]);
        info.group = m_pGroups[i];
        info.input = inputs[i];
        info.index = i;
        ButtonActionNodeEx& node = m_ActionNodes[i];
        node.Initialize(info);
        node.m_Se = SE_SYS_MAIN_TAB_ACTIVE;
        node.m_SoundEnabled = true;
        node.m_SoundMode = false;
        if (i == TAB_CALL) {
            m_ActionNodes[TAB_CALL].m_SeOk = SE_SYS_FORCE_EXIT_BTN_SELECTED;
            m_ActionNodes[TAB_CALL].m_OkSoundEnabled = true;
        } else if (i == TAB_BACK) {
            m_ActionNodes[TAB_BACK].m_SeOk = SE_SYS_MAIN_TAB_SELECTED_OFF;
            m_ActionNodes[TAB_BACK].m_OkSoundEnabled = true;
        } else {
            node.m_SeOk = SE_SYS_MAIN_TAB_SELECTED_ON;
            node.m_OkSoundEnabled = true;
        }
        const s8 tab = i;
        ButtonActionControlEx& control = (tab == TAB_CHAT || tab == TAB_MANP) ? m_ButtonControl2 : m_ButtonControl1;
        control.AddNode(&node, true);
    }
    m_ButtonControl1.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_NODE_SHORTCUT;
    m_ButtonControl2.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_NODE_SHORTCUT;

    m_Render.SetTextBoxes(m_MenuTab.FindTextBox("T_call_00"), NULL);
    script::WordFix<64> word;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_HOME, 0);
    script::UiMgr::s_pInstance->End(NULL);
    m_Render.SetText(&word);
    m_Render.CommitText();
}

// 0x006D6D44
void BsMenuTab::State_ChatEndWait()
{
    m_ButtonControl2.Update();
    if (BsMenuMgr::s_Result != 0) {
        if (m_ButtonControl2.IsSelectOkDone()) {
            if (m_CurrentTab != TAB_NONE) {
                m_ActionNodes[m_CurrentTab].m_IsActive = true;
            }
            m_CurrentTab = m_ButtonControl2.GetPressedIndex();
            m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, true);
            Change(&BsMenuTab::State_SwitchLowerMenu);
        }
    } else {
        m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, true);
        Change(&BsMenuTab::State_Back);
    }
    if (m_ButtonControl2.m_pCurrent != NULL) {
        m_MenuTab.Animate();
    }
}

// 0x006D6E20 | libgarden [tier A]
void BsMenuTab::State_TopTabOut()
{
    if (AnimateOut()) {
        if (m_TopTabMode == 1) {
            m_TopTabMode = 0;
            m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, false);
        }
        Change(&BsMenuTab::State_TabSelection);
    }
}

// 0x006D6E7C
void BsMenuTab::Trans_ChatEndWait()
{
    m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, false);
}

// 0x006D6E8C
void BsMenuTab::Trans_TopTabOut()
{
    m_TopTabMode = 1;
    m_ActionNodes[TAB_CHAT].ButtonActionNodeEx::ResetSelect();
    m_ActionNodes[TAB_MANP].ButtonActionNodeEx::ResetSelect();
    m_ButtonControl2.Reset();
    m_ButtonControl2.UnselectActive();
    m_ButtonControl2.ResetSelectAll();
    m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, true);
    m_ButtonControl2.Update();
    for (s32 i = 0; i < TAB_NUM; i++) {
        if (i == TAB_MANP || i == TAB_CHAT) {
            continue;
        }
        if ((m_VisibleTabsBits & TabBit(i)) != 0) {
            m_BoundTabAnimsBits |= TabBit(i);
        }
    }
    BindOut();
}

// 0x006D6F54 | libgarden [tier A]
void BsMenuTab::UpdateUpperTabAppearance()
{
    if (stage::GetCurrent() == stage::NAME_ISLAND_TREASURE_HUNT ||
        stage::GetCurrent() == stage::NAME_ISLAND_TREASURE_HUNT_RESULT) {
        u16& bits = m_BoundTabAnimsBits;
        bits &= ~TabBit(TAB_ITEM);
        return;
    }
    // the item tab shows the island picture on the island stages
    bool isIsland = false;
    if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
        isIsland = true;
    }
    if (stage::IsKind(stage::KIND_ISLAND_HUT, stage::GetCurrent())) {
        isIsland = true;
    }
    if (stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent())) {
        isIsland = true;
    }
    if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
        isIsland = true;
    }
    SetFlagVisible(m_MenuTab.FindPane("im_tab_00"), isIsland);
    SetFlagVisible(m_MenuTab.FindPane("im_tab_01"), !isIsland);
}

// 0x006D7038
void BsMenuTab::Trans_BottomTabIn()
{
    m_BoundTabAnimsBits |= TabBit(TAB_CHAT) | TabBit(TAB_MANP);
    BindIn();
}

// 0x006D7050 | libgarden [tier A]
void BsMenuTab::BindIn()
{
    if (m_Animating) {
        return;
    }
    if (m_IsIn == 1 && m_IsOut == 0) {
        m_IsIn = 0;
    }
    if (IsPostTabShown(m_CurrentTab)) {
        m_BoundTabAnimsBits |= TabBit(TAB_POST);
    } else {
        m_BoundTabAnimsBits &= ~TabBit(TAB_POST);
    }
    if (IsCallTabShown(m_CurrentTab)) {
        m_BoundTabAnimsBits |= TabBit(TAB_CALL);
    } else {
        m_BoundTabAnimsBits &= ~TabBit(TAB_CALL);
    }
    if (m_IsIn) {
        // the out animation runs: the in animation goes on from the same point
        const f32 frame = m_Out.GetFrame();
        m_Out.SetLastFrame();
        for (s32 i = 0; i < TAB_NUM; i++) {
            if ((m_BoundTabAnimsBits & TabBit(i)) != 0) {
                m_MenuTab.UnbindAnimation(&m_Out, m_pGroups[i], false);
                m_MenuTab.BindAnimation(&m_In, m_pGroups[i], false);
                m_ActionNodes[i].m_IsActive = false;
                m_BoundTabAnimsBits |= TAB_BITS_BOUND;
            }
        }
        const f32 inFrame = m_In.GetFrameCount() - frame;
        if ((m_BoundTabAnimsBits & TAB_BITS_BOUND) != 0) {
            m_In.SetFrame(inFrame);
            m_MenuTab.Animate();
        }
    } else {
        UpdateIn();
    }
    if ((m_BoundTabAnimsBits & TAB_BITS_BOUND) != 0) {
        if ((m_BoundTabAnimsBits & TabBit(TAB_CHAT)) != 0 || (m_BoundTabAnimsBits & TabBit(TAB_MANP)) != 0) {
            m_AnimatingLower = true;
        }
        m_IsIn = 0;
        m_Animating = true;
        m_IsOut = 0;
        m_TabSelection = 0;
    } else {
        m_IsIn = 1;
        m_Animating = false;
        m_IsOut = 0;
    }
}

// 0x006D72EC
void BsMenuTab::State_TabChatEnter()
{
    if ((s_Flags & MENU_IN_DONE) != 0) {
        return;
    }
    Change(&BsMenuTab::State_TabMapSyncEnter);
}

// 0x006D731C
void BsMenuTab::State_BottomTabIn()
{
    if (AnimateIn()) {
        Change(&BsMenuTab::State_TabSelection);
    }
}

// 0x006D7348
void BsMenuTab::Trans_TabChatEnter()
{
    BsMenuBg::s_pInstance->ChangeBg(TAB_BACK);
    m_ActionNodes[TAB_CHAT].ButtonActionNodeEx::ResetSelect();
    m_ActionNodes[TAB_MANP].ButtonActionNodeEx::ResetSelect();
}

// 0x006D7380 | libgarden [tier A]
bool BsMenuTab::AnimateIn()
{
    if ((m_BoundTabAnimsBits & TAB_BITS_BOUND) == 0) {
        return true;
    }
    if (!m_In.IsDone()) {
        m_In.IncreaseFrame();
        m_MenuTab.Animate();
        if ((m_BoundTabAnimsBits & TabBit(TAB_CHAT)) != 0 || (m_BoundTabAnimsBits & TabBit(TAB_MANP)) != 0) {
            m_AnimatingLower = true;
        }
        return false;
    }
    for (s32 i = 0; i < TAB_NUM; i++) {
        if ((m_BoundTabAnimsBits & TabBit(i)) != 0) {
            m_MenuTab.UnbindAnimation(&m_In, m_pGroups[i], false);
            m_ActionNodes[i].m_IsActive = true;
        }
    }
    m_VisibleTabsBits |= m_BoundTabAnimsBits;
    m_BoundTabAnimsBits = 0;
    UpdateBackDisabled();
    m_Animating = false;
    m_IsIn = 1;
    m_AnimatingLower = false;
    return true;
}

// 0x006D74A4 | libgarden [tier A]
void BsMenuTab::UpdateLowerTabAppearance()
{
    bool hasEmotions = false;
    f32 frame;
    const SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL && (hasEmotions = player->emotes.HasAny()) != false) {
        frame = 1.0f;
    } else {
        frame = 0.0f;
    }
    m_MenuTab.BindAnimation(&m_ChatOnly, m_pGroups[TAB_CHAT], false);
    m_ChatOnly.SetFrame(frame);
    m_MenuTab.Animate();
    m_MenuTab.UnbindAnimation(&m_ChatOnly, m_pGroups[TAB_CHAT], false);
    if (!hasEmotions && (m_BoundTabAnimsBits & TabBit(TAB_MANP)) != 0) {
        m_BoundTabAnimsBits &= ~TabBit(TAB_MANP);
    }
    // without emotions the chat tab takes the place of both
    f32 chatX = 0.0f;
    f32 manpX = 0.0f;
    if (hasEmotions) {
        chatX = m_ChatX;
        manpX = m_ManpX;
    }
    SetPaneX(m_pChatScrn, chatX);
    SetPaneX(m_pManp, manpX);
}

// 0x006D75DC | libgarden [tier A]
void BsMenuTab::BindOut()
{
    if (m_IsOut == 1) {
        return;
    }
    bool isReverse;
    if (static_cast<s8>(m_IsIn) == 0) {
        if (!m_Animating && m_IsOut == 0) {
            m_IsIn = 1;
            isReverse = false;
        } else {
            isReverse = true;
        }
    } else {
        isReverse = static_cast<s8>(m_IsIn) != 1;
    }
    if (isReverse) {
        // the in animation runs: the out animation goes on from the same point
        const f32 frame = m_In.GetFrame();
        m_In.SetLastFrame();
        for (s32 i = 0; i < TAB_NUM; i++) {
            if ((m_BoundTabAnimsBits & TabBit(i)) != 0) {
                m_MenuTab.UnbindAnimation(&m_In, m_pGroups[i], false);
                m_MenuTab.BindAnimation(&m_Out, m_pGroups[i], false);
                m_ActionNodes[i].m_IsActive = false;
                m_BoundTabAnimsBits |= TAB_BITS_BOUND;
            }
        }
        f32 outFrame = m_Out.GetFrameCount() - frame;
        if (outFrame < 0.0f) {
            outFrame = 0.0f;
        }
        if ((m_BoundTabAnimsBits & TAB_BITS_BOUND) != 0) {
            m_Out.SetFrame(outFrame);
            m_MenuTab.Animate();
        }
    } else {
        m_BoundTabAnimsBits &= ~TAB_BITS_BOUND;
        for (s32 i = 0; i < TAB_NUM; i++) {
            if ((m_BoundTabAnimsBits & TabBit(i)) != 0 && (m_VisibleTabsBits & TabBit(i)) != 0) {
                m_MenuTab.BindAnimation(&m_Out, m_pGroups[i], false);
                m_ActionNodes[i].m_IsActive = false;
                m_BoundTabAnimsBits |= TAB_BITS_BOUND;
            }
        }
        if ((m_BoundTabAnimsBits & TAB_BITS_BOUND) != 0) {
            m_Out.SetFrame(0.0f);
            m_MenuTab.Animate();
        }
    }
    if ((m_BoundTabAnimsBits & TAB_BITS_BOUND) != 0) {
        if ((m_BoundTabAnimsBits & TabBit(TAB_CHAT)) != 0 || (m_BoundTabAnimsBits & TabBit(TAB_MANP)) != 0) {
            m_AnimatingOutLower = true;
        }
        m_IsIn = 1;
        m_IsOut = 1;
        m_Animating = false;
        m_TabSelection = 0;
    } else {
        m_IsIn = 0;
        m_Animating = false;
        m_IsOut = 0;
    }
}

// 0x006D77E4
void BsMenuTab::State_Back()
{
    if (AnimateOut() && BsMenuMgr::IsAllMenusClosed()) {
        SetPaneX(m_pChatScrn, m_ChatX);
        SetPaneX(m_pManp, m_ManpX);
        m_CurrentTab = TAB_BACK;
        Change(&BsMenuTab::State_TabChatEnter);
    }
}

// 0x006D7894 | libgarden [tier A]
void BsMenuTab::State_SwitchMenu()
{
    if ((s_Flags & MENU_IN) == 0) {
        return;
    }
    if (!m_InSoundPlayed) {
        SoundMgr::PlaySound(s_TabOpenSe[m_CurrentTab], 0.0f);
        m_InSoundPlayed = true;
    }
    if (static_cast<u8>(m_CurrentTab) == TAB_PLUS && (s_Flags & MENU_IN_DONE) != 0) {
        Change(&BsMenuTab::State_WaitMenuEnd);
        return;
    }
    if ((m_VisibleTabsBits & TabBit(TAB_BACK)) == 0) {
        if (!m_In.IsDone()) {
            m_In.IncreaseFrame();
            m_MenuTab.Animate();
            return;
        }
        m_MenuTab.UnbindAnimation(&m_In, m_pGroups[TAB_BACK], false);
        m_ActionNodes[TAB_BACK].m_IsActive = true;
        m_VisibleTabsBits |= TabBit(TAB_BACK);
        UpdateBackDisabled();
    }
    if ((s_Flags & MENU_IN_DONE) == 0) {
        return;
    }
    m_ActionNodes[m_CurrentTab].m_SeOk = SE_SYS_MAIN_TAB_SELECTED_OFF;
    m_ActionNodes[m_CurrentTab].m_OkSoundEnabled = true;
    m_ActionNodes[m_CurrentTab].m_IsBack = 1;
    m_ActionNodes[m_CurrentTab].m_IsOkBack = 1;
    m_DisableBits &= ~1;
    Change(&BsMenuTab::State_TabSelection);
}

// 0x006D7A1C
void BsMenuTab::State_AllTopTabsIn()
{
    if (AnimateIn()) {
        Change(&BsMenuTab::State_TabSelection);
    }
}

// 0x006D7A48 | libgarden [tier A]
void BsMenuTab::State_TabChatExit()
{
    if (AnimateOut() && BsMenuMgr::IsAllMenusClosed() && (s_Flags & FLAG_MAP_4) != 0) {
        m_ButtonControl2.Reset();
        Change(&BsMenuTab::State_TabAppearWait);
    }
}

// 0x006D7AA0
void BsMenuTab::Trans_Back()
{
    if (m_CurrentTab == TAB_CHAT) {
        m_BoundTabAnimsBits |= TabBit(TAB_MANP);
    } else if (m_CurrentTab == TAB_MANP) {
        m_BoundTabAnimsBits |= TabBit(TAB_CHAT);
    }
    BindOut();
}

// 0x006D7AE0 | libgarden [tier A]
void BsMenuTab::Trans_SwitchMenu()
{
    if (static_cast<u8>(m_CurrentTab) != TAB_PLUS && (m_VisibleTabsBits & TabBit(TAB_BACK)) == 0) {
        m_MenuTab.BindAnimation(&m_In, m_pGroups[TAB_BACK], false);
        m_ActionNodes[TAB_BACK].m_IsActive = false;
        SetFlagVisible(m_pPanes[TAB_BACK], true);
        m_In.SetFrame(0.0f);
    }
    BsMenuMgr::CreateMenuProcess(static_cast<BsMenuMgr::Menu>(s_TabMenus[m_CurrentTab]), 1);
    BsMenuBg::s_pInstance->ChangeBg(m_CurrentTab);
    m_InSoundPlayed = false;
    if (BsDemoCancelMgr::s_pInstance != NULL) {
        BsDemoCancelMgr::s_pInstance->m_State = BsDemoCancelMgr::STATE_TALK;
    }
}

// 0x006D7BBC
void BsMenuTab::Trans_AllTopTabsIn()
{
    for (s32 i = 0; i < TAB_NUM; i++) {
        if (i == TAB_PLUS) {
            continue;
        }
        if (i == TAB_CHAT || i == TAB_MANP || i == TAB_POST) {
            continue;
        }
        m_BoundTabAnimsBits |= TabBit(i);
    }
    BindIn();
    if (m_CurrentTab != TAB_NONE) {
        ShowPressed(m_ActionNodes[m_CurrentTab]);
    }
}

// 0x006D7C74
void BsMenuTab::Trans_TabChatExit()
{
    EndHandMode();
    m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, true);
    m_ButtonControl1.SetFlags(ButtonActionControl::DISABLED, true);
    for (s32 i = 0; i < TAB_NUM; i++) {
        if (i == TAB_BACK) {
            break;
        }
        m_BoundTabAnimsBits |= TabBit(i);
    }
    BindOut();
    if (BsMenuMgr::s_pInstance->m_pBsMenuMap != NULL) {
        BsMenuMgr::s_Unknown950D25 = 0;
    } else {
        s_Flags = (s_Flags & ~FLAG_MAP_2) | FLAG_MAP_4;
    }
    if (BsMenuMgr::s_pInstance->m_pRoomMgr != NULL) {
        BsMenuMgr::s_RoomMgrState = 0;
    }
    m_TabSelection = 0;
}

// 0x006D7D5C | libgarden [tier A]
bool BsMenuTab::AnimateOut()
{
    if ((m_BoundTabAnimsBits & TAB_BITS_BOUND) == 0) {
        return true;
    }
    if (!m_Out.IsDone()) {
        m_Out.IncreaseFrame();
        m_MenuTab.Animate();
        if ((m_BoundTabAnimsBits & TabBit(TAB_CHAT)) != 0 || (m_BoundTabAnimsBits & TabBit(TAB_MANP)) != 0) {
            m_AnimatingOutLower = true;
        }
        return false;
    }
    for (s32 i = 0; i < TAB_NUM; i++) {
        if ((m_BoundTabAnimsBits & TabBit(i)) != 0) {
            m_MenuTab.UnbindAnimation(&m_Out, m_pGroups[i], false);
            m_ActionNodes[i].ButtonActionNodeEx::ResetSelect();
            SetFlagVisible(m_pPanes[i], false);
        }
    }
    m_VisibleTabsBits &= ~m_BoundTabAnimsBits;
    m_BoundTabAnimsBits = 0;
    UpdateBackDisabled();
    m_IsOut = 0;
    m_IsIn = 0;
    m_AnimatingOutLower = false;
    return true;
}

// 0x006D7EA0 (a nop that falls into SetAllTabsIn)
void BsMenuTab::Trans_TabIn()
{
    SetAllTabsIn();
}

// 0x006D7EA4 (name is ours)
void BsMenuTab::SetAllTabsIn()
{
    for (s32 i = 0; i < TAB_NUM; i++) {
        if (i == TAB_POST) {
            if (IsPostTabShown(m_CurrentTab)) {
                m_BoundTabAnimsBits |= TabBit(TAB_POST);
            }
            continue;
        }
        if (i == TAB_CALL) {
            if (IsCallTabShown(m_CurrentTab)) {
                m_BoundTabAnimsBits |= TabBit(TAB_CALL);
            }
            continue;
        }
        m_BoundTabAnimsBits |= TabBit(i);
    }
    m_BoundTabAnimsBits &= ~TabBit(TAB_BACK);
    BindIn();
}

// 0x006D8024
void BsMenuTab::State_MenuOutWait()
{
    if (AnimateIn() && (s_Flags & FLAG_MAP_2) != 0) {
        m_ActionNodes[TAB_CHAT].m_IsActive = true;
        m_ActionNodes[TAB_MANP].m_IsActive = true;
        if (demo::CheckOrder(demo::PLAYER_THINK, false)) {
            demo::EndPlayerThink();
        } else if (demo::CheckOrder(demo::ORDER_13, false)) {
            demo::EndOrder13();
        }
        if ((s_Flags & MENU_OUT) != 0) {
            s_Flags &= ~MENU_OUT;
        }
        m_TabSelection = 1;
        m_CurrentTab = TAB_NONE;
        Change(&BsMenuTab::State_TabSelection);
    }
}

// 0x006D80D4 | libgarden [tier A]
void BsMenuTab::State_ImageUp()
{
    SvPlayer* player = SvGetCurrentPlayer();
    const bool isFirstTime = player != NULL && !player->playerFlags.usedImageShare;
    switch (m_DialogMode) {
    case 0:
        if (AnimateOut() & (BsMenuMgr::s_pInstance->m_pBsMenuMap == NULL)) {
            m_DialogMode = 1;
            OpenImageUpDialog();
        }
        return;
    case 1:
        if (BsCommonDialog::GetInstance() != NULL) {
            m_DialogMode = 2;
        }
        return;
    case 2:
        if (BsCommonDialog::GetInstance() != NULL) {
            return;
        }
        if (BsMenuMgr::s_Result == 1 && m_Unknown0x191A == 0) {
            if (isFirstTime) {
                // the explanation came first: now the dialog of the post itself
                m_DialogMode = 1;
                player->playerFlags.usedImageShare = true;
                OpenImageUpDialog();
            } else if (net::RequestBrowser()) {
                m_DialogMode = 3;
            }
            return;
        }
        goto close;
    case 3:
        if (!net::IsBrowserIdle()) {
            return;
        }
        goto close;
    case 4:
        return;
    case 5:
        if (AnimateIn() & ((s_Flags & FLAG_MAP_2) != 0)) {
            if (demo::CheckOrder(demo::PLAYER_THINK, false)) {
                demo::EndPlayerThink();
            }
            m_ButtonControl1.UnselectCurrent();
            m_TabSelection = 1;
            m_CurrentTab = TAB_NONE;
            Change(&BsMenuTab::State_TabSelection);
        }
        return;
    default:
        return;
    }
close:
    SetAllTabsIn();
    BsMenuMgr::s_Unknown950D25 = 1;
    BsMenuMgr::s_RoomMgrState = 1;
    m_DialogMode = 5;
}

// 0x006D82CC
void BsMenuTab::State_AllTopTabsOut()
{
    if (AnimateOut()) {
        Change(&BsMenuTab::State_TabSelection);
    }
}

// 0x006D82F8
void BsMenuTab::Trans_MenuOutWait()
{
    m_BoundTabAnimsBits |= TabBit(TAB_ITEM) | TabBit(TAB_DESIGN) | TabBit(TAB_REFERENCE) | TabBit(TAB_TPC) |
                           TabBit(TAB_FRIEND_LIST) | TabBit(TAB_PLUS) | TabBit(TAB_CHAT) | TabBit(TAB_MANP) |
                           TabBit(TAB_POST) | TabBit(TAB_CALL);
    BindIn();
    if (BsMenuMgr::s_pInstance->m_pBsMenuMap == NULL) {
        s_Flags = (s_Flags & ~FLAG_MAP_1) | FLAG_MAP_2;
    }
}

// 0x006D834C
void BsMenuTab::Trans_ImageUp()
{
    SetAllTabsOut();
    if (BsMenuMgr::s_pInstance->m_pBsMenuMap != NULL) {
        BsMenuMgr::s_Unknown950D25 = 0;
    } else {
        s_Flags = (s_Flags & ~FLAG_MAP_2) | FLAG_MAP_4;
    }
    if (BsMenuMgr::s_pInstance->m_pRoomMgr != NULL) {
        BsMenuMgr::s_RoomMgrState = 0;
    }
    m_DialogMode = 0;
}

// 0x006D83BC
void BsMenuTab::Trans_AllTopTabsOut()
{
    for (s32 i = 0; i < TAB_NUM; i++) {
        if ((m_VisibleTabsBits & TabBit(i)) != 0) {
            m_BoundTabAnimsBits |= TabBit(i);
        }
    }
    BindOut();
}

// 0x006D8408 (a nop that falls into SetAllTabsOut)
void BsMenuTab::Trans_TabOut()
{
    SetAllTabsOut();
}

// 0x006D840C (name is ours)
void BsMenuTab::SetAllTabsOut()
{
    m_ButtonControl1.SetFlags(ButtonActionControl::DISABLED, true);
    m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, true);
    for (s32 i = 0; i < TAB_NUM; i++) {
        m_BoundTabAnimsBits |= TabBit(i);
    }
    m_BoundTabAnimsBits &= ~TabBit(TAB_BACK);
    BindOut();
    m_TabSelection = 0;
}

// 0x006D8480 | libgarden [tier A]
void BsMenuTab::State_ExitIslandPressed()
{
    BsCommonDialog* dialog = BsCommonDialog::GetInstance();
    switch (m_DialogMode) {
    case 0:
        if (AnimateOut()) {
            OpenDialogText(SYS_2D_DIALOG_TEXT_RETURN_FROM_ISLAND, ComDialogA::KIND_TWO_BUTTONS);
            m_DialogMode = 1;
        }
        return;
    case 1:
    case 3:
        if (dialog != NULL) {
            m_DialogMode = m_DialogMode == 3 ? 4 : 2;
        }
        return;
    case 2:
        if (dialog != NULL) {
            if (dialog->m_Dialog.m_Kind == ComDialogA::KIND_TWO_BUTTONS && dialog->m_Dialog.GetSelectingOkIndex() == 1) {
                netgame::TourDeskRequestTalk();
                demo::EndIslandForceLeaveThink(1);
            }
            return;
        }
        if (BsMenuMgr::s_Result != 1) {
            SetAllTabsIn();
            m_DialogMode = 5;
            return;
        }
        if (demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
            Change(&BsMenuTab::State_Idle);
            return;
        }
        break;
    case 4:
        if (dialog != NULL) {
            ButtonActionControl* control = dialog->m_Dialog.m_pOneButton;
            if (control == NULL) {
                control = dialog->m_Dialog.m_pTwoButtons;
            }
            if (control != NULL && control->IsSelectingOk()) {
                netgame::TourDeskCancelTalkRequest();
                return;
            }
            if (demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
                dialog->Close();
                Change(&BsMenuTab::State_Idle);
            }
            return;
        }
        demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false);
        SetAllTabsIn();
        m_DialogMode = 6;
        return;
    case 5:
    case 6:
        if (AnimateIn()) {
            if (m_DialogMode == 5) {
                if (demo::CheckOrder(demo::ISLAND_FORCE_LEAVE_THINK, false)) {
                    demo::EndIslandForceLeaveThink(0);
                }
            } else {
                Func5C7A70();
            }
            m_ButtonControl1.UnselectCurrent();
            m_TabSelection = 1;
            m_CurrentTab = TAB_NONE;
            Change(&BsMenuTab::State_TabSelection);
        }
        return;
    case 7:
        if (netgame::g_TourStatus.talker >= netgame::PLAYER_NO_MAX) {
            return;
        }
        if (netgame::GetMyPlayerNo() == netgame::g_TourStatus.talker) {
            Change(&BsMenuTab::State_Idle);
            return;
        }
        break;
    default:
        return;
    }
    OpenDialogText(SYS_2D_DIALOG_TEXT_RETURN_FROM_ISLAND_WAIT, ComDialogA::KIND_ONE_BUTTON);
    m_DialogMode = 3;
}

// 0x006D8794
void BsMenuTab::State_TabMapSyncEnter()
{
    if ((s_Flags & FLAG_MAP_1) == 0) {
        return;
    }
    Change(&BsMenuTab::State_MenuOutWait);
}

// 0x006D87C4
void BsMenuTab::Trans_ExitIslandPressed()
{
    if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH &&
        (netgame::g_TourStatus.talkRequests & (1 << netgame::GetMyPlayerNo())) != 0) {
        m_DialogMode = 7;
        return;
    }
    SetAllTabsOut();
    s_Flags = (s_Flags & ~FLAG_MAP_2) | FLAG_MAP_4;
    if (BsMenuMgr::s_pInstance->m_pRoomMgr != NULL) {
        BsMenuMgr::s_RoomMgrState = 0;
    }
    m_DialogMode = 0;
}

// 0x006D8850
void BsMenuTab::Trans_TabMapSyncEnter()
{
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) &&
        !stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        BsMenuMgr::s_Unknown950D25 = 1;
    } else {
        s_Flags = (s_Flags & ~(FLAG_MAP_2 | FLAG_MAP_4)) | FLAG_MAP_1;
    }
    BsMenuMgr::s_RoomMgrState = 1;
    BsMenuMgr::s_pInstance->m_HandGrabTimer = 14;
    audio::bgm::GetTrackMixer()->RemoveMix(audio::bgm::TrackMixer::MIX_MENU);
    m_TabSelection = 0;
}

// 0x006D88F4
void BsMenuTab::State_TabMyDesignEnter()
{
    if (AnimateIn()) {
        m_ButtonControl1.SetFlags(ButtonActionControl::DISABLED, false);
        Change(&BsMenuTab::State_TabSelection);
    }
}

// 0x006D892C
void BsMenuTab::State_TabAppearWait()
{
    if ((s_Flags & MENU_IN) == 0) {
        return;
    }
    if (!m_InSoundPlayed) {
        SoundMgr::PlaySound(s_TabOpenSe[m_CurrentTab], 0.0f);
        m_InSoundPlayed = true;
    }
    if ((s_Flags & MENU_IN_DONE) != 0 && AnimateIn()) {
        m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, false);
        Change(&BsMenuTab::State_ChatEndWait);
    }
}

// 0x006D89C8 | libgarden [tier A]
void BsMenuTab::State_WaitMenuEnd()
{
    if ((s_Flags & MENU_IN) != 0) {
        return;
    }
    EndHandMode();
    s_Flags |= MENU_OUT;
    BsMenuBg::s_pInstance->ChangeBg(TAB_BACK);
    m_DisableBits |= 1;
    Change(&BsMenuTab::State_TabMapSyncEnter);
}

// 0x006D8A5C
void BsMenuTab::Trans_TabMyDesignEnter()
{
    for (s32 i = 0; i < TAB_NUM; i++) {
        if (i == TAB_CHAT || i == TAB_MANP) {
            continue;
        }
        m_BoundTabAnimsBits |= TabBit(i);
    }
    BindIn();
    ShowPressed(m_ActionNodes[TAB_DESIGN]);
}

// 0x006D8AF4
void BsMenuTab::Trans_TabAppearWait()
{
    if (m_CurrentTab == TAB_CHAT) {
        m_BoundTabAnimsBits |= TabBit(TAB_MANP);
    } else if (m_CurrentTab == TAB_MANP) {
        m_BoundTabAnimsBits |= TabBit(TAB_CHAT);
    }
    BindIn();
    SetPaneX(m_pChatScrn, 0.0f);
    SetPaneX(m_pManp, 0.0f);
    m_MenuTab.Animate();
    BsMenuMgr::CreateMenuProcess(static_cast<BsMenuMgr::Menu>(s_TabMenus[m_CurrentTab]), 1);
    BsMenuBg::s_pInstance->ChangeBg(m_CurrentTab);
    m_InSoundPlayed = false;
}

// 0x006D8BDC
void BsMenuTab::Trans_WaitMenuEnd()
{
    // empty (in the original too)
}

// 0x006D8BE0 (name is ours)
void BsMenuTab::OpenImageUpDialog()
{
    BsMenuMgr::Func6D32D0();
    DialogTextRequest request;
    request.Clear();
    const SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        m_Unknown0x191A = 1;
        return;
    }
    m_Unknown0x191A = 0;
    if (m_DialogMode == 1) {
        if (!player->playerFlags.usedImageShare) {
            request.index = SYS_2D_DIALOG_TEXT_IMAGE_SHARE_INTRO;
            g_DialogTextRequest = request;
        } else if (!net::IsBrowserAvailable()) {
            request.index = SYS_2D_DIALOG_TEXT_BROWSER_SYSTEM_UPDATE;
            g_DialogTextRequest = request;
            m_Unknown0x191A = 1;
        } else if (!netgame::Func23CC7C()) {
            request.index = SYS_2D_DIALOG_TEXT_BROWSER_RESTRICTED;
            g_DialogTextRequest = request;
            m_Unknown0x191A = 1;
        } else if (!netgame::Func23CC18()) {
            request.index = SYS_2D_DIALOG_TEXT_IMAGE_SHARE_RESTRICTED;
            g_DialogTextRequest = request;
            m_Unknown0x191A = 1;
        } else {
            request.index = SYS_2D_DIALOG_TEXT_IMAGE_SHARE_LAUNCH;
            g_DialogTextRequest = request;
            g_CommonDialogArg.okSe = SE_SYS_DECIDE_L;
        }
    }
    BsMenuMgr::Func6D406C(false);
}

// 0x006D8D38 | libgarden [tier A]
void BsMenuTab::CheckFriendOnline()
{
    if (m_FriendOn.m_IsBound != 0) {
        if (!m_FriendOn.IsDone()) {
            m_FriendOn.IncreaseFrame();
            m_MenuTab.Animate();
            return;
        }
        if (--m_FriendOnTime != 0) {
            m_FriendOn.SetFrame(0.0f);
            SoundMgr::PlaySound(SE_SYS_MAIN_TAB_NEW_FRIEND_BLINK, 0.0f);
            return;
        }
        m_FriendOn.SetFrame(0.0f);
        m_MenuTab.Animate();
        m_MenuTab.UnbindAnimation(&m_FriendOn, m_pGFriOn, false);
        m_NewFriendOnline = false;
        m_FriendOnTime = 0;
        return;
    }
    if (!netgame::NetGameMgr::s_pInstance->m_ConnectMgr.IsConnectedOrConnecting(
            netgame::ConnectMgr::CONNECTION_BEST_FRIEND)) {
        return;
    }
    netgame::FriendListMgr* friends = &netgame::NetGameMgr::s_pInstance->m_FriendListMgr;
    u32 i;
    for (i = 0; i < BEST_FRIEND_NUM; i++) {
        if (friends->GetBestFriendFlag(i)) {
            break;
        }
    }
    if (i >= BEST_FRIEND_NUM) {
        m_Unknown0x19A0 = 0;
    }
    s32 count = 0;
    for (u32 j = 0; j < BEST_FRIEND_NUM; j++) {
        if (netgame::NetGameMgr::s_pInstance->m_FriendListMgr.GetBestFriendFlag(j)) {
            count++;
        }
    }
    if (!m_NewFriendOnline && m_Unknown0x19A0 < count) {
        m_NewFriendOnline = true;
        m_FriendOnTime = FRIEND_ON_BLINKS;
        m_MenuTab.BindAnimation(&m_FriendOn, m_pGFriOn, false);
    }
    m_Unknown0x19A0 = count;
}

// 0x006D8F18
void BsMenuTab::State_SwitchLowerMenu()
{
    if (AnimateOut() && BsMenuMgr::IsAllMenusClosed()) {
        m_ButtonControl2.Reset();
        Change(&BsMenuTab::State_TabAppearWait);
    }
}

// 0x006D8F5C | libgarden [tier A]
void BsMenuTab::State_Wait()
{
    if (g_pUnknown950D98 != NULL) {
        return;
    }
    Change(&BsMenuTab::State_TabSelection);
}

// 0x006D8F8C
void BsMenuTab::State_TabMyDesignExit()
{
    if (AnimateOut()) {
        Change(&BsMenuTab::State_Idle);
    }
}

// 0x006D8FB8
void BsMenuTab::Trans_SwitchLowerMenu()
{
    if (m_CurrentTab == TAB_CHAT) {
        m_BoundTabAnimsBits |= TabBit(TAB_CHAT);
    } else if (m_CurrentTab == TAB_MANP) {
        m_BoundTabAnimsBits |= TabBit(TAB_MANP);
    }
    BindOut();
    s_Flags |= MENU_OUT;
}

// 0x006D9014
void BsMenuTab::Trans_Wait()
{
    // empty (in the original too)
}

// 0x006D9018
void BsMenuTab::Trans_TabMyDesignExit()
{
    m_ButtonControl1.SetFlags(ButtonActionControl::DISABLED, true);
    for (s32 i = 0; i < TAB_NUM; i++) {
        if ((m_VisibleTabsBits & TabBit(i)) != 0) {
            m_BoundTabAnimsBits |= TabBit(i);
        }
    }
    BindOut();
}

// 0x006D9070
void BsMenuTab::State_MenuOutWait2()
{
    if (!AnimateIn()) {
        m_In.IncreaseFrame();
        m_MenuTab.Animate();
        return;
    }
    if ((s_Flags & FLAG_MAP_2) == 0) {
        return;
    }
    m_ButtonControl1.SetFlags(ButtonActionControl::DISABLED, false);
    m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, false);
    m_ActionNodes[TAB_CHAT].ButtonActionNodeEx::ResetSelect();
    m_ActionNodes[TAB_MANP].ButtonActionNodeEx::ResetSelect();
    if (demo::CheckOrder(demo::PLAYER_THINK, false)) {
        demo::EndPlayerThink();
    }
    m_TabSelection = 1;
    m_CurrentTab = TAB_NONE;
    Change(&BsMenuTab::State_TabSelection);
}

// 0x006D9128
void BsMenuTab::Trans_MenuOutWait2()
{
    if (BsMenuMgr::s_pInstance->m_pBsMenuMap == NULL) {
        s_Flags = (s_Flags & ~FLAG_MAP_1) | FLAG_MAP_2;
    }
}

// 0x006D915C (name is ours)
void BsMenuTab::UpdateFriendOnMark()
{
    bool isShown = true;
    if (!netgame::NetGameMgr::s_pInstance->m_ConnectMgr.IsConnectedOrConnecting(
            netgame::ConnectMgr::CONNECTION_BEST_FRIEND)) {
        isShown = false;
    }
    netgame::FriendListMgr* friends = &netgame::NetGameMgr::s_pInstance->m_FriendListMgr;
    u32 i;
    for (i = 0; i < BEST_FRIEND_NUM; i++) {
        if (friends->GetBestFriendFlag(i)) {
            break;
        }
    }
    if (i >= BEST_FRIEND_NUM) {
        isShown = false;
    }
    if (m_pFriOn->IsVisible() == isShown) {
        return;
    }
    if (!isShown && m_FriendOn.m_IsBound == 1) {
        m_FriendOn.SetFrame(0.0f);
        m_MenuTab.Animate();
        m_MenuTab.UnbindAnimation(&m_FriendOn, m_pGFriOn, false);
        m_NewFriendOnline = false;
        m_FriendOnTime = 0;
    }
    SetFlagVisible(m_pFriOn, isShown);
    m_MenuTab.Animate();
}

// 0x006D9270 (name is ours)
void BsMenuTab::UpdatePlusOn()
{
    if (m_PlusOn.m_IsBound != 0) {
        if (netgame::IsMultiPlayer()) {
            if (!m_PlusOn.IsDone()) {
                m_PlusOn.IncreaseFrame();
                m_MenuTab.Animate();
                return;
            }
            if (--m_PlusOnTime != 0) {
                m_PlusOn.SetFrame(0.0f);
                SoundMgr::PlaySound(SE_SYS_PARTY_LIST_BTN_BLINK, 0.0f);
                return;
            }
        }
        m_PlusOn.SetFrame(0.0f);
        m_MenuTab.Animate();
        m_MenuTab.UnbindAnimation(&m_PlusOn, m_pGPlusOn, false);
        m_PlusOnTime = 0;
        return;
    }
    if (!netgame::NetGameMgr::s_pInstance->m_NewPlayerJoined) {
        return;
    }
    m_PlusOnTime = PLUS_ON_BLINKS;
    m_MenuTab.BindAnimation(&m_PlusOn, m_pGPlusOn, false);
    netgame::NetGameMgr::s_pInstance->m_NewPlayerJoined = false;
}

// 0x006D939C slot 0x30 | libgarden
oml::framework::Result BsMenuTab::Draw()
{
    if (!m_Active) {
        return oml::framework::RESULT_SUCCESS;
    }
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_MenuTab, true);
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D93D0 (name is ours)
void BsMenuTab::Reset()
{
    s_WasBackPressed = false;
    s_Flags &= ~(MENU_OUT | DO_NOT_UPDATE_BUTTONS);
    m_Active = false;
    m_CurrentTab = TAB_NONE;
    m_IsIn = 0;
    m_Animating = false;
    m_IsOut = 0;
    m_TabSelection = 0;
    m_TopTabMode = 0;
    m_AnimatingLower = false;
    m_AnimatingOutLower = false;
    m_VisibleTabsBits = 0;
    m_BoundTabAnimsBits = 0;
    m_DisableBits = 3;
    m_FriendOn.SetFrame(0.0f);
    m_MenuTab.Animate();
    m_MenuTab.UnbindAnimation(&m_FriendOn, m_pGFriOn, false);
    m_NewFriendOnline = false;
    m_FriendOnTime = 0;
    m_PlusOn.SetFrame(0.0f);
    m_MenuTab.Animate();
    m_MenuTab.UnbindAnimation(&m_PlusOn, m_pGPlusOn, false);
    m_PlusOnTime = 0;
    m_MenuTab.UnbindAllAnimation();
    for (s32 i = 0; i < TAB_NUM; i++) {
        m_MenuTab.BindAnimation(&m_In, m_pGroups[i], false);
        m_MenuTab.BindAnimation(&m_Out, m_pGroups[i], false);
    }
    m_In.SetFrame(0.0f);
    m_Out.SetLastFrame();
    m_MenuTab.Animate();
    for (s32 i = 0; i < TAB_NUM; i++) {
        m_MenuTab.UnbindAnimation(&m_In, m_pGroups[i], false);
        m_MenuTab.UnbindAnimation(&m_Out, m_pGroups[i], false);
        m_ActionNodes[i].m_IsBack = 0;
        m_ActionNodes[i].m_IsOkBack = 0;
        m_ActionNodes[i].ButtonActionNodeEx::ResetSelect();
        SetFlagVisible(m_pPanes[i], false);
    }
    m_ButtonControl1.Reset();
    m_ButtonControl1.ResetSelectAll();
    m_ButtonControl1.Update();
    m_ButtonControl2.Reset();
    m_ButtonControl2.ResetSelectAll();
    m_ButtonControl2.Update();
    m_MenuTab.Animate();
    if (oml::framework::Process::m_State == oml::framework::Process::STATE_RUNNING) {
        Change(&BsMenuTab::State_TabSelection);
    }
}

// 0x006D968C slot 0x0C | libgarden
oml::framework::Result BsMenuTab::Initialize()
{
    if (!m_ArcReader.ReadArc("Layout/Menu/menu_tab.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    Build();
    m_ChatX = m_pChatScrn->m_Translate.x;
    m_ManpX = m_pManp->m_Translate.x;
    SetupButtons();
    Reset();
    Start("BsMenuTab", s_StateInfos, 27);
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D978C slot 0x24 | libgarden
oml::framework::Result BsMenuTab::Calc()
{
    if (m_Active) {
        m_ActionNodes[TAB_BACK].m_Input = m_DisableBits == 0 ? static_cast<u32>(BsMenuMgr::INPUT_B) : 0;
        ApplyRequest();
        UpdateButtons();
        Call();
        UpdateFriendOnMark();
        SetFlagVisible(m_pMark, netgame::NetGameMgr::s_pInstance->m_BestFriendMgr.m_IsHistoryCut == 1);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D9898 (name is ours)
void BsMenuTab::SetButtonsDisabled(bool disabled)
{
    if (disabled) {
        m_ButtonControl1.SetFlags(ButtonActionControl::DISABLED, true);
        m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, true);
    } else {
        m_ButtonControl1.SetFlags(ButtonActionControl::DISABLED, false);
        m_ButtonControl2.SetFlags(ButtonActionControl::DISABLED, false);
    }
}

// 0x006D98C0 slot 0x18 | libgarden
oml::framework::Result BsMenuTab::Finalize()
{
    m_MenuTab.UnbindAllAnimation();
    m_ArcReader.Clear();
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D98E0 | libgarden [tier A]
BsMenuTab::BsMenuTab()
    : m_Render(11), m_SelectionDelay(0), m_Active(false), m_InSoundPlayed(false), m_IsIn(0), m_Animating(false), m_IsOut(0),
      m_NewFriendOnline(false), m_TabSelection(0), m_TopTabMode(0), m_AnimatingLower(false), m_AnimatingOutLower(false),
      m_Unknown0x191A(0), m_CurrentTab(16), m_Mode(5), m_pChatScrn(NULL), m_pManp(NULL), m_pFriOn(NULL), m_pMark(NULL),
      m_pImTab01(NULL), m_pImTab0(NULL), m_pGFriOn(NULL), m_pGPlusOn(NULL), m_ChatX(0.0f), m_ManpX(0.0f),
      m_Unknown0x19A0(0), m_FriendOnTime(0), m_PlusOnTime(0), m_DialogMode(0), m_DisableBits(0), m_VisibleTabsBits(0),
      m_BoundTabAnimsBits(0)
{
}

// 0x006D9AB8 slot 0x00 | libgarden
// 0x006D9AA8 (deleting dtor)
// 0x00775E0C (thunk)
// 0x00775DF8 (deleting thunk)
BsMenuTab::~BsMenuTab()
{
    // (only the members are destroyed)
}
