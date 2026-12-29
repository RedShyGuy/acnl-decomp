#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "List/dRepeatCounter.h"
#include "nn/fnd/fnd_DateTime.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dComTitle.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "Other/dSetDateTimeBg.h"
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

// The menu that sets a date and/or a time (Layout/ClockSet/clock.arc; BsMenuMgr::MENU_SETUP_TIME_*): the date layout
// clk_day (year, month, day with up/down buttons, the weekday) and the time layout clk_time (AM/PM, hour, minute), the
// background SetDateTimeBg, a title (ComTitle) and the common buttons (ComButton2Lyt). The order of the date parts and
// the 12/24-hour clock follow the region of the game. The result goes to the clock of the game (CLOCK), to the player
// (BIRTHDAY) or to the opener (MEETING, FUTURE_DATE). Class name from the RTTI, the state names from the table, all
// other names are ours.
// RTTI 15BsMenuSetupTime @ 0x008CBF88
// vtable 0x008F1538 (vptr 0x008F1540), offset_to_top 0, 25 entries
// vtable 0x008F15A4 (vptr 0x008F15AC), offset_to_top -40, 3 entries
class BsMenuSetupTime : public ::MenuBase, public ::state::Mode<BsMenuSetupTime>
{
public:
    static const u32 BUTTON_NUM = 6;
    // the buttons of the date (the time has AM/PM, hour, minute instead)
    enum Button
    {
        BUTTON_YEAR_UP = 0,
        BUTTON_MONTH_UP = 1,
        BUTTON_DAY_UP = 2,
        BUTTON_YEAR_DOWN = 3,
        BUTTON_MONTH_DOWN = 4,
        BUTTON_DAY_DOWN = 5,
    };
    // the years of the clock
    static const s32 YEAR_MIN = 2012;
    static const s32 YEAR_MAX = 2050;

    BsMenuSetupTime(); // 0x0028D358 (name after the RTTI)
    // 0x0028D6D8 (deleting dtor)
    // 0x0077769C (thunk)
    // 0x00777688 (deleting thunk)
    ~BsMenuSetupTime() // 0x0028D6E8
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x0028CD94 slot 0x0C
    oml::framework::Result Finalize(); // 0x0028D30C slot 0x18
    oml::framework::Result Calc(); // 0x0028D1D4 slot 0x24
    oml::framework::Result Draw(); // 0x0028CD34 slot 0x30

private:
    // the texts of the values (they wrap around and keep the day in the month)
    void UpdateDay(); // 0x0028A2A4
    void UpdateAmPm(); // 0x0028A34C
    void UpdateHour(); // 0x0028A458
    // a button of the time was pressed (or repeats)
    void StepTime(); // 0x0028A52C
    void UpdateYear(); // 0x0028A5C4
    // the text boxes and the fixed texts of both layouts
    void SetupTexts(); // 0x0028A690
    void UpdateMonth(); // 0x0028ABBC
    void UpdateWeekday(); // 0x0028AC7C
    // the hour, minute and AM/PM from m_Date
    void UpdateTime(); // 0x0028AE84
    void UpdateMinute(); // 0x0028AF38
    // m_Date from the values (the hour back to 0..23)
    void Apply(); // 0x0028AFD8
    // the pane moves to the parent (at its x position 0)
    void AttachPane(nw::lyt::Pane* parent, nw::lyt::Pane* pane); // 0x0028B0A0
    // the date / time of MEETING / FUTURE_DATE is in the future (other kinds: true)
    bool IsInFuture() const; // 0x0028B14C
    // the panes of the date / time in the order of the region
    void ArrangeDateLayout(); // 0x0028B21C
    void ArrangeTimeLayout(); // 0x0028B30C
    // the buttons, title and start value of the kind
    void SetupDate(); // 0x0028B464
    void SetupTime(); // 0x0028B7DC
    void InitializeDateButtons(); // 0x0028C9A4
    void InitializeTimeButtons(); // 0x0028CAF4

    // the states (names from the table)
    void State_DateIn(); // 0x0028C0C0
    void Trans_DateIn(); // 0x0028C1D0
    void State_DateNeutral(); // 0x0028B9B0
    void Trans_DateNeutral(); // 0x002F7770
    void State_DateOut(); // 0x0028C570
    void Trans_DateOut(); // 0x0028C84C
    void State_TimeIn(); // 0x0028C148
    void Trans_TimeIn(); // 0x0028C39C
    void State_TimeNeutral(); // 0x0028BDC4
    void Trans_TimeNeutral(); // 0x0028C094
    void State_TimeOut(); // 0x0028C6C4
    void Trans_TimeOut(); // 0x0028C8F4
    void State_MistakeIn(); // 0x0028B910
    void Trans_MistakeIn(); // 0x0028B93C
    void State_Mistake(); // 0x0028B0F0
    void Trans_Mistake(); // 0x0028B148
    void State_CommonButtonIn(); // 0x0028CC44
    void Trans_CommonButtonIn(); // 0x0028CCB0
    void State_CommonButtonOut(); // 0x0028CCBC
    void Trans_CommonButtonOut(); // 0x0028CD28
    void State_Idle(); // 0x0028AE7C
    void Trans_Idle(); // 0x0028AE80

    static const Info s_StateInfos[11]; // 0x00854310
    // the days of the months (February without the leap day)
    static const s8 s_DaysInMonth[12]; // 0x008542B0

public:
    ssys::ma::lyt::ArcResAccReader m_Reader;        // 0x004C Layout/ClockSet/clock.arc
    ::Layout m_DateLayout;                          // 0x0294 clk_day
    ::Layout m_TimeLayout;                          // 0x03E0 clk_time
    ssys::ma::lyt::Animation m_DateInAnim;          // 0x052C
    ssys::ma::lyt::Animation m_DateOutAnim;         // 0x0554
    ssys::ma::lyt::Animation m_DateTouchAnim;       // 0x057C
    ssys::ma::lyt::Animation m_TimeInAnim;          // 0x05A4
    ssys::ma::lyt::Animation m_TimeOutAnim;         // 0x05CC
    ssys::ma::lyt::Animation m_TimeTouchAnim;       // 0x05F4
    nn::fnd::DateTimeParameters m_Date;             // 0x061C the value of the menu
    s32 m_Year;                                     // 0x0628
    s32 m_Month;                                    // 0x062C
    s32 m_Day;                                      // 0x0630
    s8 m_Hour;                                      // 0x0634 (12-hour clock: 1..12 or 0..11)
    s8 m_Minute;                                    // 0x0635
    u8 _padding636[2];                              // 0x0636
    s32 m_Cursor;                                   // 0x0638 the selected button (Button / the time buttons)
    s32 m_SetupKind;                                // 0x063C m_Kind (BsMenuMgr::MENU_SETUP_TIME_*)
    f32 m_DatePans[BUTTON_NUM];                     // 0x0640 the pans of the button sounds
    f32 m_TimePans[BUTTON_NUM];                     // 0x0658
    u8 m_IsAm;                                      // 0x0670
    u8 m_IsDate;                                    // 0x0671 the date is shown (else the time)
    u8 m_IsBgIn;                                    // 0x0672 the background came in
    u8 _padding673;                                 // 0x0673
    script::RenderGarden m_YearText;                // 0x0674 T_yr_00
    script::RenderGarden m_MonthText;               // 0x0738 T_mnth_00
    script::RenderGarden m_DayText;                 // 0x07FC T_dy_00
    script::RenderGarden m_WeekdayText;             // 0x08C0 T_wek_00
    script::RenderGarden m_AmPmText;                // 0x0984 T_ampm_00
    script::RenderGarden m_HourText;                // 0x0A48 T_hour_00
    script::RenderGarden m_MinuteText;              // 0x0B0C T_min_00
    script::RenderGarden m_YearLabel;               // 0x0BD0 T_yr_01
    script::RenderGarden m_MonthLabel;              // 0x0C94 T_mnth_01
    script::RenderGarden m_DayLabel;                // 0x0D58 T_dy_01
    script::RenderGarden m_HourLabel;               // 0x0E1C T_hour_01
    script::RenderGarden m_MinuteLabel;             // 0x0EE0 T_min_01
    script::RenderGarden m_DateSeparator0;          // 0x0FA4 T_btwn_00 of the date
    script::RenderGarden m_DateSeparator1;          // 0x1068 T_btwn_01 of the date
    script::RenderGarden m_TimeSeparator;           // 0x112C T_btwn_00 of the time
    ButtonActionNode m_DateNodes[BUTTON_NUM];       // 0x11F0
    ButtonActionControl m_DateControl;              // 0x1730
    ButtonActionNode m_TimeNodes[BUTTON_NUM];       // 0x1814
    ButtonActionControl m_TimeControl;              // 0x1D54
    nw::lyt::Group* m_DateGroups[BUTTON_NUM];       // 0x1E38
    nw::lyt::Group* m_TimeGroups[BUTTON_NUM];       // 0x1E50
    nw::lyt::Pane* m_DatePanes[BUTTON_NUM];         // 0x1E68
    nw::lyt::Pane* m_TimePanes[BUTTON_NUM];         // 0x1E80
    RepeatCounter m_Repeat;                         // 0x1E98
    SetDateTimeBg m_Bg;                             // 0x1EA4
    ComTitle m_Title;                               // 0x2090
    ComButton2Lyt m_Button;                         // 0x29E0
};
ASSERT_OFFSET(BsMenuSetupTime, m_DateLayout, 0x294);
ASSERT_OFFSET(BsMenuSetupTime, m_DateInAnim, 0x52C);
ASSERT_OFFSET(BsMenuSetupTime, m_Date, 0x61C);
ASSERT_OFFSET(BsMenuSetupTime, m_Hour, 0x634);
ASSERT_OFFSET(BsMenuSetupTime, m_Cursor, 0x638);
ASSERT_OFFSET(BsMenuSetupTime, m_DatePans, 0x640);
ASSERT_OFFSET(BsMenuSetupTime, m_IsAm, 0x670);
ASSERT_OFFSET(BsMenuSetupTime, m_YearText, 0x674);
ASSERT_OFFSET(BsMenuSetupTime, m_TimeSeparator, 0x112C);
ASSERT_OFFSET(BsMenuSetupTime, m_DateNodes, 0x11F0);
ASSERT_OFFSET(BsMenuSetupTime, m_TimeControl, 0x1D54);
ASSERT_OFFSET(BsMenuSetupTime, m_DateGroups, 0x1E38);
ASSERT_OFFSET(BsMenuSetupTime, m_Repeat, 0x1E98);
ASSERT_OFFSET(BsMenuSetupTime, m_Bg, 0x1EA4);
ASSERT_OFFSET(BsMenuSetupTime, m_Title, 0x2090);
ASSERT_OFFSET(BsMenuSetupTime, m_Button, 0x29E0);
ASSERT_SIZE(BsMenuSetupTime, 0x38C0);
