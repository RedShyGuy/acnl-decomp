#pragma once

// Basic value types of the save data (dates, encrypted values, time).
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include "decomp.h"

// The 64-bit values of the save data have an alignment of 4 in the original (ARMCC reads them with ldm/stm, the time
// constructor copies with __ARM_common_memcpy4_8, and they lie at offsets that are only multiples of 4), so the save
// structures need no packing for them (names are ours).
typedef s64 SvS64 __attribute__((aligned(4)));
typedef u64 SvU64 __attribute__((aligned(4)));

// Values that the game stores obfuscated (bells, medals, ...): see SvEncValue tools.
struct SvEncValue {
    // (game code, not decompiled yet; names are ours) the value 0 / a value is stored obfuscated
    SvEncValue() { Set(0); } // 0x00614898
    // (inline; name is ours) a value is stored
    explicit SvEncValue(u32 value) { Set(value); }
    void Set(u32 value); // 0x003036A4
    // (game code, not decompiled yet) the value goes up, at most to max
    void Add(u32 value, u32 max); // 0x00614764
    // (game code, not decompiled yet; names are ours) the value / the value goes down
    u32 Get() const; // 0x003037DC
    void Sub(u32 value); // 0x00614810

    // (names are ours) the obfuscated word, the random key added before the rotation, the random rotation 0..25
    // and the check byte of the word
    /* 0x0000 */ u32 word;
    /* 0x0004 */ u16 key;
    /* 0x0006 */ u8 shift;
    /* 0x0007 */ u8 check;
};
ASSERT_SIZE(SvEncValue, 0x8);

// A time in the save data: nanoseconds since 2000-01-01 00:00:00 (not since 1970); 0x7FFFFFFFFFFFFFFF is no time.
// The constructor clears it and copies the value in. The clock itself calculates with s64.
struct SvTime {
    static const s64 NONE = 0x7FFFFFFFFFFFFFFFll;

    SvTime(s64 time = NONE); // 0x005CEA18 (name is ours)
    // (ARMCC's out-of-line copy of the implicit assignment, called from the Thumb code; its tail call of
    // __ARM_common_memcpy4_8 became a nop that falls into it)
    // (implicit) SvTime& operator=(const SvTime& other); // 0x00307F1C

    // the days between a time and a date (the last two arguments are always 1)
    s32 Func303850(const nn::fnd::DateTimeParameters* date, s32 a, s32 b) const; // 0x00303850
    // (name after the address) Func303850 with the arguments 1 and 0
    s32 Func303844(const nn::fnd::DateTimeParameters* date) const; // 0x00303844
    // (game code, not decompiled yet; name after the address) a comparison of the time with another time (a, b: two values;
    // the result -1/0/1 like Func303850)
    s32 Func75A408(s64 other, s32 a, s32 b) const; // 0x0075A408
    // (name after the address; in dDayHelpers2.cpp) the seconds from a time to now (the second argument is the wrap flag of
    // time::GetDifferenceInSeconds, 1 at the only caller)
    s64 Func75A580(u32 a) const; // 0x0075A580
    bool Func75A6C8(s32 a) const; // 0x0075A6C8

    /* 0x0000 */ SvS64 value;
};
ASSERT_SIZE(SvTime, 0x8);

struct SvDate {
    // (names are ours) cleared / cleared and set (SetSvDate)
    // 0x00300734 (copy)
    SvDate() : year(0), month(0), day(0) {} // 0x003020B8
    SvDate(u16 year, u8 month, u8 day); // 0x005CBA08
    // (inline) the day of a time
    explicit SvDate(const nn::fnd::DateTimeParameters* from) : year(0), month(0), day(0) { Set(from); }
    // (name is ours) the date is set (like SetSvDate 0x005CB9F8, with another order of the stores)
    void Set(u16 year, u8 month, u8 day); // 0x0020DE04
    // (name is ours) the date is the day of a time
    void Set(const nn::fnd::DateTimeParameters* from); // 0x0030F6DC
    // (inline; name is ours) no date
    void Clear()
    {
        year = 0;
        month = 0;
        day = 0;
    }
    // (name is ours) the date is set (year, month and day not 0)
    bool IsValid() const; // 0x00300148

    // (a date of a record and a value; meaning unknown)
    bool IsSvDateToday(s32 value) const; // 0x00300174

    /* 0x0000 */ u16 year;
    /* 0x0002 */ u8 month;
    /* 0x0003 */ u8 day;
};
ASSERT_SIZE(SvDate, 0x4);

// a month and a day (name is ours; the constructor takes them from time::GetFirstDate). Only user: a local array of 18
// of them in the game function 0x104B54 (Thumb; filled with dates through 0x301B70, read with a bounds check 0x301B64);
// not the birthday of the player (SvPlayer::birthMonth/birthDay are two single bytes)
struct SvMonthDay {
    SvMonthDay(); // 0x006BA2A8

    /* 0x0000 */ u8 month;
    /* 0x0001 */ s8 day;
};
ASSERT_SIZE(SvMonthDay, 0x2);

struct SvDateTime {
    /* 0x0000 */ u16 year;
    /* 0x0002 */ u16 unk_0x2; // Maybe padding
    /* 0x0004 */ u8 month;
    /* 0x0005 */ u8 day;
    /* 0x0006 */ u8 unk_0x6; // some sort of flag probably
    /* 0x0007 */ u8 hour;
    /* 0x0008 */ u8 minute;
    /* 0x0009 */ u8 second;
    /* 0x000A */ u16 millisecond;
};
ASSERT_SIZE(SvDateTime, 0xC);

