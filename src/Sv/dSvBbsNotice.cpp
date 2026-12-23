#include "Sv/dSvBbsNotice.h"

#include <string.h>

#include "Sv/dSvNpcMove.h"

#include "Other/dRegion.h"
#include "event/event_Api.h"

// The globals and the ARM helpers of the notices of the day change (the Thumb code is in dSvBbsNoticeThumb.cpp; all
// names are ours).

// the methods of the delegates
// 0x0088FC08
void (EvBbsNotice::*const g_EvBbsNoticeSetWords)(script::Phrase*) = &EvBbsNotice::SetWords;
// 0x0088FC10
void (StrcBbsNotice::*const g_StrcBbsNoticeSetMayorWord)(script::Phrase*) = &StrcBbsNotice::SetMayorWord;
// 0x0088FC18
void (StrcBbsNotice::*const g_StrcBbsNoticeSetStructureWord)(script::Phrase*) = &StrcBbsNotice::SetStructureWord;
// 0x0088FC20
void (EvBbsNotice::*const g_EvBbsNoticeNone)(script::Phrase*) = NULL;
// 0x0088FC28
void (StrcBbsNotice::*const g_StrcBbsNoticeNone)(script::Phrase*) = NULL;

// the notices on fixed days (month, day, BBS_Event label, region)
// 0x00AD6470
BbsDateNotice g_BbsDateNotices[BBS_DATE_NOTICE_NUM] = {
    BbsDateNotice(1, 1, 1, REGION_INDEX_OTHER),     // Happy New Year
    BbsDateNotice(1, 15, 2, REGION_INDEX_OTHER),    // weather: snow
    BbsDateNotice(3, 15, 3, REGION_INDEX_OTHER),    // cherry blossoms
    BbsDateNotice(5, 6, 4, REGION_INDEX_OTHER),     // weather: early summer
    BbsDateNotice(7, 1, 5, REGION_INDEX_OTHER),     // weather: end of the rainy season
    BbsDateNotice(11, 12, 6, REGION_INDEX_OTHER),   // weather: snow flurries
    BbsDateNotice(12, 9, 7, REGION_INDEX_OTHER),    // snow warning
    BbsDateNotice(2, 7, 12, REGION_INDEX_OTHER),    // Valentine's Day
    BbsDateNotice(12, 20, 20, REGION_INDEX_OTHER),  // Toy Day is coming
    BbsDateNotice(12, 24, 21, REGION_INDEX_OTHER),  // Happy Toy Day
    BbsDateNotice(12, 27, 22, REGION_INDEX_OTHER),  // the year flew by
    BbsDateNotice(12, 31, 23, REGION_INDEX_OTHER),  // one day until the new year
    BbsDateNotice(2, 2, 25, REGION_INDEX_JAPAN),    // Bean Day
    BbsDateNotice(3, 2, 26, REGION_INDEX_JAPAN),    // Girl's Day
    BbsDateNotice(5, 4, 27, REGION_INDEX_JAPAN),    // Boy's Day
    BbsDateNotice(7, 6, 28, REGION_INDEX_JAPAN),    // Starcrossed Day
    BbsDateNotice(2, 1, 31, REGION_INDEX_AMERICAS), // Groundhog Day
    BbsDateNotice(3, 16, 32, REGION_INDEX_AMERICAS), // Shamrock Day
    BbsDateNotice(3, 16, 32, REGION_INDEX_EUROPE),
    BbsDateNotice(4, 21, 33, REGION_INDEX_AMERICAS), // Nature Day
    BbsDateNotice(12, 5, 37, REGION_INDEX_EUROPE),  // Naughty-or-Nice Day
    BbsDateNotice(4, 4, 39, REGION_INDEX_KOREA),    // Tree Day
    BbsDateNotice(5, 14, 40, REGION_INDEX_KOREA),   // Teacher's Day
};

// the notices before events (event, days before, BBS_Event label, region; the indices 0..5 are always checked, see
// PostEventNotices)
// 0x00AD64CC
BbsEventNotice g_BbsEventNotices[BBS_EVENT_NOTICE_NUM] = {
    BbsEventNotice(event::EVENT_ID_FISHING_TOURNEY, 5, 8, REGION_INDEX_OTHER),
    BbsEventNotice(event::EVENT_ID_FISHING_TOURNEY, 1, 9, REGION_INDEX_OTHER),
    BbsEventNotice(event::EVENT_ID_FISHING_TOURNEY, 1, 64, REGION_INDEX_OTHER),
    BbsEventNotice(event::EVENT_ID_BUG_OFF, 5, 10, REGION_INDEX_OTHER),
    BbsEventNotice(event::EVENT_ID_BUG_OFF, 1, 11, REGION_INDEX_OTHER),
    BbsEventNotice(event::EVENT_ID_BUG_OFF, 1, 65, REGION_INDEX_OTHER),
    BbsEventNotice(event::EVENT_ID_FESTIVALE, 7, 13, REGION_INDEX_OTHER),
    BbsEventNotice(event::EVENT_ID_BUNNY_DAY, 6, 14, REGION_INDEX_OTHER),
    BbsEventNotice(event::EVENT_ID_BUNNY_DAY, 1, 15, REGION_INDEX_OTHER),
    BbsEventNotice(event::EVENT_ID_FIREWORKS_SHOW, 1, 17, REGION_INDEX_OTHER),
    BbsEventNotice(event::EVENT_ID_WEEDING_DAY, 7, 24, REGION_INDEX_OTHER),
    BbsEventNotice(event::EVENT_ID_OBON, 1, 29, REGION_INDEX_JAPAN),
    BbsEventNotice(event::EVENT_ID_TSUKIMI_CHUSEOK, 1, 30, REGION_INDEX_JAPAN),
    BbsEventNotice(event::EVENT_ID_AUTUMN_MOON, 1, 34, REGION_INDEX_AMERICAS),
    BbsEventNotice(event::EVENT_ID_AUTUMN_MOON, 1, 34, REGION_INDEX_EUROPE),
    BbsEventNotice(event::EVENT_ID_LABOR_DAY, 7, 35, REGION_INDEX_AMERICAS),
    BbsEventNotice(event::EVENT_ID_EXPLORERS_DAY, 7, 36, REGION_INDEX_AMERICAS),
    BbsEventNotice(event::EVENT_ID_SEOLLAL, 0, 38, REGION_INDEX_KOREA),
    BbsEventNotice(event::EVENT_ID_TSUKIMI_CHUSEOK, 1, 41, REGION_INDEX_KOREA),
    BbsEventNotice(event::EVENT_ID_MOTHERS_DAY, 0, 42, REGION_INDEX_JAPAN),
    BbsEventNotice(event::EVENT_ID_MOTHERS_DAY, 0, 42, REGION_INDEX_AMERICAS),
    BbsEventNotice(event::EVENT_ID_MOTHERS_DAY, 0, 42, REGION_INDEX_EUROPE),
    BbsEventNotice(event::EVENT_ID_FATHERS_DAY, 0, 43, REGION_INDEX_JAPAN),
    BbsEventNotice(event::EVENT_ID_FATHERS_DAY, 0, 43, REGION_INDEX_AMERICAS),
    BbsEventNotice(event::EVENT_ID_FATHERS_DAY, 0, 43, REGION_INDEX_EUROPE),
    BbsEventNotice(event::EVENT_ID_MOTHERS_DAY, 0, 44, REGION_INDEX_KOREA), // Parents' Day
    BbsEventNotice(event::EVENT_ID_SUMMER_SOLSTICE, 1, 47, REGION_INDEX_OTHER),
    BbsEventNotice(event::EVENT_ID_WINTER_SOLSTICE, 1, 48, REGION_INDEX_OTHER),
};

// the delegates of the notices
// 0x00AD653C
sead::Delegate1<EvBbsNotice, script::Phrase*> g_EvBbsNoticeDelegate;
// 0x00AD654C
sead::Delegate1<StrcBbsNotice, script::Phrase*> g_StrcBbsNoticeDelegate;

// (the two arrays and the two delegates; ARMCC loads the empty methods of the delegates from 0x0088FC30/0x0088FC38)
// 0x00787E3C (static initializer)

// 0x003021CC (name is ours)
void BindEvBbsNotice(sead::Delegate1<EvBbsNotice, script::Phrase*>* delegate, EvBbsNotice* object,
                     void (EvBbsNotice::*method)(script::Phrase*))
{
    delegate->mObject = object;
    delegate->mMethod = method;
}

// 0x003021E0 (name is ours)
void UnbindEvBbsNotice(sead::Delegate1<EvBbsNotice, script::Phrase*>* delegate)
{
    delegate->mObject = NULL;
    delegate->mMethod = g_EvBbsNoticeNone;
}

// 0x003022BC (name is ours)
void BindStrcBbsNotice(sead::Delegate1<StrcBbsNotice, script::Phrase*>* delegate, StrcBbsNotice* object,
                       void (StrcBbsNotice::*method)(script::Phrase*))
{
    delegate->mObject = object;
    delegate->mMethod = method;
}

// 0x003022CC (name is ours)
void UnbindStrcBbsNotice(sead::Delegate1<StrcBbsNotice, script::Phrase*>* delegate)
{
    delegate->mObject = NULL;
    delegate->mMethod = g_StrcBbsNoticeNone;
}

// ---- the members of SmallBitArray that the notices use (ARM copies of each N) ----

template <s32 N>
SmallBitArray<N>* SmallBitArrayInit(SmallBitArray<N>* bits, bool isSet)
{
    std::memset(bits->bits, isSet ? 0xFF : 0, sizeof(bits->bits));
    return bits;
}

template <s32 N>
void SmallBitArraySetAll(SmallBitArray<N>* bits, bool isSet)
{
    std::memset(bits->bits, isSet ? 0xFF : 0, sizeof(bits->bits));
}

template <s32 N>
void SmallBitArraySet(SmallBitArray<N>* bits, s32 index, bool isSet)
{
    u8* byte = &bits->bits[index / 8];
    const u32 mask = 1u << (index & 7);
    if (isSet) {
        if (static_cast<u32>(index) < static_cast<u32>(N)) {
            *byte |= mask;
        }
    } else {
        if (static_cast<u32>(index) < static_cast<u32>(N)) {
            *byte &= ~mask;
        }
    }
}

template <s32 N>
bool SmallBitArrayGet(const SmallBitArray<N>* bits, s32 index)
{
    if (static_cast<u32>(index) >= static_cast<u32>(N)) {
        return false;
    }
    return (bits->bits[index / 8] >> (index & 7)) & 1;
}

// 0x00814FB0 (name is ours)
template SmallBitArray<23>* SmallBitArrayInit<23>(SmallBitArray<23>* bits, bool isSet);
// 0x00814FF8 (name is ours)
template SmallBitArray<28>* SmallBitArrayInit<28>(SmallBitArray<28>* bits, bool isSet);
// 0x00814F08 (name is ours)
template SmallBitArray<18>* SmallBitArrayInit<18>(SmallBitArray<18>* bits, bool isSet);
// 0x00814F38 (name is ours)
template void SmallBitArraySetAll<23>(SmallBitArray<23>* bits, bool isSet);
// 0x00814FE0 (name is ours)
template void SmallBitArraySetAll<28>(SmallBitArray<28>* bits, bool isSet);
// 0x00814EE8 (name is ours)
template void SmallBitArraySetAll<18>(SmallBitArray<18>* bits, bool isSet);
// 0x00814F58 (name is ours)
template void SmallBitArraySet<23>(SmallBitArray<23>* bits, s32 index, bool isSet);
// 0x0082A630 (name is ours)
template bool SmallBitArrayGet<23>(const SmallBitArray<23>* bits, s32 index);
// 0x0082A658 (name is ours)
template bool SmallBitArrayGet<28>(const SmallBitArray<28>* bits, s32 index);
// 0x0082A608 (name is ours)
template bool SmallBitArrayGet<18>(const SmallBitArray<18>* bits, s32 index);

// (the same template copy as SmallBitArrayInit<N> for a five-byte array, N = 33..40; Func30E90C fills 33 bits into the
// first five bytes of its Bits64, so it stays a function on bytes until Bits64 is merged with SmallBitArray<33>)
// 0x0081501C (name is ours)
u8* Func81501C(u8* bits, bool on)
{
    std::memset(bits, on ? 0xFF : 0, 5);
    return bits;
}
