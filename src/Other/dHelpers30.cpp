#include "decomp.h"
// (this file has the ARM copies of the inline SvDate() 0x003020B8/0x00300734, SvTime::operator= 0x00307F1C and
// UnknownA84AEC::GetEntry 0x00302094)
#define SV_COMMON_EMIT_COPY DECOMP_EMIT_COPY
#define EVENT_EXTERN_EMIT_COPY DECOMP_EMIT_COPY
#include "Other/dHelpers30.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Other/dRegion.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "event/dEventBase.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "netgame/netgame_Api.h"
#include "nn/fnd/fnd_TimeSpan.h"
#include "script/dScriptExtern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Item/item_Api.h"
#include "Other/dCatalogList.h"
#include "Player/dPlayerWork.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvTown.h"
#include "field/field_Extern.h"
#include "hha/dHha.h"
#include "netgame/dGameFunctions.h"
#include "sead/seadCheckedArray.h"
#include "sead/seadIDelegate1.h"
#include "Other/dMailLoadAdapt.h"
#include "Sv/dSvMuseum.h"
#include "script/dMailPhrase.h"
#include "Npc/dNpcVillager.h"
#include "Npc/dNpcFeeling.h"
#include "Other/dHelpers31.h"
#include "Sound/sound_Extern.h"
#include "event/dEventBase.h"
#include "field/dStrcMap.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvStrc.h"
#include "script/dWordFix.h"
#include "Sv/dSvNpcSickness.h"
#include "nn/cfg/CTR/cfg_Types.h"
#include <stddef.h>

// (set from nn::cfg::CTR::GetRegion at the start, 0x0011DA38; CFG_REGION_MAX until then)
// 0x0095823C (name is ours)
u8 g_ConsoleRegion = nn::cfg::CTR::CFG_REGION_MAX;

// (the date is today; isGameDay: the date of the game day, which begins at 6:00)
// 0x00300174
bool IsSvDateToday(const SvDate* date, s32 isGameDay)
{
    if (date->year == 0 || date->month == 0 || date->day == 0) {
        return false;
    }
    if (isGameDay) {
        const SvTime now(time::ToTime(*time::GetCurrentDate()));
        nn::fnd::DateTimeParameters day = time::SvTimeToParameters(&now);
        time::Func308EF0(&day);
        const SvTime gameDay(time::ToTime(day));
        const nn::fnd::DateTimeParameters today = time::SvTimeToParameters(&gameDay);
        return date->year == static_cast<u16>(today.year) && date->month == static_cast<u8>(today.month) &&
               date->day == static_cast<u8>(today.day);
    }
    const nn::fnd::DateTimeParameters* today = time::GetCurrentDate();
    return date->year == static_cast<u16>(today->year) && date->month == static_cast<u8>(today->month) &&
           date->day == static_cast<u8>(today->day);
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

namespace {
// (inline) an item of the set at random is taken out of the set into item
DECOMP_ALWAYS_INLINE void TakeRandomItem(SvFgName* item, SvFgNameSet* set, u32 count)
{
    const s32 index = set->GetNthBit(GetRandom(count));
    const SvFgName name(static_cast<SvFgName::ID>(index + SvFgName::USUAL_BEGIN));
    *item = name;
    RemoveFgName(set, item);
}
} // namespace

// (the items are taken out of the set at random; with fewer items in the set than places, the remaining places get
// copies of the taken items; with an empty set all places are emptied first, and then, as in the original, num more
// places behind the items are written)
// 0x0030031C
void Func30031C(SvFgName* items, u32 num, SvFgNameSet* set)
{
    const u32 count = Func302FC0(set);
    if (count == 0) {
        for (u32 i = 0; i < num; i++) {
            *items = SvFgName::s_Empty;
            items++;
        }
    }
    if (num > count) {
        SvFgName* taken = items;
        for (u32 left = count; left != 0; left--) {
            TakeRandomItem(items, set, left);
            items++;
            num--;
        }
        for (; num != 0; num--) {
            *items = taken[GetRandom(count)];
            items++;
        }
    } else {
        for (u32 left = count; num != 0; left--) {
            TakeRandomItem(items, set, left);
            items++;
            num--;
        }
    }
}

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

// (two attributes north of the unit are tested first: the attribute 3 there gives GROUND_KIND_UNKNOWN_2)
// 0x00300B7C (name is ours)
GroundKind GetGroundKind(s32 x, s32 z, FieldName field)
{
    const FieldAttribute north = FdInfo::GetAttribute(x, z - 1, field);
    const FieldAttribute north2 = FdInfo::GetAttribute(x, z - 2, field);
    if (north == FIELD_ATTRIBUTE_UNKNOWN_03 || north2 == FIELD_ATTRIBUTE_UNKNOWN_03) {
        return GROUND_KIND_UNKNOWN_2;
    }
    return static_cast<GroundKind>(GetAttribute95EB3C(FdInfo::GetAttribute(x, z, field)));
}

namespace event {
// 0x00301234 (name is ours)
s32 CompareSvDate(const SvDate* date, u16 year, u8 month, u8 day)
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

// (the console regions 0 and 1 are their own index, 2 Europe, 5 Korea; all others 0)
// 0x003012B8 (name is ours)
u32 GetRegionIndex()
{
    const u8 region = g_ConsoleRegion;
    if (region == 0 || region == 1 || region == 2) {
        return region;
    }
    if (region == 5) {
        return REGION_INDEX_KOREA;
    }
    return REGION_INDEX_JAPAN;
}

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

// (the event id is on one of the days from date + from to date + to (both included; the order does not matter);
// isGameDate as for event::IsEventOnDate; never in the dream town)
// 0x0030141C
bool IsEventInDays(u32 id, nn::fnd::DateTimeParameters date, s32 from, s32 to, s32 isGameDate)
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return false;
    }
    s32 first;
    s32 last;
    if (from < to) {
        first = from;
        last = to;
    } else {
        first = to;
        last = from;
    }
    event::AddDays(&date, first);
    for (s32 i = first; i <= last; i++) {
        nn::fnd::DateTimeParameters day = date;
        if (netgame::GetNetgameType() != netgame::TYPE_DREAM) {
            if (isGameDate) {
                time::Func308EF0(&day);
            }
            for (s32 j = 0; j < event::EVENT_NUM; j++) {
                event::EventBase* event = event::s_Events[j];
                if (event->m_Info.id == id && event->IsOnDate(day.year, day.month, day.day)) {
                    return true;
                }
            }
        }
        event::AddDays(&date, 1);
    }
    return false;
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

template <s32 N>
void SmallBitArray<N>::Set(s32 index, bool isSet)
{
    u8* byte = &bits[index / 8];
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

// 0x00301504 (name is ours)
template void SmallBitArray<28>::Set(s32 index, bool isSet);
// 0x00301B84 (name is ours)
template void SmallBitArray<18>::Set(s32 index, bool isSet);

// (the local array of 18 month days of 0x104B54; out-of-line copy of the operator)
// 0x00301B64
template SvMonthDay& sead::CheckedArray<SvMonthDay, 18>::operator[](s32 idx);

// 0x00301B70 (name is ours)
void SetSvMonthDay(SvMonthDay* out, const nn::fnd::DateTimeParameters* date)
{
    out->month = date->month;
    out->day = date->day;
}

// (a villager reference is set: a valid villager id and personality and a valid town)
// 0x00302050
bool Func302050(const SvNpcRef* npc)
{
    return npc->villagerId < 0x18F && npc->villagerPersonality < 8 && npc->townData2.IsValid();
}

namespace event {
// (the index of the first player of the town that is set and has playerSetNameAndTownName; 4: none)
// 0x00302218
u32 Func302218(void* object)
{
    SvPlayerData* players = static_cast<SvPlayerData*>(object);
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = &players->players[i];
        if (player->playerInfo.IsValid() && player->playerFlags.playerSetNameAndTownName) {
            return static_cast<u8>(i);
        }
    }
    return 4;
}
} // namespace event

// (the structure of the next public works project of the town)
// 0x00302704
u32 Func302704(void*)
{
    return GetGardenPlus()->data.townData.nextPwpToBuild.strcs.GetId();
}

// (from level 4 of the Nooklings' shop on unk_0x1 of Gracie's shop, else false)
// 0x00302940
bool Func302940(const SvGracieShop* shop)
{
    const SvShopZakka& zakka = GetGardenPlus()->data.townData.shops.shopZakka;
    if (zakka.nooklingState < 4) {
        return false;
    }
    return shop->unk_0x1 != 0;
}

// (all items of a kind are added; outside of a Japanese town without the items only for Japan)
// 0x00302978
void Func302978(SvFgNameSet* set, u8 kind)
{
    const ItemNameRange* range = Func5360A8(kind);
    const u16 first = range->first;
    const u16 last = range->last;
    const u32 count = range->count;
    const s32 begin = first - SvFgName::USUAL_BEGIN;
    const s32 end = last - SvFgName::USUAL_BEGIN;
    const s32 beginWord = begin >> 5;
    const s32 endWord = end >> 5;
    set->bits[beginWord] |= 0xFFFFFFFFu << (begin & 31);
    for (u32 i = beginWord + 1; i < static_cast<u32>(endWord); i++) {
        set->bits[i] = 0xFFFFFFFFu;
    }
    const u32 endMask = 0xFFFFFFFFu >> (31 - (end & 31));
    if (beginWord != endWord) {
        set->bits[endWord] |= endMask;
    } else {
        set->bits[endWord] &= endMask;
    }
    if ((GetGardenData()->townData.region >> 4) == 0) {
        return;
    }
    SvFgName firstName(static_cast<SvFgName::ID>(first));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(firstName);
    for (u32 i = 0; i < count; i++, entry++) {
        if (entry->unk_0x1B[0] & 1) {
            const u32 name = first + i;
            if (name <= SvFgName::USUAL_BEGIN + SvFgName::USUAL_COUNT - 1) {
                const u32 index = name - SvFgName::USUAL_BEGIN;
                set->bits[index >> 5] &= ~(1u << (index & 31));
            }
        }
    }
}

// (only the items of a group stay: pick is SvFgNameSet::PICK_RANK_0..3 for the walls, carpets and furniture by the ranks
// of the town, otherwise a group; a random item is kept when none stays. The group of the last wall, carpet or
// furniture also applies to the following items of other kinds, as in the original; false when none stays)
// 0x00302A90
bool Func302A90(SvFgNameSet* set, u32 pick)
{
    const u32 num = set->Count();
    const SvTownDataUnkEE28 ranks(GetGardenData()->townData.unk_0xEE28);
    const s32 kept = set->GetNthBit(GetRandom(num));
    u32 group = pick;
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        const u32 kind = entry->kind;
        if (kind < item::KIND_END &&
            (kind == item::KIND_DUMMY_WALL || kind == item::KIND_CARPET || kind == item::KIND_DUMMY_FTR)) {
            if (pick == SvFgNameSet::PICK_RANK_0) {
                group = ranks.GetGroupOfRank0(kind);
            } else if (pick == SvFgNameSet::PICK_RANK_1) {
                group = ranks.GetGroupOfRank1(kind);
            } else if (pick == SvFgNameSet::PICK_RANK_2) {
                group = ranks.GetGroupOfRank2(kind);
            } else if (pick == SvFgNameSet::PICK_RANK_3) {
                group = ranks.GetGroupOfRank3(kind);
            } else {
                group = pick;
            }
        }
        u32 entryGroup = entry->group;
        if (entryGroup >= item::GROUP_NUM) {
            entryGroup = 0;
        }
        if (entryGroup != group) {
            set->ResetBit(i);
        }
    }
    return set->KeepIfEmpty(kept);
}

namespace {
// (inline) the next Fishing Tourney from a date: the next Saturday on the day of the event
DECOMP_ALWAYS_INLINE nn::fnd::DateTimeParameters GetNextFishingDay(const nn::fnd::DateTimeParameters* from)
{
    nn::fnd::DateTimeParameters date = *from;
    time::Func308EF0(&date);
    if (event::IsEventOnDate(event::EVENT_ID_FISHING_TOURNEY, date, true)) {
        event::AddDays(&date, 7);
    }
    while (date.dayOfWeek != 6) {
        event::AddDays(&date, 1);
    }
    while (!event::IsEventOnDate(event::EVENT_ID_FISHING_TOURNEY, date, true)) {
        event::AddDays(&date, 7);
    }
    return date;
}
} // namespace

// 0x00302E18 (name is ours)
nn::fnd::DateTimeParameters SvFishingConventionGetNextDay(const nn::fnd::DateTimeParameters* from)
{
    return GetNextFishingDay(from);
}

// (the shape of a furniture item: the low four bits of ParamItemEntry::shape, 0..4; 5 without parameters)
// 0x00302EDC
u32 GetFtrShape(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL) {
        return 5;
    }
    const u32 shape = entry->shape & 0xF;
    return shape < 5 ? shape : 0;
}

// (the sex of clothes: the low two bits of ParamItemEntry::inventoryActionFlags, 0..2; 2 without parameters)
// 0x00302F58
u32 GetClothesSex(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL) {
        return 2;
    }
    const u32 sex = entry->inventoryActionFlags & 3;
    return sex < 3 ? sex : 0;
}

// (the item is added to the set; the usual names up to 0x372A)
// 0x00302F80
void Func302F80(SvFgNameSet* set, const SvFgName* item)
{
    const u32 name = GetFgNameId(item);
    if (name <= SvFgName::USUAL_BEGIN + SvFgName::USUAL_COUNT - 1) {
        const u32 index = name - SvFgName::USUAL_BEGIN;
        set->bits[index >> 5] |= 1u << (index & 31);
    }
}

// (the number of items of the set)
// 0x00302FC0
u32 Func302FC0(const SvFgNameSet* set)
{
    return set->Count();
}

// 0x0030313C (name is ours)
const SvFgName* SvMannequin::GetTops() const
{
    return GetItemClothesPart(&topWear) == item::CLOTHES_PART_TOPS ? &topWear : &SvFgName::s_Empty;
}

// 0x00303160 (name is ours)
const SvFgName* SvMannequin::GetBottom() const
{
    return GetItemClothesPart(&bottomWear) == item::CLOTHES_PART_BOTTOMS ? &bottomWear : &SvFgName::s_Empty;
}

// 0x00303184 (name is ours)
bool IsNotDressOrBottoms(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    u32 paramKind = 0;
    if (entry != NULL) {
        paramKind = entry->paramKind;
        if (paramKind >= item::PARAM_KIND_NUM) {
            paramKind = 0;
        }
    }
    switch (paramKind) {
    case item::PARAM_KIND_DRESS_LONG_SLEEVES:
    case item::PARAM_KIND_DRESS_SHORT_SLEEVES:
    case item::PARAM_KIND_DRESS_SLEEVELESS:
    case item::PARAM_KIND_PANTS:
    case item::PARAM_KIND_SHORTS:
    case item::PARAM_KIND_SKIRT:
        return false;
    default:
        return true;
    }
}

// 0x003031F4 (name is ours)
const SvFgName* SvMannequin::GetAccessory() const
{
    return GetItemClothesPart(&accessory) == item::CLOTHES_PART_ACCESSORY ? &accessory : &SvFgName::s_Empty;
}

// 0x00303218 (name is ours)
const SvFgName* SvMannequin::GetHat() const
{
    return GetItemClothesPart(&hat) == item::CLOTHES_PART_HAT ? &hat : &SvFgName::s_Empty;
}

// (false for accessories, the headwear of the kinds 43, 45, 47 and 48 and the Mii mask; otherwise true)
// 0x00303238
bool Func303238(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    u32 paramKind = 0;
    if (entry != NULL) {
        paramKind = entry->paramKind;
        if (paramKind >= item::PARAM_KIND_NUM) {
            paramKind = 0;
        }
    }
    switch (paramKind) {
    case item::PARAM_KIND_ACCESSORY:
    case item::PARAM_KIND_HEADWEAR_NO_HEAD:
    case item::PARAM_KIND_HEADWEAR_BALD_EAR_1:
    case item::PARAM_KIND_HEADWEAR_BALD_1:
    case item::PARAM_KIND_HEADWEAR_UNKNOWN_48:
        return false;
    }
    return (item->id & ~0x8000) != SvFgName::NAME_MII_MASK;
}

namespace {
// the key added to the value before it is rotated (name is ours)
const u32 ENC_VALUE_KEY = 0x8F187432;

// (inline) the check byte of an encoded word
DECOMP_ALWAYS_INLINE u8 GetEncCheck(u32 word)
{
    return word + (word >> 24) + ((word >> 16) + (word >> 8)) + 186;
}

} // namespace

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
s32 Func303850(const SvTime* time, const nn::fnd::DateTimeParameters* date, s32 a, s32 b)
{
    const SvTime other(time::ToTime(*date));
    return Func75A408(time, time::SvTimeGetValue(&other), a, b);
}

namespace netgame {
// (the player of a save number: of the town or a copy of a player of another town; NULL for others)
// 0x003038EC
SvPlayer* Func3038EC(u32 saveNo)
{
    const PlayerSaveNumber save = static_cast<PlayerSaveNumber>(saveNo);
    if (SvIsValidPlayerSaveNo(save)) {
        return Func302030(&GetGardenPlus()->data.players, saveNo);
    }
    if (SvIsNetPlayerSaveNo(save)) {
        const u32 slot = SvGetNetPlayerSlot(save);
        if (slot < 4) {
            return &g_PlayerWork.netPlayerList.players.players[slot];
        }
    }
    return NULL;
}
} // namespace netgame

// (an item with Func749394 and Func7491EC)
// 0x00303BD4
bool Func303BD4(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL || !Func749394(entry)) {
        return false;
    }
    return Func7491EC(item::GetParamItemEntry(*item));
}

// 0x00303C0C (name is ours)
const hha::FengShuiCounts* GetFengShuiAverage()
{
    return &hha::g_FengShuiAverage;
}

// 0x00304B2C (name is ours)
bool KeepByte15High(SvFgNameSet* set, u32 value, bool isWith4)
{
    const s32 kept = set->PickRandomIndex();
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    if (isWith4) {
        for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
            u32 entryValue = entry->unk_0x12[3] >> 4;
            if (entryValue >= 7) {
                entryValue = 0;
            }
            if (entryValue != value && entryValue != 4) {
                set->ResetBit(i);
            }
        }
    } else {
        for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
            u32 entryValue = entry->unk_0x12[3] >> 4;
            if (entryValue >= 7) {
                entryValue = 0;
            }
            if (entryValue != value) {
                set->ResetBit(i);
            }
        }
    }
    return set->KeepIfEmpty(kept);
}

// (the item bits of an item of Func30F704 become (a << 8) | (b << 4) | c, the two top bits kept; a 0..6, b and c
// within limits per a; false otherwise)
// 0x00304EA0
bool Func304EA0(SvFgName* item, u32 a, u32 saveNo, u32 b)
{
    if (!Func30F704(item)) {
        return false;
    }
    if (a >= 7) {
        return false;
    }
    switch (a) {
    case 0:
        if (saveNo >= 8) {
            return false;
        }
        break;
    case 1:
        if (saveNo >= 10) {
            return false;
        }
        break;
    case 4:
        if (saveNo >= 4) {
            return false;
        }
        break;
    default:
        if (saveNo != 0) {
            return false;
        }
        break;
    }
    switch (a) {
    case 0:
        if (b >= 10) {
            return false;
        }
        break;
    case 2:
    case 3:
    case 6:
        if (b >= 8) {
            return false;
        }
        break;
    default:
        if (b != 0) {
            return false;
        }
        break;
    }
    item->flags = (((a << 8) | (saveNo << 4) | b) & ~0xC000) | (item->flags & 0xC000);
    return true;
}

// (the room of a player house: rooms[room] for a room below 6, else the first room)
// 0x0030521C
void* Func30521C(void* rooms, u32 room)
{
    SvPlayerHouse* house = static_cast<SvPlayerHouse*>(rooms);
    if (room >= 6) {
        return &house->rooms[0];
    }
    return &house->rooms[room];
}

// 0x00305254 (name is ours)
void SvClubLol::SetUnlockState(u8 state)
{
    if (state == 0) {
        unk_0x1 = 0;
    } else if (state == 1) {
        unk_0x1 = 5;
    } else if (state == 2) {
        unk_0x1 = 0;
        GetGardenData()->townData.townFlags.unk_0x3_3 = 1;
        GetGardenData()->townData.history.AddKindToday(SvTownHistory::KIND_CLUB_LOL);
    }
    unlockState = state;
}

// 0x00305414 (name is ours)
u32 GetByte13OfFunc749394Item(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL || !Func749394(entry)) {
        return 0;
    }
    const u32 value = item::GetParamItemEntry(*item)->unk_0x12[1];
    return value < 34 ? value : 0;
}

// (the room is built: its size is not 1)
// 0x00305240
bool Func305240(void* entry)
{
    return static_cast<const SvRoom*>(entry)->flags.roomSize != 1;
}

// (the twin of SvInsectConvention::UpdateResults)
// 0x00300848 (name is ours)
void SvFishingConvention::UpdateResults(u32 value)
{
    AdvanceTime(1, 0, 0);
    GivePrizes(value);
    if ((flags & 1) && !(flags & 0x80)) {
        PostResultNotice();
    }
}

// (Func302704 falls through it into SvStrc::GetId)
// 0x003026FC (name is ours)
SvStrc* SvPwpProject::GetStrc()
{
    return &strcs;
}

// 0x00302F04 (name is ours)
void SvMannequin::Clear()
{
    hat = SvFgName::s_Empty;
    accessory = SvFgName::s_Empty;
    topWear = SvFgName::s_Empty;
    bottomWear = SvFgName::s_Empty;
    socks = SvFgName::s_Empty;
    shoes = SvFgName::s_Empty;
}

// ---- list B2 (0x305000..0x30AFFF) ----

// (the shape of a furniture item as GetFtrShape, but 0 for items that are no furniture (Func749394))
// 0x003054B8
u32 Func3054B8(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL || !Func749394(entry)) {
        return 0;
    }
    const u32 shape = item::GetParamItemEntry(*item)->shape & 0xF;
    return shape < 5 ? shape : 0;
}

// (the orientation of a furniture item goes into the bits 14..15 of the flags; an orientation from 4 on clears them)
// 0x00305544
void SetFtrOrientation(SvFgName* item, u32 orientation)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL || !Func749394(entry)) {
        return;
    }
    // (the original tests the item a second time and does not use the result)
    const item::ParamItemEntry* again = item::GetParamItemEntry(*item);
    if (again != NULL) {
        Func749394(again);
    }
    item->flags &= ~0xC000;
    if (orientation < 4) {
        item->flags = (item->flags & ~0xC000) | orientation << 14;
    }
}

// 0x003055A4
s32 Func3055A4(s32 value)
{
    return value % 10;
}

namespace {
// (inline) the number of fruits of a basket of fruits (KIND_MT_FRUIT / KIND_GOOD_MT_FRUIT: the item bits + 1, 2..9;
// 0 otherwise)
DECOMP_ALWAYS_INLINE u32 GetMtFruitCount(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL) {
        return 0;
    }
    const u32 kind = entry->kind;
    if (kind >= item::KIND_END || (kind != item::KIND_MT_FRUIT && kind != item::KIND_GOOD_MT_FRUIT)) {
        return 0;
    }
    const u32 count = (item->flags & ~0xC000) + 1;
    if (count - 2 > 7) {
        return 0;
    }
    return count;
}
} // namespace

// (the price of the parameters; the native fruit of the town sells for a fifth, a basket of fruits for the price of
// all its fruits)
// 0x003055C8
s32 GetItemPrice(const SvFgName* name)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*name);
    if (entry == NULL) {
        return 0;
    }
    s32 price = item::GetPriceOfEntry(entry);
    const u32 kind = entry->kind;
    if (kind >= item::KIND_END) {
        return price;
    }
    if (kind != item::KIND_FRUIT && kind != item::KIND_GOOD_FRUIT && kind != item::KIND_MT_FRUIT &&
        kind != item::KIND_GOOD_MT_FRUIT) {
        return price;
    }
    if (item::GetIndex(GetGardenPlus()->data.townData.dayInfo.townFruit) == item::GetIndex(*name)) {
        price /= 5;
    }
    if (kind == item::KIND_MT_FRUIT || kind == item::KIND_GOOD_MT_FRUIT) {
        return GetMtFruitCount(name) * price;
    }
    return price;
}

// 0x00305AEC (name is ours)
void SetReTailVillagerItem(SvReTailShop* shop, u32 slot, const SvFgName* item, u32 villager, u32 price)
{
    if (slot >= 8 || villager >= 10) {
        return;
    }
    shop->items[slot] = *item;
    shop->sellers[slot] = villager + 4;
    shop->prices[slot].Set(price);
}

namespace {
// (inline) the number of donated items of a kind (as in dSvMuseum.cpp)
DECOMP_ALWAYS_INLINE u32 CountDonatedOfKind(const SvMuseum* museum, u8 kind, u32 count)
{
    u32 donated = 0;
    for (u32 i = 0; i < count; i++) {
        const SvFgName item = SvFgName::MakeOfKind(kind, i);
        if (museum->GetDonor(item) != 0) {
            donated++;
        }
    }
    return donated;
}
} // namespace

// 0x00305B98 (name is ours)
u32 SvMuseum::CountDonatedInsects() const
{
    return CountDonatedOfKind(this, item::KIND_INSECT, 72);
}

// 0x00305BEC (name is ours)
u32 SvMuseum::CountDonatedFish() const
{
    const u32 fish = CountDonatedOfKind(this, item::KIND_FISH, 72);
    return fish + CountDonatedOfKind(this, item::KIND_DIVE_FISH, 30);
}

// 0x00305C84 (name is ours)
u32 SvMuseum::CountDonatedFossils() const
{
    return CountDonatedOfKind(this, item::KIND_FOSSIL, 67);
}

// (the number of places of a category of Leif's items by the level; one of the seven tables 0x00890468.. of five
// levels, the others are read by the copies 0x0071CFFC.. in the shared area)
// 0x00890477
const u8 s_LeifItemNum890477[5] = {0, 0, 0, 0, 1};

// 0x00306064 (name is ours)
u8 GetLeifItemNum890477(const SvLeifShop* shop)
{
    return s_LeifItemNum890477[shop->unlockStatus];
}

// (the letter is written from a label of a file to a player on a paper with the sender string; the callback gets the
// phrase first; true: written. TODO(merge): the last parameter is a sead::IDelegate1<script::Phrase*>* (the callers
// pass 0))
// 0x00306374
bool SvMail::Func306374(const char* file, s32 label, const SvPersonalId* player, const SvFgName* paper, u32 a,
                        sead::IDelegate1<script::Phrase*>* callback)
{
    MailLoadAdapt adapt;
    adapt.Begin();
    if (callback != NULL) {
        callback->invoke(adapt.GetPhrase());
    }
    adapt.LoadPlayer(this, file, label, player, paper, a);
    adapt.End();
    return adapt.IsDone();
}

// 0x003081A8 (name is ours)
void SetNpcRef(SvNpcRef* npc, const u16* villagerId, const u8* personality, const SvTownId* town)
{
    AssignTownId(&npc->townData1, town);
    AssignTownId(&npc->townData2, town);
    npc->villagerId = *villagerId;
    npc->villagerPersonality = *personality;
}

// 0x00308200 (name is ours)
char* GetVillagerModelName(VillagerEntry* entry)
{
    entry->modelName[VillagerEntry::MODEL_NAME_LENGTH] = '\0';
    return entry->modelName;
}

// 0x0030836C (name is ours)
void Func30836C(SvNpcRef* npc)
{
    ClearTownId(&npc->townData1);
    ClearTownId(&npc->townData2);
    npc->villagerId = 0xFFFF;
    npc->villagerPersonality = 8;
}

// 0x003087CC (name is ours)
script::WordFix<9> GetPlayerNameWord(const SvPlayerId* player)
{
    script::WordFix<9> word;
    MakePlayerName(&word, player->playerName, player->gender & 1);
    return word;
}

// 0x0030884C (name is ours)
char16 (&GetNpcHomeHistoryUnk50(SvNpcHomeHistory* entry))[9]
{
    return entry->unk_0x50;
}

// 0x00308870 (name is ours)
void BitSet32::Clear()
{
    bits = 0;
    count = 0;
}

namespace event {
// 0x00308E74
u8 Func308E74()
{
    // (two tests of the dream town; the original calls GetNetgameType twice)
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM || netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return EVENT_ID_NONE;
    }
    for (EventBase* event = s_pActiveEvents; event != NULL; event = event->m_pNext) {
        if ((event->m_Info.kind & 3) == 0) {
            const u8 id = event->m_Info.id;
            if (id == EVENT_ID_MOTHERS_DAY || id == EVENT_ID_FATHERS_DAY || id == EVENT_ID_VALENTINES_DAY ||
                id == EVENT_ID_HALLOWEEN_PREPARATION) {
                return EVENT_ID_NONE;
            }
            return id;
        }
    }
    return EVENT_ID_NONE;
}
} // namespace event

namespace time {
// (the start of the game day of the date: six hours back, then 6:00:00.000; the original embeds the helpers)
// 0x00308EF0
void Func308EF0(nn::fnd::DateTimeParameters* date)
{
    AddHours(date, -6);
    SetHour(date, 6);
    SetMinute(date, 0);
    SetSecond(date, 0);
    SetMilliSecond(date, 0);
}
} // namespace time

// 0x003091E4
PlayerOwnWork* Func3091E4()
{
    return &g_PlayerWork.own;
}

// 0x003091F0
SvPlayer* Func3091F0(PlayerOwnWork* work)
{
    return work->pPlayer;
}

// 0x00309378 (name is ours)
bool Func309378()
{
    const s32 hour = time::GetCurrentDate()->hour;
    if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
        return static_cast<u32>(hour - 6) < 17;
    }
    if (GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance()) {
        return static_cast<u32>(hour - 2) >= 7;
    }
    return static_cast<u32>(hour - 9) < 14;
}

// 0x0030929C (name is ours)
bool Func30929C()
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return false;
    }
    const SvPlayer* player = g_pSvCurrentPlayer;
    if (player != NULL && !player->playerFlags.finishedFirstDay) {
        return false;
    }
    return Func309378();
}

// 0x0030940C
bool IsStructurePlaced(u8 structure)
{
    s32 x = 0;
    s32 z = 0;
    if (GetGardenPlus()->data.townData.nextPwpToBuild.unk_0x2 != 0 &&
        !GetGardenPlus()->data.townData.nextPwpToBuild.IsState4() &&
        GetGardenPlus()->data.townData.nextPwpToBuild.strcs.GetId() == structure) {
        // the project of the structure is not built yet (the town hall, the station and the museum are moved)
        bool isMoved = false;
        if (IsTownHallStructure(structure)) {
            isMoved = true;
        }
        if (IsStationStructure(structure)) {
            isMoved = true;
        }
        if (structure != STRUCTURE_MUSEUM && !isMoved) {
            return false;
        }
    }
    return FindStructureUnit(&x, &z, structure);
}

// 0x003097A8 (name is ours)
bool Func3097A8(const SvNpcDataUnk1764E* data)
{
    return Func309DC8(data) && data->unk_0x9 != 3;
}

// 0x003097CC
bool Func3097CC(const SvNpcDataUnk173A4* data)
{
    switch (data->unk_0x16.unk_0x8) {
    case 14:
    case 15:
        return data->unk_0x16.unk_0x9 >= 2;
    case 16:
    case 17:
        return data->unk_0x16.unk_0x9 >= 3;
    default:
        return true;
    }
}

// 0x00309828
void NpcNmlRecord::Func309828(void* bits, u32 bit, bool on)
{
    u8* byte = static_cast<u8*>(bits) + (bit >> 3);
    const u8 mask = 1 << (bit & 7);
    if (on) {
        if (bit < 29) {
            *byte |= mask;
        }
    } else {
        if (bit < 29) {
            *byte &= ~mask;
        }
    }
}

// 0x00309A00 (name is ours)
bool IsNpcNmlRecordUnk44Bit(const NpcNmlRecord* record, u32 bit)
{
    return (record->unk_0x44 & (1 << bit)) != 0;
}

// (the birthday villager of the first of the bits 9 and 10 of the record that is set; -1: none)
// 0x00309A70
s32 Func309A70(void* extra)
{
    const u8* bits = static_cast<const u8*>(extra);
    for (u32 i = 0; i < 2; i++) {
        const u32 bit = static_cast<u8>(i + 9);
        if (bit < 29 && ((bits[bit >> 3] >> (bit & 7)) & 1) != 0) {
            return GetBirthdayVillager(i);
        }
    }
    return -1;
}

// 0x00309C6C
bool Func309C6C(u8 id, const nn::fnd::DateTimeParameters* date)
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return false;
    }
    if (event::Func750EFC(date)) {
        const event::EventBase::Function function = event::s_EventFunctions[event::EventBase::FUNCTION_IS_ALL_DAY];
        for (event::EventBase* event = event::s_pActiveEvents; event != NULL; event = event->m_pNext) {
            if (event->m_Info.id == id) {
                return (event->*function)(NULL);
            }
        }
        return false;
    }
    nn::fnd::DateTimeParameters copy = *date;
    const event::EventBase::Function function = event::s_EventFunctions[event::EventBase::FUNCTION_IS_IN_TIME];
    for (event::EventBase* event = event::s_pActiveEvents; event != NULL; event = event->m_pNext) {
        if (event->m_Info.id == id) {
            return (event->*function)(&copy);
        }
    }
    return false;
}

// 0x00309DC8
bool Func309DC8(const SvNpcDataUnk1764E* data)
{
    return data->unk_0x8 < 33;
}

// 0x00309DDC
bool Func309DDC(SvNpcDataUnk173A4* data)
{
    const SvPlayer* player = g_pSvCurrentPlayer;
    if (player == NULL || !IsSamePlayer(&player->playerInfo.playerData, &data->unk_0x0)) {
        return false;
    }
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    if (!Func75863C(data, date, static_cast<u32>(-15))) {
        return false;
    }
    return !Func75863C(data, date, 15);
}

// the sleeping hours of the personalities (hour << 8 | minute; Func309B70): the start and the end, the end with the
// early bird ordinance, the start with the night owl ordinance
// 0x0088FE30
extern const SleepHours s_SleepHours[8] = {
    {0x1700, 0x0900}, {0x0000, 0x0700}, {0x0400, 0x0A00}, {0x0200, 0x081E},
    {0x0000, 0x0600}, {0x0100, 0x0900}, {0x0200, 0x091E}, {0x0300, 0x0B00},
};
// 0x0088FE70
extern const u32 s_SleepEndsEarlyBird[8] = {0x071E, 0x0600, 0x0800, 0x0700, 0x0500, 0x0700, 0x0800, 0x081E};
// 0x0088FE90
extern const u32 s_SleepStartsNightOwl[8] = {0x011E, 0x021E, 0x0600, 0x031E, 0x0200, 0x0300, 0x0400, 0x051E};

// 0x003094C0
bool Func3094C0(void* data, const nn::fnd::DateTimeParameters* date)
{
    const u8* bits = static_cast<const u8*>(data);
    for (s32 i = 0; i < 14; i++) {
        const u8 hour = date->hour;
        const s32 minute = date->minute;
        const u8 kind = i;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            continue;
        }
        const SvPlayerFlags& flags = player->playerFlags;
        u32 bit;
        switch (hour) {
        case 6:
            if (minute > 55) {
                continue;
            }
            if (kind == 0) {
                bit = 0;
            } else if (kind == 11) {
                bit = 1;
            } else {
                continue;
            }
            break;
        case 9:
            if (minute > 30) {
                continue;
            }
            // fall through
        case 8:
            if (kind == 6 && flags.unk_0x12_6) {
                bit = 2;
            } else if (kind == 8 && flags.unk_0x15_1) {
                bit = 3;
            } else {
                continue;
            }
            break;
        case 13:
            if (minute > 30) {
                continue;
            }
            // fall through
        case 12:
            if (kind == 3 && flags.unk_0x6_1 != 0) {
                bit = 4;
            } else if (kind == 4 && flags.unk_0x6_1 > 4 && flags.unk_0x16_0) {
                bit = 5;
            } else {
                continue;
            }
            break;
        case 14:
            if (minute < 30) {
                continue;
            }
            // fall through
        case 15:
            if (kind == 5 && flags.knowKappn) {
                bit = 6;
            } else if (kind == 12 && flags.unk_0x7_0) {
                bit = 7;
            } else {
                continue;
            }
            break;
        case 17:
            if (minute < 30) {
                continue;
            }
            // fall through
        case 18:
            if (kind == 7 && flags.unk_0xC_0 != 0) {
                bit = 8;
            } else {
                continue;
            }
            break;
        case 21:
            if (minute > 55) {
                continue;
            }
            if (kind == 1) {
                bit = 9;
            } else if (kind == 13 && flags.receivedHhsIntro) {
                bit = 10;
            } else {
                continue;
            }
            break;
        case 1:
            if (minute > 30) {
                continue;
            }
            // fall through
        case 0:
            if (kind == 2) {
                bit = 13;
            } else if (kind == 9 && flags.unk_0xB_2) {
                bit = 11;
            } else if (kind == 10 && flags.kickIntroduced) {
                bit = 12;
            } else {
                continue;
            }
            break;
        default:
            continue;
        }
        if (bit < 15 && ((bits[bit >> 3] >> (bit & 7)) & 1) != 0) {
            return true;
        }
    }
    return false;
}

// 0x0030A1FC
u32 SvPlayerData::GetIndex(const SvPlayer* player)
{
    if (player != NULL) {
        if (&players[0] == player) {
            return 0;
        }
        if (&players[1] == player) {
            return 1;
        }
        if (&players[2] == player) {
            return 2;
        }
        if (&players[3] == player) {
            return 3;
        }
    }
    return 4;
}

// (the owner of this object is another file, 0x00614xxx; its static initializer 0x00797Exx clears unk_0x1)
// 0x0094E948
Unknown94E948 g_Unknown94E948 = {0, 0, -1};

// 0x0030A254 (name is ours)
void ResetUnknown94E948()
{
    g_Unknown94E948.unk_0x0 = 0;
    g_Unknown94E948.unk_0x4 = -1;
}

// 0x0030A270
void Func30A270(BitSet32* states, u32 value)
{
    if (value != 1) {
        if (Func112104()) {
            states->Add(5);
        }
        if (Func111FA8()) {
            states->Add(6);
        }
        if (value == 0) {
            return;
        }
    }
    if (Func1120B8()) {
        states->Add(21);
    }
    if (Func112004()) {
        states->Add(8);
    }
    if (Func1122AC()) {
        states->Add(22);
    }
    SvClubLol* club = &GetGardenPlus()->data.townData.shops.clubLol;
    if (club != NULL && club->Func717BD4() && (club->Func717934() || club->Func7176C4())) {
        states->Add(9);
    }
    // the museum rooms 74..84 with a donation (the states 10..20)
    SvMuseum* museum = &GetGardenPlus()->data.townData.museum;
    for (u32 room = 74; room <= 84; room++) {
        if (museum->HasDonationInRoom(static_cast<u8>(room))) {
            states->Add(room - 64);
        }
    }
}

namespace event {
// 0x0030A478
nn::fnd::DateTimeParameters Func30A478(const SvDate* date)
{
    return time::MakeDate(date->year, date->month, date->day, 0, 0, 0);
}
} // namespace event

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

// 0x0030A834
void Func30A834(SvPlayerUnk8DFA* data)
{
    data->unk_0x8 = 33;
    time::SvTimeClear(&data->time);
    data->unk_0x9 = 0xFF;
    data->unk_0xA = 9;
    data->villager = -1;
    data->unk_0xC = -1;
}

// 0x0030A86C (name is ours)
void ClearNpcStatusUnk2_0(SvNpc* npc)
{
    npc->status.unk_0x2_0 = 0;
}

// 0x0030AAE4 (name is ours)
void Func30AAE4(SvNpcDataUnk173A4* data, bool flag)
{
    SvNpcDataUnk1764E* entry = &data->unk_0x16;
    if (entry->unk_0x8 >= 33) {
        return;
    }
    if (entry->unk_0x9 == 3 || (data->unk_0x24 & 1)) {
        Func5BE0E4(data);
        return;
    }
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    if (!Func2FB6DC(*now, time::SvTimeToParameters(&entry->time))
        || FindBirthdayVillager(data->unk_0x16.villager) >= 0) {
        Func5BE0E4(data);
        return;
    }
    if (Func75863C(data, time::GetCurrentDate(), 15)) {
        if (flag) {
            Func5BE0E4(data);
            return;
        }
        switch (entry->unk_0x8) {
        case 14:
        case 15:
            if (entry->unk_0x9 < 2) {
                Func30B944(data, 0);
            }
            break;
        case 16:
        case 17:
            if (entry->unk_0x9 < 3) {
                Func30B944(data, 0);
            }
            break;
        }
    } else {
        data->unk_0x24 &= ~4;
    }
    if (((entry->unk_0x8 == 14 || entry->unk_0x8 == 15) && entry->unk_0x9 == 1)
        || ((entry->unk_0x8 == 16 || entry->unk_0x8 == 17) && entry->unk_0x9 == 1)) {
        Func30B944(data, 0);
    }
}

namespace {

// a mail item of the inventory that is the item of the record becomes a wrapped present
inline void WrapRecordItem(SvPlayerUnk8D84* data, SvPlayerInventory* inventory)
{
    for (u32 i = 0; i < 16; i++) {
        if (inventory->GetAppearance(i) == SvPlayerInventory::ITEM_APPEARANCE_MAIL
            && Func2FE704(inventory->GetItem(i), &data->unk_0x6C)) {
            inventory->SetAppearance(i, SvPlayerInventory::ITEM_APPEARANCE_WRAP_PRESENT);
            break;
        }
    }
}

inline void ChangeMinis(SvPlayerUnk8D84* data, SvPlayer* player)
{
    SvNpc* npcs = GetGardenData()->GetNpcData()->npcs;
    SvNpc* npc = FindNpcByVillagerId(npcs, data->mini1.villagerId);
    if (npc != NULL) {
        Func112FB0(npc, -7, player, 1);
    }
    npc = FindNpcByVillagerId(npcs, data->mini2.villagerId);
    if (npc != NULL) {
        Func112FB0(npc, -1, player, 1);
    }
}

} // namespace

// 0x0030AC84 (name is ours)
void Func30AC84(SvPlayerUnk8D84* data, SvPlayer* player, s32 days)
{
    if (days == 0) {
        return;
    }
    u8 state = data->unk_0x9;
    if (state >= 5) {
        return;
    }
    if (days < 0) {
        if (player != NULL) {
            WrapRecordItem(data, &player->inventory);
        }
        if (state == 0) {
            ChangeMinis(data, player);
        }
    } else {
        SvTime now(netgame::GetClock());
        if (!Func758858(data, &now)) {
            return;
        }
        if (state == 0 && player != NULL) {
            WrapRecordItem(data, &player->inventory);
            SvTime time = data->time;
            time::SvTimeNormalize(&time);
            time::SvTimeAdd(&time, 0, 18, 0, 0);
            if (data->unk_0xA == 4) {
                time::SvTimeAdd(&time, 1, 0, 0, 0);
            }
            nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&time);
            time::Func308EF0(&date);
            time::Func30A5AC(&date, 1, 0, 0, 0);
            if (!Func2FB6DC(*time::GetCurrentDate(), date)) {
                return;
            }
            ChangeMinis(data, player);
        }
    }
    Func5BEBCC(data);
}
