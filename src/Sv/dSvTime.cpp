#include "time/time_Extern.h"

#include <cstring>

#include "netgame/dGameFunctions.h"
#include "time/time_Api.h"
#include "Npc/dNpcId.h"
#include "Sv/dSvTown.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvPlayer.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Sv/dSvNpc.h"
#include "Other/dHelpers31.h"
#include "decomp.h"
#include "event/dEventBase.h"
#include "field/dStrcMap.h"
#include "sead/seadFileDevice.h"
#include "Sv/dSvTownFlags.h"
#include "nn/fnd/fnd_DateTime.h"

namespace {
// (inline) the time is cleared and gets the value (the game copies it with memcpy: the 64-bit value has an alignment of
// 4, see SvS64)
DECOMP_ALWAYS_INLINE void StoreTime(SvTime* time, s64 value)
{
    std::memset(static_cast<void*>(time), 0, sizeof(*time));
    std::memcpy(static_cast<void*>(time), &value, sizeof(*time));
}
} // namespace

// 0x00303EEC (name is ours)
// none (the copy of SvTime() in the shared code)
void time::SvTimeClear(SvTime* time)
{
    StoreTime(time, SvTime::NONE);
}

// 0x005CE884 (name is ours)
void time::SvTimeSet(SvTime* time, const nn::fnd::DateTimeParameters& date)
{
    StoreTime(time, ToTime(date));
}

// 0x005CE8B8 (name is ours)
void time::SvTimeAddDays(SvTime* time, s32 days)
{
    StoreTime(time, Func56D4F8(SvTimeGetValue(time), days, 0, 0, 0));
}

// 0x005CE904 (name is ours)
void time::SvTimeSetNow(SvTime* time)
{
    StoreTime(time, netgame::GetClock());
}

// 0x005CE934 (name is ours)
void time::SvTimeAdd(SvTime* time, s32 days, s32 hours, s32 minutes, s32 seconds)
{
    StoreTime(time, Func56D4F8(SvTimeGetValue(time), days, hours, minutes, seconds));
}

// 0x005CE990 (name is ours)
void time::SvTimeSetClock(SvTime* time, s8 hour, s8 minute, s8 second)
{
    nn::fnd::DateTimeParameters date = SvTimeToParameters(time);
    SetHour(&date, hour);
    SetMinute(&date, minute);
    SetSecond(&date, second);
    SetMilliSecond(&date, 0);
    StoreTime(time, ToTime(date));
}

// 0x0075A310 (name is ours)
u8 time::SvTimeGetWeekday(const SvTime* time)
{
    return SvTimeToParameters(time).dayOfWeek;
}

// 0x005CEA18 (name is ours)
SvTime::SvTime(s64 time)
{
    StoreTime(this, time);
}

namespace {
// the key added to the value before it is rotated (name is ours)
const u32 ENC_VALUE_KEY = 0x8F187432;

// (inline) the check byte of an encoded word
DECOMP_ALWAYS_INLINE u8 GetEncCheck(u32 word)
{
    return word + (word >> 24) + ((word >> 16) + (word >> 8)) + 186;
}

// (inline) SvEncValue::Get (ARMCC inlines it here)
DECOMP_ALWAYS_INLINE u32 GetEncValue(const SvEncValue* value)
{
    if (value->check != GetEncCheck(value->word)) {
        return 0;
    }
    const u64 rotated = static_cast<u64>(value->word) << (28 - value->shift);
    return static_cast<u32>(rotated) + static_cast<u32>(rotated >> 32) - (value->key + ENC_VALUE_KEY);
}
} // namespace

// (the date is today; isGameDay: the date of the game day, which begins at 6:00)
// 0x00300174
bool SvDate::IsSvDateToday(s32 isGameDay) const
{
    if (year == 0 || month == 0 || this->day == 0) {
        return false;
    }
    if (isGameDay) {
        const SvTime now(time::ToTime(*time::GetCurrentDate()));
        nn::fnd::DateTimeParameters day = time::SvTimeToParameters(&now);
        time::Func308EF0(&day);
        const SvTime gameDay(time::ToTime(day));
        const nn::fnd::DateTimeParameters today = time::SvTimeToParameters(&gameDay);
        return year == static_cast<u16>(today.year) && month == static_cast<u8>(today.month) &&
               this->day == static_cast<u8>(today.day);
    }
    const nn::fnd::DateTimeParameters* today = time::GetCurrentDate();
    return year == static_cast<u16>(today->year) && month == static_cast<u8>(today->month) &&
           this->day == static_cast<u8>(today->day);
}

// 0x003036A4 (name is ours)
void SvEncValue::Set(u32 value)
{
    key = GetRandom(0x10000);
    shift = GetRandom(26);
    const u64 rotated = static_cast<u64>(key + ENC_VALUE_KEY + value) << (shift + 4);
    word = static_cast<u32>(rotated) + static_cast<u32>(rotated >> 32);
    check = GetEncCheck(word);
}

// 0x003037DC (name is ours)
u32 SvEncValue::Get() const
{
    if (check != GetEncCheck(word)) {
        return 0;
    }
    const u64 rotated = static_cast<u64>(word) << (28 - shift);
    return static_cast<u32>(rotated) + static_cast<u32>(rotated >> 32) - (key + ENC_VALUE_KEY);
}

// (a comparison of a time with a date: Func75A408 with the time of the date)
// 0x00303850
s32 SvTime::Func303850(const nn::fnd::DateTimeParameters* date, s32 a, s32 b) const
{
    const SvTime other(time::ToTime(*date));
    return Func75A408(time::SvTimeGetValue(&other), a, b);
}

// 0x00614764
void SvEncValue::Add(u32 value, u32 max)
{
    const u32 current = GetEncValue(this);
    if (static_cast<u64>(current) + value > max) {
        Set(max);
    } else {
        Set(current + value);
    }
}

// 0x00614810
void SvEncValue::Sub(u32 value)
{
    const u32 current = GetEncValue(this);
    if (value > current) {
        Set(0);
    } else {
        Set(current - value);
    }
}

// (the comparison of Func2FD4D8 of another time with the time; with a, both are normalized by Func308EF0 first)
// 0x0075A408
DECOMP_NOINLINE s32 SvTime::Func75A408(s64 other, s32 a, s32 b) const
{
    if (a != 0) {
        SvTime timeA(time::SvTimeGetValue(this));
        SvTime timeB(other);
        nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&timeA);
        time::Func308EF0(&date);
        timeA = SvTime(time::ToTime(date));
        date = time::SvTimeToParameters(&timeB);
        time::Func308EF0(&date);
        timeB = SvTime(time::ToTime(date));
        const nn::fnd::DateTimeParameters dateA = time::SvTimeToParameters(&timeA);
        const nn::fnd::DateTimeParameters dateB = time::SvTimeToParameters(&timeB);
        return time::Func2FD4D8(&dateB, &dateA, b);
    }
    const nn::fnd::DateTimeParameters dateB = time::ToParameters(other);
    const nn::fnd::DateTimeParameters dateA = time::SvTimeToParameters(this);
    return time::Func2FD4D8(&dateB, &dateA, b);
}

// (the seconds from the time to now)
// 0x0075A580
s64 SvTime::Func75A580(u32 a) const
{
    const nn::fnd::DateTimeParameters now = time::ToParameters(time::GetNow());
    const nn::fnd::DateTimeParameters date = time::SvTimeToParameters(this);
    return time::GetDifferenceInSeconds(now, date, a);
}

// (Func751014 with the date of the time)
// 0x0075A6C8
bool SvTime::Func75A6C8(s32 a) const
{
    const nn::fnd::DateTimeParameters date = time::SvTimeToParameters(this);
    return Func751014(&date, a);
}

namespace time {
// 0x002FB354 (name is ours)
bool SvTimeIsValid(const SvTime* time)
{
    s64 value;
    std::memcpy(&value, time, sizeof(value));
    return value != SvTime::NONE;
}
} // namespace time

namespace time {
// 0x002FB3C8 (name is ours)
DECOMP_NOINLINE nn::fnd::DateTimeParameters SvTimeToParameters(const SvTime* time)
{
    s64 value;
    std::memcpy(&value, time, sizeof(value));
    nn::fnd::DateTimeParameters date = GetFirstDate();
    if (value != SvTime::NONE && value != 0) {
        date = ToParameters(value);
    }
    return date;
}
} // namespace time

// 0x00314B78 (name is ours)
void time::SvTimeNormalize(SvTime* time)
{
    nn::fnd::DateTimeParameters date = time::SvTimeToParameters(time);
    nn::fnd::DateTimeParameters copy = date;
    time::Func308EF0(&copy);
    s64 value = time::ToTime(copy);
    // (the SvTime constructor inline: cleared, then the value)
    std::memset(static_cast<void*>(time), 0, sizeof(SvTime));
    std::memcpy(static_cast<void*>(&time->value), &value, sizeof(value));
}

// (copy in the shared area) the value of the time; none or 0 give the first time
// 0x0075A680
DECOMP_NOINLINE s64 time::SvTimeGetValue(const SvTime* time)
{
    const s64 value = time->value;
    if (value == SvTime::NONE || value == 0) {
        return GetFirstTime();
    }
    return value;
}
