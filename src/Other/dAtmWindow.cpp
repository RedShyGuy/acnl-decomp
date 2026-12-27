#include "Other/dAtmWindow.h"
#include "Player/dPlayerApi.h"

#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSvMgr.h"
#include "event/dEventBase.h"
#include "fgobj/fgobj_Extern.h"
#include "font/dMgr.h"
#include "netgame/dPacketId.h"
#include "netgame/netgame_Api.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dPaneVisible.h"
#include "Other/dRegion.h"
#include "script/dChip.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "script/dWordNumDigit.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvPlayer.h"

namespace {
// the command cache size and the layer of the layout
const u32 CMD_CACHE_SIZE = 0x6700;
const u8 LAYOUT_LAYER = 154;
// the most bells of the savings and of a number
const u32 BELLS_MAX = 999999999;
// the bells of a coupon
const u32 BELLS_PER_COUPON = 3000;
// the arguments of the numbers (script::WordNumDigit::Func312CD4)
const u32 NUMBER_ARG_1 = 9;
const u32 NUMBER_ARG_2 = 5;
const u32 NUMBER_ARG_3 = 4;
const u32 NUMBER_ARG_3_REGION_8 = 1;

// the coupons of the player (an encoded value in the initiatives)
inline SvEncValue& GetCoupons(SvPlayer* player)
{
    return *reinterpret_cast<SvEncValue*>(&player->initiative.initiativeProgress[72]);
}

// the font of a text box becomes narrower until the text fits
inline void FitTextBox(nw::lyt::TextBox* textBox, const script::IWord* word)
{
    const f32 scale = script::Chip::CalcFitScale(textBox, word);
    textBox->SetFontSize(nw::lyt::Size(textBox->m_FontSize.width * scale, textBox->m_FontSize.height));
}
} // namespace

// 0x0094F41C
const char* AtmWindow::s_ColorAnimNames[KIND_NUM] = {
    "atm_win_Clr_saving.bclan", "atm_win_Clr_withdrawal.bclan", "atm_win_Clr_loan.bclan",
    "atm_win_Clr_saving.bclan", "atm_win_Clr_withdrawal.bclan", "atm_win_Clr_saving.bclan",
};

// 0x008462D4
const u16 AtmWindow::s_LineLabels[LINE_NUM][KIND_NUM] = {
    {SYS_2D_UI_ATM_BELLS_ON_HAND, SYS_2D_UI_ATM_BALANCE, SYS_2D_UI_ATM_BELLS_ON_HAND, SYS_2D_UI_ATM_UNTIL_GOAL,
     SYS_2D_UI_ATM_TOTAL_COUPONS, SYS_2D_UI_ATM_KIND_5_LINE_0},
    {SYS_2D_UI_ATM_DEPOSIT, SYS_2D_UI_ATM_WITHDRAWAL, SYS_2D_UI_ATM_AMOUNT_TO_PAY, SYS_2D_UI_ATM_DONATION_TOTAL,
     SYS_2D_UI_ATM_TO_CONVERT, SYS_2D_UI_ATM_KIND_5_LINE_1},
    {SYS_2D_UI_ATM_BALANCE, SYS_2D_UI_ATM_BELLS_ON_HAND, SYS_2D_UI_ATM_REMAINDER, SYS_2D_UI_ATM_REMAINDER,
     SYS_2D_UI_ATM_PROCEEDS, SYS_2D_UI_ATM_KIND_5_LINE_2},
};

// 0x00846298
const AtmWindow::Info AtmWindow::s_StateInfos[3] = {
    {"待機", &AtmWindow::Trans_Wait, &AtmWindow::State_Wait},
    {"In", &AtmWindow::Trans_In, &AtmWindow::State_In},
    {"Out", &AtmWindow::Trans_Out, &AtmWindow::State_Out},
};

// 0x006CDBA8 (name is ours)
void AtmWindow::Apply()
{
    SvPlayer* player = SvGetCurrentPlayer();
    switch (m_Kind) {
    case KIND_DEPOSIT: {
        Func2C02C8(&player->inventory, m_Input);
        player->AddSavings(m_Input);
        const u32 savings = player->bankAmount.Get();
        GetCensus()->UpdateAbdBalance(savings);
        break;
    }
    case KIND_WITHDRAWAL: {
        player->SubSavings(m_Input);
        Func2C00A8(&player->inventory, m_Input);
        const u32 savings = player->bankAmount.Get();
        GetCensus()->UpdateAbdBalance(savings);
        break;
    }
    case KIND_LOAN:
        Func2C02C8(&player->inventory, m_Input);
        player->PayDebt(m_Input);
        GetCensus()->AddBellsSpent(m_Input);
        GetCensus()->AddLoanPaid(m_Input);
        player->AddInitiativeProgress(SvInitiative::PaybackTime, m_Input);
        if (player->GetDebt() == 0) {
            SvGetCurrentPlayer()->AddInitiativeProgress(SvInitiative::EquityBuilding, 1);
        }
        break;
    case KIND_DONATION:
        Func2C02C8(&player->inventory, m_Input);
        NextPwpAccessor::Get()->Pay(m_Input);
        GetCensus()->AddBellsSpent(m_Input);
        GetCensus()->AddPublicWorkExpenses(m_Input);
        if (PlayerIsOwnSaveValid()) {
            // (the argument of a removed debug output)
            if (NextPwpAccessor::Get()->GetRemainingBells() != 0) {
                player->AddInitiativeProgress(SvInitiative::PublicWorks, m_Input);
            } else {
                player->AddInitiativeProgress(SvInitiative::PublicWorks, SvGetInitiativeInfo(SvInitiative::PublicWorks)->goal);
            }
        }
        if (netgame::IsMultiplePlayer()) {
            u32 bells = m_Input;
            netgame::EnqueuePacket(netgame::PACKET_DONATION, netgame::PLAYER_NO_TARGET_ALL, &bells, sizeof(bells));
        }
        SvAddActivity(SV_ACTIVITY_DONATION, m_Input);
        break;
    case KIND_COUPONS: {
        GetCoupons(player).Sub(m_Input);
        player->AddSavings(m_Input * BELLS_PER_COUPON);
        const u32 savings = player->bankAmount.Get();
        GetCensus()->UpdateAbdBalance(savings);
        GetCensus()->AddBellsEarned(m_Input * BELLS_PER_COUPON);
        break;
    }
    case KIND_60:
        GetCoupons(player).Sub(m_Input);
        break;
    }
}

// 0x006CDE8C 待機
void AtmWindow::State_Wait()
{
    // empty (in the original too)
}

// 0x006CDE90 待機
void AtmWindow::Trans_Wait()
{
    // empty (in the original too)
}

// 0x006CDE94 (name is ours)
void AtmWindow::SetInput(u32 input)
{
    if (m_Input != input) {
        m_Input = input;
        UpdateNumbers();
        m_Layout.Animate();
    }
}

// 0x006CDEC4 (name is ours)
void AtmWindow::UpdateNumbers()
{
    script::WordNumDigit first;
    script::WordNumDigit input;
    script::WordNumDigit result;
    const u32 arg3 = GetRegion() == event::REGION_EUROPE_GERMAN ? NUMBER_ARG_3_REGION_8 : NUMBER_ARG_3;
    input.Func312CD4(m_Input, NUMBER_ARG_1, NUMBER_ARG_2, arg3);
    switch (m_Kind) {
    case KIND_DEPOSIT:
        first.Func312CD4(m_Wallet, NUMBER_ARG_1, NUMBER_ARG_2, arg3);
        result.Func312CD4(m_Input + m_Value, NUMBER_ARG_1, NUMBER_ARG_2, arg3);
        break;
    case KIND_WITHDRAWAL:
        first.Func312CD4(m_Value, NUMBER_ARG_1, NUMBER_ARG_2, arg3);
        result.Func312CD4(m_Input + m_Wallet, NUMBER_ARG_1, NUMBER_ARG_2, arg3);
        break;
    case KIND_LOAN:
        first.Func312CD4(m_Wallet, NUMBER_ARG_1, NUMBER_ARG_2, arg3);
        result.Func312CD4(m_Value, NUMBER_ARG_1, NUMBER_ARG_2, arg3);
        break;
    case KIND_DONATION: {
        // (the argument of a removed debug output)
        const s32 remainder = NextPwpAccessor::Get()->GetRemainingBells() - m_Input;
        first.Func312CD4(m_Value, NUMBER_ARG_1, NUMBER_ARG_2, arg3);
        result.Func312CD4(remainder, NUMBER_ARG_1, NUMBER_ARG_2, arg3);
        break;
    }
    case KIND_COUPONS:
        first.Func312CD4(m_Value, NUMBER_ARG_1, NUMBER_ARG_2, arg3);
        result.Func312CD4(m_Input * BELLS_PER_COUPON, NUMBER_ARG_1, NUMBER_ARG_2, arg3);
        break;
    case KIND_60:
        first.Func312CD4(m_Value, NUMBER_ARG_1, NUMBER_ARG_2, arg3);
        result.Func312CD4(0, NUMBER_ARG_1, NUMBER_ARG_2, arg3);
        break;
    }
    m_NumberText0.SetText(&first);
    m_NumberText0.CommitText();
    m_NumberText1.SetText(&input);
    m_NumberText1.CommitText();
    m_NumberText2.SetText(&result);
    m_NumberText2.CommitText();
}

// 0x006CE15C In
void AtmWindow::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("A00_win_msg"), false);
        Change(&AtmWindow::State_Wait);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x006CE1D0 In
void AtmWindow::Trans_In()
{
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("A00_win_msg"), false);
    m_InAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x006CE224 Out
void AtmWindow::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("A00_win_msg"), false);
        Change(&AtmWindow::State_Wait);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x006CE298 Out
void AtmWindow::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("A00_win_msg"), false);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x006CE2EC (name is ours)
void AtmWindow::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x006CE308 (name is ours)
bool AtmWindow::Setup(u8 kind)
{
    if (m_IsSetup == true) {
        return true;
    }
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                    fonts->GetFont(font::GARDEN_MSG_16));
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(static_cast<font::FontID>(1))->getCString(),
                                                    fonts->GetFont(static_cast<font::FontID>(1)));
    m_Layout.m_pArcReader = &m_Reader;
    m_Layout.Build("atm_win.bclyt", NULL, CMD_CACHE_SIZE);
    m_Layout.m_Layer = LAYOUT_LAYER;
    m_InAnim.Initialize("atm_win_in.bclan", &m_Reader);
    m_OutAnim.Initialize("atm_win_out.bclan", &m_Reader);
    m_Kind = kind;
    SetupTexts();
    m_IsSetup = true;
    Start("AtmWindow", s_StateInfos, 3);
    return true;
}

// 0x006CE4C0 (name is ours)
bool AtmWindow::Finalize()
{
    m_Reader.Clear();
    m_Layout.UnbindAllAnimation();
    return true;
}

// 0x006CE4E0 (name is ours)
void AtmWindow::Update()
{
    Call();
}

// 0x006CE568 (name is ours)
bool AtmWindow::ReadArchive()
{
    return m_Reader.ReadArc("Layout/atm/atm_win.arc");
}

// 0x006CE58C (name is ours)
void AtmWindow::SetupTexts()
{
    u8 index = m_Kind - KIND_DEPOSIT;
    if (index > KIND_NUM - 1) {
        index = KIND_NUM - 1;
    }
    m_ColorAnim.Initialize(s_ColorAnimNames[index], &m_Reader);
    m_Layout.BindAnimation(&m_ColorAnim, m_Layout.FindGroup("B00_txt_color"), false);
    m_ColorAnim.SetFrame(0.0f);
    // the texts with their shadows
    static const char* const s_TextNames[LINE_NUM][2] = {
        {"T_msg_00", "S_msg_00"}, {"T_msg_01", "S_msg_01"}, {"T_msg_02", "S_msg_02"},
    };
    {
        nw::lyt::TextBox* text = m_Layout.FindTextBox(s_TextNames[0][0]);
        SetFlagVisible(text, true);
        nw::lyt::TextBox* shadow = m_Layout.FindTextBox(s_TextNames[0][1]);
        SetFlagVisible(shadow, true);
        m_MessageText0.SetTextBoxes(text, shadow);
    }
    {
        nw::lyt::TextBox* text = m_Layout.FindTextBox(s_TextNames[1][0]);
        SetFlagVisible(text, true);
        nw::lyt::TextBox* shadow = m_Layout.FindTextBox(s_TextNames[1][1]);
        SetFlagVisible(shadow, true);
        m_MessageText1.SetTextBoxes(text, shadow);
    }
    {
        nw::lyt::TextBox* text = m_Layout.FindTextBox(s_TextNames[2][0]);
        SetFlagVisible(text, true);
        nw::lyt::TextBox* shadow = m_Layout.FindTextBox(s_TextNames[2][1]);
        SetFlagVisible(shadow, true);
        m_MessageText2.SetTextBoxes(text, shadow);
    }
    m_NumberText0.SetTextBoxes(m_Layout.FindTextBox("T_9keta_00"), NULL);
    m_NumberText1.SetTextBoxes(m_Layout.FindTextBox("T_9keta_01"), NULL);
    m_NumberText2.SetTextBoxes(m_Layout.FindTextBox("T_9keta_02"), NULL);
    m_UnitText0.SetTextBoxes(m_Layout.FindTextBox("T_bel_00"), NULL);
    m_UnitText1.SetTextBoxes(m_Layout.FindTextBox("T_bel_01"), NULL);
    m_UnitText2.SetTextBoxes(m_Layout.FindTextBox("T_bel_02"), NULL);
    script::WordFix<64> word;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", s_LineLabels[0][index], 0);
    script::UiMgr::s_pInstance->End();
    m_MessageText0.SetText(&word);
    m_MessageText0.CommitText();
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", s_LineLabels[1][index], 0);
    script::UiMgr::s_pInstance->End();
    m_MessageText1.SetText(&word);
    m_MessageText1.CommitText();
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", s_LineLabels[2][index], 0);
    script::UiMgr::s_pInstance->End();
    m_MessageText2.SetText(&word);
    m_MessageText2.CommitText();
    // the values of the kind
    SvPlayer* player = SvGetCurrentPlayer();
    m_Wallet = GetBellsInPockets(&player->inventory);
    m_Input = 0;
    switch (m_Kind) {
    case KIND_DEPOSIT:
        m_Value = player->bankAmount.Get();
        m_Max = m_Wallet;
        if (m_Wallet + m_Value > BELLS_MAX) {
            m_Max = BELLS_MAX - m_Value;
        }
        break;
    case KIND_WITHDRAWAL: {
        m_Value = player->bankAmount.Get();
        m_Max = m_Value;
        const u32 free = GetBellsPocketsCanTake(&player->inventory, 0);
        m_Max = m_Value > free ? free : m_Value;
        break;
    }
    case KIND_LOAN:
        m_Value = player->GetDebt();
        m_Max = m_Wallet;
        if (m_Wallet > m_Value) {
            m_Max = m_Value;
        }
        break;
    case KIND_DONATION:
        // (the argument of a removed debug output)
        m_Value = NextPwpAccessor::Get()->GetRemainingBells();
        m_Max = m_Wallet;
        if (m_Wallet > m_Value) {
            m_Max = m_Value;
        }
        break;
    case KIND_COUPONS: {
        m_Value = GetCoupons(player).Get();
        m_Wallet = m_Value;
        m_Max = m_Value;
        const u32 savings = player->bankAmount.Get();
        if (savings + m_Input * BELLS_PER_COUPON > BELLS_MAX) {
            m_Max = (BELLS_MAX - savings) / BELLS_PER_COUPON;
        }
        break;
    }
    case KIND_60: {
        const u32 coupons = GetCoupons(player).Get();
        m_Wallet = coupons;
        m_Max = coupons;
        m_Value = 0;
        if (coupons > 0) {
            m_Max = 0;
        }
        break;
    }
    }
    UpdateNumbers();
    // the units of the numbers
    script::WordFix<64> unitCoupons;
    script::WordFix<64> unitNone;
    script::WordFix<64> unitBells;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&unitBells, "SYS_2D_UI", SYS_2D_UI_UNIT_BELLS, 0);
    script::UiMgr::s_pInstance->ReadWord(&unitCoupons, "SYS_2D_UI", SYS_2D_UI_ATM_UNIT_COUPONS, 0);
    script::UiMgr::s_pInstance->ReadWord(&unitNone, "SYS_2D_UI", SYS_2D_UI_ATM_UNIT_NONE, 0);
    script::UiMgr::s_pInstance->End();
    if (m_Kind == KIND_COUPONS) {
        static_cast<script::IWord&>(word).Copy(unitCoupons);
    } else if (m_Kind == KIND_60) {
        static_cast<script::IWord&>(word).Copy(unitNone);
        static_cast<script::IWord&>(unitBells).Copy(unitNone);
    } else {
        static_cast<script::IWord&>(word).Copy(unitBells);
    }
    FitTextBox(m_Layout.FindTextBox("T_bel_00"), &word);
    FitTextBox(m_Layout.FindTextBox("T_bel_01"), &word);
    FitTextBox(m_Layout.FindTextBox("T_bel_02"), &unitBells);
    m_UnitText0.SetText(&word);
    m_UnitText0.CommitText();
    m_UnitText1.SetText(&word);
    m_UnitText1.CommitText();
    m_UnitText2.SetText(&unitBells);
    m_UnitText2.CommitText();
    m_Layout.Animate();
}

// 0x006CEDE8 (name is ours)
void AtmWindow::StartIn()
{
    if (IsState(&AtmWindow::State_Wait)) {
        Change(&AtmWindow::State_In);
    }
}

// 0x006CEE3C (name is ours)
void AtmWindow::StartOut()
{
    if (IsState(&AtmWindow::State_Wait)) {
        Change(&AtmWindow::State_Out);
    }
}

// 0x006CEF18 slot 0x00
// 0x006CEE90 (deleting dtor)
AtmWindow::~AtmWindow()
{
    // (only the members are destroyed)
}

// 0x0077004C
bool AtmWindow::IsBusy() const
{
    return (GetState() == &AtmWindow::State_Out) | (GetState() == &AtmWindow::State_In);
}
