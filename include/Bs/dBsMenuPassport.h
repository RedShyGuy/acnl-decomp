#pragma once

#include "decomp.h"
#include "Change/dChangeMenuWindow.h"
#include "Other/dCensusWindow.h"
#include "Other/dLifeSupportWindow.h"
#include "Other/dMenuBase.h"
#include "Other/dPassport.h"
#include "state/dMode.h"

// The menu of the Town Pass Card (TPC): the tabs (ChangeMenuWindow) switch between three windows, the initiatives
// (LifeSupportWindow, Welcome amiibo), the census (CensusWindow, unused in the game) and the passport (Passport). The
// current window is g_Unknown951014 (WINDOW_*). Without the initiatives (SvPlayerFlags::unk_0x2B_5) only the passport is
// shown. The menu explains the TPC and the initiatives with common dialogs the first time. Class name from the RTTI, the
// state names from the table, all other names are ours.
// RTTI 14BsMenuPassport @ 0x008CBBD8
// vtable 0x008EFF08 (vptr 0x008EFF10), offset_to_top 0, 25 entries
// vtable 0x008EFF74 (vptr 0x008EFF7C), offset_to_top -40, 3 entries
class BsMenuPassport : public ::MenuBase, public ::state::Mode<BsMenuPassport>
{
public:
    // the windows (g_Unknown951014, the index of the tab)
    enum Window : s32
    {
        WINDOW_LIFE_SUPPORT = 0,
        WINDOW_CENSUS = 1,
        WINDOW_PASSPORT = 2,
    };
    typedef void (BsMenuPassport::*DialogFunc)();

    BsMenuPassport(); // 0x0025D048 (name after the RTTI)
    // 0x0025D150 (deleting dtor)
    // 0x007772F8 (thunk)
    // 0x0077725C (deleting thunk)
    virtual ~BsMenuPassport(); // 0x0025D1F0 slot 0x00
    oml::framework::Result Initialize() override; // 0x0025CDBC slot 0x0C
    oml::framework::Result Finalize() override; // 0x0025CF98 slot 0x18
    oml::framework::Result Calc() override; // 0x0025CEFC slot 0x24
    oml::framework::Result Draw() override; // 0x0025CD7C slot 0x30

    // the states (names from the table)
    void State_In(); // 0x0025BE58 In
    void Trans_In(); // 0x0025C070 In
    void State_Neutral(); // 0x0025BCA4 Neutral
    void Trans_Neutral(); // 0x0025BDE4 Neutral
    void State_Out(); // 0x0025C0DC Out
    void Trans_Out(); // 0x0025C19C Out
    void State_ChangeWindowDelete(); // 0x0025CCC0 ChangeWindowDelete
    void Trans_ChangeWindowDelete(); // 0x0025CD34 ChangeWindowDelete
    void State_ChangeWindowCreate(); // 0x0025CB44 ChangeWindowCreate
    void Trans_ChangeWindowCreate(); // 0x0025CD24 ChangeWindowCreate
    void State_CommentIn(); // 0x0025CAA0 CommentIn
    // (its code lies in front of InOutWindow::StartAnimation and falls into it)
    void Trans_CommentIn(); // 0x001CBD74 CommentIn
    void State_Comment(); // 0x0025C900 Comment
    void Trans_Comment(); // 0x0025C964 Comment
    void State_DialogIn(); // 0x0025BE2C DialogIn
    void Trans_DialogIn(); // 0x0025C054 DialogIn
    void State_Dialog(); // 0x0025BBCC Dialog
    void Trans_Dialog(); // 0x0025BCA0 Dialog
    void State_PlusDialog(); // 0x0025C1F4 PlusDialog
    void Trans_PlusDialog(); // 0x0025C30C PlusDialog
    void State_Idle(); // 0x0025B9C4 Idle
    void Trans_Idle(); // 0x0025B9C8 Idle

    // the second and the third page of the explanation of the TPC (SYS_2D_UI, after the first one in State_In)
    void OpenTpcPage2(); // 0x0025B8C0
    void OpenTpcPage3(); // 0x0025B938
    // the passport with the data of the current player (true: done)
    bool SetupPassport(); // 0x0025B9CC
    // the window of g_Unknown951014 and its tab (true: done)
    bool SetupWindow(); // 0x0025C328
    // the tabs (touch, L/R with the d-pad left/right)
    void UpdateTabs(); // 0x0025C450
    // the current window (not during the dialogs)
    void UpdateWindow(); // 0x0025C7B8

    // the dialogs about the Meow Coupon initiatives (LifeSupportWindow; texts of SYS_2D_Dialog_Text): the first initiative
    // (20 Fashion Forward / 22 Small Talk), its completion (21 / 23), the first coupons (24)
    void OpenIntroDialog(bool isFashionForward); // 0x0025C968
    void OpenStampDialog(bool isFashionForward); // 0x0025C9D4
    void OpenKickoffDialog(); // 0x0025CA40

    // the windows start again with the initiatives (called by the game)
    static void ResetWindows(); // 0x0025D018

    static const Info s_StateInfos[11]; // 0x00853664
    static const char* s_pChangeWindowName; // 0x0095100C
    static BsMenuPassport* s_pInstance; // 0x00951010

    ChangeMenuWindow m_ChangeWindow;           // 0x004C pset_base_00
    Passport m_Passport;                       // 0x0800
    CensusWindow m_Census;                     // 0x72FC
    LifeSupportWindow m_LifeSupport;           // 0x8E28
    SoPaCaWindowBase* m_pWindow;               // 0xA34C the current window
    bool m_IsTpcExplained;                     // 0xA350 the third page of the TPC explanation was opened
    // the dialog that was opened (State_PlusDialog sets the flag of the player after it)
    bool m_IsIntroDialog;                      // 0xA351 OpenIntroDialog
    bool m_IsStampDialog;                      // 0xA352 OpenStampDialog
    bool m_IsKickoffDialog;                    // 0xA353 OpenKickoffDialog
    bool m_IsInitiativesDialog;                // 0xA354 text 26 (the initiatives tab)
    bool m_IsWindowUpdateSkipped;              // 0xA355 the window is not updated in the next frame
    DialogFunc m_pNextDialog;                  // 0xA358 called after the common dialog (NULL: Neutral)
};
ASSERT_OFFSET(BsMenuPassport, m_ChangeWindow, 0x4C);
ASSERT_OFFSET(BsMenuPassport, m_Passport, 0x800);
ASSERT_OFFSET(BsMenuPassport, m_Census, 0x72FC);
ASSERT_OFFSET(BsMenuPassport, m_LifeSupport, 0x8E28);
ASSERT_OFFSET(BsMenuPassport, m_pWindow, 0xA34C);
ASSERT_OFFSET(BsMenuPassport, m_pNextDialog, 0xA358);
ASSERT_SIZE(BsMenuPassport, 0xA360);
