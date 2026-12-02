#pragma once

#include "decomp.h"
#include "Button/dButtonActionControlEx.h"
#include "Button/dButtonActionNodeEx.h"
#include "Other/dBase.h"
#include "Other/dLayout.h"
#include "script/dRenderGarden.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The tab bar of the menus on the lower screen (Layout/Menu/menu_tab.arc): eleven tabs that open the menus (item,
// design, reference, TPC, friend list, plus, chat, emotions, post, call, back), with in/out animations per tab, the
// blinking marks of a best friend online and of the party list, and the image post dialog. Class, the tab names, the
// flags, the modes and the members after libgarden (bs/BsMenuTab.hpp), the other names are ours; the state names in the
// comments are the debug names of the binary (s_StateInfos 0x00854864).
// RTTI 9BsMenuTab @ 0x008CD728
// vtable 0x008FA42C (vptr 0x008FA434), offset_to_top 0, 16 entries
// vtable 0x008FA474 (vptr 0x008FA47C), offset_to_top -20, 3 entries
class BsMenuTab : public ::Base, public ::state::Mode<BsMenuTab>
{
public:
    // the tabs (names after libgarden TabName)
    enum TabName : u8
    {
        TAB_ITEM = 0,
        TAB_DESIGN = 1,
        TAB_REFERENCE = 2,
        TAB_TPC = 3,
        TAB_FRIEND_LIST = 4,
        TAB_PLUS = 5,
        TAB_CHAT = 6,
        TAB_MANP = 7,
        TAB_POST = 8,
        TAB_CALL = 9,
        TAB_BACK = 10,
        TAB_NUM = 11,
    };
    // no tab (m_CurrentTab)
    static const s8 TAB_NONE = -1;
    // the bit of m_BoundTabAnimsBits: an animation of some tab is bound (name is ours)
    static const u16 TAB_BITS_BOUND = 0x8000;

    // what the tab does after its button was decided (m_Mode; names after libgarden)
    enum TabMode : u8
    {
        MODE_NONE = 0,
        MODE_TAB_SELECTION = 1,
        MODE_WAIT = 2,          // g_pUnknown950D98 got the press
        MODE_MENU_IN = 3,
        MODE_TOP_TAB_OUT = 4,   // no menu may be opened now
    };

    // the bits of s_Flags (shared by the menus; MENU_IN, MENU_IN_DONE, MENU_OUT, DO_NOT_UPDATE_BUTTONS and
    // INVENTORY_TAB_ONLY after libgarden, the others are ours after what the code does with them)
    enum Flag : u32
    {
        FLAG_MAP_1 = 1 << 0,
        FLAG_MAP_2 = 1 << 1,
        FLAG_MAP_4 = 1 << 2,         // (also: a menu may be created on stage 164)
        MENU_IN = 1 << 3,
        MENU_IN_DONE = 1 << 4,
        MENU_OUT = 1 << 5,           // the menu (or the common dialog) goes out
        FLAG_40 = 1 << 6,            // (the keyboard)
        FLAG_80 = 1 << 7,            // (the keyboard)
        FLAG_100 = 1 << 8,           // (the keyboard)
        FLAG_KEEP_MAP = 1 << 9,      // the map and room manager are not updated
        FLAG_NO_DEMO_CHECK = 1 << 10, // IsDemoRunning is false
        DO_NOT_UPDATE_BUTTONS = 1 << 11,
        FLAG_ERASE_HOUSE = 1 << 12,   // (BsMenuModelHomeBoard) the player and the model home are erased
        FLAG_BLOCK_PLAYER = 1 << 13,  // (BsMenuModelHomeBoard) the person is never shown again
        INVENTORY_TAB_ONLY = 1 << 14,
        FLAG_RESET_MASK = 0x3C00,
    };

    // the requests of the menus to the tab bar (BsMenuMgr::s_Unknown950D24, read once per frame by ApplyRequest;
    // names are ours after the state they start)
    enum Request : u8
    {
        REQUEST_TAB_OUT = 0,
        REQUEST_TAB_IN = 1,
        REQUEST_MAP_SYNC = 2,
        REQUEST_MENU_OUT = 3,
        REQUEST_MY_DESIGN_EXIT = 4,
        REQUEST_MY_DESIGN_ENTER = 5,
        REQUEST_ALL_TOP_TABS_IN = 6,
        REQUEST_ALL_TOP_TABS_OUT = 7,
        REQUEST_TOP_TAB_IN = 8,
        REQUEST_TOP_TAB_OUT = 9,
        REQUEST_BOTTOM_TAB_IN = 10,
        REQUEST_NONE = 11,
    };

    BsMenuTab(); // 0x006D98E0 | libgarden [tier A]
    // 0x006D9AA8 (deleting dtor)
    ~BsMenuTab() override; // 0x006D9AB8 slot 0x00 | libgarden
    oml::framework::Result Initialize() override; // 0x006D968C slot 0x0C | libgarden
    oml::framework::Result Finalize() override; // 0x006D98C0 slot 0x18 | libgarden
    oml::framework::Result Calc() override; // 0x006D978C slot 0x24 | libgarden
    oml::framework::Result Draw() override; // 0x006D939C slot 0x30 | libgarden

    // all tabs are hidden and their animations, buttons and flags reset (BsMenuMgr::Reset; name is ours)
    DECOMP_NOINLINE void Reset(); // 0x006D93D0
    // the current button of both controls is unselected (called by other menus; name is ours)
    DECOMP_NOINLINE void UnselectCurrent(); // 0x006D5EB4
    // the buttons of both controls are disabled (or enabled again; called by other menus; name is ours)
    DECOMP_NOINLINE void SetButtonsDisabled(bool disabled); // 0x006D9898

    // the input of the controls (B or the X of the item tab): the hand cursor mode of BsMenuMgr ends
    static bool CheckInput(); // 0x006D5EF0 | libgarden [tier A]

    // (names are ours) the archive is read: the fonts, the layout, the animations, the groups and panes of the tabs
    DECOMP_NOINLINE void Build(); // 0x006D53CC
    // the controls and the buttons of the tabs, the text of the call tab
    DECOMP_NOINLINE void SetupButtons(); // 0x006D6A28
    // the request of the menus (BsMenuMgr::s_Unknown950D24) changes the state
    DECOMP_NOINLINE void ApplyRequest(); // 0x006D5738
    // the controls are updated; while a tab is selected they are disabled when the handler or the player blocks them
    DECOMP_NOINLINE void UpdateButtons(); // 0x006D5C80
    // the mark of a best friend online is shown if one is
    DECOMP_NOINLINE void UpdateFriendOnMark(); // 0x006D915C
    // the blinking of the plus tab (party list)
    DECOMP_NOINLINE void UpdatePlusOn(); // 0x006D9270
    // the tab goes out with the out animation; true when done (or when it was not visible)
    DECOMP_NOINLINE bool AnimateTabOut(u32 tab); // 0x006D6944
    // all tabs come in / go out
    DECOMP_NOINLINE void SetAllTabsIn(); // 0x006D7EA4
    DECOMP_NOINLINE void SetAllTabsOut(); // 0x006D840C
    // the image post dialog (by m_DialogMode)
    DECOMP_NOINLINE void OpenImageUpDialog(); // 0x006D8BE0

    // (libgarden)
    DECOMP_NOINLINE void UpdateIn(); // 0x006D59E4 | libgarden [tier A]
    DECOMP_NOINLINE void UpdateUpperTabAppearance(); // 0x006D6F54 | libgarden [tier A]
    DECOMP_NOINLINE void UpdateLowerTabAppearance(); // 0x006D74A4 | libgarden [tier A]
    DECOMP_NOINLINE void BindIn(); // 0x006D7050 | libgarden [tier A]
    DECOMP_NOINLINE void BindOut(); // 0x006D75DC | libgarden [tier A]
    DECOMP_NOINLINE bool AnimateIn(); // 0x006D7380 | libgarden [tier A]
    DECOMP_NOINLINE bool AnimateOut(); // 0x006D7D5C | libgarden [tier A]
    DECOMP_NOINLINE void CheckFriendOnline(); // 0x006D8D38 | libgarden [tier A]

    // the states and their transitions (libgarden: State_*, Trans_* for the transitions it names)
    void State_Idle();               // 0x006D5C78 待機 (wait)
    void Trans_Idle();               // 0x006D5C7C
    void State_TabIn();              // 0x006D5E44 タブＩＮ (tab in)
    void Trans_TabIn();              // 0x006D7EA0
    void State_TabOut();             // 0x006D64BC タブＯＵＴ (tab out)
    void Trans_TabOut();             // 0x006D8408
    void State_TabSelection();       // 0x006D5F80 タブ選択 (tab selection) | libgarden [tier A]
    void Trans_TabSelection();       // 0x006D65C0
    void State_MenuIn();             // 0x006D5F34 メニューイン (menu in) | libgarden [tier A]
    void Trans_MenuIn();             // 0x006D64E8
    void State_SwitchMenu();         // 0x006D7894 メニュー切り替え (switch the menu) | libgarden [tier A]
    void Trans_SwitchMenu();         // 0x006D7AE0 | libgarden [tier A]
    void State_MenuOut();            // 0x006D6690 メニューアウト (menu out) | libgarden [tier A]
    void Trans_MenuOut();            // 0x006D671C | libgarden [tier A]
    void State_MenuOutWait();        // 0x006D8024 メニューアウト待ち (wait for the menu out)
    void Trans_MenuOutWait();        // 0x006D82F8
    void State_Wait();               // 0x006D8F5C 待機 (wait) | libgarden [tier A]
    void Trans_Wait();               // 0x006D9014
    void State_TabChatExit();        // 0x006D7A48 チャット用タブ退場 (tabs out for the chat) | libgarden [tier A]
    void Trans_TabChatExit();        // 0x006D7C74
    void State_TabChatEnter();       // 0x006D72EC チャット用タブ入場 (tabs in for the chat)
    void Trans_TabChatEnter();       // 0x006D7348
    void State_TabAppearWait();      // 0x006D892C タブ出現待ち (wait for the tabs)
    void Trans_TabAppearWait();      // 0x006D8AF4
    void State_MenuOutWait2();       // 0x006D9070 メニューアウト待ち (wait for the menu out)
    void Trans_MenuOutWait2();       // 0x006D9128
    void State_ChatEndWait();        // 0x006D6D44 チャット終了待ち (wait for the chat end)
    void Trans_ChatEndWait();        // 0x006D6E7C
    void State_SwitchLowerMenu();    // 0x006D8F18 下メニュー切り替え (switch the lower menu)
    void Trans_SwitchLowerMenu();    // 0x006D8FB8
    void State_Back();               // 0x006D77E4 もどる (back)
    void Trans_Back();               // 0x006D7AA0
    void State_TabMyDesignExit();    // 0x006D8F8C Mydesign用タブ退場 (tabs out for my design)
    void Trans_TabMyDesignExit();    // 0x006D9018
    void State_TabMyDesignEnter();   // 0x006D88F4 Mydesign用タブ入場 (tabs in for my design)
    void Trans_TabMyDesignEnter();   // 0x006D8A5C
    void State_TabMapSyncEnter();    // 0x006D8794 地図同期タブ入場 (tabs in with the map)
    void Trans_TabMapSyncEnter();    // 0x006D8850
    void State_AllTopTabsIn();       // 0x006D7A1C 上タブをすべてイン (all upper tabs in)
    void Trans_AllTopTabsIn();       // 0x006D7BBC
    void State_AllTopTabsOut();      // 0x006D82CC 上タブをすべてアウト (all upper tabs out)
    void Trans_AllTopTabsOut();      // 0x006D83BC
    void State_TopTabIn();           // 0x006D66F0 上タブをイン (upper tabs in)
    void Trans_TopTabIn();           // 0x006D682C
    void State_TopTabOut();          // 0x006D6E20 上タブをアウト (upper tabs out) | libgarden [tier A]
    void Trans_TopTabOut();          // 0x006D6E8C
    void State_BottomTabIn();        // 0x006D731C 下タブをイン (lower tabs in)
    void Trans_BottomTabIn();        // 0x006D7038
    void State_WaitMenuEnd();        // 0x006D89C8 メニュー終了まで待機 (wait until the menu ends) | libgarden [tier A]
    void Trans_WaitMenuEnd();        // 0x006D8BDC
    void State_ImageUp();            // 0x006D80D4 画像投稿 (image post) | libgarden [tier A]
    void Trans_ImageUp();            // 0x006D834C
    void State_ExitIslandPressed();  // 0x006D8480 ランダムマッチ帰還 (return from the random match) | libgarden [tier A]
    void Trans_ExitIslandPressed();  // 0x006D87C4

    // (inline) bit 1 of m_DisableBits follows the visibility of the back tab
    void UpdateBackDisabled()
    {
        const bool isHidden = (m_VisibleTabsBits & (1 << TAB_BACK)) == 0;
        if (isHidden) {
            m_DisableBits |= 2;
        } else {
            m_DisableBits &= ~2;
        }
    }

    ssys::ma::lyt::ArcResAccReader m_ArcReader;  // 0x0038
    ::Layout m_MenuTab;                           // 0x0280 menu_tab.bclyt
    ssys::ma::lyt::Animation m_In;               // 0x03CC menu_tab_in
    ssys::ma::lyt::Animation m_Out;              // 0x03F4 menu_tab_out
    ssys::ma::lyt::Animation m_ChatOnly;         // 0x041C menu_tab_chat_only (frame 1: the emotions are there)
    ssys::ma::lyt::Animation m_FriendOn;         // 0x0444 menu_tab_friend_on
    ssys::ma::lyt::Animation m_PlusOn;           // 0x046C menu_tab_plus_on
    ButtonActionControlEx m_ButtonControl1;      // 0x0494 the tabs except chat and emotions
    ButtonActionControlEx m_ButtonControl2;      // 0x0618 chat and emotions
    ButtonActionNodeEx m_ActionNodes[TAB_NUM];   // 0x079C
    script::RenderGarden m_Render;               // 0x1848 the text of the call tab
    // the presses the tab selection still turns into a think order of the player (demo) before it gives up (libgarden:
    // m_State)
    s32 m_SelectionDelay;                        // 0x190C
    bool m_Active;                               // 0x1910 the tab bar is shown (set by BsMenuMgr every frame)
    bool m_InSoundPlayed;                        // 0x1911
    u8 m_IsIn;                                   // 0x1912
    bool m_Animating;                            // 0x1913
    u8 m_IsOut;                                  // 0x1914
    bool m_NewFriendOnline;                      // 0x1915
    s8 m_TabSelection;                           // 0x1916 (read by BsMenuMgr::Func6D3334)
    u8 m_TopTabMode;                             // 0x1917
    bool m_AnimatingLower;                       // 0x1918
    bool m_AnimatingOutLower;                    // 0x1919
    u8 m_Unknown0x191A;                          // 0x191A the image post dialog ended without posting (libgarden: unk3)
    s8 m_CurrentTab;                             // 0x191B TabName (TAB_NONE)
    u8 m_Mode;                                   // 0x191C TabMode
    u8 _padding191D[3];                          // 0x191D
    nw::lyt::Group* m_pGroups[TAB_NUM];          // 0x1920 G_*_00
    nw::lyt::Pane* m_pPanes[TAB_NUM];            // 0x194C N_*_00
    nw::lyt::Pane* m_pChatScrn;                  // 0x1978 N_chat_scrn_00
    nw::lyt::Pane* m_pManp;                      // 0x197C N_manp_00
    nw::lyt::Pane* m_pFriOn;                     // 0x1980 N_fri_on
    nw::lyt::Pane* m_pMark;                      // 0x1984 P_mark
    nw::lyt::Pane* m_pImTab01;                   // 0x1988 im_tab_01
    nw::lyt::Pane* m_pImTab0;                    // 0x198C im_tab_00
    nw::lyt::Group* m_pGFriOn;                   // 0x1990 G_fri_on
    nw::lyt::Group* m_pGPlusOn;                  // 0x1994 G_plus_on
    f32 m_ChatX;                                 // 0x1998 the x of N_chat_scrn_00 in the layout
    f32 m_ManpX;                                 // 0x199C the x of N_manp_00 in the layout
    s32 m_Unknown0x19A0;                         // 0x19A0 (libgarden: unk4) the number of best friends online
    s32 m_FriendOnTime;                          // 0x19A4 the blinks left of the friend mark
    s32 m_PlusOnTime;                            // 0x19A8 the blinks left of the plus tab
    s32 m_DialogMode;                            // 0x19AC the step of the image post dialog
    // the tabs that do not take B (bit 0: the menu goes out, bit 1: the back tab is hidden)
    u16 m_DisableBits;                           // 0x19B0
    u16 m_VisibleTabsBits;                       // 0x19B2 the tabs that are shown
    u16 m_BoundTabAnimsBits;                     // 0x19B4 the tabs whose in/out animation runs (TAB_BITS_BOUND)
    u8 _padding19B6[2];                          // 0x19B6

    // the menu of each tab (BsMenuMgr::Menu)
    static const u8 s_TabMenus[TAB_NUM];
    static const Info s_StateInfos[27];
    // the sound when the menu of a tab opens
    static SeID s_TabOpenSe[TAB_NUM];

    static u32 s_Flags; // (name after libgarden)
    static bool s_WasBackPressed; // (name after libgarden)
};
ASSERT_OFFSET(BsMenuTab, m_ArcReader, 0x38);
ASSERT_OFFSET(BsMenuTab, m_MenuTab, 0x280);
ASSERT_OFFSET(BsMenuTab, m_In, 0x3CC);
ASSERT_OFFSET(BsMenuTab, m_ButtonControl1, 0x494);
ASSERT_OFFSET(BsMenuTab, m_ButtonControl2, 0x618);
ASSERT_OFFSET(BsMenuTab, m_ActionNodes, 0x79C);
ASSERT_OFFSET(BsMenuTab, m_Render, 0x1848);
ASSERT_OFFSET(BsMenuTab, m_SelectionDelay, 0x190C);
ASSERT_OFFSET(BsMenuTab, m_Active, 0x1910);
ASSERT_OFFSET(BsMenuTab, m_TabSelection, 0x1916);
ASSERT_OFFSET(BsMenuTab, m_CurrentTab, 0x191B);
ASSERT_OFFSET(BsMenuTab, m_pGroups, 0x1920);
ASSERT_OFFSET(BsMenuTab, m_pPanes, 0x194C);
ASSERT_OFFSET(BsMenuTab, m_pGPlusOn, 0x1994);
ASSERT_OFFSET(BsMenuTab, m_DialogMode, 0x19AC);
ASSERT_OFFSET(BsMenuTab, m_DisableBits, 0x19B0);
ASSERT_OFFSET(BsMenuTab, m_BoundTabAnimsBits, 0x19B4);
ASSERT_SIZE(BsMenuTab, 0x19B8);
