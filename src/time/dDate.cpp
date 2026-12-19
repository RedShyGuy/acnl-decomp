// Date helpers of the game (nn::fnd::DateTimeParameters, SvDate, SvTime; names are ours).

#include "Ac/dAcFtr.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Other/dHelpers30.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerActivity.h"
#include "Sv/dSvTown.h"
#include "event/event_Extern.h"
#include "field/dFieldBuilderUtil.h"
#include "nn/fnd/fnd_DateTime.h"
#include "nn/fnd/fnd_TimeSpan.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

namespace time {
// 0x0020DEC0
void ClearTimeFlag(s64* time)
{
    // the flag is bit 0 of the byte behind the time (the first byte of SvTownData::unk_0xED84)
    *reinterpret_cast<u8*>(time + 1) &= ~1;
}
} // namespace time

// 0x002FB6DC (name is ours)
bool Func2FB6DC(nn::fnd::DateTimeParameters date, nn::fnd::DateTimeParameters other)
{
    return time::ToTime(date) >= time::ToTime(other);
}

namespace event {
// 0x002FD3E4 (name is ours)
bool IsNotBefore(nn::fnd::DateTimeParameters a, nn::fnd::DateTimeParameters b)
{
    if (a.year != b.year) {
        return a.year >= b.year;
    }
    if (a.month != b.month) {
        return a.month >= b.month;
    }
    return a.day >= b.day;
}
} // namespace event

namespace time {
// 0x002FD4D8 (name is ours)
DECOMP_NOINLINE s32 Func2FD4D8(const nn::fnd::DateTimeParameters* a, const nn::fnd::DateTimeParameters* b, bool flag)
{
    nn::fnd::DateTime dateTimeA = nn::fnd::DateTime::FromParameters(*a);
    nn::fnd::DateTime dateTimeB = nn::fnd::DateTime::FromParameters(*b);
    if (flag && (s_State.flags & FLAG_BEFORE_FIRST_DAY) != 0 && dateTimeA < dateTimeB) {
        dateTimeA += nn::fnd::TimeSpan::FromNanoSeconds(s_State.yearsSpan);
    }
    // the days (the nanoseconds divided by 86400 * 10^9)
    return (dateTimeA - dateTimeB).DivideNanoSeconds(0x683FFF6F48F948E3LL, 45);
}
} // namespace time

namespace event {
// 0x002FD5E8 (name is ours)
nn::fnd::DateTimeParameters MakeDateTime(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second,
                                         s32 milliSecond)
{
    return nn::fnd::DateTime(year, month, day, hour, minute, second, milliSecond).GetParameters();
}
} // namespace event

namespace time {
// (the date of the game day while FLAG_BIT3 is set, otherwise the saved time as GetSavedTime)
// 0x003004A8
void Func3004A8(nn::fnd::DateTimeParameters* date)
{
    if (s_State.flags & FLAG_BIT3) {
        nn::fnd::DateTimeParameters day = s_CurrentDate;
        Func308EF0(&day);
        *date = day;
        return;
    }
    if (g_SvIsSaveMemoryValid && GetGardenPlus()->data.townData.townData1.IsValid() &&
        SvTimeIsValid(&GetGardenPlus()->data.townData.dayInfo.savedTime)) {
        SvTimeClear(&s_State.savedTime);
        *date = SvTimeToParameters(&GetGardenPlus()->data.townData.dayInfo.savedTime);
        return;
    }
    if (!SvTimeIsValid(&s_State.savedTime)) {
        SvTimeSet(&s_State.savedTime, s_CurrentDate);
        SvTimeNormalize(&s_State.savedTime);
    }
    *date = SvTimeToParameters(&s_State.savedTime);
}
} // namespace time

namespace event {
// 0x003012E8 (name is ours)
void AddDays(nn::fnd::DateTimeParameters* date, s32 days)
{
    if (days == 0) {
        return;
    }
    nn::fnd::DateTime dateTime = nn::fnd::DateTime::FromParameters(*date);
    dateTime += nn::fnd::TimeSpan::FromNanoSeconds(days * 86400000000000LL);
    *date = dateTime.GetParameters();
    time::WrapYear(date);
}
} // namespace event

// 0x00301394 (name is ours)
bool IsDateInRange(nn::fnd::DateTimeParameters date, nn::fnd::DateTimeParameters begin,
                   nn::fnd::DateTimeParameters end)
{
    const s64 time = time::ToTime(date);
    const s64 beginTime = time::ToTime(begin);
    const s64 endTime = time::ToTime(end);
    if (beginTime < endTime) {
        if (time < beginTime) {
            return false;
        }
        if (time < endTime) {
            return true;
        }
        return false;
    }
    if (time < endTime) {
        return true;
    }
    if (time < beginTime) {
        return false;
    }
    return true;
}

// 0x00301B70 (name is ours)
void SetSvMonthDay(SvMonthDay* out, const nn::fnd::DateTimeParameters* date)
{
    out->month = date->month;
    out->day = date->day;
}

namespace event {
// 0x00301FEC (name is ours)
bool IsLeapYear(s32 year)
{
    if (year % 4 != 0) {
        return false;
    }
    if (year % 100 == 0 && year % 400 != 0) {
        return false;
    }
    return true;
}
} // namespace event

namespace time {
// (the start of the game day of the date: six hours back, then 6:00:00.000; the original embeds the helpers)
// 0x00308EF0
DECOMP_NOINLINE void Func308EF0(nn::fnd::DateTimeParameters* date)
{
    AddHours(date, -6);
    SetHour(date, 6);
    SetMinute(date, 0);
    SetSecond(date, 0);
    SetMilliSecond(date, 0);
}
} // namespace time

namespace time {
// 0x0030A5AC
void Func30A5AC(nn::fnd::DateTimeParameters* date, s32 days, s32 hours, s32 minutes, s32 seconds)
{
    nn::fnd::DateTime dateTime = nn::fnd::DateTime::FromParameters(*date);
    if (days != 0) {
        dateTime += nn::fnd::TimeSpan::FromNanoSeconds(days * 86400000000000LL);
    }
    if (hours != 0) {
        dateTime += nn::fnd::TimeSpan::FromNanoSeconds(hours * 3600000000000LL);
    }
    if (minutes != 0) {
        dateTime += nn::fnd::TimeSpan::FromNanoSeconds(minutes * 60000000000LL);
    }
    if (seconds != 0) {
        dateTime += nn::fnd::TimeSpan::FromNanoSeconds(seconds * 1000000000LL);
    }
    *date = dateTime.GetParameters();
    WrapYear(date);
}
} // namespace time

// 0x00312848 (name is ours)
void Func312848(nn::fnd::DateTimeParameters* date, s32 days, s32 hours, s32 minutes, s32 seconds)
{
    time::Func30A5AC(date, days, hours, minutes, seconds);
}

// 0x0031285C (name is ours)
SvTime Func31285C(const nn::fnd::DateTimeParameters* date)
{
    SvTime time;
    time::SvTimeSet(&time, *date);
    return time;
}

// (Func2FD4D8 of today and the date is 0; with value, both go through Func308EF0 first)
// 0x00751014
bool Func751014(const nn::fnd::DateTimeParameters* date, u32 value)
{
    if (value != 0) {
        nn::fnd::DateTimeParameters today = time::s_CurrentDate;
        nn::fnd::DateTimeParameters other = *date;
        time::Func308EF0(&today);
        time::Func308EF0(&other);
        return time::Func2FD4D8(&today, &other, true) == 0;
    }
    return time::Func2FD4D8(&time::s_CurrentDate, date, true) == 0;
}

namespace event {
// 0x003002B0 (name is ours)
void GetTodaySvDate(SvDate* date, bool isGameDay)
{
    nn::fnd::DateTimeParameters today = *time::GetCurrentDate();
    if (isGameDay) {
        Func312848(&today, 0, -6, 0, 0);
    }
    date->year = today.year;
    date->month = today.month;
    date->day = today.day;
}
} // namespace event

namespace event {
// 0x00301234 (name is ours)
DECOMP_NOINLINE s32 CompareSvDate(const SvDate* date, u16 year, u8 month, u8 day)
{
    if (date->year > year) {
        return 1;
    }
    if (date->year != year) {
        return -1;
    }
    const u16 monthDay = static_cast<u16>(date->month << 8 | date->day);
    const u16 other = static_cast<u16>(month << 8 | day);
    if (monthDay == other) {
        return 0;
    }
    if (monthDay < other) {
        return -1;
    }
    return 1;
}
} // namespace event

namespace event {
// 0x0030A478
nn::fnd::DateTimeParameters Func30A478(const SvDate* date)
{
    return time::MakeDate(date->year, date->month, date->day, 0, 0, 0);
}
} // namespace event

// 0x003140E4 (name is ours)
void time::Func3140E4(nn::fnd::DateTimeParameters* date)
{
    time::Func30A5AC(date, -date->dayOfWeek, 0, 0, 0);
}
