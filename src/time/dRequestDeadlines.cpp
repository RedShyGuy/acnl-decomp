#include "time/dRequestDeadlines.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "time/time_Api.h"

namespace {
// the game day begins at 6:00
const s32 GAME_DAY_START_HOUR = 6;
// from this minute on the next full hour is too near
const s32 NEXT_HOUR_MIN_MINUTE = 50;
} // namespace

// 0x00181390 (name is ours)
nn::fnd::DateTimeParameters time::GetNextFullHourDeadline(const nn::fnd::DateTimeParameters& base)
{
    if (base.minute >= NEXT_HOUR_MIN_MINUTE) {
        return MakeDate(base.year, base.month, base.day, base.hour + 2, 0, 0);
    }
    return MakeDate(base.year, base.month, base.day, base.hour + 1, 0, 0);
}

// 0x0018244C (name is ours)
nn::fnd::DateTimeParameters time::GetNextNoonOrEveningDeadline(const nn::fnd::DateTimeParameters& base)
{
    if (base.hour < 10) {
        return MakeDate(base.year, base.month, base.day, 12, 0, 0);
    }
    if (base.hour < 16) {
        return MakeDate(base.year, base.month, base.day, 18, 0, 0);
    }
    return MakeDate(base.year, base.month, base.day + 1, 0, 0, 0);
}

// 0x00181110 (name is ours)
nn::fnd::DateTimeParameters time::GetNextMidnightDeadline(const nn::fnd::DateTimeParameters& base)
{
    return MakeDate(base.year, base.month, base.day + 1, 0, 0, 0);
}

// 0x00183DA8 (name is ours)
nn::fnd::DateTimeParameters time::GetNextGameDayDeadline(const nn::fnd::DateTimeParameters& base)
{
    nn::fnd::DateTimeParameters date = base;
    Func312848(&date, 1, -GAME_DAY_START_HOUR, 0, 0);
    SetHour(&date, GAME_DAY_START_HOUR);
    SetMinute(&date, 0);
    SetSecond(&date, 0);
    SetMilliSecond(&date, 0);
    return date;
}

// 0x00181B58 (name is ours)
nn::fnd::DateTimeParameters time::GetSecondMidnightDeadline(const nn::fnd::DateTimeParameters& base)
{
    return MakeDate(base.year, base.month, base.day + 2, 0, 0, 0);
}

// 0x001830A0 (name is ours)
nn::fnd::DateTimeParameters time::GetThirdGameDayDeadline(const nn::fnd::DateTimeParameters& base)
{
    nn::fnd::DateTimeParameters date = base;
    Func312848(&date, 0, -GAME_DAY_START_HOUR, 0, 0);
    SetHour(&date, GAME_DAY_START_HOUR);
    SetMinute(&date, 0);
    SetSecond(&date, 0);
    SetMilliSecond(&date, 0);
    Func312848(&date, 3, 0, 0, 0);
    return date;
}

// 0x00181AFC (name is ours)
nn::fnd::DateTimeParameters time::GetHalfDayDeadline(const nn::fnd::DateTimeParameters& base)
{
    return MakeDate(base.year, base.month, base.day, base.hour + 12, base.minute, 0);
}

// 0x00180CA0 (name is ours)
nn::fnd::DateTimeParameters time::GetWeekDeadline(const nn::fnd::DateTimeParameters& base)
{
    return MakeDate(base.year, base.month, base.day + 7, base.hour, base.minute, 0);
}

// 0x0089039C
extern const time::RequestDeadlineFunc time::s_RequestDeadlineFuncs[time::REQUEST_DEADLINE_KIND_NUM] = {
    &time::GetNextFullHourDeadline,   &time::GetNextNoonOrEveningDeadline, &time::GetNextMidnightDeadline,
    &time::GetNextGameDayDeadline,    &time::GetSecondMidnightDeadline,    &time::GetThirdGameDayDeadline,
    &time::GetHalfDayDeadline,        NULL,                                &time::GetWeekDeadline,
};
