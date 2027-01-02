#include "Bs/dBsMenuSetupTime.h"
#include "Other/dTownMailSend.h"

#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "event/dEventBase.h"
#include "event/event_Extern.h"
#include "font/dMgr.h"
#include "nn/cfg/CTR/CTR_Api.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dPaneVisible.h"
#include "Other/dRegion.h"
#include "Other/dSetDateTimeBg.h"
#include "script/dStrWeekLabel.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordCPtr.h"
#include "script/dWordFix.h"
#include "script/dWordNumDigit.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

// SetDateTimeBg ----------------------------------------------------------------------------------------------------------

// 0x008542C0
const SetDateTimeBg::Info SetDateTimeBg::s_StateInfos[4] = {
    {"Idle", &SetDateTimeBg::Trans_Idle, &SetDateTimeBg::State_Idle},
    {"In", &SetDateTimeBg::Trans_In, &SetDateTimeBg::State_In},
    {"Neutral", &SetDateTimeBg::Trans_Neutral, &SetDateTimeBg::State_Neutral},
    {"Out", &SetDateTimeBg::Trans_Out, &SetDateTimeBg::State_Out},
};

// 0x00244C6C (name from the state table)
void SetDateTimeBg::State_Idle()
{
    // empty (in the original too)
}

// 0x00244C70 (name from the state table)
void SetDateTimeBg::Trans_Idle()
{
    // empty (in the original too)
}

// 0x00244C74 (name from the state table)
void SetDateTimeBg::State_Neutral()
{
    m_LoopAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x00244C90 (name from the state table)
void SetDateTimeBg::Trans_Neutral()
{
    // empty (in the original too)
}

// 0x00244C94 (name from the state table)
void SetDateTimeBg::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout_00"), false);
        Change(&SetDateTimeBg::State_Neutral);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x00244D08 (name from the state table)
void SetDateTimeBg::Trans_In()
{
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout_00"), false);
    m_InAnim.SetFrame(0.0f);
    m_LoopAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x00244D74 (name from the state table)
void SetDateTimeBg::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout_00"), false);
        // (back to Neutral, in the original too)
        Change(&SetDateTimeBg::State_Neutral);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x00244DE8 (name from the state table)
void SetDateTimeBg::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout_00"), false);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x00244E3C (name is ours)
void SetDateTimeBg::Initialize(ssys::ma::lyt::ArcResAccReader* reader)
{
    m_Layout.SetArcResAccReader(reader);
    m_Layout.Build("clk_BG.bclyt", NULL, 0x1000);
    m_InAnim.Initialize("clk_BG_in.bclan", reader);
    m_OutAnim.Initialize("clk_BG_out.bclan", reader);
    m_LoopAnim.Initialize("clk_BG_loop.bclan", reader);
    m_Layout.BindAnimation(&m_LoopAnim, m_Layout.FindGroup("G_loop_00"), false);
    m_LoopAnim.SetFrame(0.0f);
    Start("SetDateTimeBg", s_StateInfos, 4);
}

// BsMenuSetupTime --------------------------------------------------------------------------------------------------------

namespace {
// the command cache sizes of the layouts
const u32 DATE_CMD_CACHE_SIZE = 0x5000;
const u32 TIME_CMD_CACHE_SIZE = 0x4500;
// the frames of the title icons (ComTitle::Set)
const s32 TITLE_ICON_CLOCK = 36;
const s32 TITLE_ICON_BIRTHDAY = 34;
const s32 TITLE_ICON_DATE = 24;
// the minutes of MEETING
const s32 MEETING_MINUTE_STEP = 10;
const s32 MEETING_MINUTE_MAX = 50;
// the year of a birthday (it is not shown)
const s32 BIRTHDAY_YEAR = 2012;

// (inline) the regions of the game that write the day before the month (America Spanish/French and Europe)
inline bool IsDayFirstRegion(s32 region)
{
    return static_cast<u32>(region - event::REGION_AMERICA_SPANISH) <=
           static_cast<u32>(event::REGION_EUROPE_GERMAN - event::REGION_AMERICA_SPANISH);
}

// (inline) the regions of the game with a 24-hour clock (the day-first regions without Europe English)
inline bool Is24HourRegion(s32 region)
{
    switch (region) {
    case event::REGION_AMERICA_SPANISH:
    case event::REGION_AMERICA_FRENCH:
    case event::REGION_EUROPE_SPANISH:
    case event::REGION_EUROPE_FRENCH:
    case event::REGION_EUROPE_ITALIAN:
    case event::REGION_EUROPE_GERMAN:
        return true;
    }
    return false;
}

// (inline) the pan of a button sound from the x position of the pane (as in ButtonActionNode)
inline f32 GetPanOfPane(const nw::lyt::Pane* pane)
{
    f32 x;
    const u8 basePosition = pane->GetBasePositionH();
    if (basePosition == 0) {
        x = pane->m_GlbMtx.m[0][3] + pane->m_Size.width * 0.5f;
    } else {
        x = pane->m_GlbMtx.m[0][3];
        if (basePosition == 2) {
            x -= pane->m_Size.width * 0.5f;
        }
    }
    return x * (1.0f / 320.0f) * 2.0f;
}

// (inline) the number of days in the month
inline s32 GetDaysInMonth(const s8* days, s32 month, s32 year)
{
    s32 count = days[month - 1];
    if (month == 2 && event::IsLeapYear(year)) {
        count++;
    }
    return count;
}

// (inline) the value as a number of the width
inline void SetNumber(script::RenderGarden* text, s32 value, u32 digits)
{
    script::WordNumDigit number;
    number.Func312CD4(value, digits, 6, 4);
    text->SetText(&number);
    text->CommitText();
}
} // namespace

// 0x008542B0
const s8 BsMenuSetupTime::s_DaysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// 0x00854310
const BsMenuSetupTime::Info BsMenuSetupTime::s_StateInfos[11] = {
    {"DateIn", &BsMenuSetupTime::Trans_DateIn, &BsMenuSetupTime::State_DateIn},
    {"DateNeutral", &BsMenuSetupTime::Trans_DateNeutral, &BsMenuSetupTime::State_DateNeutral},
    {"DateOut", &BsMenuSetupTime::Trans_DateOut, &BsMenuSetupTime::State_DateOut},
    {"TimeIn", &BsMenuSetupTime::Trans_TimeIn, &BsMenuSetupTime::State_TimeIn},
    {"TimeNeutral", &BsMenuSetupTime::Trans_TimeNeutral, &BsMenuSetupTime::State_TimeNeutral},
    {"TimeOut", &BsMenuSetupTime::Trans_TimeOut, &BsMenuSetupTime::State_TimeOut},
    {"MistakeIn", &BsMenuSetupTime::Trans_MistakeIn, &BsMenuSetupTime::State_MistakeIn},
    {"Mistake", &BsMenuSetupTime::Trans_Mistake, &BsMenuSetupTime::State_Mistake},
    {"CommonButtonIn", &BsMenuSetupTime::Trans_CommonButtonIn, &BsMenuSetupTime::State_CommonButtonIn},
    {"CommonButtonOut", &BsMenuSetupTime::Trans_CommonButtonOut, &BsMenuSetupTime::State_CommonButtonOut},
    {"Idle", &BsMenuSetupTime::Trans_Idle, &BsMenuSetupTime::State_Idle},
};

// 0x0028A2A4 (name is ours)
void BsMenuSetupTime::UpdateDay()
{
    const s32 days = GetDaysInMonth(s_DaysInMonth, m_Month, m_Year);
    if (m_Day < 1) {
        m_Day = days;
    } else if (days < m_Day) {
        m_Day = 1;
    }
    SetNumber(&m_DayText, m_Day, 2);
}

// 0x0028A34C (name is ours)
void BsMenuSetupTime::UpdateAmPm()
{
    script::WordFix<15> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    // (no End, in the original too)
    if (m_IsAm == 1) {
        script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_SETUP_TIME_AM, 0);
    } else {
        script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_SETUP_TIME_PM, 0);
    }
    m_AmPmText.SetText(&text);
    m_AmPmText.CommitText();
}

// 0x0028A458 (name is ours)
void BsMenuSetupTime::UpdateHour()
{
    s32 max = 11;
    s32 min = 0;
    const s32 region = GetRegion();
    if (region == event::REGION_AMERICA_ENGLISH || region == event::REGION_EUROPE_ENGLISH) {
        max = 12;
        min = 1;
    } else if (Is24HourRegion(GetRegion())) {
        max = 23;
    }
    if (m_Hour < min) {
        m_Hour = max;
    } else if (max < m_Hour) {
        m_Hour = min;
    }
    SetNumber(&m_HourText, m_Hour, 2);
}

// 0x0028A52C (name is ours)
void BsMenuSetupTime::StepTime()
{
    switch (m_Cursor) {
    case 0:
    case 3:
        m_IsAm = m_IsAm == 0;
        UpdateAmPm();
        break;
    case 1:
        m_Hour++;
        UpdateHour();
        break;
    case 2:
        m_Minute += m_SetupKind == BsMenuMgr::MENU_SETUP_TIME_MEETING ? MEETING_MINUTE_STEP : 1;
        UpdateMinute();
        break;
    case 4:
        m_Hour--;
        UpdateHour();
        break;
    case 5:
        m_Minute -= m_SetupKind == BsMenuMgr::MENU_SETUP_TIME_MEETING ? MEETING_MINUTE_STEP : 1;
        UpdateMinute();
        break;
    }
}

// 0x0028A5C4 (name is ours)
void BsMenuSetupTime::UpdateYear()
{
    if (m_Year < YEAR_MIN) {
        m_Year = YEAR_MAX;
    } else if (YEAR_MAX + 1 <= m_Year) {
        m_Year = YEAR_MIN;
    }
    SetNumber(&m_YearText, m_Year, 4);
    const s32 days = GetDaysInMonth(s_DaysInMonth, m_Month, m_Year);
    if (m_Day > days) {
        m_Day = days;
        UpdateDay();
    }
}

// 0x0028A690 (name is ours)
void BsMenuSetupTime::SetupTexts()
{
    m_YearText.SetTextBoxes(m_DateLayout.FindTextBox("T_yr_00"), NULL);
    m_MonthText.SetTextBoxes(m_DateLayout.FindTextBox("T_mnth_00"), NULL);
    m_DayText.SetTextBoxes(m_DateLayout.FindTextBox("T_dy_00"), NULL);
    m_WeekdayText.SetTextBoxes(m_DateLayout.FindTextBox("T_wek_00"), NULL);
    m_YearLabel.SetTextBoxes(m_DateLayout.FindTextBox("T_yr_01"), NULL);
    m_MonthLabel.SetTextBoxes(m_DateLayout.FindTextBox("T_mnth_01"), NULL);
    m_DayLabel.SetTextBoxes(m_DateLayout.FindTextBox("T_dy_01"), NULL);
    m_DateSeparator0.SetTextBoxes(m_DateLayout.FindTextBox("T_btwn_00"), NULL);
    m_DateSeparator1.SetTextBoxes(m_DateLayout.FindTextBox("T_btwn_01"), NULL);
    script::WordFix<10> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_SETUP_TIME_YEAR, 0);
    script::UiMgr::s_pInstance->End(NULL);
    m_YearLabel.SetText(&text);
    m_YearLabel.CommitText();
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_SETUP_TIME_MONTH, 0);
    script::UiMgr::s_pInstance->End(NULL);
    m_MonthLabel.SetText(&text);
    m_MonthLabel.CommitText();
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_SETUP_TIME_DAY, 0);
    script::UiMgr::s_pInstance->End(NULL);
    m_DayLabel.SetText(&text);
    m_DayLabel.CommitText();
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_SETUP_TIME_DATE_SEPARATOR, 0);
    script::UiMgr::s_pInstance->End(NULL);
    m_DateSeparator0.SetText(&text);
    m_DateSeparator0.CommitText();
    m_DateSeparator1.SetText(&text);
    m_DateSeparator1.CommitText();
    m_AmPmText.SetTextBoxes(m_TimeLayout.FindTextBox("T_ampm_00"), NULL);
    m_HourText.SetTextBoxes(m_TimeLayout.FindTextBox("T_hour_00"), NULL);
    m_MinuteText.SetTextBoxes(m_TimeLayout.FindTextBox("T_min_00"), NULL);
    m_HourLabel.SetTextBoxes(m_TimeLayout.FindTextBox("T_hour_01"), NULL);
    m_MinuteLabel.SetTextBoxes(m_TimeLayout.FindTextBox("T_min_01"), NULL);
    m_TimeSeparator.SetTextBoxes(m_TimeLayout.FindTextBox("T_btwn_00"), NULL);
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_SETUP_TIME_HOUR, 0);
    script::UiMgr::s_pInstance->End(NULL);
    m_HourLabel.SetText(&text);
    m_HourLabel.CommitText();
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_SETUP_TIME_MINUTE, 0);
    script::UiMgr::s_pInstance->End(NULL);
    m_MinuteLabel.SetText(&text);
    m_MinuteLabel.CommitText();
    script::WordCPtr colon(L":", 10);
    m_TimeSeparator.SetText(&colon);
    m_TimeSeparator.CommitText();
}

// 0x0028ABBC (name is ours)
void BsMenuSetupTime::UpdateMonth()
{
    if (m_Month < 1) {
        m_Month = 12;
    } else if (m_Month > 12) {
        m_Month = 1;
    }
    SetNumber(&m_MonthText, m_Month, 2);
    const s32 days = GetDaysInMonth(s_DaysInMonth, m_Month, m_Year);
    if (m_Day > days) {
        m_Day = days;
        UpdateDay();
    }
}

// 0x0028AC7C (name is ours)
void BsMenuSetupTime::UpdateWeekday()
{
    script::WordFix<15> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    switch (time::GetDayOfWeek(m_Year, m_Month, m_Day)) {
    case nn::fnd::DAY_OF_WEEK_SUNDAY:
        script::UiMgr::s_pInstance->ReadWord(&text, "STR_Week", STR_WEEK_CLOCK_SUNDAY, 0);
        break;
    case nn::fnd::DAY_OF_WEEK_MONDAY:
        script::UiMgr::s_pInstance->ReadWord(&text, "STR_Week", STR_WEEK_CLOCK_MONDAY, 0);
        break;
    case nn::fnd::DAY_OF_WEEK_TUESDAY:
        script::UiMgr::s_pInstance->ReadWord(&text, "STR_Week", STR_WEEK_CLOCK_TUESDAY, 0);
        break;
    case nn::fnd::DAY_OF_WEEK_WEDNESDAY:
        script::UiMgr::s_pInstance->ReadWord(&text, "STR_Week", STR_WEEK_CLOCK_WEDNESDAY, 0);
        break;
    case nn::fnd::DAY_OF_WEEK_THURSDAY:
        script::UiMgr::s_pInstance->ReadWord(&text, "STR_Week", STR_WEEK_CLOCK_THURSDAY, 0);
        break;
    case nn::fnd::DAY_OF_WEEK_FRIDAY:
        script::UiMgr::s_pInstance->ReadWord(&text, "STR_Week", STR_WEEK_CLOCK_FRIDAY, 0);
        break;
    case nn::fnd::DAY_OF_WEEK_SATURDAY:
        script::UiMgr::s_pInstance->ReadWord(&text, "STR_Week", STR_WEEK_CLOCK_SATURDAY, 0);
        break;
    }
    script::UiMgr::s_pInstance->End(NULL);
    m_WeekdayText.SetText(&text);
    m_WeekdayText.CommitText();
}

// 0x0028AE7C (name from the state table)
void BsMenuSetupTime::State_Idle()
{
    // empty (in the original too)
}

// 0x0028AE80 (name from the state table)
void BsMenuSetupTime::Trans_Idle()
{
    // empty (in the original too)
}

// 0x0028AE84 (name is ours)
void BsMenuSetupTime::UpdateTime()
{
    m_Hour = m_Date.hour;
    m_Minute = m_Date.minute;
    m_IsAm = 1;
    if (m_Date.hour > 11) {
        m_IsAm = 0;
        const s32 region = GetRegion();
        if (region == event::REGION_AMERICA_ENGLISH || region == event::REGION_EUROPE_ENGLISH) {
            if (m_Hour != 12) {
                m_Hour -= 12;
            }
        } else if (!Is24HourRegion(GetRegion())) {
            m_Hour -= 12;
        }
    }
    UpdateAmPm();
    UpdateHour();
    UpdateMinute();
}

// 0x0028AF38 (name is ours)
void BsMenuSetupTime::UpdateMinute()
{
    if (m_Minute < 0) {
        m_Minute = m_SetupKind == BsMenuMgr::MENU_SETUP_TIME_MEETING ? MEETING_MINUTE_MAX : 59;
    } else if (m_Minute > 59) {
        m_Minute = 0;
    }
    SetNumber(&m_MinuteText, m_Minute, 2);
}

// 0x0028AFD8 (name is ours)
void BsMenuSetupTime::Apply()
{
    if (!Is24HourRegion(GetRegion()) && m_IsAm == 0) {
        m_Hour += 12;
    }
    const s32 region = GetRegion();
    if (region == event::REGION_AMERICA_ENGLISH || region == event::REGION_EUROPE_ENGLISH) {
        if (m_IsAm == 1 && m_Hour == 12) {
            m_Hour = 0;
        } else if (m_Hour == 24) {
            m_Hour = 12;
        }
    }
    m_Date = event::MakeDateTime(m_Year, m_Month, m_Day, m_Hour, m_Minute, 0, 0);
}

// 0x0028B0A0 (name is ours)
void BsMenuSetupTime::AttachPane(nw::lyt::Pane* parent, nw::lyt::Pane* pane)
{
    if (pane == NULL || parent == NULL) {
        return;
    }
    pane->m_Translate.x = 0.0f;
    nw::ut::ClearBits(&pane->m_Flag, nw::lyt::Pane::FLAG_MTX_CONDITION_MASK);
    if (pane->m_pParent != NULL) {
        pane->m_pParent->RemoveChild(pane);
    }
    parent->AppendChild(pane);
}

// 0x0028B0F0 (name from the state table)
void BsMenuSetupTime::State_Mistake()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        return;
    }
    if (m_SetupKind == BsMenuMgr::MENU_SETUP_TIME_MEETING) {
        Change(&BsMenuSetupTime::State_TimeIn);
    } else if (m_SetupKind == BsMenuMgr::MENU_SETUP_TIME_FUTURE_DATE) {
        Change(&BsMenuSetupTime::State_DateIn);
    }
}

// 0x0028B148 (name from the state table)
void BsMenuSetupTime::Trans_Mistake()
{
    // empty (in the original too)
}

// 0x0028B14C (name is ours)
bool BsMenuSetupTime::IsInFuture() const
{
    nn::fnd::DateTimeParameters now = *time::GetCurrentDate();
    if (m_SetupKind == BsMenuMgr::MENU_SETUP_TIME_MEETING) {
        if (m_Date.hour < now.hour) {
            return false;
        }
        if (m_Date.hour == now.hour && m_Date.minute < now.minute) {
            return false;
        }
    } else if (m_SetupKind == BsMenuMgr::MENU_SETUP_TIME_FUTURE_DATE) {
        time::Func30A5AC(&now, 1, 0, 0, 0);
        if (m_Date.year < now.year) {
            return false;
        }
        if (m_Date.year == now.year) {
            if (m_Date.month < now.month) {
                return false;
            }
            if (m_Date.month == now.month && m_Date.day < now.day) {
                return false;
            }
        }
    }
    return true;
}

// 0x0028B21C (name is ours)
void BsMenuSetupTime::ArrangeDateLayout()
{
    const char* const positions[] = {"N_pos_B_L_win", "N_pos_B_R_win", "N_pos_B_yr", "N_pos_B_yr",
                                     "N_pos_B_L", "N_pos_B_R", "N_pos_B_btwn_00", "N_pos_B_btwn_01"};
    if (GetRegion() == event::REGION_AMERICA_ENGLISH) {
        // month, day, year
        const char* const panes[] = {"N_mnth_win_00", "N_dy_win_00", "N_yr_win_00", "N_yr_00",
                                     "N_mnth_00", "N_dy_00", "N_btwn_00", "N_btwn_01"};
        for (u32 i = 0; i < 8; i++) {
            AttachPane(m_DateLayout.FindPane(positions[i]), m_DateLayout.FindPane(panes[i]));
        }
    } else if (IsDayFirstRegion(GetRegion())) {
        // day, month, year
        const char* const panes[] = {"N_dy_win_00", "N_mnth_win_00", "N_yr_win_00", "N_yr_00",
                                     "N_dy_00", "N_mnth_00", "N_btwn_00", "N_btwn_01"};
        for (u32 i = 0; i < 8; i++) {
            AttachPane(m_DateLayout.FindPane(positions[i]), m_DateLayout.FindPane(panes[i]));
        }
    }
}

// 0x0028B30C (name is ours)
void BsMenuSetupTime::ArrangeTimeLayout()
{
    const char* const positions[] = {"N_pos_ampm_00", "N_pos_ampm_00", "N_pos_time_00", "N_pos_time_00"};
    const char* const panes[] = {"N_ampm_win_00", "N_ampm_00", "N_time_win_00", "N_time_00"};
    const u32 regionIndex = GetRegionIndex();
    if (regionIndex == REGION_INDEX_AMERICAS || regionIndex == REGION_INDEX_EUROPE) {
        // AM/PM after the time
        for (u32 i = 0; i < 4; i++) {
            AttachPane(m_TimeLayout.FindPane(positions[i]), m_TimeLayout.FindPane(panes[i]));
        }
    }
    if (Is24HourRegion(GetRegion())) {
        // a 24-hour clock: no AM/PM, the time in the middle
        nw::lyt::Pane* ampm = m_TimeLayout.FindPane("N_pos_ampm_00");
        if (ampm != NULL) {
            SetFlagVisible(ampm, false);
        }
        m_TimeNodes[0].m_IsActive = false;
        m_TimeNodes[3].m_IsActive = false;
        const char* const names[] = {"N_pos_time_w_01", "N_pos_time_01", "N_time_win_00", "N_time_00"};
        for (u32 i = 0; i < 2; i++) {
            AttachPane(m_TimeLayout.FindPane(names[i]), m_TimeLayout.FindPane(names[i + 2]));
        }
    }
}

// 0x0028B464 (name is ours)
void BsMenuSetupTime::SetupDate()
{
    Control2Button& buttons = m_Button.m_Control;
    switch (m_SetupKind) {
    case BsMenuMgr::MENU_SETUP_TIME_CLOCK:
        m_Button.ShowOne(2);
        buttons.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
        buttons.SetText(BsMenuMgr::s_MenuArg, SYS_2D_UI_BUTTON_NEXT, "SYS_2D_UI");
        buttons.SetDecide(false, true);
        m_Title.Set(m_Kind, TITLE_ICON_CLOCK, SYS_2D_UI_SETUP_TIME_SELECT_DATE);
        break;
    case BsMenuMgr::MENU_SETUP_TIME_FUTURE_DATE:
        buttons.SetDecide(false, true);
        buttons.SetText(SYS_2D_UI_BUTTON_QUIT, BsMenuMgr::s_MenuArg, "SYS_2D_UI");
        m_Title.Set(m_Kind, TITLE_ICON_DATE, SYS_2D_UI_SETUP_TIME_SELECT_DATE);
        SetFlagVisible(m_DateLayout.FindPane("P_wek_00"), false);
        // from tomorrow on
        m_Date = *time::GetCurrentDate();
        time::Func30A5AC(&m_Date, 1, 0, 0, 0);
        break;
    case BsMenuMgr::MENU_SETUP_TIME_BIRTHDAY: {
        nn::cfg::CTR::Birthday birthday;
        nn::cfg::CTR::GetBirthday(&birthday);
        m_Date = event::MakeDateTime(BIRTHDAY_YEAR, static_cast<s8>(birthday.month), static_cast<s8>(birthday.day),
                                     0, 0, 0, 0);
        m_Button.ShowOne(1);
        buttons.SetText(-1, BsMenuMgr::s_MenuArg, "SYS_2D_UI");
        buttons.SetDecide(false, true);
        buttons.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
        m_Title.Set(m_Kind, TITLE_ICON_BIRTHDAY, SYS_2D_UI_SETUP_TIME_BIRTHDAY);
        // without the year and the weekday
        SetFlagVisible(m_DateLayout.FindPane("P_wek_00"), false);
        SetFlagVisible(m_DateLayout.FindPane("N_yr_00"), false);
        SetFlagVisible(m_DateLayout.FindPane("N_yr_win_00"), false);
        if (GetRegion() != event::REGION_EUROPE_GERMAN) {
            SetFlagVisible(m_DateLayout.FindPane("N_btwn_01"), false);
        }
        m_DateNodes[BUTTON_YEAR_UP].m_IsActive = false;
        m_DateNodes[BUTTON_YEAR_DOWN].m_IsActive = false;
        if (IsDayFirstRegion(GetRegion())) {
            const char* const panes[] = {"N_dy_win_00", "N_mnth_win_00", "N_dy_00",
                                         "N_mnth_00",   "N_btwn_00",     "N_btwn_01"};
            const char* const positions[] = {"N_pos_A_L_win", "N_pos_A_R_win", "N_pos_A_L",
                                             "N_pos_A_R", "N_pos_A_btwn_00", "N_pos_A_btwn_01"};
            for (u32 i = 0; i < 6; i++) {
                AttachPane(m_DateLayout.FindPane(positions[i]), m_DateLayout.FindPane(panes[i]));
            }
        } else {
            const char* const panes[] = {"N_mnth_win_00", "N_dy_win_00", "N_mnth_00",
                                         "N_dy_00",       "N_btwn_00",   "N_btwn_01"};
            const char* const positions[] = {"N_pos_A_L_win", "N_pos_A_R_win", "N_pos_A_L",
                                             "N_pos_A_R", "N_pos_A_btwn_00", "N_pos_A_btwn_01"};
            for (u32 i = 0; i < 6; i++) {
                AttachPane(m_DateLayout.FindPane(positions[i]), m_DateLayout.FindPane(panes[i]));
            }
        }
        break;
    }
    }
}

// 0x0028B7DC (name is ours)
void BsMenuSetupTime::SetupTime()
{
    Control2Button& buttons = m_Button.m_Control;
    if (m_SetupKind == BsMenuMgr::MENU_SETUP_TIME_CLOCK) {
        m_Button.ShowBoth();
        buttons.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR |
                           ButtonActionControl::ENABLE_NODE_SHORTCUT;
        buttons.SetDecide(false, true);
        buttons.SetText(SYS_2D_UI_BUTTON_BACK, SYS_2D_UI_BUTTON_CONFIRM, "SYS_2D_UI");
        m_Title.Set(m_Kind, TITLE_ICON_CLOCK, SYS_2D_UI_SETUP_TIME_SELECT_TIME);
    } else if (m_SetupKind == BsMenuMgr::MENU_SETUP_TIME_MEETING) {
        buttons.SetDecide(false, true);
        buttons.SetText(SYS_2D_UI_BUTTON_QUIT, BsMenuMgr::s_MenuArg, "SYS_2D_UI");
        buttons.SetButtonOkSound(SE_SYS_DECIDE_L, 1);
        m_Title.Set(m_Kind, TITLE_ICON_CLOCK, SYS_2D_UI_SETUP_TIME_MEETING);
        // the next half hour and 30 minutes more
        m_Date = *time::GetCurrentDate();
        const s32 minute = m_Date.minute;
        const s32 minutes = minute < 30 ? 30 - minute : 60 - minute;
        time::Func30A5AC(&m_Date, 0, 0, minutes + 30, 0);
    }
}

// 0x0028B910 (name from the state table)
void BsMenuSetupTime::State_MistakeIn()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        Change(&BsMenuSetupTime::State_Mistake);
    }
}

// 0x0028B93C (name from the state table)
void BsMenuSetupTime::Trans_MistakeIn()
{
    g_CommonDialogArg.kind = ComDialogA::KIND_ONE_BUTTON;
    g_CommonDialogArg.pFile = "SYS_2D_UI";
    g_CommonDialogArg.labels[0] = SYS_2D_UI_SETUP_TIME_FUTURE_ONLY;
    g_CommonDialogArg.labels[3] = SYS_2D_UI_BUTTON_OK;
    g_CommonDialogArg.isCentered = true;
    g_CommonDialogArg.isLast = true;
    g_CommonDialogArg.isIconShown = false;
    g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
    g_CommonDialogArg.okSe = SE_SYS_DECIDE;
    if (BsCommonDialog::GetInstance() == NULL) {
        BsMenuMgr::Func6D406C(true);
    }
}

// 0x0028B9B0 (name from the state table)
void BsMenuSetupTime::State_DateNeutral()
{
    Control2Button& buttons = m_Button.m_Control;
    const bool isBusy = buttons.IsSelectOkDone() || buttons.IsSelectOkOngoing();
    m_DateControl.SetFlags(ButtonActionControl::DISABLED, isBusy);
    m_DateControl.ButtonActionControl::Update();
    if (m_DateControl.IsSelectOkDone()) {
        const s32 index = m_DateControl.GetSelectedIndex();
        m_DateControl.UnselectCurrent();
        m_DateControl.ButtonActionControl::Reset();
        if (BsMenuMgr::Get()->m_pBsHandCursor->m_IsEnabled == 1) {
            m_DateControl.SelectNode(index, true);
        }
    }
    m_Cursor = m_DateControl.GetSelectedIndex();
    bool isPressed = m_DateControl.IsCurrentPressed();
    if (isPressed) {
        if (BsMenuMgr::Get()->m_pBsHandCursor->m_IsEnabled == 1) {
            if (BsMenuMgr::s_pInstance->IsHold(BsMenuMgr::INPUT_A)) {
                if (m_DateTouchAnim.IsUnbound()) {
                    m_DateLayout.BindAnimation(&m_DateTouchAnim, m_DateGroups[m_Cursor], false);
                    m_DateTouchAnim.SetFrame(1.0f);
                }
                BsMenuMgr::Get()->m_pBsHandCursor->SetPressed(true);
            } else {
                isPressed = false;
                BsMenuMgr::Get()->m_pBsHandCursor->SetPressed(false);
                if (m_DateTouchAnim.IsBound()) {
                    m_DateTouchAnim.SetFrame(0.0f);
                    m_DateLayout.Animate();
                    m_DateLayout.UnbindAnimation(&m_DateTouchAnim);
                }
            }
        }
    } else if (m_DateTouchAnim.IsBound()) {
        m_DateTouchAnim.SetFrame(0.0f);
        m_DateLayout.Animate();
        m_DateLayout.UnbindAnimation(&m_DateTouchAnim);
    }
    m_Repeat.Update(isPressed);
    if (m_Repeat.m_Counter == 0) {
        switch (m_Cursor) {
        case BUTTON_YEAR_UP:
            m_Year = m_Year + 1;
            UpdateYear();
            break;
        case BUTTON_MONTH_UP:
            m_Month = m_Month + 1;
            UpdateMonth();
            break;
        case BUTTON_DAY_UP:
            m_Day = m_Day + 1;
            UpdateDay();
            break;
        case BUTTON_YEAR_DOWN:
            m_Year = m_Year - 1;
            UpdateYear();
            break;
        case BUTTON_MONTH_DOWN:
            m_Month = m_Month - 1;
            UpdateMonth();
            break;
        case BUTTON_DAY_DOWN:
            m_Day = m_Day - 1;
            UpdateDay();
            break;
        }
        UpdateWeekday();
        const bool isUp = m_Cursor != BUTTON_YEAR_DOWN && m_Cursor != BUTTON_MONTH_DOWN && m_Cursor != BUTTON_DAY_DOWN;
        const f32 pan = m_DatePans[m_Cursor];
        if (m_Repeat.m_IsFirst == 1) {
            SoundMgr::PlaySound(isUp ? SE_SYS_BTN_INC_ACTIVE : SE_SYS_BTN_DEC_ACTIVE, pan);
        } else {
            SoundMgr::PlaySound(isUp ? SE_SYS_BTN_INC_REPEAT : SE_SYS_BTN_DEC_REPEAT, pan);
        }
    }
    m_Button.Update();
    if (!buttons.IsSelectOkDone()) {
        return;
    }
    if (m_SetupKind != BsMenuMgr::MENU_SETUP_TIME_CLOCK) {
        BsMenuMgr::s_Result = buttons.GetDecidedIndex();
        Change(&BsMenuSetupTime::State_CommonButtonOut);
        return;
    }
    // the clock: only "Next"
    if (buttons.GetDecidedIndex() == 1) {
        BsMenuMgr::s_Result = 1;
        Change(&BsMenuSetupTime::State_CommonButtonOut);
        return;
    }
    buttons.Reset();
}

// 0x0028BDC4 (name from the state table)
void BsMenuSetupTime::State_TimeNeutral()
{
    Control2Button& buttons = m_Button.m_Control;
    const bool isBusy = buttons.IsSelectOkDone() || buttons.IsSelectOkOngoing();
    m_TimeControl.SetFlags(ButtonActionControl::DISABLED, isBusy);
    m_TimeControl.ButtonActionControl::Update();
    if (m_TimeControl.IsSelectOkDone()) {
        const s32 index = m_TimeControl.GetSelectedIndex();
        m_TimeControl.UnselectCurrent();
        m_TimeControl.ButtonActionControl::Reset();
        if (BsMenuMgr::Get()->m_pBsHandCursor->m_IsEnabled == 1) {
            m_TimeControl.SelectNode(index, true);
        }
    }
    m_Cursor = m_TimeControl.GetSelectedIndex();
    bool isPressed = m_TimeControl.IsCurrentPressed();
    if (isPressed) {
        if (BsMenuMgr::Get()->m_pBsHandCursor->m_IsEnabled == 1) {
            if (BsMenuMgr::s_pInstance->IsHold(BsMenuMgr::INPUT_A)) {
                if (m_TimeTouchAnim.IsUnbound()) {
                    m_TimeLayout.BindAnimation(&m_TimeTouchAnim, m_TimeGroups[m_Cursor], false);
                    m_TimeTouchAnim.SetFrame(1.0f);
                }
                BsMenuMgr::Get()->m_pBsHandCursor->SetPressed(true);
            } else {
                isPressed = false;
                // (true here, the date sets false)
                BsMenuMgr::Get()->m_pBsHandCursor->SetPressed(true);
                if (m_TimeTouchAnim.IsBound()) {
                    m_TimeTouchAnim.SetFrame(0.0f);
                    m_TimeLayout.Animate();
                    m_TimeLayout.UnbindAnimation(&m_TimeTouchAnim);
                }
            }
        }
    } else if (m_TimeTouchAnim.IsBound()) {
        m_TimeTouchAnim.SetFrame(0.0f);
        m_TimeLayout.Animate();
        m_TimeLayout.UnbindAnimation(&m_TimeTouchAnim);
    }
    m_Repeat.Update(isPressed);
    if (m_Repeat.m_Counter == 0) {
        StepTime();
        const bool isUp = m_Cursor != 3 && m_Cursor != 4 && m_Cursor != 5;
        const f32 pan = m_TimePans[m_Cursor];
        if (m_Repeat.m_IsFirst == 1) {
            SoundMgr::PlaySound(isUp ? SE_SYS_BTN_INC_ACTIVE : SE_SYS_BTN_DEC_ACTIVE, pan);
        } else {
            SoundMgr::PlaySound(isUp ? SE_SYS_BTN_INC_REPEAT : SE_SYS_BTN_DEC_REPEAT, pan);
        }
    }
    m_Button.Update();
    if (buttons.IsSelectOkDone()) {
        BsMenuMgr::s_Result = buttons.GetDecidedIndex();
        Change(&BsMenuSetupTime::State_CommonButtonOut);
    }
}

// 0x0028C094 (name from the state table)
void BsMenuSetupTime::Trans_TimeNeutral()
{
    m_TimeControl.SetFlags(ButtonActionControl::DISABLED, false);
    m_TimeControl.UnselectActive();
    m_TimeControl.ButtonActionControl::Reset();
}

// 0x0028C0C0 (name from the state table)
void BsMenuSetupTime::State_DateIn()
{
    if (!m_DateInAnim.IsDone() || m_Title.IsBusy()) {
        m_DateInAnim.IncreaseFrame();
        return;
    }
    m_DateLayout.UnbindAnimation(&m_DateInAnim, m_DateLayout.FindGroup("G_inout_00"), false);
    Change(&BsMenuSetupTime::State_CommonButtonIn);
}

// 0x0028C148 (name from the state table)
void BsMenuSetupTime::State_TimeIn()
{
    if (!m_TimeInAnim.IsDone() || m_Title.IsBusy()) {
        m_TimeInAnim.IncreaseFrame();
        return;
    }
    m_TimeLayout.UnbindAnimation(&m_TimeInAnim, m_TimeLayout.FindGroup("G_inout_00"), false);
    Change(&BsMenuSetupTime::State_CommonButtonIn);
}

// 0x0028C1D0 (name from the state table)
void BsMenuSetupTime::Trans_DateIn()
{
    m_IsDate = 1;
    SetFlagVisible(m_DateLayout.FindPane("N_all_00"), true);
    SetFlagVisible(m_TimeLayout.FindPane("N_all_00"), false);
    m_DateLayout.BindAnimation(&m_DateInAnim, m_DateLayout.FindGroup("G_inout_00"), false);
    m_DateInAnim.SetFrame(0.0f);
    SetupDate();
    for (s32 i = 0; i < static_cast<s32>(BUTTON_NUM); i++) {
        m_DatePans[i] = GetPanOfPane(m_DatePanes[i]);
    }
    m_Year = m_Date.year;
    m_Month = m_Date.month;
    m_Day = m_Date.day;
    UpdateYear();
    UpdateMonth();
    UpdateDay();
    UpdateWeekday();
    UpdateTime();
    if (!m_IsBgIn) {
        m_Bg.Change(&SetDateTimeBg::State_In);
        m_IsBgIn = 1;
    }
    m_Title.StartIn();
    m_DateControl.SetFlags(ButtonActionControl::DISABLED);
}

// 0x0028C39C (name from the state table)
void BsMenuSetupTime::Trans_TimeIn()
{
    m_IsDate = 0;
    SetFlagVisible(m_DateLayout.FindPane("N_all_00"), false);
    SetFlagVisible(m_TimeLayout.FindPane("N_all_00"), true);
    m_TimeLayout.BindAnimation(&m_TimeInAnim, m_TimeLayout.FindGroup("G_inout_00"), false);
    m_TimeInAnim.SetFrame(0.0f);
    SetupTime();
    for (s32 i = 0; i < static_cast<s32>(BUTTON_NUM); i++) {
        m_TimePans[i] = GetPanOfPane(m_TimePanes[i]);
    }
    if (m_SetupKind != BsMenuMgr::MENU_SETUP_TIME_CLOCK) {
        m_Year = m_Date.year;
        m_Month = m_Date.month;
        m_Day = m_Date.day;
        UpdateYear();
        UpdateMonth();
        UpdateDay();
        UpdateWeekday();
    }
    UpdateTime();
    if (!m_IsBgIn) {
        m_Bg.Change(&SetDateTimeBg::State_In);
        m_IsBgIn = 1;
    }
    m_Title.StartIn();
    m_TimeControl.SetFlags(ButtonActionControl::DISABLED);
}

// 0x0028C570 (name from the state table)
void BsMenuSetupTime::State_DateOut()
{
    if (!m_DateOutAnim.IsDone() || m_Title.IsBusy()) {
        m_DateOutAnim.IncreaseFrame();
        return;
    }
    m_DateLayout.UnbindAnimation(&m_DateOutAnim, m_DateLayout.FindGroup("G_inout_00"), false);
    Apply();
    switch (m_SetupKind) {
    case BsMenuMgr::MENU_SETUP_TIME_CLOCK:
        Change(&BsMenuSetupTime::State_TimeIn);
        break;
    case BsMenuMgr::MENU_SETUP_TIME_BIRTHDAY: {
        SvPlayer* player = SvGetCurrentPlayer();
        player->birthMonth = m_Date.month;
        player->birthDay = m_Date.day;
        StopSelf();
        break;
    }
    case BsMenuMgr::MENU_SETUP_TIME_FUTURE_DATE:
        if (BsMenuMgr::s_Result == 1 && !IsInFuture()) {
            Change(&BsMenuSetupTime::State_MistakeIn);
            return;
        }
        // (also when cancelled, in the original too)
        SetFutureLetterDate(&m_Date);
        StopSelf();
        break;
    }
    ButtonActionControl::DisableHandCursor();
}

// 0x0028C6C4 (name from the state table)
void BsMenuSetupTime::State_TimeOut()
{
    if (!m_TimeOutAnim.IsDone() || m_Title.IsBusy()) {
        m_TimeOutAnim.IncreaseFrame();
        return;
    }
    m_TimeLayout.UnbindAnimation(&m_TimeOutAnim, m_TimeLayout.FindGroup("G_inout_00"), false);
    Apply();
    if (m_SetupKind == BsMenuMgr::MENU_SETUP_TIME_CLOCK) {
        if (BsMenuMgr::s_Result != 1) {
            // back to the date
            Change(&BsMenuSetupTime::State_DateIn);
        } else {
            if (stage::GetCurrent() == stage::NAME_PLAYER_SELECT) {
                Func150068(&m_Date);
            }
            time::SetCurrentDate(m_Date);
            time::SaveOffset();
            if (stage::GetCurrent() == stage::NAME_TRAIN) {
                time::UpdateBeforeFirstDayFlag();
            }
            StopSelf();
        }
    } else if (m_SetupKind == BsMenuMgr::MENU_SETUP_TIME_MEETING) {
        if (BsMenuMgr::s_Result == 1) {
            if (!IsInFuture()) {
                Change(&BsMenuSetupTime::State_MistakeIn);
                return;
            }
            BsMenuMgr::SetUnknown98D554(&m_Date);
        }
        StopSelf();
    }
    ButtonActionControl::DisableHandCursor();
}

// 0x0028C84C (name from the state table)
void BsMenuSetupTime::Trans_DateOut()
{
    m_DateLayout.BindAnimation(&m_DateOutAnim, m_DateLayout.FindGroup("G_inout_00"), false);
    m_DateOutAnim.SetFrame(0.0f);
    if (m_SetupKind != BsMenuMgr::MENU_SETUP_TIME_CLOCK) {
        m_Bg.Change(&SetDateTimeBg::State_Out);
        m_IsBgIn = 0;
    }
    m_Title.StartOut();
    m_DateControl.UnselectCurrent();
    m_DateControl.SetFlags(ButtonActionControl::DISABLED);
}

// 0x0028C8F4 (name from the state table)
void BsMenuSetupTime::Trans_TimeOut()
{
    m_TimeLayout.BindAnimation(&m_TimeOutAnim, m_TimeLayout.FindGroup("G_inout_00"), false);
    m_TimeOutAnim.SetFrame(0.0f);
    if (BsMenuMgr::s_Result == 1) {
        m_Bg.Change(&SetDateTimeBg::State_Out);
        m_IsBgIn = 0;
    }
    m_Title.StartOut();
    m_TimeControl.UnselectCurrent();
    m_TimeControl.SetFlags(ButtonActionControl::DISABLED);
}

// 0x0028C9A4 (name is ours)
void BsMenuSetupTime::InitializeDateButtons()
{
    const ButtonActionControl::Description description = {
        &m_Reader, &m_DateLayout, NULL, "clk_day_touch.bclan", "clk_day_select.bclan", "clk_day_touch_ok.bclan",
        "clk_day_select_ok.bclan", 9, NULL};
    m_DateControl.Initialize(description, NULL);
    m_DateControl.SetFlags(ButtonActionControl::ENABLE_BUTTON_SHORTCUT);
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, -60.0f), 0, 0, NULL};
    for (u32 i = 0; i < BUTTON_NUM; i++) {
        info.pane = m_DatePanes[i];
        info.group = m_DateGroups[i];
        info.index = i;
        info.input = 0;
        ButtonActionNode& node = m_DateNodes[i];
        node.Initialize(info);
        node.m_OkSoundEnabled = false;
        node.m_Se = SE_SYS_BTN_ACTIVE_S;
        node.m_SoundEnabled = true;
        node.m_SoundMode = true;
        m_DateControl.AddNode(&node, true);
    }
    m_DateControl.SetCursor(false);
    m_DateControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR |
                             ButtonActionControl::WAIT_FOR_SELECT_RELEASE;
    m_DateControl.SetFlags(ButtonActionControl::DISABLED, false);
}

// 0x0028CAF4 (name is ours)
void BsMenuSetupTime::InitializeTimeButtons()
{
    const ButtonActionControl::Description description = {
        &m_Reader, &m_TimeLayout, NULL, "clk_time_touch.bclan", "clk_time_select.bclan", "clk_time_touch_ok.bclan",
        "clk_time_select_ok.bclan", 9, NULL};
    m_TimeControl.Initialize(description, NULL);
    m_TimeControl.SetFlags(ButtonActionControl::ENABLE_BUTTON_SHORTCUT);
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, -60.0f), 0, 0, NULL};
    for (u32 i = 0; i < BUTTON_NUM; i++) {
        info.pane = m_TimePanes[i];
        info.group = m_TimeGroups[i];
        info.index = i;
        info.input = 0;
        ButtonActionNode& node = m_TimeNodes[i];
        node.Initialize(info);
        node.m_OkSoundEnabled = false;
        node.m_Se = SE_SYS_BTN_ACTIVE_S;
        node.m_SoundEnabled = true;
        node.m_SoundMode = true;
        m_TimeControl.AddNode(&node, true);
    }
    m_TimeControl.SetCursor(false);
    m_TimeControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR |
                             ButtonActionControl::WAIT_FOR_SELECT_RELEASE;
    m_TimeControl.SetFlags(ButtonActionControl::DISABLED, false);
}

// 0x0028CC44 (name from the state table)
void BsMenuSetupTime::State_CommonButtonIn()
{
    if (!m_Button.m_Control.IsBusy()) {
        if (m_IsDate == 1) {
            Change(&BsMenuSetupTime::State_DateNeutral);
        } else {
            Change(&BsMenuSetupTime::State_TimeNeutral);
        }
    }
    m_Button.Update();
}

// 0x0028CCB0 (name from the state table)
void BsMenuSetupTime::Trans_CommonButtonIn()
{
    m_Button.m_Control.StartIn();
}

// 0x0028CCBC (name from the state table)
void BsMenuSetupTime::State_CommonButtonOut()
{
    if (!m_Button.m_Control.IsBusy()) {
        if (m_IsDate == 1) {
            Change(&BsMenuSetupTime::State_DateOut);
        } else {
            Change(&BsMenuSetupTime::State_TimeOut);
        }
    }
    m_Button.Update();
}

// 0x0028CD28 (name from the state table)
void BsMenuSetupTime::Trans_CommonButtonOut()
{
    m_Button.m_Control.StartOut();
}

// 0x0028CD34 slot 0x30 (name after libgarden)
oml::framework::Result BsMenuSetupTime::Draw()
{
    SetDateTimeBg& bg = m_Bg;
    ssys::ma::lyt::LayoutMgr::Get()->Register(&bg.m_Layout, true);
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_DateLayout, true);
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_TimeLayout, true);
    m_Title.Draw();
    m_Button.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0028CD94 slot 0x0C (name after libgarden)
oml::framework::Result BsMenuSetupTime::Initialize()
{
    if (!m_Reader.ReadArc("Layout/ClockSet/clock.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    if (!m_Title.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    if (!m_Button.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_NO)->getCString(),
                                                   fonts->GetFont(font::GARDEN_NO));
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                   fonts->GetFont(font::GARDEN_MSG_16));
    m_DateLayout.SetArcResAccReader(&m_Reader);
    m_TimeLayout.SetArcResAccReader(&m_Reader);
    m_DateLayout.Build("clk_day.bclyt", NULL, DATE_CMD_CACHE_SIZE);
    m_DateInAnim.Initialize("clk_day_in.bclan", &m_Reader);
    m_DateOutAnim.Initialize("clk_day_out.bclan", &m_Reader);
    m_DateTouchAnim.Initialize("clk_day_touch.bclan", &m_Reader);
    m_TimeLayout.Build("clk_time.bclyt", NULL, TIME_CMD_CACHE_SIZE);
    m_TimeInAnim.Initialize("clk_time_in.bclan", &m_Reader);
    m_TimeOutAnim.Initialize("clk_time_out.bclan", &m_Reader);
    m_TimeTouchAnim.Initialize("clk_time_touch.bclan", &m_Reader);
    m_Bg.Initialize(&m_Reader);
    m_Button.Setup();
    m_Title.Setup();
    SetupTexts();
    {
        const char* const panes[] = {"B_yr_btnT_00", "B_mnth_btnT_00", "B_dy_btnT_00",
                                     "B_yr_btnB_00", "B_mnth_btnB_00", "B_dy_btnB_00"};
        const char* const groups[] = {"G_yr_btnT_00", "G_mnth_btnT_00", "G_dy_btnT_00",
                                      "G_yr_btnB_00", "G_mnth_btnB_00", "G_dy_btnB_00"};
        for (s32 i = 0; i < static_cast<s32>(BUTTON_NUM); i++) {
            m_DateGroups[i] = m_DateLayout.FindGroup(groups[i]);
            m_DatePanes[i] = m_DateLayout.FindPane(panes[i]);
        }
    }
    {
        const char* const panes[] = {"B_ampm_btnT_00", "B_hour_btnT_00", "B_min_btnT_00",
                                     "B_ampm_btnB_00", "B_hour_btnB_00", "B_min_btnB_00"};
        const char* const groups[] = {"G_ampm_btnT_00", "G_hour_btnT_00", "G_time_btnT_00",
                                      "G_ampm_btnB_00", "G_hour_btnB_00", "G_time_btnB_00"};
        for (s32 i = 0; i < static_cast<s32>(BUTTON_NUM); i++) {
            m_TimeGroups[i] = m_TimeLayout.FindGroup(groups[i]);
            m_TimePanes[i] = m_TimeLayout.FindPane(panes[i]);
        }
    }
    InitializeDateButtons();
    InitializeTimeButtons();
    m_SetupKind = m_Kind;
    ArrangeDateLayout();
    ArrangeTimeLayout();
    // the meeting starts with the time; the table keeps its count of 11 from there (in the original too)
    Start("BsMenuSetupTime", &s_StateInfos[m_SetupKind == BsMenuMgr::MENU_SETUP_TIME_MEETING ? 3 : 0], 11);
    return oml::framework::RESULT_SUCCESS;
}

// 0x0028D1D4 slot 0x24 (name after libgarden)
oml::framework::Result BsMenuSetupTime::Calc()
{
    Call();
    m_Bg.Call();
    m_Title.Update();
    m_DateLayout.Animate();
    m_TimeLayout.Animate();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0028D30C slot 0x18 (name after libgarden)
oml::framework::Result BsMenuSetupTime::Finalize()
{
    m_Reader.Clear();
    m_DateLayout.UnbindAllAnimation();
    m_TimeLayout.UnbindAllAnimation();
    m_Bg.m_Layout.UnbindAllAnimation();
    m_Title.Finalize();
    m_Button.Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0028D358 (name after the RTTI)
BsMenuSetupTime::BsMenuSetupTime()
    : m_Date(*time::GetCurrentDate()), m_Year(m_Date.year), m_Month(m_Date.month), m_Day(m_Date.day),
      m_Hour(m_Date.hour), m_Minute(m_Date.minute), m_Cursor(-1), m_SetupKind(0), m_IsAm(1), m_IsDate(1), m_IsBgIn(0),
      m_YearText(5), m_MonthText(5), m_DayText(5), m_WeekdayText(15), m_AmPmText(5), m_HourText(5), m_MinuteText(5),
      m_YearLabel(10), m_MonthLabel(10), m_DayLabel(10), m_HourLabel(10), m_MinuteLabel(10), m_DateSeparator0(10),
      m_DateSeparator1(10), m_TimeSeparator(10)
{
}
