#include "Sv/dSvBbsNotice.h"

#include <string.h>

#include "Sv/dSvNpcMove.h"

#include "Other/dRegion.h"
#include "event/event_Api.h"
#include <stddef.h>
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Npc/dNpcId.h"
#include "event/event_Extern.h"
#include "field/field_Extern.h"
#include "script/dCopyExcludeKanjiEngine.h"
#include "script/dMailPhrase.h"
#include "script/dPhrase.h"
#include "script/dScriptExtern.h"
#include "script/dStrMgr.h"
#include "sead/seadCheckedArray.h"
#include "sead/seadFixedSafeString.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvStrc.h"
#include "Sv/dSvTownFlags.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "weather/weather_Api.h"
#include "Other/dHelpers30.h"
#include "Other/dNoticeLoadAdapt.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvTown.h"
#include "sead/seadIDelegate1.h"
#include "Sv/dSvNpcRef.h"
#include "Other/dHelpers31.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Bs/dBsNpcMgr.h"

// The globals and the ARM helpers of the notices of the day change (the Thumb code is at the end of the file; all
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

// the Thumb part of the file
#pragma thumb

// The notices of the bulletin board and the daily stock of the campground and of the shops of Gracie and Kicks (the
// Thumb code 0x106994..0x108C40 and 0x10A0C8..0x10A1A0; all names are ours, the class names after the RTTI).

namespace {
// (inline) a notice is written from BBS_Event and posted
inline void PostEventMessage(SvBulletinBoard* board, SvBulletinBoardMessage* message, s32 label,
                                           const nn::fnd::DateTimeParameters* date,
                                           sead::IDelegate1<script::Phrase*>* callback)
{
    message->Func3020CC("BBS_Event", label, date, NULL, NULL, callback);
    board->Func302120(message);
}

// (inline) the date of a month day in the year, at 6:00
inline nn::fnd::DateTimeParameters MakeDay(s32 year, s32 month, s32 day)
{
    return event::MakeDateTime(year, month, day, 6, 0, 0, 0);
}
} // namespace

// 0x00106D0C (name is ours)
void EvBbsNotice::SetWords(script::Phrase* phrase)
{
    if (static_cast<u32>(m_Year) < 2051) {
        phrase->SetTag4_13(m_Year, 0);
    }
    if (static_cast<u32>(m_Month) < 13) {
        phrase->SetMonth(m_Month, 0);
    }
    if (static_cast<u32>(m_Day) <= 31) {
        phrase->SetDay(m_Day, 0);
    }
    if (m_Villager < 10) {
        const void* npc = event::Func300928(&GetGardenPlus()->data.npcData.villagers.npcs, m_Villager);
        if (npc != NULL) {
            script::WordFix<9> word = Func56E43C(npc);
            phrase->SetWord2B8(word, 0);
        }
    }
    if (m_Player < 4) {
        script::WordFix<9> word = Func300AF4(static_cast<u8>(m_Player));
        phrase->SetWord2B4(word, 0);
    }
}

// 0x00107688 (name is ours)
void PostEventNotices(s32 days, const nn::fnd::DateTimeParameters* today)
{
    if (days == 0) {
        return;
    }
    s32 back;
    if (days < 0) {
        back = 0;
    } else {
        back = days - 1;
        if (back > 30) {
            back = 30;
        }
    }
    const u32 region = GetRegionIndex();
    nn::fnd::DateTimeParameters start = *today;
    event::AddDays(&start, -back);
    nn::fnd::DateTimeParameters end = *today;
    event::AddDays(&end, 1);

    // the fixed days in [start, end)
    SmallBitArray<23> dateBits;
    SmallBitArrayInit(&dateBits, false);
    SmallBitArraySetAll(&dateBits, false);
    for (s32 i = 0; i < BBS_DATE_NOTICE_NUM; i++) {
        const BbsDateNotice& notice = g_BbsDateNotices[i];
        if (notice.region == REGION_INDEX_OTHER || notice.region == region) {
            const nn::fnd::DateTimeParameters date =
                event::MakeDateTime(start.year, notice.month, notice.day, today->hour, 0, 0, 0);
            if (IsDateInRange(date, start, end)) {
                SmallBitArraySet(&dateBits, i, true);
            }
        }
    }

    // the events in [start, end) plus the days before them (the first six are always checked)
    SmallBitArray<28> eventBits;
    SmallBitArrayInit(&eventBits, false);
    SmallBitArraySetAll(&eventBits, false);
    const s32 span = time::Func2FD4D8(&end, &start, true);
    for (s32 i = 6; i < BBS_EVENT_NOTICE_NUM; i++) {
        const BbsEventNotice& notice = g_BbsEventNotices[i];
        if (notice.region == REGION_INDEX_OTHER || notice.region == region) {
            if (IsEventInDays(notice.eventId, start, 0, span + notice.daysBefore, 1)) {
                if (i == 10) {
                    // Weeding Day: only with the shop of Leif built
                    const SvLeifShop* leif = &GetGardenPlus()->data.townData.shops.leif;
                    if (leif != NULL && leif->unlockStatus >= 2) {
                        eventBits.Set(i, true);
                    }
                } else {
                    eventBits.Set(i, true);
                }
            }
        }
    }
    for (s32 i = 0; i <= 5; i++) {
        eventBits.Set(i, true);
    }

    // the days of the year: Sunday before the first Sunday of August (the fireworks), Halloween notice on the Monday
    // near October 24th, the Monday after November 19th (Harvest Festival), February 29th, the birthdays
    sead::CheckedArray<SvMonthDay, 18> monthDays;
    SmallBitArray<18> dayBits;
    SmallBitArrayInit(&dayBits, false);
    SmallBitArraySetAll(&dayBits, false);
    {
        nn::fnd::DateTimeParameters date = MakeDay(today->year, 8, 1);
        if (date.dayOfWeek != 0) {
            event::AddDays(&date, 7 - date.dayOfWeek);
        }
        event::AddDays(&date, -6);
        SetSvMonthDay(&monthDays[0], &date);
        if (IsDateInRange(date, start, end)) {
            dayBits.Set(0, true);
        }
    }
    {
        nn::fnd::DateTimeParameters date = MakeDay(today->year, 10, 24);
        if (date.dayOfWeek != 1) {
            event::AddDays(&date, 1 - date.dayOfWeek);
        }
        SetSvMonthDay(&monthDays[1], &date);
        if (IsDateInRange(date, start, end)) {
            dayBits.Set(1, true);
        }
    }
    {
        nn::fnd::DateTimeParameters date = MakeDay(today->year, 11, 19);
        if (date.dayOfWeek != 1) {
            if (date.dayOfWeek < 1) {
                event::AddDays(&date, 1 - date.dayOfWeek);
            } else {
                event::AddDays(&date, 8 - date.dayOfWeek);
            }
        }
        SetSvMonthDay(&monthDays[2], &date);
        if (IsDateInRange(date, start, end)) {
            dayBits.Set(2, true);
        }
    }
    if (event::IsLeapYear(today->year)) {
        nn::fnd::DateTimeParameters date = MakeDay(today->year, 2, 29);
        SetSvMonthDay(&monthDays[3], &date);
        if (IsDateInRange(date, start, end)) {
            dayBits.Set(3, true);
        }
    }
    SvPlayerData* players = &GetGardenPlus()->data.players;
    for (s32 i = 0; i < 4; i++) {
        const SvPlayer* player = Func302030(players, static_cast<u8>(i));
        if (player != NULL && player->playerInfo.IsValid()) {
            const s32 index = i + 4;
            const s32 year = today->year;
            nn::fnd::DateTimeParameters date;
            if (player->birthDay == 29 && player->birthMonth == 2 && !event::IsLeapYear(year)) {
                date = MakeDay(year, player->birthMonth, 28);
            } else {
                date = MakeDay(year, player->birthMonth, player->birthDay);
            }
            SvMonthDay& monthDay = monthDays[index];
            monthDay.month = date.month;
            monthDay.day = date.day;
            if (IsDateInRange(date, start, end)) {
                dayBits.Set(index, true);
            }
        }
    }
    void* npcs = &GetGardenPlus()->data.npcData.villagers.npcs;
    for (s32 i = 0; i < 10; i++) {
        const SvNpc* npc = static_cast<const SvNpc*>(event::Func300928(npcs, i));
        if (npc == NULL || !npc->npc.Func302050()) {
            continue;
        }
        if (npc->Func119900() && !npc->Func11A1E0()) {
            continue;
        }
        const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.GetVillagerId());
        const s32 day = event::Func112788(entry);
        const s32 month = event::Func112FE8(entry);
        const nn::fnd::DateTimeParameters date = MakeDay(today->year, month, day);
        const s32 index = i + 8;
        SvMonthDay& monthDay = monthDays[index];
        monthDay.month = date.month;
        monthDay.day = date.day;
        if (IsDateInRange(date, start, end)) {
            dayBits.Set(index, true);
        }
    }

    SvBulletinBoard* board = &GetGardenData()->townData.bulletinBoard;
    for (; !event::IsNotBefore(start, end); event::AddDays(&start, 1)) {
        const s32 month = start.month;
        const s32 day = start.day;
        // the fixed days
        for (s32 i = 0; i < BBS_DATE_NOTICE_NUM; i++) {
            if (!SmallBitArrayGet(&dateBits, i)) {
                continue;
            }
            const BbsDateNotice& notice = g_BbsDateNotices[i];
            if (notice.month == month && notice.day == day) {
                SvBulletinBoardMessage message;
                PostEventMessage(board, &message, notice.label, &start, NULL);
            }
        }
        // the days before the events
        for (s32 i = 0; i < BBS_EVENT_NOTICE_NUM; i++) {
            if (!SmallBitArrayGet(&eventBits, i)) {
                continue;
            }
            const BbsEventNotice& notice = g_BbsEventNotices[i];
            nn::fnd::DateTimeParameters date = start;
            event::AddDays(&date, notice.daysBefore);
            if (!event::IsEventOnDate(notice.eventId, date, true)) {
                continue;
            }
            if (i == 2) {
                if (!Func7247D8(&GetGardenPlus()->data.townData.unk_0x1C7A8.fishingConvention, &date)) {
                    continue;
                }
            } else if (i == 5) {
                if (!Func723FC8(&GetGardenPlus()->data.townData.insectConvention, &date)) {
                    continue;
                }
            }
            EvBbsNotice ev;
            BindEvBbsNotice(&g_EvBbsNoticeDelegate, &ev, g_EvBbsNoticeSetWords);
            switch (i) {
            case 2: {
                // the next Fishing Tourney
                const nn::fnd::DateTimeParameters next = SvFishingConventionGetNextDay(&date);
                ev.m_Year = next.year;
                ev.m_Month = next.month;
                ev.m_Day = next.day;
                break;
            }
            case 5: {
                // the next Bug-Off
                const nn::fnd::DateTimeParameters next = SvInsectConventionGetNextDay(&date);
                ev.m_Year = next.year;
                ev.m_Month = next.month;
                ev.m_Day = next.day;
                break;
            }
            case 6:
            case 10:
            case 15:
            case 16: {
                nn::fnd::DateTimeParameters next = start;
                event::AddDays(&next, 7);
                ev.m_Month = next.month;
                ev.m_Day = next.day;
                break;
            }
            case 7: {
                nn::fnd::DateTimeParameters next = start;
                event::AddDays(&next, 6);
                ev.m_Month = next.month;
                ev.m_Day = next.day;
                break;
            }
            case 8:
            case 18: {
                nn::fnd::DateTimeParameters next = start;
                event::AddDays(&next, 1);
                ev.m_Month = next.month;
                ev.m_Day = next.day;
                break;
            }
            default:
                UnbindEvBbsNotice(&g_EvBbsNoticeDelegate);
                break;
            }
            PostEventMessage(board, &ev.m_Message, notice.label, &start, &g_EvBbsNoticeDelegate);
        }
        // the days of the year
        for (s32 i = 0; i < 18; i++) {
            if (!SmallBitArrayGet(&dayBits, i)) {
                continue;
            }
            if (!Func768A44(&monthDays[i], start.month, start.day)) {
                continue;
            }
            EvBbsNotice ev;
            UnbindEvBbsNotice(&g_EvBbsNoticeDelegate);
            s32 label;
            switch (i) {
            case 0:
                label = BBS_EVENT_SUMMER_FIREWORKS;
                break;
            case 1:
                label = BBS_EVENT_HALLOWEEN;
                break;
            case 2: {
                nn::fnd::DateTimeParameters next = start;
                label = BBS_EVENT_HARVEST_FESTIVAL;
                event::AddDays(&next, 3);
                ev.m_Day = next.day;
                BindEvBbsNotice(&g_EvBbsNoticeDelegate, &ev, g_EvBbsNoticeSetWords);
                break;
            }
            case 3:
                label = BBS_EVENT_LEAP_DAY;
                break;
            case 4:
                label = BBS_EVENT_MAYOR_BIRTHDAY + GetRandom(3);
                ev.m_Player = 0;
                BindEvBbsNotice(&g_EvBbsNoticeDelegate, &ev, g_EvBbsNoticeSetWords);
                break;
            case 5:
            case 6:
            case 7:
                label = BBS_EVENT_PLAYER_BIRTHDAY + GetRandom(3);
                ev.m_Player = i - 4;
                BindEvBbsNotice(&g_EvBbsNoticeDelegate, &ev, g_EvBbsNoticeSetWords);
                break;
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
                label = BBS_EVENT_VILLAGER_BIRTHDAY + GetRandom(3);
                ev.m_Villager = i - 8;
                BindEvBbsNotice(&g_EvBbsNoticeDelegate, &ev, g_EvBbsNoticeSetWords);
                break;
            default:
                label = -1;
                break;
            }
            PostEventMessage(board, &ev.m_Message, label, &start, &g_EvBbsNoticeDelegate);
        }
    }

    if (weather::IsMeteorShowerDay()) {
        SvBulletinBoardMessage message;
        PostEventMessage(board, &message, BBS_EVENT_METEOR_SHOWER, today, NULL);
    }
}

// 0x00107ECC (name is ours)
void PostNewMayorNotice(const nn::fnd::DateTimeParameters* today)
{
    SvTownFlags* flags = &GetGardenData()->townData.townFlags;
    if (!flags->unk_0x0_0 || flags->unk_0xB_0) {
        return;
    }
    const u32 mayor = event::Func302218(&GetGardenPlus()->data.players);
    if (mayor == 4) {
        return;
    }
    const SvPlayer* player = Func302030(&GetGardenPlus()->data.players, mayor);
    if (player == NULL || !player->playerFlags.finishedFirstDay) {
        return;
    }
    SvBulletinBoard* board = &GetGardenData()->townData.bulletinBoard;
    StrcBbsNotice notice;
    BindStrcBbsNotice(&g_StrcBbsNoticeDelegate, &notice, g_StrcBbsNoticeSetMayorWord);
    if (notice.m_Message.Func3020CC("BBS_Pworks", BBS_PWORKS_NEW_MAYOR, today, NULL, NULL,
                   &g_StrcBbsNoticeDelegate)) {
        flags->SetUnk_0xB_0(1);
        board->Func302120(&notice.m_Message);
        UnbindStrcBbsNotice(&g_StrcBbsNoticeDelegate);
    }
}

// 0x00107F80 (name is ours)
void PostTownNotices(s32 days, const nn::fnd::DateTimeParameters* today)
{
    PostNewMayorNotice(today);
    PostOrdinanceNotice(days, today);
    PostPwpFundraisingNotice(days, today);
    PostPwpCompletedNotice(days, today);
}

// 0x00107FA8 (name is ours)
void PostClubLolOpenedNotice(s32 days, const nn::fnd::DateTimeParameters* today)
{
    if (days == 0) {
        return;
    }
    if (!GetGardenPlus()->data.townData.townFlags.unk_0x3_3) {
        return;
    }
    SvBulletinBoard* board = &GetGardenData()->townData.bulletinBoard;
    StrcBbsNotice notice;
    if (notice.m_Message.Func3020CC("BBS_Pworks", BBS_PWORKS_CLUB_LOL_OPENED, today, NULL, NULL, NULL)) {
        board->Func302120(&notice.m_Message);
    }
}

// 0x00108014 (name is ours)
void PostOrdinanceNotice(s32 days, const nn::fnd::DateTimeParameters* today)
{
    if (days <= 0) {
        return;
    }
    const SvTownFlags* flags = &GetGardenData()->townData.townFlags;
    const u32 next = flags->nextOrdinance;
    bool isChanged = false;
    switch (next) {
    case SvTownFlags::ORDINANCE_EARLY_BIRD:
        isChanged = !flags->earlyBirdOrdinance;
        break;
    case SvTownFlags::ORDINANCE_NIGHT_OWL:
        isChanged = !flags->nightOwlOrdinance;
        break;
    case SvTownFlags::ORDINANCE_BELL_BOOM:
        isChanged = !flags->bellBoomOrdinance;
        break;
    case SvTownFlags::ORDINANCE_BEAUTIFUL:
        isChanged = !flags->beautifulOrdinance;
        break;
    case SvTownFlags::ORDINANCE_NONE:
        isChanged = flags->earlyBirdOrdinance || flags->nightOwlOrdinance || flags->bellBoomOrdinance ||
                    flags->beautifulOrdinance;
        break;
    }
    if (!isChanged) {
        return;
    }
    SvBulletinBoard* board = &GetGardenData()->townData.bulletinBoard;
    StrcBbsNotice notice;
    s32 label;
    switch (next) {
    case SvTownFlags::ORDINANCE_EARLY_BIRD:
        label = BBS_PWORKS_EARLY_BIRD_ORDINANCE;
        break;
    case SvTownFlags::ORDINANCE_NIGHT_OWL:
        label = BBS_PWORKS_NIGHT_OWL_ORDINANCE;
        break;
    case SvTownFlags::ORDINANCE_BELL_BOOM:
        label = BBS_PWORKS_BELL_BOOM_ORDINANCE;
        break;
    case SvTownFlags::ORDINANCE_BEAUTIFUL:
        label = BBS_PWORKS_BEAUTIFUL_ORDINANCE;
        break;
    default:
        // no ordinance any more: no notice
        return;
    }
    if (notice.m_Message.Func3020CC("BBS_Pworks", label, today, NULL, NULL, NULL)) {
        board->Func302120(&notice.m_Message);
    }
}

// 0x001080E8 (name is ours)
void PostPwpFundraisingNotice(s32 days, const nn::fnd::DateTimeParameters* today)
{
    if (days == 0) {
        return;
    }
    if (!GetGardenData()->townData.townFlags.openPublicWorkProject) {
        return;
    }
    const u32 structure = GetGardenData()->townData.nextPwpToBuild.GetStrc()->GetId();
    SvBulletinBoard* board = &GetGardenData()->townData.bulletinBoard;
    StrcBbsNotice notice;
    s32 label;
    switch (structure) {
    case STRUCTURE_POLICE_STATION_MODERN:
    case STRUCTURE_POLICE_STATION_CLASSIC:
        label = BBS_PWORKS_FUNDRAISING_POLICE_STATION;
        break;
    case STRUCTURE_CAFE:
        label = BBS_PWORKS_FUNDRAISING_CAFE;
        break;
    case STRUCTURE_RESET_CENTER:
        label = BBS_PWORKS_FUNDRAISING_RESET_CENTER;
        break;
    case STRUCTURE_TOWN_HALL_CLASSIC:
    case STRUCTURE_TOWN_HALL_ZEN:
    case STRUCTURE_TOWN_HALL_FAIRY_TALE:
    case STRUCTURE_TOWN_HALL_MODERN:
        label = BBS_PWORKS_FUNDRAISING_TOWN_HALL;
        break;
    case STRUCTURE_STATION_CLASSIC:
    case STRUCTURE_STATION_ZEN:
    case STRUCTURE_STATION_FAIRY_TALE:
    case STRUCTURE_STATION_MODERN:
        label = BBS_PWORKS_FUNDRAISING_STATION;
        break;
    case STRUCTURE_MUSEUM:
        label = BBS_PWORKS_FUNDRAISING_MUSEUM_2F;
        break;
    case STRUCTURE_EMPTY_SPACE:
        return;
    default:
        notice.m_Structure = structure;
        label = BBS_PWORKS_FUNDRAISING;
        BindStrcBbsNotice(&g_StrcBbsNoticeDelegate, &notice, g_StrcBbsNoticeSetStructureWord);
        break;
    }
    if (notice.m_Message.Func3020CC("BBS_Pworks", label, today, NULL, NULL, &g_StrcBbsNoticeDelegate)) {
        board->Func302120(&notice.m_Message);
    }
    UnbindStrcBbsNotice(&g_StrcBbsNoticeDelegate);
}

// 0x001081D4 (name is ours)
void PostPwpCompletedNotice(s32 days, const nn::fnd::DateTimeParameters* today)
{
    if (days == 0) {
        return;
    }
    SvPwpProject* project = &GetGardenData()->townData.nextPwpToBuild;
    if (!project->HasTotalCost() || !project->IsPaid()) {
        return;
    }
    const u32 structure = project->GetStrc()->GetId();
    SvBulletinBoard* board = &GetGardenData()->townData.bulletinBoard;
    StrcBbsNotice notice;
    s32 label;
    switch (structure) {
    case STRUCTURE_POLICE_STATION_MODERN:
    case STRUCTURE_POLICE_STATION_CLASSIC:
        label = BBS_PWORKS_COMPLETED_POLICE_STATION;
        break;
    case STRUCTURE_CAFE:
        label = BBS_PWORKS_COMPLETED_CAFE;
        break;
    case STRUCTURE_RESET_CENTER:
        label = BBS_PWORKS_COMPLETED_RESET_CENTER;
        break;
    case STRUCTURE_TOWN_HALL_CLASSIC:
    case STRUCTURE_TOWN_HALL_ZEN:
    case STRUCTURE_TOWN_HALL_FAIRY_TALE:
    case STRUCTURE_TOWN_HALL_MODERN:
        label = BBS_PWORKS_COMPLETED_TOWN_HALL;
        break;
    case STRUCTURE_STATION_CLASSIC:
    case STRUCTURE_STATION_ZEN:
    case STRUCTURE_STATION_FAIRY_TALE:
    case STRUCTURE_STATION_MODERN:
        label = BBS_PWORKS_COMPLETED_STATION;
        break;
    case STRUCTURE_MUSEUM:
        label = BBS_PWORKS_COMPLETED_MUSEUM_2F;
        break;
    case STRUCTURE_EMPTY_SPACE:
        return;
    default:
        notice.m_Structure = structure;
        label = BBS_PWORKS_COMPLETED;
        BindStrcBbsNotice(&g_StrcBbsNoticeDelegate, &notice, g_StrcBbsNoticeSetStructureWord);
        break;
    }
    // (unlike PostPwpFundraisingNotice the delegate is only cleared after a written notice)
    if (notice.m_Message.Func3020CC("BBS_Pworks", label, today, NULL, NULL, &g_StrcBbsNoticeDelegate)) {
        board->Func302120(&notice.m_Message);
        UnbindStrcBbsNotice(&g_StrcBbsNoticeDelegate);
    }
}

// 0x0010A0C8 (name is ours)
BbsDateNotice::BbsDateNotice(u8 month, u8 day, u8 label, u8 region)
{
    this->region = region;
    this->month = month;
    this->day = day;
    this->label = label;
}

// 0x0010A0D8 (name is ours)
BbsEventNotice::BbsEventNotice(u8 eventId, s8 daysBefore, u8 label, u8 region)
{
    this->eventId = eventId;
    this->region = region;
    this->daysBefore = daysBefore;
    this->label = label;
}

// 0x0010A0E8 (name is ours)
void StrcBbsNotice::SetStructureWord(script::Phrase* phrase)
{
    if (static_cast<u8>(m_Structure) >= STRUCTURE_EMPTY_SPACE) {
        return;
    }
    script::WordFix<38> name;
    const s32 number = GetStructureNameNumber(static_cast<u8>(m_Structure));
    if (number == -1) {
        name.Clear();
    } else {
        script::StrMgr::s_pInstance->GetStringNumbered(&name, "STR_Fobj_name", number);
    }
    script::WordFix<38> word;
    script::CopyExcludeKanjiEngine engine;
    engine.Copy(&word, &name);
    phrase->SetWord2CC(word, 0);
}

// 0x0010A170 (name is ours)
void StrcBbsNotice::SetMayorWord(script::Phrase* phrase)
{
    const u32 mayor = event::Func302218(&GetGardenPlus()->data.players);
    if (mayor != 4) {
        script::WordFix<9> word = Func300AF4(mayor);
        phrase->SetWord2B4(word, 0);
    }
}

// 0x00107534 (name is ours)
void BeginBulletinBoardPostCount()
{
    g_BulletinBoardPostCount = 0;
}

// 0x00107540 (name is ours)
void SvBulletinBoard::SortPostedMessages()
{
    s32 num;
    for (num = 0; num < MESSAGE_NUM; num++) {
        if (!(bBoardMessages[num].usedFlag & 1)) {
            break;
        }
    }
    s32 first = num - g_BulletinBoardPostCount;
    if (first < 0) {
        first = 0;
    }
    SvBulletinBoardMessage message;
    // (an insertion sort of the posted messages, which are the last ones)
    for (s32 i = first + 1; i < num; i++) {
        const SvDate& date = bBoardMessages[i].messageDate;
        if (event::CompareSvDate(&bBoardMessages[i - 1].messageDate, date.year, date.month, date.day) > 0) {
            message = bBoardMessages[i];
            bBoardMessages[i] = bBoardMessages[i - 1];
            s32 j = i - 1;
            while (j > first) {
                if (event::CompareSvDate(&bBoardMessages[j - 1].messageDate, message.messageDate.year,
                                  message.messageDate.month, message.messageDate.day) <= 0) {
                    break;
                }
                bBoardMessages[j] = bBoardMessages[j - 1];
                j--;
            }
            bBoardMessages[j] = message;
        }
    }
}

// 0x00107630 (name is ours)
void SvBulletinBoard::RemoveMessage(s32 index)
{
    if (static_cast<u32>(index) >= MESSAGE_NUM) {
        return;
    }
    SvBulletinBoardMessage* last = &bBoardMessages[index];
    for (s32 i = index + 1; i < MESSAGE_NUM; i++) {
        if (!(bBoardMessages[i].usedFlag & 1)) {
            break;
        }
        *last = bBoardMessages[i];
        last = &bBoardMessages[i];
    }
    memset(last, 0, sizeof(*last));
}

// 0x00107678 (name is ours)
void EndBulletinBoardPostCount()
{
    g_BulletinBoardPostCount = -1;
}

// 0x001083F8 (name is ours)
void SortPostedBulletinBoardMessages()
{
    if (g_BulletinBoardPostCount > 1) {
        GetGardenData()->townData.bulletinBoard.SortPostedMessages();
    }
}

// 0x0010841C (name is ours)
SvBulletinBoardMessage* SvBulletinBoard::GetMessage(s32 index)
{
    if (static_cast<u32>(index) >= MESSAGE_NUM) {
        return NULL;
    }
    return &bBoardMessages[index];
}

// 0x00108430 (name is ours)
SvBulletinBoard::SvBulletinBoard()
{
    // (only the members are built)
}

// 0x003011F4 (name is ours)
SvBulletinBoardMessage::SvBulletinBoardMessage() : playerName(), townName(), message(), messageDate(), usedFlag(0)
{
}

// (a message of the bulletin board is written: the receiver of the mail system writes it from the label of the file;
// the callback gets the phrase first to set its words; a and b are the name and the town of the writer, see
// NoticeLoadAdapt::Load)
// 0x003020CC
bool SvBulletinBoardMessage::Func3020CC(const char* file, s32 label, const nn::fnd::DateTimeParameters* date, const script::IWord* a, const script::IWord* b, sead::IDelegate1<script::Phrase*>* callback)
{
    NoticeLoadAdapt adapt;
    adapt.Begin();
    if (callback != NULL) {
        callback->invoke(adapt.GetPhrase());
    }
    adapt.Load(this, file, label, date, a, b);
    adapt.End();
    return adapt.IsDone();
}

// (the message goes into the first unused place; when all are used, the oldest one is dropped and the others move up)
// 0x00302120 (name is ours)
void SvBulletinBoard::Func302120(const SvBulletinBoardMessage* message)
{
    s32 i = 0;
    do {
        if (!(bBoardMessages[i].usedFlag & 1)) {
            break;
        }
        i++;
    } while (i < MESSAGE_NUM);
    SvBulletinBoardMessage* place;
    if (i < MESSAGE_NUM) {
        place = &bBoardMessages[i];
    } else {
        for (s32 j = 1; j < MESSAGE_NUM; j++) {
            bBoardMessages[j - 1] = bBoardMessages[j];
        }
        place = &bBoardMessages[MESSAGE_NUM - 1];
    }
    *place = *message;
    if (g_BulletinBoardPostCount >= 0) {
        g_BulletinBoardPostCount++;
    }
}

#pragma arm
