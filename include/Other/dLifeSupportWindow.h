#pragma once

#include "decomp.h"
#include "Other/dContentList.h"
#include "Other/dLifeSupportExplainWindow.h"
#include "Other/dSoPaCaWindowBase.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// the layouts of the initiatives window and the initiative chosen in it (names are ours)
struct LifeSupportSetting
{
    const char* listName;      // 0x0 plife_00 (ContentList)
    const char* explainName;   // 0x4 plifeT_00 (LifeSupportExplainWindow)
    s32 selected;              // 0x8 the index of the explained initiative (-1: none)
};
// 0x0095436C
extern LifeSupportSetting g_LifeSupportSetting;

// The initiatives window of BsMenuPassport (Layout/passWin/m_plife.arc, the Meow Coupon initiatives of Welcome amiibo): the
// list of the initiatives of the player (ContentList) and the explanation of the chosen one (LifeSupportExplainWindow),
// with the stamps of newly completed initiatives. Class name from the RTTI, the state names from the table, all other names
// are ours.
// RTTI 17LifeSupportWindow @ 0x008CC674
// vtable 0x008F3AD4 (vptr 0x008F3ADC), offset_to_top 0, 11 entries
// vtable 0x008F3B08 (vptr 0x008F3B10), offset_to_top -36, 10 entries
class LifeSupportWindow : public ::state::Mode<LifeSupportWindow>, public ::SoPaCaWindowBase
{
public:
    LifeSupportWindow(); // 0x002CF300 (name after the RTTI)
    // 0x002CF494 (deleting dtor)
    // 0x002CF4A4 (thunk)
    ~LifeSupportWindow() override; // 0x002CF4AC slot 0x00

    void StartIn() override; // 0x002CF014 slot 0x0C
    // 0x00776BC0 (thunk)
    bool IsInDone() const override; // 0x0071FE5C slot 0x10
    void StartOut() override; // 0x002CF02C slot 0x14
    // 0x00776C48 (thunk)
    bool IsOutDone() const override; // 0x0071FEE0 slot 0x18
    // 0x002CF044 (thunk)
    bool Setup() override; // 0x002CF04C slot 0x1C
    void Update() override; // 0x002CE464 slot 0x20
    void Draw() override; // 0x002CEFF4 slot 0x24
    bool Finalize() override; // 0x002CF210 slot 0x28

    // the states (names from the table)
    void State_Idle(); // 0x002CE45C Idle
    void Trans_Idle(); // 0x002CE460 Idle
    void State_In(); // 0x002CE7CC In
    void Trans_In(); // 0x002CE868 In
    void State_ExplainWait(); // 0x002CEF60 ExplainWait
    void Trans_ExplainWait(); // 0x002CEFE8 ExplainWait
    void State_StampDemo(); // 0x002CEAC4 Stamp Demo
    void Trans_StampDemo(); // 0x002CEDB4 Stamp Demo
    void State_Neutral(); // 0x002CE554 Neutral
    void Trans_Neutral(); // 0x002CE7B4 Neutral
    void State_Out(); // 0x002CED10 Out
    void Trans_Out(); // 0x002CEEA0 Out
    void State_ExplainIn(); // 0x002CEA44 ExplainIn
    void Trans_ExplainIn(); // 0x002CEDA4 ExplainIn
    void State_ExplainOut(); // 0x002CEF1C ExplainOut
    void Trans_ExplainOut(); // 0x002CEF50 ExplainOut

    // whether an initiative is chosen (g_LifeSupportSetting.selected; an invalid one is reset)
    bool IsInitiativeSelected(); // 0x002CE4FC

    static const Info s_StateInfos[8]; // 0x0087AEB0

    ssys::ma::lyt::ArcResAccReader m_Reader;   // 0x002C m_plife.arc
    ContentList m_List;                        // 0x0274 plife_00
    LifeSupportExplainWindow m_Explain;        // 0x0F58 plifeT_00
    // a stamp dialog of BsMenuPassport was opened: the list and the explanation are read again in Neutral
    bool m_IsRefreshRequested;                 // 0x1520
};
ASSERT_OFFSET(LifeSupportWindow, m_Reader, 0x2C);
ASSERT_OFFSET(LifeSupportWindow, m_List, 0x274);
ASSERT_OFFSET(LifeSupportWindow, m_Explain, 0xF58);
ASSERT_OFFSET(LifeSupportWindow, m_IsRefreshRequested, 0x1520);
ASSERT_SIZE(LifeSupportWindow, 0x1524);
