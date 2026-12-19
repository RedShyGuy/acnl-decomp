#include "Sv/dSvBbsNotice.h"

#include <cstddef>
#include <cstring>

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Npc/dNpcId.h"
#include "Other/dRegion.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "field/field_Extern.h"
#include "script/dCopyExcludeKanjiEngine.h"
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

// The notices of the bulletin board and the daily stock of the campground and of the shops of Gracie and Kicks (the
// Thumb code 0x106994..0x108C40 and 0x10A0C8..0x10A1A0; all names are ours, the class names after the RTTI).

extern const s32 g_CampgroundWeights[3][8];

namespace {
// (inline) an index 0..7 picked with the weights (7 when the random value lies beyond them)
DECOMP_ALWAYS_INLINE void PickWeighted(u8* out, const s32* weights)
{
    s32 sum = 0;
    for (s32 i = 0; i < 8; i++) {
        sum += weights[i];
    }
    const s32 value = GetRandom(sum);
    s32 limit = 0;
    *out = 7;
    for (u8 i = 0; i < 8; i++) {
        limit += weights[i];
        if (value < limit) {
            *out = i;
            break;
        }
    }
}

// (inline) a notice is written from BBS_Event and posted
DECOMP_ALWAYS_INLINE void PostEventMessage(SvBulletinBoard* board, SvBulletinBoardMessage* message, s32 label,
                                           const nn::fnd::DateTimeParameters* date,
                                           sead::IDelegate1<script::Phrase*>* callback)
{
    Func3020CC(message, "BBS_Event", label, date, NULL, NULL, callback);
    board->Func302120(message);
}

// (inline) the two items are swapped when the first one has the smaller furniture shape
DECOMP_ALWAYS_INLINE void SortByShape(SvFgName* a, SvFgName* b)
{
    if (!a->IsEmpty() && !b->IsEmpty() && GetFtrShape(a) < GetFtrShape(b)) {
        SvFgName tmp(*a);
        *a = *b;
        *b = tmp;
    }
}

// (inline) the date of a month day in the year, at 6:00
DECOMP_ALWAYS_INLINE nn::fnd::DateTimeParameters MakeDay(s32 year, s32 month, s32 day)
{
    return event::MakeDateTime(year, month, day, 6, 0, 0, 0);
}
} // namespace

// 0x00106994 (name is ours)
void UpdateCampgroundDay(SvCampground* campground)
{
    SvDate* date = &campground->date;
    if (date->IsValid() && IsSvDateToday(date, 1)) {
        return;
    }
    event::GetTodaySvDate(date, true);
    for (s32 i = 0; i < 2; i++) {
        campground->shopItems[i] = SvFgName::s_Empty;
        campground->isShopItemSold[i] = 0;
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_CAMPGROUND, false);
        Func30031C(campground->shopItems, 2, &set);
    }

    stage::SetOffset(0, 1);
    campground->campingCars[1] = campground->campingCars[0] = 0xFFFF;
    nn::fnd::DateTimeParameters today;
    time::Func3004A8(&today);
    const char* name = Func75EB24(&GetGardenPlus()->data.townData.unk_0x1AE50, today);
    for (u32 id = NPC_ID_OTHER_FIRST; id < NPC_ID_NOT_FOUND; id++) {
        u32 npcId;
        Func1B6328(&npcId, id);
        sead::FixedSafeString<7> model(sead::SafeStringBase<char>(Func70CBE8(&npcId)));
        model.trim(3);
        if (model.isEqual(sead::SafeStringBase<char>(name))) {
            campground->campingCars[0] = id;
            break;
        }
    }
    Func4DE31C(1);

    PickWeighted(&campground->unk_0x14[0], g_CampgroundWeights[0]);
    PickWeighted(&campground->unk_0x14[1], g_CampgroundWeights[1]);
    PickWeighted(&campground->unk_0x14[2], g_CampgroundWeights[2]);
}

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
        const void* npc = event::Func300928(&GetGardenPlus()->data.npcData.npcs, m_Villager);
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
    void* npcs = &GetGardenPlus()->data.npcData.npcs;
    for (s32 i = 0; i < 10; i++) {
        const SvNpc* npc = static_cast<const SvNpc*>(event::Func300928(npcs, i));
        if (npc == NULL || !Func302050(&npc->npc)) {
            continue;
        }
        if (Func119900(npc) && !Func11A1E0(npc)) {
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
    if (Func3020CC(&notice.m_Message, "BBS_Pworks", BBS_PWORKS_NEW_MAYOR, today, NULL, NULL,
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
    if (Func3020CC(&notice.m_Message, "BBS_Pworks", BBS_PWORKS_CLUB_LOL_OPENED, today, NULL, NULL, NULL)) {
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
    if (Func3020CC(&notice.m_Message, "BBS_Pworks", label, today, NULL, NULL, NULL)) {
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
    if (Func3020CC(&notice.m_Message, "BBS_Pworks", label, today, NULL, NULL, &g_StrcBbsNoticeDelegate)) {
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
    if (!Func70BFDC(project) || !project->IsPaid()) {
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
    if (Func3020CC(&notice.m_Message, "BBS_Pworks", label, today, NULL, NULL, &g_StrcBbsNoticeDelegate)) {
        board->Func302120(&notice.m_Message);
        UnbindStrcBbsNotice(&g_StrcBbsNoticeDelegate);
    }
}

// 0x00108450 (name is ours)
void UpdateGracieStock(SvGracieShop* gracie, u32 isForced)
{
    if (GetGardenPlus()->data.townData.shops.shopZakka.nooklingState < 4) {
        return;
    }
    if (isForced) {
        gracie->unlockStatus = 1;
    }
    if (Func711270()) {
        if (gracie->unlockStatus) {
            gracie->unk_0x1 = 1;
        }
    } else {
        gracie->unlockStatus = 1;
        gracie->unk_0x1 = 0;
    }

    // the group of the season (item::GROUP_GRACIE_SPRING..WINTER; the group + 5 is its extra furniture item)
    u32 season = 0;
    nn::fnd::DateTimeParameters today;
    time::Func3004A8(&today);
    switch (today.month) {
    case 3:
    case 4:
    case 5:
        season = item::GROUP_GRACIE_SPRING;
        break;
    case 6:
    case 7:
    case 8:
        season = item::GROUP_GRACIE_SUMMER;
        break;
    case 9:
    case 10:
    case 11:
        season = item::GROUP_GRACIE_AUTUMN;
        break;
    case 1:
    case 2:
    case 12:
        season = item::GROUP_GRACIE_WINTER;
        break;
    }

    for (s32 i = 0; i < 18; i++) {
        gracie->items[i] = SvFgName::s_Empty;
        gracie->isItemSold[i] = 0;
    }
    if (Func302940(gracie)) {
        // with the bargain room
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_FTR, season, false);
            Func30031C(&gracie->items[0], 2, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_FTR, static_cast<u8>(season + 5), false);
            Func30031C(&gracie->items[2], 1, &set);
        }
        {
            SvFgNameSet set;
            Func302978(&set, item::KIND_DUMMY_WALL);
            Func302978(&set, item::KIND_CARPET);
            Func302A90(&set, season);
            Func30031C(&gracie->items[3], 1, &set);
        }
        FillGracieShopItems(gracie, 4, 2, item::KIND_ACCE, season);
        FillGracieShopItems(gracie, 6, 2, item::KIND_SHOES, season);
        {
            SvFgNameSet set;
            Func302978(&set, item::KIND_TOPS);
            Func302978(&set, item::KIND_ONE_PIECE_OUTFIT);
            Func302A90(&set, season);
            Func30031C(&gracie->items[8], 2, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_BOTTOMS, season, false);
            Func30031C(&gracie->items[10], 1, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_CARD_SERIES, false);
            Func30031C(&gracie->items[11], 2, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_CARD_WALL_CLOCK, false);
            Func30031C(&gracie->items[13], 1, &set);
        }
        {
            SvFgNameSet set;
            Func302978(&set, item::KIND_DUMMY_WALL);
            Func302978(&set, item::KIND_CARPET);
            Func302978(&set, item::KIND_UMBRELLA);
            Func302A90(&set, item::GROUP_CARD_SERIES);
            Func30031C(&gracie->items[14], 1, &set);
        }
        {
            SvFgNameSet set;
            Func302978(&set, item::KIND_TOPS);
            Func302978(&set, item::KIND_ONE_PIECE_OUTFIT);
            Func302A90(&set, item::GROUP_CARD_SERIES);
            Func30031C(&gracie->items[15], 2, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_BOTTOMS, item::GROUP_CARD_SERIES, false);
            Func30031C(&gracie->items[17], 1, &set);
        }
        // the bargains: during the sale the first 11 items are marked by the discount, with time::IsFlagBit2 all
        if (time::IsFlagBit2()) {
            std::memset(gracie->isItemSold, 1, 11);
        } else {
            for (s32 i = 0; i < 11; i++) {
                if (static_cast<s32>(GetRandom(100)) < static_cast<s32>(Func7111F8())) {
                    gracie->isItemSold[i] = 1;
                }
            }
        }
    } else {
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_FTR, season, false);
            Func30031C(&gracie->items[0], 4, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_FTR, static_cast<u8>(season + 5), false);
            Func30031C(&gracie->items[4], 1, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_WALL, season, false);
            Func30031C(&gracie->items[5], 1, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_CARPET, season, false);
            Func30031C(&gracie->items[6], 1, &set);
        }
        FillGracieShopItems(gracie, 7, 2, item::KIND_ACCE, season);
        FillGracieShopItems(gracie, 9, 2, item::KIND_SHOES, season);
        FillGracieShopItems(gracie, 11, 4, item::KIND_TOPS, season);
        FillGracieShopItems(gracie, 15, 2, item::KIND_BOTTOMS, season);
    }

    // the furniture with the larger shape first
    if (Func302940(gracie)) {
        SortByShape(&gracie->items[0], &gracie->items[1]);
        SortByShape(&gracie->items[11], &gracie->items[12]);
    } else {
        for (s32 i = 0; i < 3; i++) {
            if (gracie->items[i].IsEmpty()) {
                continue;
            }
            for (s32 j = i + 1; j < 4; j++) {
                if (!gracie->items[j].IsEmpty() && GetFtrShape(&gracie->items[i]) < GetFtrShape(&gracie->items[j])) {
                    SvFgName tmp(gracie->items[i]);
                    gracie->items[i] = gracie->items[j];
                    gracie->items[j] = tmp;
                }
            }
        }
    }

    // the two mannequins wear unsold clothes of the shop (0: GetClothesSex 1 or 2, 1: 0 or 2)
    for (s32 k = 0; k < 2; k++) {
        SvMannequin* mannequin = &gracie->mannequins[k];
        mannequin->Clear();
        SvFgNameSet set;
        for (s32 j = 0; j < 18; j++) {
            SvFgName item = Func711584(gracie, j);
            if (!item.IsEmpty() && !Func711604(gracie, j)) {
                bool isFit;
                if (k != 0) {
                    isFit = GetClothesSex(&item) == 0 || GetClothesSex(&item) == 2;
                } else {
                    isFit = GetClothesSex(&item) == 1 || GetClothesSex(&item) == 2;
                }
                if (isFit) {
                    Func302F80(&set, &item);
                }
            }
        }
        while (Func302FC0(&set) > 1) {
            SvFgName item = PickFgName(&set);
            RemoveFgName(&set, &item);
            switch (item.GetKind()) {
            case item::KIND_TOPS:
            case item::KIND_ONE_PIECE_OUTFIT:
                if (mannequin->GetTops()->IsEmpty() &&
                    (mannequin->GetBottom()->IsEmpty() || IsNotDressOrBottoms(&item))) {
                    mannequin->topWear = item;
                }
                break;
            case item::KIND_BOTTOMS:
                if (mannequin->GetBottom()->IsEmpty() &&
                    (mannequin->GetTops()->IsEmpty() || IsNotDressOrBottoms(mannequin->GetTops()))) {
                    mannequin->bottomWear = item;
                }
                break;
            case item::KIND_ACCE:
                if (mannequin->GetAccessory()->IsEmpty() &&
                    (mannequin->GetHat()->IsEmpty() || Func303238(mannequin->GetHat()))) {
                    mannequin->accessory = item;
                }
                break;
            case item::KIND_CAP:
                if (mannequin->GetHat()->IsEmpty() &&
                    (mannequin->GetAccessory()->IsEmpty() || Func303238(&item))) {
                    mannequin->hat = item;
                }
                break;
            case item::KIND_SHOES:
                if (mannequin->GetShoes()->IsEmpty()) {
                    mannequin->shoes = item;
                }
                break;
            case item::KIND_SOCKS:
                if (mannequin->GetSocks()->IsEmpty()) {
                    mannequin->socks = item;
                }
                break;
            default:
                break;
            }
        }
    }
}

// 0x00108ADC (name is ours)
void UpdateKicksStock(SvKicksShop* kicks)
{
    for (s32 i = 0; i < 6; i++) {
        kicks->items[i] = SvFgName::s_Empty;
        kicks->isItemSold[i] = 0;
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_SHOES, item::GROUP_KICKS, false);
        Func30031C(&kicks->items[0], 4, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_SOCKS, item::GROUP_KICKS, false);
        Func30031C(&kicks->items[4], 2, &set);
    }
}

// 0x00108B84 (name is ours)
void UpdateKicksUnlock(SvKicksShop* kicks, s32 days)
{
    if (kicks == NULL) {
        return;
    }
    switch (kicks->unlockStatus) {
    case 0: {
        // locked: the days count down; built once the Able Sisters and Labelle took 8000 Bells
        if (days > 0 && kicks->unk_0x0 > 0) {
            kicks->unk_0x0 -= days;
            if (kicks->unk_0x0 <= 0) {
                kicks->unk_0x0 = 0;
            }
        }
        u64 total = 0;
        const SvTownShops* shops = &GetGardenData()->townData.shops;
        if (shops != NULL) {
            total = static_cast<s32>(shops->ableSisters.unk_0x34.Get());
        }
        if (shops != NULL) {
            total += shops->labelle.unk_0x24.Get();
        }
        if (total >= 8000 && kicks->unk_0x0 <= 0) {
            kicks->SetUnlockStatus(1);
        }
        break;
    }
    case 1:
        // being built: done when the days have passed
        if (days > 0 && kicks->unk_0x0 > 0) {
            kicks->unk_0x0 -= days;
            if (kicks->unk_0x0 <= 0) {
                kicks->unk_0x0 = 0;
                kicks->SetUnlockStatus(2);
            }
        }
        break;
    case 2:
        if (days > 0 && kicks->unk_0x4 > 0) {
            kicks->unk_0x4 -= days;
            if (kicks->unk_0x4 <= 0) {
                kicks->unk_0x4 = 0;
            }
        }
        break;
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
