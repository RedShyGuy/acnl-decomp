#include "script/dTalkSystem.h"
#include "script/dTalkSeq.h"
#include "time/time_Api.h"
#include "weather/weather_Api.h"

namespace script {
namespace {
// the values of the bytes of the attribute (a value of *_NUM or more: no condition)
enum HourCondition : u8
{
    HOUR_CONDITION_NONE = 0,
    HOUR_CONDITION_PART = 1,        // 1..6: a part of the day
    HOUR_CONDITION_PARTS_0_1 = 7,   // two parts of the day
    HOUR_CONDITION_PARTS_2_3 = 8,
    HOUR_CONDITION_PARTS_4_5 = 9,
    HOUR_CONDITION_HOUR = 10,       // 10..33: an hour
    HOUR_CONDITION_NUM = 34,
};
enum DayCondition : u8
{
    DAY_CONDITION_NONE = 0,         // 1..31: a day of the month
    DAY_CONDITION_LAST = 32,
    DAY_CONDITION_FIRST_THIRD = 33, // 1..10
    DAY_CONDITION_SECOND_THIRD = 34, // 11..20
    DAY_CONDITION_LAST_THIRD = 35,  // 21..31
    DAY_CONDITION_EVEN = 36,
    DAY_CONDITION_ODD = 37,
    DAY_CONDITION_NUM = 38,
};
enum MonthCondition : u8
{
    MONTH_CONDITION_NONE = 0,       // 1..12: a month
    MONTH_CONDITION_SEASON = 13,    // 13..16: a season
    MONTH_CONDITION_SNOW = 17,      // snow lies
    MONTH_CONDITION_CHERRY_BLOSSOM = 18,
    MONTH_CONDITION_CHERRY_BLOSSOM_2 = 19, // (the same)
    MONTH_CONDITION_CHERRY_BLOSSOM_3 = 20, // (the same)
    MONTH_CONDITION_LEAVES = 21,    // leaves lie
    MONTH_CONDITION_NUM = 22,
};
const u8 SEX_NUM = 3;
} // namespace

// 0x0075C454 (name is ours)
u8 TalkAttribute::GetPlayerSex() const
{
    return pData[7] < SEX_NUM ? pData[7] : 0;
}

// 0x0075C46C (name is ours)
bool TalkAttribute::IsRandom() const
{
    return pData[1] == 1;
}

// 0x0075C390 (name is ours)
bool TalkAttribute::IsHour(const TalkSystem* talk) const
{
    const u8 condition = pData[6];
    if (condition >= HOUR_CONDITION_NUM || condition == HOUR_CONDITION_NONE) {
        return true;
    }
    if (condition >= HOUR_CONDITION_HOUR) {
        return talk->m_pDate->hour == condition - HOUR_CONDITION_HOUR;
    }
    const u8 part = time::GetPartOfDay(*talk->m_pDate);
    switch (condition) {
    case HOUR_CONDITION_PARTS_0_1:
        return part == 0 || part == 1;
    case HOUR_CONDITION_PARTS_2_3:
        return part == 2 || part == 3;
    case HOUR_CONDITION_PARTS_4_5:
        return part == 4 || part == 5;
    default:
        return part == condition - HOUR_CONDITION_PART;
    }
}

// 0x0075C480 (name is ours)
bool TalkAttribute::IsDay(const TalkSystem* talk) const
{
    const u8 condition = pData[9];
    if (condition >= DAY_CONDITION_NUM || condition == DAY_CONDITION_NONE) {
        return true;
    }
    const nn::fnd::DateTimeParameters* date = talk->m_pDate;
    switch (condition) {
    case DAY_CONDITION_LAST:
        return date->day == time::GetDaysInMonth(date->year, date->month);
    case DAY_CONDITION_FIRST_THIRD:
        return date->day >= 1 && date->day <= 10;
    case DAY_CONDITION_SECOND_THIRD:
        return date->day >= 11 && date->day <= 20;
    case DAY_CONDITION_LAST_THIRD:
        return date->day >= 21 && date->day <= 31;
    case DAY_CONDITION_EVEN:
        return (date->day & 1) == 0;
    case DAY_CONDITION_ODD:
        return (date->day & 1) != 0;
    default:
        return date->day == condition;
    }
}

// 0x0075C224 (name is ours)
bool TalkAttribute::IsMonth(const TalkSystem* talk) const
{
    const u8 condition = pData[8];
    if (condition >= MONTH_CONDITION_NUM || condition == MONTH_CONDITION_NONE) {
        return true;
    }
    switch (condition) {
    case MONTH_CONDITION_SEASON:
    case MONTH_CONDITION_SEASON + 1:
    case MONTH_CONDITION_SEASON + 2:
    case MONTH_CONDITION_SEASON + 3:
        return time::GetSeason(*talk->m_pDate) == condition - MONTH_CONDITION_SEASON;
    case MONTH_CONDITION_SNOW:
        return weather::IsSnowCoverSeason();
    case MONTH_CONDITION_CHERRY_BLOSSOM:
    case MONTH_CONDITION_CHERRY_BLOSSOM_2:
    case MONTH_CONDITION_CHERRY_BLOSSOM_3:
        return weather::IsCherryBlossomSeason();
    case MONTH_CONDITION_LEAVES:
        return weather::IsLeafCoverSeason();
    default:
        return talk->m_pDate->month == condition;
    }
}

// 0x0075C574 (name is ours)
u8 TalkAttribute::GetWindow() const
{
    const u8 kind = GetSpeaker();
    return kind < SPEAKER_NUM ? TalkSeq::s_SpeakerWindows[kind] : 0;
}
} // namespace script
