// The villagers of the town and the data around them (SvVillagers, Sv/dSvNpc.h; names are ours).

#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Npc/dNpcFeeling.h"
#include "Npc/dNpcVillager.h"
#include "Other/dAddressBook.h"
#include "Other/dHelpers2F.h"
#include "Other/dHelpers31.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvDayChangeB.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvNpcRequests.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvTown.h"
#include "event/dEventBase.h"
#include "event/event_Extern.h"
#include "math/dRandom.h"
#include "netgame/dGameFunctions.h"
#include "sead/seadCheckedArray.h"
#include "stage/stage_Extern.h"
#include "time/time_Api.h"
#include "Other/dHelpers30.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Player/dPlayerWork.h"
#include "Sv/dSvMuseum.h"
#include "Sv/dSvNpc.h"
#include "Ac/dAcNpcNml.h"
#include "Ac/dAcNpcSpShopExtern.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsSvDemo.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Bs/dBsWeatherRain.h"
#include "Camera/camera_Extern.h"
#include "Item/item_Api.h"
#include "Npc/dNpcId.h"
#include "Npc/dNpcNetPacketMgr.h"
#include "Npc/dNpcNetShareInfo.h"
#include "Other/dAtmWindow.h"
#include "Other/dFriendList.h"
#include "Other/dMailLoadAdapt.h"
#include "Other/dProcMgr.h"
#include "Other/dRegion.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvHolder.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvNpcSickness.h"
#include "Sv/dSvPersonalId.h"
#include "event/event_Api.h"
#include "field/dFdInfo.h"
#include "field/dFieldBuilderUtil.h"
#include "field/dFieldTypes.h"
#include "field/dStrcMap.h"
#include "field/field_Extern.h"
#include "mutil/dBaseResourceMgr.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/netgame_Api.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "script/dItemFilters.h"
#include "script/dMailChecker.h"
#include "script/dStrMgr.h"
#include "sead/seadExpHeap.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadRandom.h"
#include "stage/stage_Api.h"
#include "time/time_Extern.h"
#include <string.h>

// the villagers whose birthday is today (src/Sv/dSvNpcSickness.cpp)
extern sead::CheckedArray<s32, 2> g_BirthdayVillagers;

// 0x0030BF44 (name is ours)
s32 GetBirthdayVillager(s32 index)
{
    if (index == 0) {
        return g_BirthdayVillagers[0];
    }
    if (index == 1) {
        return g_BirthdayVillagers[1];
    }
    return -1;
}

// 0x003102C4 (name is ours)
void ClearNpcTopics(bool isAll)
{
    for (s32 i = 0; i < 10; i++) {
        NpcNmlRecord* record = i < 10 ? &g_NpcNmlRecords[i] : NULL;
        if (!isAll && (record->unk_0x24 == 18 || Func5BE604(record->unk_0x24) == 11)) {
            continue;
        }
        (i < 10 ? &g_NpcNmlRecords[i] : NULL)->unk_0x24 = 33;
    }
}

// (in the collection area 0x313xxx) the villager id has an entry and the low four bits of VillagerEntry::kinds are 0
// 0x00313844 (name is ours)
bool Func313844(u16 villagerId)
{
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(villagerId);
    return entry != NULL && (entry->kinds & 15) == 0;
}

// 0x005B7CA4 (name is ours)
void SvVillagers::Func5B7CA4(s32 days)
{
    if (!IsStructurePlaced(STRUCTURE_CAMPSITE) && !IsStructurePlaced(STRUCTURE_CAMPERS_TENT)) {
        return;
    }
    SvNpcDataUnk1767A* camper = &unk_0x17676;
    // (the days without a camper, 0..5)
    s8* daysWithout = &unk_0x19766;
    if (camper->unk_0x0.Func302050()) {
        if (Func11926C()) {
            return;
        }
        if (*daysWithout < 1 && days >= 0) {
            const s32 value = *daysWithout + days;
            if (value < 1) {
                *daysWithout = value;
                return;
            }
            camper->ClearNpcDataUnk1767A();
            const s32 old = *daysWithout;
            *daysWithout = 0;
            days -= 1 - old;
            unk_0x172F0_2 = 2;
        } else {
            camper->ClearNpcDataUnk1767A();
        }
    }
    if (days > 0) {
        const s32 value = *daysWithout + days;
        *daysWithout = value >= 5 ? 5 : value;
    }
    if (IsEventTodayOrTomorrow()) {
        return;
    }
    if (camper->unk_0x0.Func302050()) {
        return;
    }
    f32 chance;
    if (unk_0x172F0_2 == 1) {
        chance = 100.0f;
    } else {
        chance = (*daysWithout - 1) * 5.0f;
    }
    if (!(math::GetRandomF32(100.0f) < chance)) {
        return;
    }
    const UnknownA8449C* table = &g_UnknownA8449C;
    u16 pick = 0xFFFF;
    u32 count = 0;
    for (const UnknownA8449CEntry* const* it = table->list; it != table->list + 399; it++) {
        const u16 id = (*it)->id;
        if (static_cast<u32>(FindVillagerIndexById(id, npcs, 10)) < 10) {
            continue;
        }
        if (IsVillagerBitSet(id, unk_0x196FC)) {
            continue;
        }
        if (event::g_UnknownA84AEC.entries[id][0x1C] & 15) {
            continue;
        }
        count++;
        if (math::GetRandomF32(static_cast<f32>(count)) < 1.0f) {
            pick = id;
        }
    }
    if (pick != 0xFFFF) {
        Func10C888(camper, pick);
    }
}

// 0x005B7F10 (name is ours)
void SvVillagers::Func5B7F10(u32 player, u16 year)
{
    unk_0x196F2[player] = year;
}

// 0x005B7F24 (name is ours)
bool SvVillagers::Func5B7F24(s32 days)
{
    if (days <= 0) {
        days = 1;
    }
    UpdateMovedInVillagers(days);
    Func10F134(days);
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    const bool isDecember23 = now->month == 12 && now->day == 23;
    if (RemoveMovingOutVillager()) {
        if (!isDecember23) {
            Func10CB0C(npcs, days, false);
        }
        Func10D754(days);
        return true;
    }
    // (SvNpcData::unk_0x19764: a counter)
    s8* counter = &unk_0x19760;
    bool result = false;
    if (!isDecember23) {
        bool flag = false;
        const s32 num = Func118C8C(npcs);
        if (num < 8) {
            s32 i;
            for (i = 0; i < 10; i++) {
                SvNpc* npc = &npcs[i];
                if (npc->npc.Func302050() && npc->status.hasMoved) {
                    break;
                }
            }
            if (i == 10) {
                flag = true;
            }
        } else if (num == 8) {
            if (math::GetRandomF32(100.0f) < *counter * 12.5f) {
                flag = true;
            }
        }
        result = Func10CB0C(npcs, days, flag);
    }
    const s32 state = Func10D754(days);
    if (state != 0) {
        return state == 2;
    }
    Func30916C(npcs);
    if (static_cast<u32>(static_cast<s8>(unk_0x19762)) < 10) {
        return result;
    }
    SvPlayer* player = netgame::Func3038EC(0);
    if (player == NULL || !player->playerFlags.unk_0x5_2) {
        return result;
    }
    const u32 count = *counter;
    const s32 num = Func118C8C(npcs);
    f32 chance;
    if (num == 10) {
        chance = count * 12.5f;
    } else if (num == 9) {
        if (count >= 12) {
            goto remove;
        }
        chance = count * 100.0f * (1.0f / 12.0f);
    } else {
        return result;
    }
    if (!(math::GetRandomF32(100.0f) < chance)) {
        return result;
    }
remove:
    Func110448();
    *counter = 0;
    return true;
}

// 0x0062DAE4 (name is ours; no caller in code.bin)
// the personality (high four bits of VillagerEntry::kinds) of the villager is 0..3; also true without an entry
bool IsVillagerPersonalityLow(u32 villagerId)
{
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(villagerId);
    if (entry == NULL) {
        return true;
    }
    switch (entry->kinds >> 4) {
    case 0:
    case 1:
        return true;
    case 2:
    case 3:
        return true;
    default:
        return false;
    }
}

namespace {
// the entry of a villager id (below 399) by the pointer list of g_UnknownA84AEC
inline const VillagerEntry* GetEntryOfId(u16 id)
{
    return reinterpret_cast<const VillagerEntry*>(event::g_UnknownA84AEC.entries[id]);
}
} // namespace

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

// 0x0030F17C (name is ours)
u16 VillagerQuery::PickNewVillager(const u8* usedBits, bool isFlagged) const
{
    const UnknownA8449C* table = &g_UnknownA8449C;
    u32 count = 0;
    u16 pick = 0xFFFF;
    const u32 num = this->num;
    SvNpc* npcs = this->npcs;
    const u8 personality = this->personality;
    for (const UnknownA8449CEntry* const* it = table->list; it != table->list + 399; it++) {
        const u16 id = (*it)->id;
        if (personality != (GetEntryOfId(id)->kinds >> 4)) {
            continue;
        }
        if (FindVillagerIndexById(id, npcs, num) != -1) {
            continue;
        }
        if (isFlagged && !(GetEntryOfId(id)->unk1F & 4)) {
            continue;
        }
        if (GetEntryOfId(id)->kinds & 15) {
            continue;
        }
        if (IsVillagerBitSet(id, usedBits)) {
            continue;
        }
        count++;
        if (math::GetRandomF32(count * 100.0f) <= 100.0f) {
            pick = id;
        }
    }
    return pick;
}

// The villagers of the town and the data around them (SvVillagers, Sv/dSvNpc.h; names are ours). The Thumb part.
#pragma thumb

namespace {

// the villagers of the town
const u32 VILLAGER_NUM = 10;

} // namespace

namespace {
// the index is cleared (BitSet32::Remove inline)
inline void RemoveInline(BitSet32* set, u32 index)
{
    if (index < set->num && (set->bits & (1 << index))) {
        set->bits &= ~(1 << index);
        set->count--;
    }
}

// the villager of the index if it is a valid villager (NULL otherwise)
inline SvNpc* GetValidVillagerOf(SvNpc* npcs, s32 index)
{
    SvNpc* npc = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
    if (npc == NULL || !npc->Func2FE4C0()) {
        return NULL;
    }
    return npc;
}

// the index is set (BitSet32::Test inline)
inline bool TestInline(const BitSet32* set, u32 index)
{
    return index < set->num && (set->bits & (1 << index));
}

// the index is set (BitSet32::Add inline)
inline void AddInline(BitSet32* set, u32 index)
{
    if (index < set->num && !(set->bits & (1 << index))) {
        set->bits |= 1 << index;
        set->count++;
    }
}

// (inline) the number of the valid home records of the villager
inline s32 CountValidHomes(const SvNpc* npc)
{
    s32 count = 0;
    for (u32 i = 0; i < 16; i++) {
        if (npc->home[i].unk_0x0.IsValid()) {
            count++;
        }
    }
    return count;
}

// (inline) the sum of the flag fields 0 (unk_0x0_0) of the valid home records
inline s32 SumHomeFlags0(const SvNpc* npc)
{
    s32 sum = 0;
    for (u32 i = 0; i < 16; i++) {
        if (npc->home[i].unk_0x0.IsValid()) {
            sum += npc->home[i].flags.unk_0x0_0;
        }
    }
    return sum;
}

// (inline) the largest band (unk_0xB9_1) of the valid home records
inline u32 GetMaxHomeBand(const SvNpc* npc)
{
    u32 max = 0;
    for (u32 i = 0; i < 16; i++) {
        if (npc->home[i].unk_0x0.IsValid()) {
            const u32 band = npc->home[i].unk_0xB9_1;
            if (max < band) {
                max = band;
            }
        }
    }
    return max;
}

// (inline) the fewest days between today and the times unk_0xD6 of the valid home records (-1: none)
inline s32 GetMinHomeDays(const SvNpc* npc, const nn::fnd::DateTimeParameters* today)
{
    s32 min = -1;
    for (u32 i = 0; i < 16; i++) {
        const SvNpcHomeHistory* home = &npc->home[i];
        if (home->unk_0x0.IsValid() && time::SvTimeIsValid(&home->unk_0xD6)) {
            nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&home->unk_0xD6);
            s32 days = time::Func2FD4D8(today, &date, true);
            if (days < 0) {
                days = -days;
            }
            if (min < 0 || days < min) {
                min = days;
            }
        }
    }
    return min;
}

const u32 ROOM_LAYOUT_ITEM_NUM = 12;

// the size of the item list of Func318FDC
const u32 ROOM_LAYOUT_SIZE = ROOM_LAYOUT_ITEM_NUM * sizeof(FgDataItem);

// (inline) the villager of the index if it is valid (Func2FE4C0), else NULL
inline SvNpc* GetValidNpc(SvNpc* npcs, u32 index)
{
    SvNpc* npc = index < VILLAGER_NUM ? &npcs[index] : NULL;
    if (npc == NULL || !npc->Func2FE4C0()) {
        return NULL;
    }
    return npc;
}

// (inline) the u16 mask of villagers at g_NpcDayState +4
inline u16* GetNpcDayStateMask()
{
    return &g_NpcDayState.unk_0x4;
}

// the bit of the save number in the status bits 3..6 of the villager (SvNpcStatus::unk_0x0_3)
inline void ClearStatusPlayerBit(SvNpcStatus* status, u32 saveNo)
{
    if (saveNo < 4) {
        status->unk_0x0_3 &= ~(1 << saveNo);
    }
}

// the villager of the index if it is a valid villager (NULL otherwise)
inline SvNpc* GetValidVillager(SvNpc* npcs, s32 index)
{
    SvNpc* npc = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
    if (npc == NULL || !npc->Func2FE4C0()) {
        return NULL;
    }
    return npc;
}

// the first villager whose NpcNml record has the bit of unk_0x44 (-1: none)
inline s32 FindVillagerWithRecordBit(u32 bit)
{
    for (s32 i = 0; i < 10; i++) {
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record != NULL && record->IsNpcNmlRecordUnk44Bit(bit)) {
            return i;
        }
    }
    return -1;
}

// the slot (0/1) of the birthday list whose record bit (9 + slot) is set, the bit is cleared (-1: none)
inline s32 TakeBirthdaySlot(NpcNmlRecord* record)
{
    for (s32 slot = 0; slot < 2; slot++) {
        if (record->IsNpcNmlRecordBit(9 + slot)) {
            NpcNmlRecord::Func309828(record, 9 + slot, false);
            return slot;
        }
    }
    return -1;
}

// a villager in the state 3 of unk_0x250F gets the state 2
inline void ResetVillagerState3(SvNpc* npcs, s32 index)
{
    SvNpc* npc = GetValidVillager(npcs, index);
    if (npc != NULL && npc->unk_0x250F == 3) {
        npc->unk_0x250F = 2;
    }
}

// (inline) the years of the birthday letters that a villager sent to the players (SvNpc::birthdayLetterYears)
inline u16* GetLetterYears(SvNpc* npc)
{
    return npc->birthdayLetterYears;
}

// the records of the players at a villager
const u32 HOME_HISTORY_NUM = 0x10;

// the default of the years birthdayLetterYears of a villager
const u16 NPC_DEFAULT_YEAR = 2011;

// (inline, like BitSet32::Add/Remove) a place of the set is set / cleared
inline void AddBit(BitSet32* set, u32 index)
{
    if (index < set->num && !(set->bits & (1 << index))) {
        set->bits |= 1 << index;
        set->count++;
    }
}

inline void RemoveBit(BitSet32* set, u32 index)
{
    if (index < set->num && (set->bits & (1 << index))) {
        set->bits &= ~(1 << index);
        set->count--;
    }
}

// (inline) the villager of the index (NULL: out of range)
inline SvNpc* GetVillagerAt(SvNpc* npcs, u32 index)
{
    return index < VILLAGER_NUM ? &npcs[index] : NULL;
}

// the villager ids (the entries of the villager table) and the personalities (Func2FE510)
const u32 VILLAGER_ID_NUM = 399;

const u32 PERSONALITY_NUM = 8;

// the personalities 3 and 7, which AddNewVillagers does not prefer
const u32 EXCLUDED_PERSONALITIES = 0x88;

// (inline, like BitSet32::SetBits) the bits are set and counted again
inline void SetBitsInline(BitSet32* set, u32 bits)
{
    set->count = 0;
    set->bits = bits;
    for (s32 i = 0; i < static_cast<s32>(set->num); i++) {
        if (bits & 1) {
            set->count++;
        }
        bits >>= 1;
    }
}

// (inline) the move state of a villager (status bits 9..10)
inline u32 GetMoveState(const SvNpc* npc)
{
    return npc->status.unk_0x1_1;
}

// (inline) the first villager slot that is free (no valid villager or, with isState6, one with unk_0x2508 6)
inline SvNpc* FindFreeVillagerSlot(SvNpc* npcs, bool isState6)
{
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        SvNpc* npc = &npcs[i];
        if (!npc->npc.Func302050() || (isState6 && npc->unk_0x2508 == 6)) {
            return GetVillagerAt(npcs, i);
        }
    }
    return NULL;
}

// (inline) the villagers of the save data
inline SvNpc* GetTownVillagers()
{
    return GetGardenPlus()->data.npcData.villagers.npcs;
}

// (inline) the years of the players (SvNpc::birthdayLetterYears)
inline u16* GetNpcYears(SvNpc* npc)
{
    return npc->birthdayLetterYears;
}

// (inline, like Func1141BC) the band 0..5 of a value by the six limits of the table 0x0088FC68
inline u8 GetValueBand(u32 value)
{
    for (s32 i = 0; i < 6; i++) {
        if (g_Unknown88FC68[i] <= value) {
            return static_cast<u8>(i);
        }
    }
    return 5;
}

// (inline) the villager is the object of the phrase delegate
inline void SetNpcPhraseDelegate(SvNpc* npc)
{
    g_NpcPhraseDelegate.mObject = npc;
    // TODO(merge): g_NpcPhraseDelegate.mMethod = &SvNpc::SetBirthdayWords (0x00113704 is a member function of
    // svnpc::Animal = SvNpc after the RTTI of the delegate; the original copies the PMF from 0x0088FC90)
}

// a villager of SendNpcBirthdayLetters with its value
struct BirthdayPick {
    s32 index;
    s32 value;
};
} // namespace

// 0x0010CBD0 (name is ours)
void SvVillagers::Func10CBD0(BitSet32* villagers, bool hasFreeUnit)
{
    if (!hasFreeUnit) {
        return;
    }
    if (villagers->count == 0) {
        return;
    }
    if (event::Func308E74() != event::EVENT_ID_NONE) {
        return;
    }
    if (unk_0x1764A.villager != -1) {
        return;
    }
    nn::fnd::DateTimeParameters today = *time::GetCurrentDate();
    time::Func308EF0(&today);
    SvNpcDataUnk1764E* record = &unk_0x1764A;
    nn::fnd::DateTimeParameters last = time::SvTimeToParameters(&record->time);
    time::Func308EF0(&last);
    s32 passed = time::Func2FD4D8(&today, &last, true);
    if (passed < 0) {
        time::SvTimeSet(&record->time, today);
        passed = 0;
    }
    // the chance in percent grows with the days since the time of the record
    s32 chance;
    if (record->unk_0x9 == 2) {
        chance = (passed - 7) * 20;
    } else {
        chance = (passed - 2) * 5;
        if (chance > 50) {
            chance = 50;
        }
    }
    if (static_cast<s32>(Func2FF638(100)) >= chance) {
        return;
    }
    record->Func5BCAE0(villagers->PickRandom());
    villagers->Remove(unk_0x1764A.villager);
}

// 0x0010CCA8 (name is ours)
void SvVillagers::Func10CCA8()
{
    Func309100();
    Func30916C(npcs);
}

// 0x0010CCB8 (name is ours)
void SvVillagers::UpdateVillagerDayStates()
{
    const nn::fnd::DateTimeParameters today = *time::GetCurrentDate();
    SvPlayer* player = Func3091F0(Func3091E4());
    // the kinds of the day: 0 at home, 1 Re-Tail, 2 the cafe, 3 and 4 other places (see below)
    BitSet32 kinds(5, 31);
    if (!Func51D0CC()) {
        kinds.Clear();
        kinds.Add(0);
    } else {
        bool isReTail = false;
        if (!netgame::IsMultiPlayer() && event::Func308E74() == event::EVENT_ID_NONE) {
            SvPlayer* host = SvGetNetPlayer(netgame::PLAYER_NO_0);
            if (host != NULL && host->playerFlags.finishedFirstDay && host->playerFlags.unk_0x4_1 && Func30929C() &&
                Func309378() &&
                GetGardenPlus()->data.townData.shops.campground.campingCars[1] != NPC_ID_SP_FIRST + 2) {
                isReTail = true;
            }
        }
        if (!isReTail) {
            kinds.Remove(1);
        }
        bool isCafe = false;
        if (!netgame::IsMultiPlayer() && IsStructurePlaced(STRUCTURE_CAFE) &&
            event::Func308E74() == event::EVENT_ID_NONE) {
            SvPlayer* host = SvGetNetPlayer(netgame::PLAYER_NO_0);
            if (host != NULL && host->playerFlags.finishedFirstDay &&
                !Func3094C0(&GetGardenPlus()->data.townData.unk_0x1DABC, time::GetCurrentDate())) {
                isCafe = true;
            }
        }
        if (!isCafe) {
            kinds.Remove(2);
        }
    }

    const s32 sick = GetSickVillager(npcs, false);
    s32 villagerB = -1;
    s32 villagerC = -1;
    s32 villagerA = -1;
    if (player != NULL) {
        SvPlayerUnk8DFA* request = &player->unk_0x8DFA;
        if (request->Func3097A8()) {
            villagerC = request->unk_0xC;
            villagerB = request->villager;
        }
    }
    if (!unk_0x173C6.Func3097CC()) {
        villagerA = unk_0x173C6.unk_0x16.villager;
    }
    const bool isAprilFools = event::IsActive(event::EVENT_ID_APRIL_FOOLS_DAY);

    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!npc->npc.Func302050()) {
            continue;
        }
        if (npc->unk_0x250E >= 2) {
            continue;
        }
        npc->unk_0x250F = 24;
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record == NULL) {
            continue;
        }
        NpcNmlRecord::Func309828(record, 14, false);
        u8 state;
        if (record->IsNpcNmlRecordUnk44Bit(5) || i == villagerC || i == villagerA) {
            state = 0;
            goto set;
        }
        if (record->IsNpcNmlRecordUnk44Bit(6)) {
            state = 3;
            goto set;
        }
        {
            SvNpc* self = static_cast<u32>(i) < 10 ? &npcs[i] : NULL;
            if (self != NULL && self->Func2FE4C0() && self != NULL && self->Func309A14()) {
                state = 2;
                goto set;
            }
            const s32 partner = Func309A70(record);
            SvNpc* other = static_cast<u32>(partner) < 10 ? &npcs[partner] : NULL;
            if (other != NULL && other->Func2FE4C0() && other != NULL && IsVillagerBirthday(other, NULL) &&
                other->Func309A14()) {
                state = 3;
                goto set;
            }
        }
        if (npc->Func309B70(&today)) {
            // (asleep)
            SvPlayer* current = netgame::IsMultiplePlayer() ? SvGetNetPlayer(netgame::PLAYER_NO_0)
                                                            : Func3091F0(Func3091E4());
            NpcNetShareInfo* info = NpcNetShareInfo::s_pInstance;
            if (current != NULL) {
                if (!current->playerFlags.finishedFirstDay) {
                    state = 2;
                    goto set;
                }
                if (info->aprilFoolsVillager == i) {
                    state = 2;
                    goto set;
                }
                if (Func309C6C(event::EVENT_ID_TOY_DAY, time::GetCurrentDate()) &&
                    !(current->specialMail.unk_0x34 & (1 << i))) {
                    state = 2;
                    goto set;
                }
            }
            SvNpc* self = static_cast<u32>(i) < 10 ? &npcs[i] : NULL;
            if (self != NULL && self->Func2FE4C0() && self != NULL && !netgame::IsMultiPlayer()) {
                SvNpc* town = GetGardenPlus()->data.npcData.villagers.npcs;
                const s32 index = FindVillagerIndex(&self->npc, town, 10);
                NpcNmlRecord* own = Func2FE4A0(index);
                if (own != NULL && own->IsNpcNmlRecordUnk44Bit(5)) {
                    state = 2;
                    goto set;
                }
                if (static_cast<s8>(SvVillagers::FromNpcs(town)->unk_0x19763[0]) != index &&
                    FindBirthdayVillager(index) >= 0 && self->Func309A14() && time::GetCurrentDate()->hour >= 6) {
                    state = 2;
                    goto set;
                }
            }
            state = 23;
            goto set;
        }
        if (sick == i || villagerB == i) {
            state = 2;
            goto set;
        }
        if (npc->status.isBoxed || npc->status.hasMoved) {
            state = 2;
            goto set;
        }
        {
            SvPlayer* current = Func3091F0(Func3091E4());
            if (current != NULL) {
                SvNpc* town = GetGardenPlus()->data.npcData.villagers.npcs;
                const s32 index = FindVillagerIndex(&npc->npc, town, 10);
                const SvNpcHomeHistory* history = Func309D90(npc, &current->playerInfo);
                if (history != NULL) {
                    const bool isMatch = static_cast<s8>(SvVillagers::FromNpcs(town)->unk_0x19762) == index;
                    if (isMatch) {
                        if (!history->flags.unk_0x2_1) {
                            state = 0;
                            goto set;
                        }
                    } else if (history->flags.unk_0x2_1 && !history->flags.unk_0x6_1 && !history->flags.unk_0x6_3) {
                        state = 0;
                        goto set;
                    }
                }
            }
        }
        {
            SvNpc* town = GetGardenPlus()->data.npcData.villagers.npcs;
            const s32 index = FindVillagerIndex(&npc->npc, town, 10);
            SvNpcDataUnk173A4* other = &SvVillagers::FromNpcs(town)->unk_0x173C6;
            if (other->unk_0x16.Func309DC8() && other->unk_0x16.villager == index && !other->Func3097CC() &&
                other->Func309DDC()) {
                state = 2;
                goto set;
            }
        }
        if (isAprilFools && record->IsNpcNmlRecordUnk44Bit(7)) {
            state = 2;
            goto set;
        }
        if (record->IsNpcNmlRecordUnk44Bit(3)) {
            state = 3;
            goto set;
        }
        if (record->IsNpcNmlRecordUnk44Bit(4)) {
            state = 2;
            goto set;
        }
        {
            SvNpcHomeHistory* history = player != NULL ? Func30A1C4(npc, &player->playerInfo) : NULL;
            if (npc->unk_0x250E == 0) {
                state = 0;
                goto set;
            }
            if (player != NULL) {
                if (history == NULL || !history->flags.unk_0x6_7 || !player->playerFlags.finishedFirstDay) {
                    state = 2;
                    goto set;
                }
                SvPlayer* current = Func3091F0(Func3091E4());
                if (current != NULL) {
                    const SvNpcHomeHistory* own = Func309D90(npc, &current->playerInfo);
                    SvTownId* town = &GetGardenData()->townData.townData1;
                    if (own == NULL || !own->flags.unk_0x6_7) {
                        GetGardenPlus()->data.players.GetIndex(current);
                        state = 2;
                        goto set;
                    }
                    if (current->playerFlags.unk_0x5_2 && !IsSameTownId(town, &own->unk_0xC0)) {
                        state = 2;
                        goto set;
                    }
                }
            }
        }
        {
            const s32 kind = kinds.PickRandom();
            if (kind != 0) {
                kinds.Remove(kind);
            }
            switch (kind) {
            case 0:
                state = 2;
                break;
            case 1:
                npc->unk_0x250F = 5;
                ResetUnknown94E948();
                continue;
            case 2:
                state = 6;
                break;
            case 3: {
                // a place that is not one of the rooms 10..20
                BitSet32 states(24, 0);
                Func30A270(&states, 1);
                states.Remove(13);
                states.Remove(14);
                states.Remove(15);
                states.Remove(10);
                states.Remove(11);
                states.Remove(12);
                states.Remove(16);
                states.Remove(17);
                states.Remove(18);
                states.Remove(19);
                states.Remove(20);
                if (states.count <= 0) {
                    state = 2;
                    break;
                }
                npc->unk_0x250F = states.PickRandom();
                if (npc->unk_0x250F == 5) {
                    ResetUnknown94E948();
                }
                continue;
            }
            case 4: {
                // a place that is not 8, 9, 21 or 22
                BitSet32 states(24, 0);
                Func30A270(&states, 1);
                states.Remove(8);
                states.Remove(9);
                states.Remove(21);
                states.Remove(22);
                if (states.count <= 0) {
                    state = 2;
                    break;
                }
                npc->unk_0x250F = states.PickRandom();
                if (npc->unk_0x250F == 5) {
                    ResetUnknown94E948();
                }
                continue;
            }
            default:
                state = 2;
                break;
            }
        }
    set:
        npc->unk_0x250F = state;
    }
}

// (the villager leaves the town, Func3110F4) the villager id goes to the front of the list SvNpcData::unk_0x1765A of the
// villagers that left (newest first; an older entry of the same villager is removed and the list closed up)
// 0x0010D68C (name is ours)
void SvVillagers::PushMovedOutVillager(u16 villagerId)
{
    if (villagerId == 0xFFFF) {
        return;
    }
    u16* ids = unk_0x17656;
    for (u32 i = 0; i < 16; i++) {
        if (ids[i] == villagerId) {
            ids[i] = 0xFFFF;
            u16 copy[16];
            memcpy(copy, ids, sizeof(copy));
            for (u32 j = 0; j < 16; j++) {
                ids[j] = 0xFFFF;
            }
            u32 num = 0;
            for (u32 j = 0; j < 16; j++) {
                if (copy[j] != 0xFFFF) {
                    ids[num++] = copy[j];
                }
            }
            break;
        }
    }
    for (s32 i = 15; i > 0; i--) {
        ids[i] = ids[i - 1];
    }
    ids[0] = villagerId;
}

// (the villager of SvNpcData::unk_0x19766 is boxed up: 0 without a valid villager; else after the days of unk_0x19765,
// or without them after 7 days counted in unk_0x19764 (10 with the state unk_0x2_0 == 2, with a player whose record has
// the band 0 or 1 (then a villager in the state 0 starts again: unk_0x19766 -1 at 10 days or more, the count from 0), or
// in the state 0 with Func30AA74), the villager gets isBoxed and loses unk_0x19766 (2; past the limit the moving-out
// villager is removed, RemoveMovingOutVillager); else 1. days is not used)
// 0x0010D754
s32 SvVillagers::Func10D754(s32 days)
{
    (void)days;
    const u32 index = static_cast<s8>(unk_0x19762);
    SvNpc* npc = index < 10 ? &npcs[index] : NULL;
    if (npc == NULL || !npc->Func2FE4C0()) {
        return 0;
    }
    s32 result = 1;
    const u32 state = npc->status.unk_0x2_0;
    s32 counter = unk_0x19760;
    s32 limit = state == 2 ? 10 : 7;
    bool isFound = false;
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = Func302030(&GetGardenPlus()->data.players, static_cast<u8>(i));
        if (player == NULL) {
            continue;
        }
        const SvNpcHomeHistory* history = Func309D90(npc, &player->playerInfo);
        if (history == NULL) {
            continue;
        }
        const u32 value = history->unk_0xB9_1;
        s32 band;
        for (band = 0; band < 6; band++) {
            if (g_Unknown88FC68[band] <= value) {
                break;
            }
        }
        if (band < 6 && static_cast<u8>(band) <= 1) {
            limit = 10;
            isFound = true;
            if (npc->status.unk_0x2_0 == 0) {
                if (static_cast<u32>(counter) >= 10) {
                    unk_0x19762 = -1;
                    unk_0x19760 = 0;
                }
                counter = 0;
            }
            break;
        }
    }
    if (!isFound && state == 0 && npc->Func30AA74()) {
        limit = 10;
    }
    const s32 rest = static_cast<s8>(unk_0x19761);
    if (rest >= 0 ? rest == 0 : counter >= limit) {
        npc->ClearNpcStatusUnk2_0();
        npc->status.isBoxed = 1;
        npc->status.hasMoved = 0;
        npc->unk_0x250E = 1;
        npc->unk_0x250F = 2;
        unk_0x19762 = -1;
        unk_0x19760 = 0;
        if (counter > limit) {
            unk_0x19760 = 1;
            unk_0x19761 = 0;
            RemoveMovingOutVillager();
        }
        isMovingToAnotherTown = 0;
        result = 2;
    }
    Func30916C(npcs);
    return result;
}

// 0x0010D8CC (name is ours)
void SvVillagers::ResetNpcNmlRecordBits(s32 days)
{
    for (s32 i = 0; i < 10; i++) {
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record == NULL) {
            continue;
        }
        // the ten fields of the bits at 0x1E
        for (s32 field = 0; field < 10; field++) {
            switch (field) {
            case 0:
                record->bits1E = (record->bits1E >> 4) << 4;
                break;
            case 1:
                record->bits1E &= 0xEF;
                break;
            case 2:
                record->bits1E &= 0xDF;
                break;
            case 3:
                record->bits1E &= 0xBF;
                break;
            case 4:
                record->bits1E &= 0x7F;
                break;
            case 5:
                record->bits1F = (record->bits1F >> 1) << 1;
                break;
            case 6:
                record->bits1F &= 0xFD;
                break;
            case 7:
                record->bits1F &= 0xFB;
                break;
            case 8:
                record->bits1F &= 0xC7;
                break;
            case 9:
                record->bits1F &= 0xBF;
                break;
            }
        }
        if (days != 0) {
            Func51E8B8(record);
        }
        if (Func51D728()) {
            NpcNmlRecord::Func309828(record, 18, true);
        }
    }
}

// 0x0010D980 (name is ours)
void SvVillagers::UpdateVillagerRecordsDay(s32 days)
{
    UpdateSicknessDay(npcs, days);
    unk_0x173C6.Func30AAE4(days);
    unk_0x173A0.Func30AAE4(days);
    unk_0x173EC.Func5BC7D4(days);
    unk_0x1764A.Func5BCCCC();
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(static_cast<u8>(i)));
        if (player == NULL || !player->playerInfo.IsValid()) {
            continue;
        }
        player->unk_0x8D4C.Func5BDC5C(days);
        if (days != 0) {
            player->unk_0x8D6C.Func5BE444();
        }
        player->unk_0x8D5C.Func5BDE58(days);
        player->unk_0x8D84.Func30AC84(player, days);
        player->unk_0x8DFA.Func112E48(days, i);
        player->unk_0x8E08.Func5BD81C(days, player);
    }
}

// (clears what Func10E22C sets)
// 0x0010DB28 (name is ours)
void SvVillagers::Func10DB28()
{
    unk_0x196FA = SvFgName::NAME_EMPTY;
    unk_0x19767 = -1;
}

// (the letters of the save number are cleared at all villagers)
// 0x0010DB4C
void SvVillagers::Func10DB4C(u32 saveNo)
{
    for (s32 i = 0; i < 10; i++) {
        SvNpc* npc = GetValidVillager(npcs, i);
        if (npc != NULL && saveNo < 4) {
            npc->letter[saveNo].Clear();
        }
    }
}

// 0x0010DBA0 (name is ours)
void SvVillagers::UpdateVillagersAtHome(bool isNewDay)
{
    if (isNewDay) {
        SvNpc* npc = npcs;
        for (s32 i = 0; i < 10; i++, npc++) {
            if (npc->npc.Func302050() && npc->unk_0x250E == 0) {
                NpcNmlRecord* record = Func2FE4A0(i);
                if (record != NULL) {
                    record->unk_0x44 = 0;
                }
            }
        }
    }
    g_NpcDayState.unk_0x0 = 0;
    // half of the villagers (rounded up) stay at home
    s32 num = 0;
    {
        SvNpc* npc = npcs;
        for (u32 i = 0; i < 10; i++, npc++) {
            if (npc->npc.Func302050()) {
                num++;
            }
        }
    }
    s32 left = static_cast<u32>(num + 1) >> 1;
    SvPlayer* player = Func3091F0(Func3091E4());
    if (isNewDay && player != NULL && player->playerFlags.peteIntroduction &&
        event::IsActive(event::EVENT_ID_PLAYER_BIRTHDAY)) {
        MarkTopVillagersOfYear();
    }
    BitSet32 candidates(10, 0);
    BitSet32 chosen(10, 0);
    event::IsActive(event::EVENT_ID_APRIL_FOOLS_DAY);
    Func110E38(&candidates, &chosen, &left);
    while (chosen.count > left) {
        chosen.Remove(chosen.PickRandom());
    }
    // the chosen ones first, then random candidates
    if (chosen.count != 0) {
        do {
            const s32 index = chosen.GetNth(0);
            chosen.Remove(index);
            SvNpc* npc = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
            if (npc != NULL && npc->Func2FE4C0() && npc != NULL) {
                npc->unk_0x250E = 0;
                candidates.Remove(index);
                left--;
            }
        } while (chosen.count != 0);
    }
    while (left > 0 && candidates.count != 0) {
        const s32 index = candidates.PickRandom();
        SvNpc* npc = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
        if (npc != NULL && npc->Func2FE4C0() && npc != NULL) {
            npc->unk_0x250E = 0;
            candidates.Remove(index);
            left--;
        }
    }
    const u8 event = event::Func308E74();
    bool isEvent = false;
    if (event == event::EVENT_ID_FISHING_TOURNEY || event == event::EVENT_ID_HARVEST_FESTIVAL ||
        event == event::EVENT_ID_FIREWORKS_SHOW || event == event::EVENT_ID_BUG_OFF) {
        isEvent = true;
    }
    s32 villagerA = -1;
    s32 villagerB = -1;
    SvNpcDataUnk173A4* recordA = &unk_0x173C6;
    if (recordA->unk_0x16.Func309DC8() && Func758700(recordA) && !recordA->Func3097CC()) {
        villagerA = recordA->unk_0x16.villager;
    }
    SvNpcDataUnk173A4* recordB = &unk_0x173A0;
    if (recordB->unk_0x16.Func309DC8() && !recordB->Func3097CC()) {
        villagerB = recordB->unk_0x16.villager;
    }
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!npc->npc.Func302050() || npc->unk_0x250E != 0) {
            continue;
        }
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record == NULL) {
            continue;
        }
        if (isEvent) {
            record->unk_0x44 |= 1;
        }
        if (villagerA == i) {
            record->unk_0x44 |= 4;
            if (recordA->Func309DDC()) {
                npc->unk_0x250F = 2;
            }
        }
        if (villagerB == i) {
            record->unk_0x44 |= 2;
        }
    }
    Func10F458();
    if (!isEvent) {
        Func110A7C();
    }
    Func309100();
    Func10F568();
}

// 0x0010DEA0 (name is ours)
void SvVillagers::Func10DEA0()
{
    SvNpcDataUnk173F0* record = &unk_0x173EC;
    if (!record->unk_0x46.Func309DC8()) {
        return;
    }
    if (Func2FF70C(&GetGardenData()->players, &record->unk_0x0) &&
        record->unk_0x46.unk_0x9 == 4 &&
        !record->unk_0x52.IsEmpty()) {
        return;
    }
    record->ClearNpcDataUnk173F0();
}

// 0x0010DF18
void SvVillagers::Func10DF18(u32 saveNo)
{
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (npc->npc.Func302050() && saveNo < 4) {
            ClearStatusPlayerBit(&npc->status, saveNo);
        }
    }
}

// (the villagers that moved in (hasMoved) are boxed and enter the town history, not on December 24; after more than one
// day both bits are cleared again)
// 0x0010DF60 (name is ours)
void SvVillagers::UpdateMovedInVillagers(s32 days)
{
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!npc->npc.Func302050() || !npc->status.hasMoved) {
            continue;
        }
        npc->status.unk_0x1_1 = 0;
        if (!npc->status.isBoxed) {
            if (date->month == 12 && date->day == 24) {
                continue;
            }
            npc->status.isBoxed = 1;
            GetGardenData()->townData.history.AddVillager(i);
            if (days <= 1) {
                continue;
            }
        }
        npc->status.isBoxed = 0;
        npc->status.hasMoved = 0;
    }
}

// (the villagers who are not busy stay at home (unk_0x250F 0), at most three of the free ones go out)
// 0x0010DFE0 (name is ours)
void SvVillagers::UpdateVillagersStayAtHome()
{
    SvNpcDataUnk173A4* recordA = &unk_0x173C6;
    recordA->Func30B3B4();
    SvNpcDataUnk173A4* recordB = &unk_0x173A0;
    recordB->Func30B3B4();
    Func2FE520(-1);
    Func30B458(0);
    NpcNetShareInfo* info = NpcNetShareInfo::s_pInstance;
    if (info != NULL) {
        Func814E7C(info->villagersInTown, false);
    }
    BitSet32 free(10, 0);
    s32 num = 0;
    SvNpcDataUnk173F0* record = &unk_0x173EC;
    bool isRecordSet = false;
    if (record->unk_0x46.unk_0x9 < 4) {
        isRecordSet = true;
    }
    s32 villagerA = -1;
    s32 villagerB = -1;
    if (!recordA->Func3097CC()) {
        villagerA = recordA->unk_0x16.villager;
    }
    if (!recordB->Func3097CC()) {
        villagerB = recordB->unk_0x16.villager;
    }
    s32 villagerC = -1;
    s32 villagerD = -1;
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player != NULL) {
        SvPlayerUnk8DFA* request = &player->unk_0x8DFA;
        if (request->Func3097A8()) {
            villagerC = request->unk_0xC;
        }
        if (player->unk_0x8F77.unk_0x11_6 && !player->unk_0x8F77.unk_0x11_7) {
            villagerD = player->unk_0x8F77.unk_0x11_2;
        }
    }
    for (s32 i = 0; i < 10; i++) {
        if (i == villagerD) {
            continue;
        }
        SvNpc* npc = static_cast<u32>(i) < 10 ? &npcs[i] : NULL;
        if (npc == NULL || !npc->Func2FE4C0() || npc == NULL) {
            continue;
        }
        NpcNmlRecord* nml = Func2FE4A0(i);
        if ((nml != NULL && Func309A70(nml) >= 0) || FindBirthdayVillager(i) >= 0) {
            npc->unk_0x250F = 2;
            continue;
        }
        if (npc->unk_0x250E == 0) {
            if (info != NULL) {
                Func814E98(info->villagersInTown, i);
            }
            npc->unk_0x250F = 0;
            num++;
            if (i == villagerA || i == villagerB || i == villagerC) {
                continue;
            }
            if (isRecordSet && Func757A98(record, i) != 3) {
                continue;
            }
            free.Add(i);
        }
        if (npc->unk_0x250F == 3 || npc->unk_0x250F == 5 || npc->unk_0x250F == 6) {
            npc->unk_0x250F = 2;
        }
    }
    while (num > 3) {
        const s32 index = free.PickRandom();
        SvNpc* npc = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
        if (npc != NULL && npc->Func2FE4C0() && npc != NULL) {
            npc->unk_0x250F = 2;
            free.Remove(index);
            num--;
            if (info != NULL) {
                Func814EC0(info->villagersInTown, index);
            }
        }
    }
    Func1ADB80();
}

// 0x0010E20C (name is ours)
void SvVillagers::Func10E20C()
{
    unk_0x173C6.Func30B4E8();
    unk_0x173A0.Func30B4E8();
}

// (a random villager with a furniture item of the type 1 or 2 (GetFurnitureType) in the room and a random interior item)
// 0x0010E22C (name is ours)
void SvVillagers::Func10E22C()
{
    BitSet32 villagers(10, 0);
    for (s32 i = 0; i < 10; i++) {
        SvNpc* npc = static_cast<u32>(i) < 10 ? &npcs[i] : NULL;
        if (npc == NULL || !npc->Func2FE4C0() || npc == NULL) {
            continue;
        }
        for (s32 j = 0; j < 10; j++) {
            SvFgName item = npc->Func30B5A8(j);
            if (item.Func30B658()) {
                const u32 type = item.GetFurnitureType();
                if (type == 1 || type == 2) {
                    villagers.Add(i);
                    break;
                }
            }
        }
    }
    unk_0x19767 = villagers.PickRandom();
    SvFgNameSet set;
    set.AddInteriorOfPick(5, false, true, true, true);
    SvFgName item = set.PickFgName();
    unk_0x196FA = item.GetFgNameId();
}

// (a copy of Func119010: SvNpcData::unk_0x173A4 (Func30B848 14/15) or unk_0x173CA (16/17) for the villager; host only)
// 0x0010E310 (name is ours)
SvNpcDataUnk173A4* SvVillagers::Func10E310(AcNpcNml* npc)
{
    if (!netgame::IsHost()) {
        return NULL;
    }
    if (npc != NULL && npc->m_pSvNpc != NULL) {
        switch (Func30B848(&npc->m_pSvNpc->npc)) {
        case 14:
        case 15:
            return &unk_0x173A0;
        case 16:
        case 17:
            return &unk_0x173C6;
        }
    }
    return NULL;
}

// 0x0010E35C
bool Func10E35C(u16 villagerId)
{
    for (s32 i = 0; i < 10; i++) {
        if (g_Unknown95D250[i] == villagerId) {
            return true;
        }
    }
    return false;
}

// (the item the villager carries (unk_0x8E6) for the day: the net on the Bug-Off, the fishing rod on the Fishing
// Tourney, the umbrella in the rain; returns 0: nothing to do, 1: it already carries it, 2: it was changed)
// 0x0010E388 (name is ours)
u32 SvVillagers::UpdateVillagerHeldItem(s32 index)
{
    SvPlayer* host = SvGetNetPlayer(static_cast<netgame::PlayerNo>(0));
    if (host != NULL && !host->playerFlags.finishedFirstDay) {
        return 0;
    }
    SvNpc* npc = GetValidVillager(npcs, index);
    if (npc == NULL) {
        return 0;
    }
    SvFgName item(SvFgName::s_Empty);
    SvFgName* held = &npc->unk_0x8E6;
    const u32 place = Func30B9F4(&npc->npc);
    time::GetCurrentDate();
    const u8 event = event::Func308E74();
    const u8 other = Func30BA74();
    switch (event) {
    case event::EVENT_ID_BUG_OFF:
        if (event::IsActive(event)) {
            if (Func309C6C(event, time::GetCurrentDate())) {
                item = SvFgName(SvFgName::NAME_NET);
                goto check;
            }
            goto empty;
        }
        break;
    case event::EVENT_ID_FISHING_TOURNEY:
        if (event::IsActive(event)) {
            if (Func309C6C(event, time::GetCurrentDate())) {
                item = SvFgName(SvFgName::NAME_FISHING_ROD);
                goto check;
            }
            goto empty;
        }
        break;
    case event::EVENT_ID_HALLOWEEN:
        if (event::IsActive(event)) {
            goto empty;
        }
        break;
    case event::EVENT_ID_FIREWORKS_SHOW:
    case event::EVENT_ID_FESTIVALE:
    case event::EVENT_ID_COUNTDOWN:
        if (Func309C6C(event, time::GetCurrentDate())) {
            goto empty;
        }
        if (event == event::EVENT_ID_COUNTDOWN) {
            if (Func309C6C(event, time::GetCurrentDate()) || event::IsAfterEnd(event, time::GetCurrentDate())) {
                goto empty;
            }
        }
        break;
    }
    switch (other) {
    case event::EVENT_ID_NEW_YEARS_DAY:
        if (Func309C6C(other, time::GetCurrentDate())) {
            goto empty;
        }
        break;
    case event::EVENT_ID_BEAN_DAY:
        if (event::IsActive(other)) {
            if (held->IsName(SvFgName::NAME_BEANS) || held->IsEmpty()) {
                return 0;
            }
            goto empty;
        }
        break;
    }
    if (place != 3) {
        goto empty;
    }
    if (BsWeatherRain::GetDropCount() > 0) {
        const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.GetVillagerId());
        if (entry != NULL && entry->race == RACE_FROG) {
            goto empty;
        }
        item = npc->GetNpcUmbrella();
        goto check;
    }
    if (held->GetKind() != item::KIND_UMBRELLA) {
        return 0;
    }
empty:
    item = SvFgName::s_Empty;
check:
    if (Func2FE704(&item, held)) {
        return 1;
    }
    if (item.IsEmpty() || item.Func30BB68()) {
        *held = item;
    }
    return 2;
}

// (a villager with a time capsule of the player is chosen (SvNpcData::unk_0x1744C.unk_0x200) by a chance growing with the days
// since the time capsules; nothing without a free unit in the town)
// 0x0010E694 (name is ours)
void SvVillagers::Func10E694(BitSet32* villagers, bool hasFreeUnit)
{
    if (!hasFreeUnit) {
        return;
    }
    SvTimeCapsuleList* capsules = &unk_0x17448;
    if (!Func75739C(capsules, Func3091F0(Func3091E4())) || event::Func308E74() != event::EVENT_ID_NONE) {
        return;
    }
    BitSet32 set;
    set = *villagers;
    if (!Func757640(capsules, &set)) {
        return;
    }
    const nn::fnd::DateTimeParameters* today = time::GetCurrentDate();
    nn::fnd::DateTimeParameters date;
    s32 chance;
    if (Func757434(capsules, &date)) {
        SvPlayer* player = netgame::Func3038EC(0);
        if (player != NULL) {
            chance = (player->unk_0x8F28 - 7) * 20;
        } else {
            chance = 0;
        }
    } else {
        s32 passed = time::Func2FD4D8(today, &date, true);
        if (passed < 0) {
            passed = 0;
        }
        chance = (passed - 4) * 5;
        if (chance > 50) {
            chance = 50;
        }
    }
    // (signed comparison in the original)
    if (static_cast<s32>(Func2FF638(100)) < chance) {
        const s32 index = set.PickRandom();
        unk_0x17448.unk_0x200 = index;
        villagers->Remove(index);
    }
}

// 0x0010E770 (name is ours)
void SvVillagers::Func10E770()
{
    if (unk_0x172F0_2 < 3) {
        unk_0x172F0_2 = 3;
        unk_0x19766 = 0;
        Func30C3A0(unk_0x17676.unk_0x0.villagerId);
    }
}

// (the day data of the villagers are cleared, then half of the free villagers (at most five) stay at home)
// 0x0010E7A8
void SvVillagers::Func10E7A8()
{
    sickness.Clear();
    unk_0x173A0.ClearNpcDataUnk173A4();
    unk_0x173C6.ClearNpcDataUnk173A4();
    unk_0x173EC.ResetNpcDataUnk173F0();
    ClearNpcDataUnk1744C(&unk_0x17448);
    unk_0x1764A.Func30C5E4();
    unk_0x17676.ClearNpcDataUnk1767A();
    unk_0x185F2.ClearNpcDataUnk1767A();
    ClearNpcDataUnk19574List(unk_0x19570);
    ClearNpcDataUnk19574List(unk_0x19630);
    unk_0x19767 = -1;
    BitSet32 free(10, 0);
    s32 left = 5;
    SvPlayer* player = Func3091F0(Func3091E4());
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!npc->npc.Func302050()) {
            continue;
        }
        npc->unk_0x250E = 1;
        if (!npc->status.isBoxed && !npc->status.hasMoved) {
            free.Add(i);
        }
        if (player != NULL) {
            SvNpcHomeHistory* history = Func30A1C4(npc, &player->playerInfo);
            if (history != NULL) {
                history->unk_0xBA_1 = 0;
                history->unk_0xBA_4 = 0;
            }
        }
    }
    while (left > 0 && free.count != 0) {
        const s32 index = free.PickRandom();
        SvNpc* chosen = GetValidVillager(npcs, index);
        if (chosen != NULL) {
            chosen->unk_0x250E = 0;
            free.Remove(index);
            left--;
        }
    }
    npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (npc->npc.Func302050()) {
            npc->unk_0x250F = npc->unk_0x250E != 0 ? 2 : 0;
        }
    }
    NpcNetPacketMgr::s_pInstance->ClearRecords0To9();
}

// (in a player house: one of the villagers AcNpcIn passes the test of the module function 0x0014FCC8)
// 0x0010E958 (name is ours)
bool Func10E958()
{
    if (!stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent())) {
        return false;
    }
    BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
    if (mgr == NULL) {
        return false;
    }
    for (u32 i = 0; i < 10; i++) {
        AcNpc* npc = mgr->FindNpcByName(i, PROC_AC_NPC_IN);
        if (npc != NULL && Func14FCC8(npc)) {
            return true;
        }
    }
    return false;
}

// (the daily update of the villagers)
// 0x0010EA0C
void SvVillagers::Func10EA0C(s32 days, bool isWhilePlaying)
{
    SvPlayerData* players = &GetGardenData()->players;
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player != NULL) {
            SvPlayerUnk8EBE* data = &player->filledWithFF;
            for (s32 j = 0; j < 11; j++) {
                data->Func5BECC4(player, static_cast<u8>(j), days);
            }
        }
    }
    ResetNpcNmlRecordBits(days);
    ClearBirthdayVillagers();
    for (s32 i = 0; i < 10; i++) {
        SvNpc* npc = GetValidVillager(npcs, i);
        if (npc != NULL && IsVillagerBirthday(npc, NULL)) {
            AddBirthdayVillager(i);
        }
    }
    if (days != 0) {
        const bool wasSet = g_NpcDayState.unk_0x2;
        Func30C97C(days, isWhilePlaying);
        if (wasSet && !isWhilePlaying) {
            Func30B458(1);
        }
        // in December until the 24th the item unk_0x8EA of the villagers of another year is cleared
        nn::fnd::DateTimeParameters date;
        time::Func3004A8(&date);
        if (date.month == 12 && date.day <= 24) {
            SvNpc* npc = npcs;
            for (s32 i = 0; i < 10; i++, npc++) {
                if (npc->unk_0x2490 != date.year) {
                    npc->unk_0x8EA = SvFgName::s_Empty;
                }
            }
        }
        const bool flag = wasSet && isWhilePlaying;
        SvNpc* npc = npcs;
        for (s32 i = 0; i < 10; i++, npc++) {
            if (npc->npc.Func302050()) {
                Func30CCD0(npc, days, flag);
            }
        }
        for (s32 i = 0; i < 4; i++) {
            SvPlayer* player = players->Get(static_cast<u8>(i));
            if (player == NULL || !player->playerInfo.IsValid()) {
                continue;
            }
            u32 villagers = 0;
            if (days > 0 && player->playerInfo.IsValid()) {
                SvNpc* npc = npcs;
                for (s32 j = 0; j < 10; j++, npc++) {
                    if (!npc->npc.Func302050()) {
                        continue;
                    }
                    SvNpcHomeHistory* history = Func30A1C4(npc, &player->playerInfo);
                    if (history == NULL || !history->unk_0x0.IsValid()) {
                        continue;
                    }
                    const u8 band = GetValueBand(history->unk_0xB9_1);
                    if (AnswerPlayerLetters(history->playerLetters, days, band, npc, player)) {
                        villagers |= 1 << j;
                    }
                }
            }
            const u32 index = Func10F1E4(player);
            if (index < 10) {
                villagers |= 1 << index;
            }
            if (isWhilePlaying) {
                Func1119C0(player, villagers);
            }
        }
        npc = npcs;
        for (s32 i = 0; i < 10; i++, npc++) {
            if (!npc->npc.Func302050()) {
                continue;
            }
            for (u32 j = 0; j < 16; j++) {
                SvNpcHomeHistory* history = &npc->home[j];
                if (history != NULL && history->unk_0x0.IsValid()) {
                    history->playerLetters[0].SetWord(g_Unknown88FC64.GetWord());
                    history->playerLetters[1].SetWord(g_Unknown88FC64.GetWord());
                    history->playerLetters[2].SetWord(g_Unknown88FC64.GetWord());
                    history->playerLetters[3].SetWord(g_Unknown88FC64.GetWord());
                }
            }
        }
        Func10E22C();
        if (days > 0) {
            // the villagers give bells to the Public Works Project
            NextPwpAccessor* project = NextPwpAccessor::Get();
            if (Func767228()) {
                SvPlayer* host = netgame::Func3038EC(0);
                if (host != NULL) {
                    u32 bells = 0;
                    for (s32 j = 0; j < 10; j++) {
                        SvNpc* villager = GetValidVillager(npcs, j);
                        if (villager == NULL) {
                            continue;
                        }
                        const SvNpcHomeHistory* history = Func309D90(villager, &host->playerInfo);
                        if (history != NULL && history->unk_0xBC_7) {
                            bells += history->unk_0xB9_1;
                        }
                    }
                    if (static_cast<u32>(project->GetRemainingBells()) > bells && bells != 0) {
                        project->Pay(bells);
                    }
                }
            }
        }
    } else if (g_NpcDayState.unk_0x2) {
        Func30C97C(0, isWhilePlaying);
        SvNpc* npc = npcs;
        for (s32 i = 0; i < 10; i++, npc++) {
            if (npc->npc.Func302050()) {
                Func30CCD0(npc, days, isWhilePlaying);
            }
        }
    }
    {
        SvNpc* npc = npcs;
        for (s32 i = 0; i < 10; i++, npc++) {
            if (!npc->npc.Func302050()) {
                continue;
            }
            NpcNmlRecord* record = npc->FindNpcNmlRecord();
            if (record != NULL) {
                Func30C798(&record->counter.value, npc, NULL);
            }
        }
    }
    netgame::NpcInfo info;
    netgame::CopyNpcInfo(npcs, &info, 0);
    netgame::CloseSession();
    netgame::LoadNpcInfo(&info, static_cast<netgame::PlayerNo>(0));
}

// (the villager leaves the town, Func3110F4; npcs is not used) each player of the town with a record at the villager and
// a band (of unk_0xB9_1) below 5 gets the letter NPC_LETTER_MOVE; the band 0 brings the photo of the villager. A letter
// that cannot be sent is kept for the player (kind 7)
// 0x0010EDD0 (name is ours)
void SvVillagers::SendMoveOutLetters(SvNpc* npc)
{
    (void)npcs;
    SvPlayerData* players = &GetGardenData()->players;
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL) {
            continue;
        }
        const SvPersonalId* id = &player->playerInfo;
        SvNpcHomeHistory* record = Func30A1C4(npc, id);
        if (record == NULL) {
            continue;
        }
        const u8 band = GetValueBand(record->unk_0xB9_1);
        if (band >= 5) {
            continue;
        }
        SvMail mail;
        SvFgName present(SvFgName::s_Empty);
        if (band == 0) {
            present = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_PIC_OF_CYRANO + npc->npc.GetVillagerId()));
        }
        mail.Func30D044(npc->npc.villagerId, id, NPC_LETTER_MOVE, present, -1);
        if (!npc->Func30D88C(&mail, id, 3, 0, NULL)) {
            player->filledWithFF.Func30D960(7, npc->npc.villagerId, !present.IsEmpty(), 0);
        }
    }
}

// 0x0010EEE8 (name is ours)
void SvVillagers::Func10EEE8()
{
    const u32 index = static_cast<s8>(unk_0x19762);
    SvNpc* npc = index < 10 ? &npcs[index] : NULL;
    if (npc == NULL || !npc->Func2FE4C0()) {
        unk_0x19761 = -1;
        return;
    }
    if (static_cast<s8>(unk_0x19761) >= 0) {
        return;
    }
    const s32 days = npc->Func30AA74() ? 10 : 7;
    unk_0x19761 = days - unk_0x19760;
}

// 0x0010F0AC
void SvVillagers::Func10F0AC(s32 days, bool isWhilePlaying)
{
    Func30DC88();
    Func2FE520(-1);
    if (days != 0) {
        if (Func5B7F24(days) && static_cast<s8>(unk_0x19762) < 0) {
            unk_0x19760 = 0;
        }
        Func5B7CA4(days);
        ClearNpcDataUnk19574List(unk_0x19570);
        ClearNpcDataUnk19574List(unk_0x19630);
    }
    Func5BBD8C(&unk_0x17448, days);
    stage::SetOffset(1, 0);
}

// 0x0010F11C (name is ours)
void SvVillagers::Func10F11C()
{
    unk_0x172F0_4 = 1;
    unk_0x172F0_0 = 2;
}

// (unk_0x19764 counts the days up to 127, unk_0x19765 counts down to 0)
// 0x0010F134 (name is ours)
void SvVillagers::Func10F134(u32 days)
{
    u32 count = static_cast<s8>(unk_0x19760) + days;
    if (count > 127) {
        count = 127;
    }
    const s32 left = static_cast<s8>(unk_0x19761);
    unk_0x19760 = count;
    if (left > 0) {
        unk_0x19761 = static_cast<u32>(left) <= days ? 0 : left - days;
    }
}

// (on Valentine's Day the villager of the other gender with the highest unk_0xB9_1 of the player (a random one of equal
// ones) sends the player a letter with chocolate or roses by the band of the value; returns the villager or -1)
// 0x0010F1E4
u32 SvVillagers::Func10F1E4(SvPlayer* player)
{
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    if (date->month != 2 || time::GetCurrentDate()->day != 14 || player == NULL || !player->playerInfo.IsValid()) {
        return -1;
    }
    SvPersonalId* id = &player->playerInfo;
    s32 best = -1;
    u32 most = 0;
    s32 equal = 0;
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!npc->npc.Func302050() || npc->npc.GetNpcGender() == (id->playerData.gender & 1)) {
            continue;
        }
        SvNpcHomeHistory* history = Func30A1C4(npc, id);
        if (history == NULL) {
            continue;
        }
        const u32 value = history->unk_0xB9_1;
        if (static_cast<s32>(most) < static_cast<s32>(value)) {
            equal = 0;
            best = i;
            most = value;
        } else if (most == value) {
            if (Func2FF638(++equal) == 0) {
                best = i;
            }
        }
    }
    if (static_cast<u32>(best) >= 10) {
        return -1;
    }
    const u8 band = GetValueBand(most);
    SvFgName present;
    s32 value;
    switch (band) {
    case 0:
        present = SvFgName(SvFgName::NAME_CHOCOLATE_HEART);
        value = Func2FF638(3);
        break;
    case 1:
        present = SvFgName(SvFgName::NAME_PURPLE_ROSES_2947);
        value = Func2FF638(3) + 3;
        break;
    case 2:
        present = SvFgName(SvFgName::NAME_PINK_ROSES_2945);
        value = Func2FF638(3) + 6;
        break;
    default:
        return -1;
    }
    SvMail mail;
    SvNpc* sender = &npcs[best];
    mail.Func30D044(sender->npc.villagerId, id, 9, present, value);
    if (!sender->Func30D88C(&mail, id, 3, 0, NULL)) {
        player->filledWithFF.Func30D960(8, sender->npc.villagerId, band, 0);
    }
    return best;
}

// (unk_0x19766 becomes the villager, unk_0x19765 -1; bits of the records of all players at the villager are cleared)
// 0x0010F3CC (name is ours)
void SvVillagers::Func10F3CC(s8 index)
{
    unk_0x19761 = -1;
    unk_0x19762 = index;
    SvNpc* npc = GetValidVillager(npcs, index);
    if (npc == NULL) {
        return;
    }
    npc->ClearNpcStatusUnk2_0();
    for (s32 i = 0; i < 16; i++) {
        SvNpcHomeHistoryFlags* flags = &npc->home[i].flags;
        flags->unk_0x2_1 = 0;
        flags->unk_0x2_2 = 0;
        flags->unk_0x6_1 = 0;
        flags->unk_0x6_3 = 0;
    }
    for (u32 i = 0; i < 16; i++) {
        SvNpcHomeHistory* history = &npc->home[i];
        if (history->unk_0x0.IsValid()) {
            history->flags.unk_0x6_5 = 0;
        }
    }
}

// (the villagers that live in the town, are not sick and not in the state of Func30E3E0 are paired at random up to three
// times (the partners unk_0x2515/unk_0x2516 are cleared first))
// 0x0010F458
void SvVillagers::Func10F458()
{
    BitSet32 villagers(10, 0);
    const s32 sick = GetSickVillager(npcs, false);
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (npc->npc.Func302050() && !(npc->status.hasMoved && !npc->status.isBoxed) && !npc->Func30E3E0() &&
            sick != i && !npc->status.isBoxed) {
            villagers.Add(i);
        }
        npc->unk_0x2516 = -1;
        npc->unk_0x2515 = -1;
    }
    if (villagers.count >= 2) {
        PairRandomVillagers(&villagers, false);
        if (villagers.count >= 2) {
            PairRandomVillagers(&villagers, true);
            if (villagers.count >= 2) {
                PairRandomVillagers(&villagers, false);
            }
        }
    }
}

// (on April Fools' Day the villager with a record of the player (unk_0xBC_7) who wakes up first gets the record flag 7;
// on equal times a random one, a personality other than 0 first)
// 0x0010F568
void SvVillagers::Func10F568()
{
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL || !event::IsActive(event::EVENT_ID_APRIL_FOOLS_DAY)) {
        return;
    }
    s32 equal = 0;
    u32 bestPersonality = 8;
    SvPersonalId* id = &player->playerInfo;
    s32 best = -1;
    u32 earliest = 0x1900;
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!npc->npc.Func302050()) {
            continue;
        }
        const SvNpcHomeHistory* history = Func309D90(npc, id);
        if (history == NULL || !history->unk_0xBC_7) {
            continue;
        }
        const u32 personality = Func2FE510(npc);
        // the time the villager wakes up (the night owl ordinance only moves the start of the sleep)
        u32 wake;
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
            wake = s_SleepEndsEarlyBird[personality];
        } else {
            GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance();
            wake = s_SleepHours[personality].end;
        }
        if (wake < earliest) {
            earliest = wake;
            best = i;
            equal = 0;
            bestPersonality = Func2FE510(npc);
        } else if (wake == earliest) {
            const u32 other = Func2FE510(npc);
            if (bestPersonality != 0) {
                if (other == 0) {
                    continue;
                }
            } else if (other != 0) {
                best = i;
                equal = 0;
                bestPersonality = other;
            }
            if (Func2FF638(++equal) == 0) {
                best = i;
            }
        }
    }
    NpcNmlRecord* record = Func2FE4A0(best);
    if (record != NULL) {
        record->SetNpcNmlRecordFlag(7);
    }
}

// 0x0010F678 (name is ours)
void SvVillagers::StartVillagerMoveOut(s32 index, bool isToAnotherTown)
{
    SvNpc* npc = GetValidVillager(npcs, index);
    if (npc == NULL) {
        return;
    }
    if (static_cast<s8>(unk_0x19762) == index) {
        unk_0x19762 = -1;
        unk_0x19760 = 0;
    }
    if (isToAnotherTown) {
        isMovingToAnotherTown = 1;
    } else {
        isMovingToAnotherTown = 0;
    }
    unk_0x19763[0] = index;
    npc->status.isBoxed = 1;
    npc->status.hasMoved = 0;
    npc->status.isBoxed = 1;
    if (isToAnotherTown) {
        npc->Func5B8C58();
    }
    npc->unk_0x250E = 1;
    npc->unk_0x250F = 2;

    NpcNmlRecord* record = Func2FE4A0(index);
    if (record != NULL) {
        record->unk_0x44 = 0;
        record->feeling.Set(0, 0, 0);
    }

    // the partner of the record bits 3/4
    if (FindVillagerWithRecordBit(4) == index) {
        NpcNmlRecord* partner = Func2FE4A0(FindVillagerWithRecordBit(3));
        if (partner != NULL) {
            partner->ClearNpcNmlRecordFlag(3);
        }
        ResetVillagerState3(npcs, FindVillagerWithRecordBit(3));
    }

    // the other villagers marked for the birthday of this one
    for (s32 i = 0; i < 10; i++) {
        if (i == index) {
            continue;
        }
        NpcNmlRecord* other = Func2FE4A0(i);
        for (s32 slot = 0; slot < 2; slot++) {
            if (!other->IsNpcNmlRecordBit(9 + slot)) {
                continue;
            }
            if (slot >= 0 && GetBirthdayVillager(slot) == index) {
                NpcNmlRecord::Func309828(other, 9 + slot, false);
                ResetVillagerState3(npcs, i);
            }
            break;
        }
    }

    // its own birthday mark
    const s32 slot = TakeBirthdaySlot(record);
    if (slot >= 0) {
        BitSet32 all;
        all.num = 10;
        all.count = 10;
        all.bits = 0x3FF;
        Func30BF78(&all, slot);
        Func30C174(&all, slot);
    }

    Bits64 bits = Func30E90C(npc, 2, 0, 0, 0);
    if (!IsBit33(bits.bytes, 4)) {
        SvPlayer* player = Func30EBF0(&GetGardenData()->players, &npc->npc);
        if (player != NULL) {
            SvPlayerUnk8DFA* request = &player->unk_0x8DFA;
            if (request->Func309DC8() && FindVillagerIndex(&npc->npc, npcs, 10) == request->unk_0xC) {
                SetBit33(bits.bytes, 4);
            }
        }
    }

    for (u32 kind = 0; kind < 33; kind++) {
        if (!IsBit33(bits.bytes, kind)) {
            continue;
        }
        switch (kind) {
        case 1:
            Func30ECEC(index, 0);
            break;
        case 2:
            Func30ECEC(index, 1);
            break;
        case 4:
            Func30ECEC(index, 3);
            break;
        case 5:
            Func30ECEC(index, 4);
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12: {
            SvPlayerData* players = &GetGardenData()->players;
            for (s32 p = 0; p < 4; p++) {
                SvPlayer* player = players->Get(static_cast<u8>(p));
                if (player == NULL || !player->playerInfo.IsValid()) {
                    continue;
                }
                SvPlayerUnk8D84* entry = &player->unk_0x8D84;
                if (!entry->unk_0x6C.IsEmpty() && !Func758A18(entry) && Func758790(entry, &npc->npc)) {
                    entry->Func5BEB3C(player);
                }
            }
            break;
        }
        case 13: {
            SvNpcDataUnk1764E* entry = &unk_0x1764A;
            const s32 villager = unk_0x1764A.villager;
            if (villager != -1 && villager == index) {
                Func5BC914(entry);
                entry->Func5BC9B0();
                entry->Func30C5E4();
            }
            break;
        }
        case 14:
        case 15:
            if (!unk_0x173A0.Func3097CC()) {
                unk_0x173A0.Func30B944(0);
            }
            break;
        case 16:
        case 17:
            if (!unk_0x173C6.Func3097CC()) {
                unk_0x173C6.Func30B944(0);
            }
            break;
        case 18:
            if (Func757CA0(&unk_0x173EC)) {
                BsTimeBelWindow::CancelHideAndSeek();
                unk_0x173EC.ClearNpcDataUnk173F0();
            }
            break;
        case 19:
            sickness.Reset(time::GetCurrentDate());
            break;
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
            Func30ECEC(index, 11);
            break;
        }
    }
}

// 0x0010FF58 (name is ours)
void SvVillagers::SendVillagerBirthdayLetters()
{
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    const s32 movingA = static_cast<s8>(unk_0x19763[0]);
    const s32 movingB = static_cast<s8>(unk_0x19762);
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (i == movingB || i == movingA || !npc->npc.Func302050()) {
            continue;
        }
        if (npc->status.hasMoved && !npc->status.isBoxed) {
            continue;
        }
        if (npc->Func30E3E0() || npc->status.hasMoved || npc->status.isBoxed) {
            continue;
        }
        const s32 year = npc->GetNpcBirthdayYear(7, 0, date);
        if (year == -1) {
            continue;
        }
        SvPlayerData* players = &GetGardenData()->players;
        for (s32 p = 0; p < 4; p++) {
            SvPlayer* player = players->Get(static_cast<u8>(p));
            if (player == NULL) {
                continue;
            }
            SvPersonalId* personalId = &player->playerInfo;
            if (!personalId->IsValid()) {
                continue;
            }
            SvNpcHomeHistory* record = Func30A1C4(npc, personalId);
            if (record == NULL || !record->flags.unk_0x6_7) {
                continue;
            }
            if (!player->playerFlags.finishedFirstDay || player->unk_0x8F28 == 0) {
                continue;
            }
            if (record->flags.unk_0x5_1 && GetLetterYears(npc)[static_cast<u8>(p)] == year) {
                continue;
            }
            SvMail mail;
            sead::FixedSafeString<32> file;
            file.format("Mail_%s_Npcbday", AcNpcNml::TalkRcpt::s_PersonalityCodes[Func2FE510(npc)]);
            SvFgName paper = Func30DE0C(Func2FE510(npc));
            // (TODO(merge): the method of the delegate is copied from 0x0088FC90, see g_NpcPhraseDelegate)
            g_NpcPhraseDelegate.mObject = npc;
            const s32 label = Func2FF638(3) + 1;
            mail.Func30DFEC(file.getCString(), label, npc, personalId, &paper, &g_NpcPhraseDelegate);
            u32 kind = 3;
            if (FindBirthdayVillager(i) >= 0) {
                kind = 0;
            }
            if (npc->Func30D88C(&mail, personalId, kind, 1, NULL)) {
                GetLetterYears(npc)[static_cast<u8>(p)] = year;
                record->flags.unk_0x5_1 = 1;
            }
        }
    }
}

// 0x00110218 (name is ours)
void SvVillagers::MarkTopVillagersOfYear()
{
    SvPlayer* player = Func3091F0(Func3091E4());
    const s32 hour = time::GetCurrentDate()->hour;
    SvPlayerHouse* house = GetGardenPlus()->data.townData.playerHouses.Get(SvGetPlayerSaveNo());
    house = Func7172B0(house);
    if (player == NULL || !player->playerFlags.unk_0x12_1 || Func726180(house) == 0 || hour < 6 || hour > 23 ||
        time::GetCurrentDate()->year == player->unk_0x8F2A) {
        return;
    }

    const s32 sick = GetSickVillager(npcs, false);
    sead::CheckedArray<s32, VILLAGER_NUM> values;
    BitSet32 candidates;
    candidates.num = VILLAGER_NUM;
    candidates.bits = 0;
    candidates.count = 0;
    BitSet32 birthdays;
    birthdays.num = VILLAGER_NUM;
    birthdays.bits = 0;
    birthdays.count = 0;
    SvNpc* npc = npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++, npc++) {
        if (!npc->npc.Func302050()) {
            continue;
        }
        const SvNpcHomeHistory* record = Func309D90(npc, &player->playerInfo);
        if (record == NULL || sick == i || npc->status.isBoxed || npc->status.hasMoved) {
            continue;
        }
        values[i] = record->unk_0xB9_1;
        AddBit(&candidates, i);
        if (FindBirthdayVillager(i) >= 0) {
            AddBit(&birthdays, i);
        }
    }
    if (candidates.count < 3) {
        return;
    }

    s32 picks[3] = {-1, -1, -1};
    for (s32 k = 0; k < 3; k++) {
        s32 max = 0;
        u32 ties = 0;
        for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
            if (!(static_cast<u32>(i) < candidates.num && (candidates.bits & (1 << i)))) {
                continue;
            }
            // the first one has no birthday today
            if (k == 0 && static_cast<u32>(i) < birthdays.num && (birthdays.bits & (1 << i))) {
                continue;
            }
            if (values[i] > max) {
                picks[k] = i;
                max = values[i];
                ties = 0;
            } else if (values[i] == max) {
                ties++;
                if (Func2FF638(ties) == 0) {
                    picks[k] = i;
                }
            }
        }
        if (picks[k] < 0) {
            return;
        }
        RemoveBit(&candidates, picks[k]);
    }

    NpcNmlRecord* first = Func2FE4A0(picks[0]);
    if (first == NULL) {
        return;
    }
    first->SetNpcNmlRecordFlag(5);
    NpcNmlRecord* second = Func2FE4A0(picks[1]);
    if (second == NULL) {
        first->ClearNpcNmlRecordFlag(5);
        return;
    }
    second->SetNpcNmlRecordFlag(6);
    NpcNmlRecord* third = Func2FE4A0(picks[2]);
    if (third == NULL) {
        first->ClearNpcNmlRecordFlag(5);
        second->ClearNpcNmlRecordFlag(6);
        return;
    }
    third->SetNpcNmlRecordFlag(6);
}

// 0x00110448 (name is ours)
void SvVillagers::Func110448()
{
    s32 pick = -1;
    const s32 excluded2 = static_cast<s8>(unk_0x19765);
    const s32 excluded1 = static_cast<s8>(unk_0x19763[1]);
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    time::Func30A5AC(&date, 7, 0, 0, 0);
    BitSet32 preferred;
    preferred.num = VILLAGER_NUM;
    preferred.bits = 0;
    preferred.count = 0;
    BitSet32 candidates;
    candidates.num = VILLAGER_NUM;
    candidates.bits = 0;
    candidates.count = 0;
    SvNpc* npc = npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++, npc++) {
        if (i == excluded1 || i == excluded2 || !npc->npc.Func302050()) {
            continue;
        }
        if (npc->status.hasMoved && !npc->status.isBoxed) {
            continue;
        }
        if (npc->Func30E3E0()) {
            continue;
        }
        Bits64 bits = Func30E90C(npc, 2, 0, 0, 1);
        if (CountBits33(bits.bytes, 1) != 0) {
            continue;
        }
        if (npc->GetNpcBirthdayYear(7, 0, &date) != -1) {
            continue;
        }
        AddBit(&candidates, i);
        if (npc->unk_0x2508 != 4 && npc->unk_0x2508 != 5) {
            AddBit(&preferred, i);
        }
    }
    if (preferred.count != 0) {
        pick = preferred.PickRandom();
    } else if (candidates.count != 0) {
        pick = candidates.PickRandom();
    }
    Func10F3CC(pick);
}

// 0x00110580 (name is ours)
void SvVillagers::Func110580(BitSet32* villagers)
{
    const s32 index = static_cast<s8>(unk_0x17448.unk_0x200);
    if (index != -1) {
        NpcNmlRecord* record = Func2FE4A0(index);
        if (record != NULL) {
            record->unk_0x24 = 3;
        }
    }

    if (event::Func308E74() == event::EVENT_ID_NONE && FriendList::s_pInstance->m_FriendNum != 0) {
        SvPlayer* player = Func3091F0(Func3091E4());
        if (player != NULL && !player->unk_0x8E08.Func309DC8()) {
            SvPlayerData* players = &GetGardenPlus()->data.players;
            bool hasBit6 = false;
            bool hasBit7 = false;
            for (s32 i = 0; i < 4; i++) {
                SvPlayer* other = Func302030(players, static_cast<u8>(i));
                if (other != NULL) {
                    if (other->playerFlags.unk_0xC_6) {
                        hasBit6 = true;
                    }
                    if (other->playerFlags.unk_0xC_7) {
                        hasBit7 = true;
                    }
                }
            }
            if ((hasBit6 & hasBit7) && Func2FF638(100) < 20) {
                AssignRandomVillagerState(villagers, 20);
            }
        }
    }

    if (event::Func308E74() == event::EVENT_ID_NONE && Func30BA74() == event::EVENT_ID_NONE &&
        !unk_0x173EC.unk_0x46.Func309DC8() && Func2FF638(100) < 25) {
        AssignRandomVillagerState(villagers, 18);
    }
}

// 0x00110668 (name is ours)
void SvVillagers::SendNpcBirthdayLetters(bool isClearSent)
{
    if (isClearSent) {
        SvNpc* npc = npcs;
        for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++, npc++) {
            if (!npc->npc.Func302050()) {
                continue;
            }
            for (u32 j = 0; j < HOME_HISTORY_NUM; j++) {
                SvNpcHomeHistory* history = j < HOME_HISTORY_NUM ? &npc->home[j] : NULL;
                if (history != NULL) {
                    history->flags.unk_0x7_3 = 0;
                }
            }
        }
    }

    SvPlayerData* players = &GetGardenPlus()->data.players;
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    time::Func308EF0(&date);
    for (s32 p = 0; p < 4; p++) {
        if (unk_0x196F2[static_cast<u8>(p)] == date.year) {
            continue;
        }
        bool isSent = false;
        SvPlayer* player = Func302030(players, static_cast<u8>(p));
        if (player == NULL || !IsPlayerBirthday(player, &date)) {
            continue;
        }

        // the two villagers with the highest value unk_0x3_1 (ties: by chance)
        BirthdayPick picks[2] = {{10, 0}, {10, 0}};
        s32 num = 0;
        SvPersonalId* personalId = &player->playerInfo;
        for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
            SvNpc* npc = &npcs[i];
            if (!npc->npc.Func302050()) {
                continue;
            }
            SvPlayer* birthdayPlayer = player;
            if (birthdayPlayer == NULL) {
                birthdayPlayer = Func3091F0(Func3091E4());
                if (birthdayPlayer == NULL) {
                    continue;
                }
            }
            const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
            if (!IsPlayerBirthday(birthdayPlayer, now) || now->hour < 6) {
                continue;
            }
            const SvNpcHomeHistory* record = Func309D90(npc, &birthdayPlayer->playerInfo);
            if (record == NULL || !record->flags.unk_0x6_7 || record->flags.unk_0x5_2 ||
                GetValueBand(record->flags.unk_0x3_1) > 3) {
                continue;
            }
            SvNpc* townNpcs = GetTownVillagers();
            const s32 index = FindVillagerIndex(&npc->npc, townNpcs, VILLAGER_NUM);
            if (index < 0 || Func2FE4A0(index) == NULL || record->flags.unk_0x8_1 || record->flags.unk_0x8_2) {
                continue;
            }
            if (FindBirthdayVillager(index) >= 0 || npc->status.isBoxed || GetSickVillager(townNpcs, false) == index) {
                continue;
            }
            NpcNmlRecord* nmlRecord = Func2FE4A0(i);
            if (nmlRecord == NULL || nmlRecord->IsNpcNmlRecordUnk44Bit(5) || nmlRecord->IsNpcNmlRecordUnk44Bit(6)) {
                continue;
            }
            const SvNpcHomeHistory* history = Func30A1C4(npc, personalId);
            if (history == NULL) {
                continue;
            }
            const s32 value = history->flags.unk_0x3_1;
            if (GetValueBand(value) > 2) {
                continue;
            }
            if (num == 0) {
                picks[0].index = i;
                picks[0].value = value;
                num = 1;
            } else if (num == 1) {
                s32 slot = 1;
                if (picks[0].value < value || (picks[0].value == value && Func2FF638(2) == 0)) {
                    picks[1] = picks[0];
                    slot = 0;
                }
                picks[slot].index = i;
                picks[slot].value = value;
                num = 2;
            } else if (picks[0].value < value || (picks[0].value == value && Func2FF638(2) == 0)) {
                picks[1] = picks[0];
                picks[0].index = i;
                picks[0].value = value;
            } else if (picks[1].value < value || (picks[1].value == value && Func2FF638(2) == 0)) {
                picks[1].index = i;
                picks[1].value = value;
            }
        }

        for (s32 k = 0; k < num; k++) {
            SvNpc* npc = GetVillagerAt(npcs, picks[k].index);
            if (npc == NULL || !npc->Func2FE4C0()) {
                continue;
            }
            SvMail mail;
            sead::FixedSafeString<32> file;
            file.format("Mail_%s_Bday", AcNpcNml::TalkRcpt::s_PersonalityCodes[Func2FE510(npc)]);
            SvFgName paper = Func30DE0C(Func2FE510(npc));
            // (the callback is set but not passed; TODO(merge): its method is SvNpc::SetBirthdayWords, see
            // g_NpcPhraseDelegate)
            SetNpcPhraseDelegate(npc);
            const s32 label = Func2FF638(3) + 1;
            mail.Func30DFEC(file.getCString(), label, npc, personalId, &paper, NULL);
            mail.Func769154(PickVillagerGift(1, NULL, 0), 1);
            if (npc->Func30D88C(&mail, personalId, 5, 1, NULL)) {
                SvNpcHomeHistory* sent = Func30A1C4(npc, personalId);
                if (sent != NULL) {
                    sent->flags.unk_0x7_3 = 1;
                }
                isSent = true;
            }
        }
        if (isSent) {
            Func5B7F10(static_cast<u8>(p), date.year);
        }
    }
}

// 0x00110A7C (name is ours)
void SvVillagers::Func110A7C()
{
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL || player->unk_0x8F77.unk_0x1_0 || !player->playerFlags.finishedFirstDay) {
        return;
    }
    if (event::HasActiveEvent(true) || event::IsActive(36)) {
        return;
    }
    if (event::IsActive(35) && static_cast<u32>(Func30FCCC()) < 10) {
        return;
    }
    if (Func2FF638(100) >= 10) {
        return;
    }

    // the villagers with a partner (unk_0x2515)
    BitSet32 villagers;
    villagers.num = VILLAGER_NUM;
    villagers.bits = 0;
    villagers.count = 0;
    SvNpc* npc = npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++, npc++) {
        NpcNmlRecord* record = Func2FE4A0(i);
        if (!npc->npc.Func302050() || npc->status.isBoxed || npc->status.hasMoved) {
            continue;
        }
        Bits64 bits = Func30E90C(npc, 0, 1, 0, 0);
        if (CountBits33(bits.bytes, 1) != 0) {
            continue;
        }
        if (record == NULL || record->unk_0x44 != 0 || npc->Func309B70(NULL) || npc->unk_0x2515 == -1) {
            continue;
        }
        AddBit(&villagers, i);
    }
    const s32 sick = GetSickVillager(npcs, false);
    if (static_cast<u32>(sick) < VILLAGER_NUM) {
        RemoveBit(&villagers, sick);
    }
    if (villagers.count < 2) {
        return;
    }

    // a random pair of a villager and its partner (both in the set)
    bool isFound = false;
    s32 first = -1;
    s32 second = -1;
    npc = npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++, npc++) {
        if (!(static_cast<u32>(i) < villagers.num && (villagers.bits & (1 << i)))) {
            continue;
        }
        if (isFound && Func2FF638(100) >= 50) {
            continue;
        }
        if (Func2FF638(100) < 50) {
            first = i;
            second = npc->unk_0x2515;
        } else {
            second = i;
            first = npc->unk_0x2515;
        }
        if (static_cast<u32>(first) < villagers.num && (villagers.bits & (1 << first)) &&
            static_cast<u32>(second) < villagers.num && (villagers.bits & (1 << second))) {
            villagers.bits &= ~(1 << first);
            if (villagers.bits & (1 << second)) {
                villagers.bits &= ~(1 << second);
            }
            if (isFound) {
                break;
            }
            isFound = true;
        } else {
            RemoveBit(&villagers, first);
            RemoveBit(&villagers, second);
            first = -1;
            second = -1;
        }
    }
    if (first == -1 || second == -1) {
        return;
    }

    SvNpc* firstNpc = GetVillagerAt(npcs, first);
    if (firstNpc == NULL || !firstNpc->Func2FE4C0()) {
        firstNpc = NULL;
    }
    SvNpc* secondNpc = GetVillagerAt(npcs, second);
    if (secondNpc == NULL || !secondNpc->Func2FE4C0()) {
        secondNpc = NULL;
    }
    NpcNmlRecord* firstRecord = Func2FE4A0(first);
    NpcNmlRecord* secondRecord = Func2FE4A0(second);
    if (firstNpc == NULL || secondNpc == NULL || firstRecord == NULL || secondRecord == NULL) {
        return;
    }
    firstNpc->unk_0x250F = 2;
    secondNpc->unk_0x250F = 3;
    firstRecord->SetNpcNmlRecordFlag(4);
    secondRecord->SetNpcNmlRecordFlag(3);
}

// 0x00110CFC (name is ours)
void SvVillagers::UpdateNpcDailyStates(s32 days)
{
    ClearNpcTopics(true);
    unk_0x17448.unk_0x200 = 0xFF;
    if (event::IsActive(2) || event::IsActive(36)) {
        return;
    }
    BitSet32 villagers = Func310334();
    if (days != 0) {
        RollSickness(npcs, &villagers, days);
        // a free unit in the town (an empty item, not HasPart95E93E or IsAttribute02_03_04_A2_A5_F8)
        bool hasFreeUnit = false;
        Field* field = stage::GetField(FIELD_NAME_TOWN);
        if (field != NULL) {
            for (s32 z = 16; z < 80; z++) {
                for (s32 x = 16; x < 96; x++) {
                    const SvFgName* item = field->GetFg(x, z, 0);
                    if (item != NULL && !FdInfo::HasPart95E93E(x, z, FIELD_NAME_TOWN) &&
                        !FdInfo::IsAttribute02_03_04_A2_A5_F8(x, z, FIELD_NAME_TOWN) && item->IsEmpty()) {
                        hasFreeUnit = true;
                        goto found;
                    }
                }
            }
        }
    found:
        Func10E694(&villagers, hasFreeUnit);
        Func10CBD0(&villagers, hasFreeUnit);
    }
    Func110580(&villagers);
    Func3104EC(&villagers);
    Func31055C();
}

// 0x00110DD4 (name is ours)
void SvVillagers::Func110DD4()
{
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL) {
        return;
    }
    SvPersonalId* personalId = &player->playerInfo;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        SvNpc* npc = &npcs[i];
        if (!npc->npc.Func302050()) {
            continue;
        }
        SvNpcHomeHistory* history = Func30A1C4(npc, personalId);
        if (history == NULL || !history->unk_0x0.IsValid() || !history->flags.unk_0x4_7) {
            continue;
        }
        history->flags.unk_0x4_7 = 0;
        history->flags.unk_0x0_7 = 1;
    }
}

// 0x00110E38 (name is ours)
void SvVillagers::Func110E38(BitSet32* candidates, BitSet32* chosen, s32* left)
{
    const s32 special = Func30FCCC();
    SvNpc* npc = npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++, npc++) {
        if (!npc->npc.Func302050()) {
            continue;
        }
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record != NULL) {
            const u32 old = record->unk_0x44;
            record->unk_0x44 = 0;
            if (i == special) {
                record->unk_0x44 = 0x20;
            }
            if ((old >> 6) & 1) {
                record->unk_0x44 |= 0x40;
            }
        }
        if (i == special) {
            (*left)--;
            npc->unk_0x250E = 0;
            continue;
        }

        // 0: a candidate that is chosen, 1: none, 2: a candidate
        s32 state;
        if (!npc->npc.Func302050()) {
            state = 2;
            goto add;
        }
        {
            SvNpc* townNpcs = GetTownVillagers();
            const s32 index = FindVillagerIndex(&npc->npc, townNpcs, VILLAGER_NUM);
            if (FindBirthdayVillager(index) >= 0 && npc->Func309A14()) {
                state = 1;
                goto set;
            }
            if (npc->status.isBoxed || npc->status.hasMoved) {
                state = 1;
                goto set;
            }
            SvPlayer* current = SvGetCurrentPlayer();
            if (current != NULL) {
                SvPlayerUnk8DFA* request = &current->unk_0x8DFA;
                if (request->Func3097A8()) {
                    if (request->unk_0xC == index) {
                        state = 0;
                        goto add;
                    }
                    if (request->villager == index) {
                        state = 1;
                        goto set;
                    }
                }
            }
            SvNpcDataUnk173A4* data = NULL;
            switch (SvVillagers::FromNpcs(townNpcs)->Func30B848(&npc->npc)) {
            case 14:
            case 15:
                data = &SvVillagers::FromNpcs(townNpcs)->unk_0x173A0;
                break;
            case 16:
            case 17:
                data = &SvVillagers::FromNpcs(townNpcs)->unk_0x173C6;
                break;
            }
            if (data != NULL) {
                state = 0;
                goto add;
            }
            if (GetSickVillager(townNpcs, false) == index) {
                state = 1;
                goto set;
            }
            state = 2;
            SvPlayer* player = Func3091F0(Func3091E4());
            if (player != NULL) {
                townNpcs = GetTownVillagers();
                const s32 townIndex = FindVillagerIndex(&npc->npc, townNpcs, VILLAGER_NUM);
                const SvNpcHomeHistory* history = Func309D90(npc, &player->playerInfo);
                if (history != NULL) {
                    const bool isSelected = static_cast<s8>(SvVillagers::FromNpcs(townNpcs)->unk_0x19762) == townIndex;
                    if (isSelected) {
                        if (!history->flags.unk_0x2_1) {
                            state = 0;
                        }
                    } else if (history->flags.unk_0x2_1 && !history->flags.unk_0x6_1 && !history->flags.unk_0x6_3) {
                        state = 0;
                    }
                }
            }
        }
    add:
        AddBit(candidates, i);
        npc->unk_0x250E = 1;
        if (state == 0) {
            AddBit(chosen, i);
        }
        continue;
    set:
        npc->unk_0x250E = state;
    }
}

// 0x00111064 (name is ours)
void SvVillagers::Func111064()
{
    if (event::IsActive(2) || event::IsActive(36)) {
        return;
    }
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    nn::fnd::DateTimeParameters date = *Func51E368();
    time::AddHours(&date, 1);
    if (!Func2FB6DC(*now, date)) {
        return;
    }
    ClearNpcTopics(false);
    BitSet32 villagers = Func310334();
    // only the villagers without a topic
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        if (!(static_cast<u32>(i) < villagers.num && (villagers.bits & (1 << i)))) {
            continue;
        }
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record != NULL && record->unk_0x24 == 33) {
            continue;
        }
        RemoveBit(&villagers, i);
    }
    Func3104EC(&villagers);
    Func31055C();
}

// 0x00111114 (name is ours)
bool SvVillagers::Func111114(s32* outIndex, SvFgName* outItem)
{
    *outIndex = -1;
    *outItem = SvFgName::s_Empty;

    // a random villager (not moved or boxed, not sick)
    BitSet32 villagers;
    villagers.num = VILLAGER_NUM;
    villagers.bits = 0;
    villagers.count = 0;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        SvNpc* npc = &npcs[i];
        if (npc->npc.Func302050() && !npc->status.hasMoved && !npc->status.isBoxed) {
            AddBit(&villagers, i);
        }
    }
    const s32 sick = GetSickVillager(npcs, false);
    if (sick != -1) {
        RemoveBit(&villagers, sick);
    }
    if (villagers.count == 0) {
        return false;
    }
    *outIndex = villagers.PickRandom();
    SvNpc* npc = GetVillagerAt(npcs, *outIndex);
    if (npc == NULL || !npc->Func2FE4C0()) {
        *outIndex = -1;
        return false;
    }

    // the furniture slots of the villager that may be given away (0..9, 14 = 10, 15 = 11, the four of Func31082C = 12..15)
    BitSet32 slots;
    slots.num = 16;
    slots.bits = 0;
    slots.count = 0;
    s32 num = 0;
    SvFgName item;
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.GetVillagerId());
    for (s32 i = 0; i < 10; i++) {
        item = npc->Func30B5A8(i);
        if (!item.Func30B658()) {
            continue;
        }
        num++;
        if (Func310588(entry, i) || !Func3105F8(&item, 0) || item.Func3107F4() || item.Func3054B8() >= 3) {
            continue;
        }
        AddBit(&slots, i);
    }
    item = npc->GetNpcFurniture14();
    if (item.Func30B658()) {
        num++;

        if ((entry == NULL || !entry->unk21_7) && Func3105F8(&item, 0) && !item.Func3107F4()) {
            AddBit(&slots, 10);
        }
    }
    item = npc->GetNpcFurniture15();
    if (item.Func30B658()) {
        num++;
        // (the bit of Func112798)
        if ((entry == NULL || !entry->unk21_6) && Func3105F8(&item, 0) && !item.Func3107F4()) {
            AddBit(&slots, 11);
        }
    }
    for (s32 i = 0; i < 4; i++) {
        item = npc->Func31082C(i);
        if (!item.Func30B658()) {
            continue;
        }
        num++;
        if (Func3105F8(&item, 0) && !item.Func3107F4()) {
            AddBit(&slots, 12 + i);
        }
    }

    const u32 personality = Func2FE510(npc);
    s32 slot;
    if (personality == 3 || personality == 4 || personality == 6 || personality == 7) {
        if (num < 6) {
            goto other;
        }
        slot = slots.PickRandom();
        if (slot < 0) {
            goto other;
        }
    } else {
        if (Func2FF638(100) < 5) {
            goto group;
        }
        if (num >= 8) {
            slot = slots.PickRandom();
            if (slot >= 0) {
                goto give;
            }
        }
        if (Func2FF638(100) < 30) {
            goto group;
        }
        goto other;
    }
give:
    // the item of the slot is given away
    *outItem = npc->Func310880(slot);
    npc->Func112D48(slot, &SvFgName::s_Empty, 0);
    return true;

group:
    {
        // a random item of the group 138
        SvFgNameSet set;
        set.SetupFgNameSet(138);
        *outItem = set.PickFgName();
        return true;
    }

other:
    {
        // a random item of the kind 5 that the villager does not have
        SvFgNameSet set;
        set.AddOfKind(5, 5, false);
        for (s32 i = 0; i < 10; i++) {
            item = npc->Func30B5A8(i);
            if (item.Func30B658()) {
                set.RemoveFgName(&item);
            }
        }
        for (s32 i = 0; i < 4; i++) {
            item = npc->Func31082C(i);
            if (item.Func30B658()) {
                set.RemoveFgName(&item);
            }
        }
        item = npc->GetNpcFurniture14();
        if (item.Func30B658()) {
            set.RemoveFgName(&item);
        }
        item = npc->GetNpcFurniture15();
        if (item.Func30B658()) {
            set.RemoveFgName(&item);
        }
        for (u32 i = 0; i < 4; i++) {
            const SvFgName* group1 = i < 4 ? &npc->unk_0x8C6[i] : NULL;
            if (group1 != NULL && group1->Func30B658()) {
                set.RemoveFgName(group1);
            }
        }
        *outItem = set.PickFgName();
        return !outItem->IsEmpty();
    }
}

// 0x00111624 (name is ours)
void SvVillagers::AddNewVillagers(const SvTownId* town)
{
    ClearVillagers();
    // the villagers that moved to this town from another one (bits of the ids) are used already
    const u8* moved = reinterpret_cast<const u8*>(SvGetMovePlayerPlsNpcInfo());
    if (moved != NULL) {
        for (u16 id = 0; id < VILLAGER_ID_NUM; id++) {
            const u32 byte = id >> 3;
            const u32 bit = 1 << (id & 7);
            if (!(moved[byte] & bit)) {
                continue;
            }
            if (id < VILLAGER_ID_NUM && byte < 50) {
                unk_0x196FC[byte] |= bit;
                unk_0x1972E[byte] |= bit;
            }
        }
    }
    g_NpcDayState.unk_0x2 = true;

    BitSet32 personalities;
    personalities.num = PERSONALITY_NUM;
    personalities.bits = 0;
    personalities.count = 0;
    for (u32 n = 0; n < 5; n++) {
        // the number of the villagers of each personality
        u32 counts[PERSONALITY_NUM] = {0};
        for (u32 i = 0; i < VILLAGER_NUM; i++) {
            const SvNpc* npc = &npcs[i];
            if (npc->npc.Func302050() && Func2FE510(npc) < PERSONALITY_NUM) {
                counts[Func2FE510(npc)]++;
            }
        }
        // the personalities with the fewest villagers (not 3 and 7; all others but them when there is none)
        personalities.Clear();
        u32 min = 0xFFFFFFFF;
        for (u32 p = 0; p < PERSONALITY_NUM; p++) {
            if (EXCLUDED_PERSONALITIES & (1 << p)) {
                continue;
            }
            if (counts[p] < min) {
                SetBitsInline(&personalities, 1 << p);
                min = counts[p];
            } else if (counts[p] == min) {
                AddBit(&personalities, p);
            }
        }
        if (personalities.count == 0) {
            SetBitsInline(&personalities, 0x77);
        }
        // a new villager of one of them (in the first empty slot or one of the state 6)
        BitSet32 left;
        left = personalities;
        VillagerQuery query;
        query.npcs = npcs;
        query.num = VILLAGER_NUM;
        while (left.count > 0) {
            const u32 personality = left.PickRandom();
            if (personality >= PERSONALITY_NUM) {
                break;
            }
            query.personality = personality;
            const u16 id = query.PickNewVillager(unk_0x196FC, true);
            if (id == 0xFFFF) {
                RemoveBit(&left, personality);
                continue;
            }
            SvNpc* slot = FindFreeVillagerSlot(npcs, true);
            if (slot != NULL) {
                slot->InitVillager(id, 0, town);
                if (id < VILLAGER_ID_NUM && (id >> 3) < 50) {
                    unk_0x196FC[id >> 3] |= 1 << (id & 7);
                    unk_0x1972E[id >> 3] |= 1 << (id & 7);
                }
            }
            break;
        }
    }
}

// 0x001118A0 (name is ours)
bool SvVillagers::RemoveMovingOutVillager()
{
    bool result = false;
    const s8 index = unk_0x19763[0];
    if (index >= 0) {
        SvNpc* npc = GetVillagerAt(npcs, index);
        if (npc != NULL && npc->Func2FE4C0() && npc != NULL) {
            if (GetMoveState(npc) == 0) {
                Func310C48(GetGardenData()->GetNpcData()->unk_0x1976C, npc);
            }
            Func3110F4(static_cast<s8>(unk_0x19763[0]), npc, true);
            result = true;
        }
        unk_0x19763[0] = -1;
    }
    s32 i;
    for (i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        SvNpc* npc = &npcs[i];
        if (!npc->npc.Func302050()) {
            continue;
        }
        if ((npc->status.isBoxed && !npc->status.hasMoved) || npc->Func3111FC()) {
            break;
        }
    }
    if (i >= static_cast<s32>(VILLAGER_NUM)) {
        i = -1;
    }
    SvNpc* npc = GetVillagerAt(npcs, i);
    if (npc == NULL || !npc->Func2FE4C0() || npc == NULL) {
        return result;
    }
    const u32 state = GetMoveState(npc);
    if (state != 0) {
        unk_0x19760 = 1;
        unk_0x19761 = 0;
    }
    if (static_cast<s8>(unk_0x19760) < 1) {
        return result;
    }
    if (state == 0) {
        Func310C48(GetGardenData()->GetNpcData()->unk_0x1976C, npc);
    }
    unk_0x19762 = -1;
    Func3110F4(i, npc, false);
    return true;
}

// 0x001119C0 (name is ours)
void SvVillagers::Func1119C0(SvPlayer* player, u32 villagers)
{
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    // not in December and not up to the 10th of January
    if (date->month == 12 || (date->month == 1 && date->day <= 10)) {
        return;
    }
    SvPersonalId* personalId = &player->playerInfo;
    if (!personalId->IsValid()) {
        return;
    }
    // not in the week before and after the birthday of the player
    if (player->playerFlags.unk_0x5_3) {
        nn::fnd::DateTimeParameters birthday;
        if (!event::IsLeapYear(date->year) && player->birthMonth == 2 && player->birthDay == 29) {
            birthday = event::MakeDateTime(date->year, 2, 28, 0, 0, 0, 0);
        } else {
            birthday = event::MakeDateTime(date->year, player->birthMonth, player->birthDay, 0, 0, 0, 0);
        }
        nn::fnd::DateTimeParameters end = *date;
        time::Func30A5AC(&end, 7, 0, 0, 0);
        nn::fnd::DateTimeParameters begin = *date;
        time::Func30A5AC(&begin, -7, 0, 0, 0);
        if (IsDateInRange(birthday, begin, end)) {
            return;
        }
    }
    if (player->unk_0x8F38 - 1 >= 10) {
        return;
    }

    // the candidates: villagers that are not sick, not the ones of unk_0x19766 or moving out, not in villagers, with a
    // record of the player in a band up to 2 whose date3 is unset or (by chance) long enough ago
    BitSet32 candidates;
    candidates.num = VILLAGER_NUM;
    candidates.bits = 0;
    candidates.count = 0;
    const s32 sick = GetSickVillager(npcs, false);
    const s32 excluded = static_cast<s8>(unk_0x19762);
    s32 movingOut;
    for (movingOut = 0; movingOut < static_cast<s32>(VILLAGER_NUM); movingOut++) {
        SvNpc* npc = &npcs[movingOut];
        if (!npc->npc.Func302050()) {
            continue;
        }
        if ((npc->status.isBoxed && !npc->status.hasMoved) || npc->Func3111FC()) {
            break;
        }
    }
    if (movingOut >= static_cast<s32>(VILLAGER_NUM)) {
        movingOut = -1;
    }
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        SvNpc* npc = GetVillagerAt(npcs, i);
        if (npc == NULL || !npc->Func2FE4C0() || npc == NULL || !npc->npc.Func302050()) {
            continue;
        }
        if (i == sick || i == excluded || i == movingOut) {
            continue;
        }
        const u32 bit = 1 << i;
        if (villagers & bit) {
            continue;
        }
        const SvNpcHomeHistory* record = Func309D90(npc, personalId);
        if (record == NULL || GetValueBand(record->flags.unk_0x3_1) > 2) {
            continue;
        }
        const SvDate* last = &record->date3;
        if (last->year != 0 && last->month != 0 && last->day != 0) {
            const s32 chance = Func2FF638(100);
            nn::fnd::DateTimeParameters lastDate = event::Func30A478(last);
            if (chance >= time::Func2FD4D8(date, &lastDate, true) + 10) {
                continue;
            }
        }
        AddBit(&candidates, i);
    }
    if (candidates.count <= 0) {
        return;
    }

    // a random one of them writes a letter (with a present when 0..399 is below its value unk_0x3_1)
    SvNpc* npc = GetVillagerAt(npcs, candidates.PickRandom());
    if (npc == NULL || !npc->Func2FE4C0() || npc == NULL) {
        return;
    }
    const SvNpcHomeHistory* history = Func30A1C4(npc, personalId);
    if (history == NULL) {
        return;
    }
    sead::FixedSafeString<32> file;
    const u32 personality = Func2FE510(npc);
    SvFgName paper = Func30DE0C(personality);
    SvFgName present(SvFgName::s_Empty);
    const s32 label = Func2FF638(10);
    if (Func2FF638(400) < history->flags.unk_0x3_1) {
        file.format("Mail_%s_SendPresent", AcNpcNml::TalkRcpt::s_PersonalityCodes[personality]);
        present = personalId->Func166CE8(personality, label, &paper);
    } else {
        file.format("Mail_%s_SendNormal", AcNpcNml::TalkRcpt::s_PersonalityCodes[personality]);
    }
    SvMail mail;
    mail.Func30DFEC(file.getCString(), label + 1, npc, personalId, &paper, NULL);
    if (!present.IsEmpty()) {
        mail.Func769154(present, 1);
    }
    npc->Func30D88C(&mail, personalId, 0, 1, NULL);
}

// 0x00111F60 (name is ours)
bool IsVillagerBitSet(u16 id, const u8* bits)
{
    if (bits == NULL || id >= 399) {
        return false;
    }
    const u32 byte = id >> 3;
    if (byte >= 50) {
        return false;
    }
    return (bits[byte] >> (id & 7)) & 1;
}

// (the four tests of the shops that villagers may visit: the states 6 cafe, 8 Nooklings, 21 Able Sisters and 5 Re-Tail
// of BsNpcMgr; like the tests of SvNpcDay)
// 0x00111FA8
bool Func111FA8()
{
    if (netgame::IsMultiPlayer()) {
        return false;
    }
    if (!IsStructurePlaced(STRUCTURE_CAFE)) {
        return false;
    }
    if (event::Func308E74() != event::EVENT_ID_NONE) {
        return false;
    }
    SvPlayer* host = SvGetNetPlayer(netgame::PLAYER_NO_0);
    if (host == NULL || !host->playerFlags.finishedFirstDay) {
        return false;
    }
    return !Func3094C0(&GetGardenPlus()->data.townData.unk_0x1DABC, time::GetCurrentDate());
}

// 0x00112004
bool Func112004()
{
    const SvShopZakka* shop = &GetGardenPlus()->data.townData.shops.shopZakka;
    if (shop == NULL || !Func7123A8(shop) || !shop->IsOpen()) {
        return false;
    }
    switch (shop->nooklingState) {
    case 1:
    case 2:
    case 3:
    case 4:
        return true;
    default:
        return false;
    }
}

// 0x00112044 (name is ours)
bool Func112044()
{
    SvNpcData* data = &GetGardenPlus()->data.npcData;
    const SvNpcRef* camper = &data->villagers.unk_0x17676.unk_0x0;
    if (!camper->Func302050()) {
        return false;
    }
    if (data->villagers.unk_0x19766 == 1) {
        return time::GetCurrentDate()->hour < 17;
    }
    if (camper->Func302050() && data->villagers.unk_0x172F0_4 && data->villagers.unk_0x19766 != 0) {
        return false;
    }
    return time::GetCurrentDate()->hour >= 9;
}

// 0x001120B8
bool Func1120B8()
{
    const SvAbleSistersShop* able = &GetGardenPlus()->data.townData.shops.ableSisters;
    const SvPlayer* host = SvGetNetPlayer(netgame::PLAYER_NO_0);
    return able != NULL && Func713E34(able) && Func713C34(able) && host != NULL && host->playerFlags.unk_0xF_6;
}

// 0x00112104
bool Func112104()
{
    if (netgame::IsMultiPlayer() || event::Func308E74() != event::EVENT_ID_NONE) {
        return false;
    }
    const SvPlayer* host = SvGetNetPlayer(netgame::PLAYER_NO_0);
    if (host == NULL || !host->playerFlags.finishedFirstDay || !host->playerFlags.unk_0x4_1) {
        return false;
    }
    // (the original tests the address of the Re-Tail shop against NULL and passes it to both tests)
    if (!Func30929C() || !Func309378()) {
        return false;
    }
    return GetGardenPlus()->data.townData.shops.campground.campingCars[1] != NPC_ID_SP_FIRST + 2;
}

// 0x00112204 (name is ours)
s32 FindVillagerIndexById(u16 id, const SvNpc* npcs, u32 num)
{
    for (u32 i = 0; i < num; i++) {
        if (npcs[i].npc.Func302050() && npcs[i].npc.villagerId == id) {
            return i;
        }
    }
    return -1;
}

// 0x001122AC (name is ours)
bool Func1122AC()
{
    const SvLeifShop* leif = &GetGardenPlus()->data.townData.shops.leif;
    if (leif == NULL || !leif->Func71D2D8() || !leif->IsLeifShopOpenNow() || leif->unlockStatus != 4 ||
        BsNpcMgr::HasCleaningVisit() || Func309C6C(11, time::GetCurrentDate())) {
        return false;
    }
    return true;
}

// (the kept villagers unk_0x1976C as two rows of two)
// 0x00112550
void SvNpcData::Func112550()
{
    std::memset(static_cast<void*>(this), 0, sizeof(SvNpcData));
    villagers.ClearVillagers();
    for (u32 row = 0; row < 2; row++) {
        for (u32 index = 0; index < 2; index++) {
            (&unk_0x1976C[row * 2 + index])->ClearVillager();
        }
    }
}

// (the original first calls the constructor 0x00111D5C of the part 0x0004..0x1976C (we have no type for it; its own
// clear calls are overwritten by the clear below) and builds the kept villagers in a type of their own whose constructor
// clears the four; then the data is cleared like Func112550, which the original embeds)
// 0x00112598 (name is ours)
SvNpcData::SvNpcData()
{
    for (u32 row = 0; row < 2; row++) {
        for (u32 index = 0; index < 2; index++) {
            (&unk_0x1976C[row * 2 + index])->ClearVillager();
        }
    }
    this->Func112550();
}

// 0x001138F4 (name is ours)
void CopyNpc(SvNpc* dst, const SvNpc* src)
{
    std::memcpy(dst, src, sizeof(SvNpc));
}

// 0x001140A0 (name is ours)
void SetKeptVillager(SvNpc* list, const SvNpc* npc, u32 row, u32 index)
{
    if (!npc->Func3111FC() && !Func313844(npc->npc.villagerId)) {
        return;
    }
    if (row >= 2 || index >= 2) {
        return;
    }
    SvNpc* kept = &list[row * 2 + index];
    std::memcpy(static_cast<void*>(kept), npc, sizeof(SvNpc));
    if (row == 1 && index == 1) {
        SvNpc* last = &list[3];
        last->unk_0x2514 = index - 2;
        last->letter[4].Clear();
        for (u32 i = 0; i < 4; i++) {
            last->letter[i].Clear();
            GetNpcYears(last)[static_cast<u8>(i)] = NPC_DEFAULT_YEAR;
        }
        last->SetDefaultCatchphrase();
        last->ResetNpcDesignShirt();
    }
    if (GetRegionIndexOf(npc->townId1.region) != GetRegionIndex()) {
        kept->SetDefaultCatchphrase();
    }
}

// 0x00114178 (name is ours)
void ClearKeptVillager(SvNpc* list, u32 row, u32 index)
{
    if (row < 2 && index < 2) {
        (&list[row * 2 + index])->ClearVillager();
    }
}

// 0x001141BC (name is ours)
u8 Func1141BC(u32 value)
{
    return GetValueBand(value);
}

// 0x001141F4 (name is ours)
void AddToNpcDataUnk19574List(SvNpcDataUnk19574* list, const SvPersonalId* player)
{
    const u32 playerHash = HashPlayerId(&player->playerData);
    const u32 townHash = HashTownId(&player->townData);
    for (u32 i = 0; i < 16; i++) {
        if (list[i].unk_0x0[0] == playerHash && list[i].unk_0x0[1] == townHash) {
            return;
        }
    }
    u32 slot;
    for (slot = 0; slot < 16; slot++) {
        const SvDate& date = list[slot].unk_0x8;
        if (date.year == 0 || date.month == 0 || date.day == 0) {
            goto found;
        }
    }
    {
        SvGardenData* data = &GetGardenPlus()->data;
        const u32 ownTown = HashTownId(&data->townData.townData1);
        u32 playerHashes[4];
        u32 num = 0;
        const u32 hash = HashPlayerId(&player->playerData);
        for (s32 i = 0; i < 4; i++) {
            SvPlayer* townPlayer = Func302030(&data->players, static_cast<u8>(i));
            if (townPlayer != NULL) {
                playerHashes[num++] = HashPlayerId(&townPlayer->playerInfo.playerData);
            }
        }
        SvDate oldest(2199, 12, 31);
        u32 oldestIndex = 0;
        for (slot = 0; slot < 16; slot++) {
            SvNpcDataUnk19574* entry = &list[slot];
            if (event::CompareSvDate(&entry->unk_0x8, oldest.year, oldest.month, oldest.day) < 0) {
                event::SetSvDate(&oldest, entry->unk_0x8.year, entry->unk_0x8.month, entry->unk_0x8.day);
                oldestIndex = slot;
            }
            if (entry->unk_0x0[1] != ownTown) {
                continue;
            }
            // (the player of the argument is tested, not the one of the entry)
            u32 k;
            for (k = 0; k < num; k++) {
                if (playerHashes[k] == hash) {
                    break;
                }
            }
            if (k >= num) {
                goto found;
            }
        }
        slot = oldestIndex;
    }
found:
    list[slot].unk_0x0[0] = HashPlayerId(&player->playerData);
    list[slot].unk_0x0[1] = HashTownId(&player->townData);
    event::GetTodaySvDate(&list[slot].unk_0x8, true);
}

// 0x00118BDC (name is ours)
bool SvVillagers::HasRoomForVillager()
{
    if (unk_0x196F0 != 0xFFFF) {
        return false;
    }
    s32 count = 0;
    for (u32 i = 0; i < 10; i++) {
        if (npcs[i].npc.Func302050()) {
            count++;
        }
    }
    if (unk_0x17676.unk_0x0.Func302050() && unk_0x172F0_4) {
        count++;
    }
    SvNpc* kept = &GetGardenPlus()->data.npcData.unk_0x1976C[2];
    if (kept->npc.Func302050() && kept->Func3111FC()) {
        count++;
    }
    if (unk_0x185F2.unk_0x0.Func302050()) {
        count++;
    }
    return count < 10;
}

// 0x00118CB4 (name is ours)
s32 SvVillagers::Func118CB4(const SvNpcRef* npc)
{
    return FindVillagerIndex(npc, npcs, 10);
}

// 0x00119244 (name is ours)
s32 SvVillagers::Func119244()
{
    (void)npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        const NpcNmlRecord* record = Func2FE4A0(i);
        if (record != NULL && record->IsNpcNmlRecordUnk44Bit(4)) {
            return i;
        }
    }
    return -1;
}

// 0x0011926C (name is ours)
bool SvVillagers::Func11926C()
{
    return unk_0x17676.unk_0x0.Func302050() && unk_0x172F0_4 != 0;
}

// 0x001192A0 (name is ours)
void SvVillagers::Func1192A0()
{
    u16* mask = GetNpcDayStateMask();
    *mask = 0;
    SvPlayer* player = Func3091F0(Func3091E4());
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        g_Unknown95D250[i] = 0xFFFF;
        SvNpc* npc = &npcs[i];
        if (!npc->npc.Func302050()) {
            continue;
        }
        g_Unknown95D250[i] = npc->npc.villagerId;
        if (player == NULL) {
            continue;
        }
        const SvNpcHomeHistory* history = Func309D90(npc, &player->playerInfo);
        if (history != NULL && history->unk_0xBC_7) {
            *GetNpcDayStateMask() |= 1 << i;
        }
    }
}

// 0x00119320 (name is ours)
s32 SvVillagers::Func119320()
{
    SvVillagers* data = SvVillagers::FromNpcs(npcs);
    if (static_cast<s8>(data->unk_0x19761) >= 0) {
        return static_cast<s8>(data->unk_0x19761);
    }
    SvNpc* npc = GetValidNpc(npcs, static_cast<s8>(data->unk_0x19762));
    if (npc == NULL) {
        return -1;
    }
    const s32 days = npc->Func30AA74() ? 10 : 7;
    return days - static_cast<s8>(data->unk_0x19760);
}

// 0x00119378 (name is ours)
s32 SvVillagers::Func119378()
{
    (void)npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        const NpcNmlRecord* record = Func2FE4A0(i);
        if (record != NULL && record->IsNpcNmlRecordUnk44Bit(3)) {
            return i;
        }
    }
    return -1;
}

// 0x001193A0 (name is ours)
void SvVillagers::Func1193A0()
{
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        SvNpc* npc = &npcs[i];
        if (!npc->npc.Func302050()) {
            continue;
        }
        FgDataItem items[ROOM_LAYOUT_ITEM_NUM];
        Func318FDC(items, ROOM_LAYOUT_SIZE, npc->roomLayout);
        npc->Func1199C4(items, NULL, NULL);
    }
}

// 0x001193E8 (name is ours)
u32 SvVillagers::Func1193E8(u16 villagerId) const
{
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        if (npcs[i].npc.Func302050() && npcs[i].npc.villagerId == villagerId) {
            return i;
        }
    }
    return static_cast<u32>(-1);
}

// 0x00119474 (name is ours)
bool SvVillagers::Func119474(s32 value)
{
    if (value < 0) {
        for (s32 i = 0; i < 2; i++) {
            SvNpc* npc = GetValidNpc(npcs, GetBirthdayVillager(i));
            if (npc != NULL && npc->Func309A14()) {
                return true;
            }
        }
        return false;
    }
    SvNpc* npc = GetValidNpc(npcs, GetBirthdayVillager(value));
    return npc != NULL && npc->Func309A14();
}

// 0x001194F8 (name is ours)
s32 SvVillagers::Func1194F8(u32 index)
{
    (void)npcs;
    return GetBirthdayVillager(index);
}

// 0x00119928 (name is ours)
s32 Func119928(SvNpc* npc)
{
    s32 count = 0;
    for (s32 i = 0; i < 4; i++) {
        if (!npc->unk_0x8C6[i].IsEmpty()) {
            count++;
        }
    }
    return count;
}

// 0x00119FE4 (name is ours)
bool Func119FE4(const SvNpc* npc)
{
    return npc->status.isBoxed && !npc->status.hasMoved;
}

// 0x0011B424 (name is ours)
SvNpc* GetKeptVillager(SvNpc* list, s32 row, s32 index)
{
    return &list[row * 2 + index];
}

// (a copy of event::Func300928: the villager of an index when Func2FE4C0 holds for it; NULL from index 10 on)
// 0x00305AC0
SvNpc* SvVillagers::Func305AC0(s32 value)
{
    if (static_cast<u32>(value) >= 10) {
        return NULL;
    }
    SvNpc* npc = npcs + value;
    if (npc != NULL && npc->Func2FE4C0()) {
        return npc;
    }
    return NULL;
}

// 0x00308C88 (name is ours)
SvNpc* SvVillagers::FindNpcByVillagerId(u32 villagerId)
{
    for (u32 i = 0; i < 10; i++) {
        SvNpc* npc = &npcs[i];
        if (npc->npc.Func302050() && npc->npc.villagerId == villagerId) {
            return npc;
        }
    }
    return NULL;
}

// 0x00309100 (name is ours)
void SvVillagers::Func309100()
{
    if (GetBirthdayVillager(0) < 0) {
        return;
    }
    for (s32 i = 0; i < 10; i++) {
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record != NULL) {
            NpcNmlRecord::Func309828(record, 8, false);
            for (u32 j = 0; j < 2; j++) {
                NpcNmlRecord::Func309828(record, static_cast<u8>(j + 9), false);
            }
        }
    }
    BitSet32 villagers(10, 0x3FF);
    Func30BF78(&villagers, -1);
    Func30C174(&villagers, -1);
}

// 0x0030B848 (name is ours)
u8 SvVillagers::Func30B848(const SvNpcRef* npc) const
{
    if (!npc->Func302050()) {
        return 33;
    }
    s32 index = FindVillagerIndex(npc, npcs, 10);

    const SvNpcDataUnk173A4* record = &unk_0x173C6;
    if (record->unk_0x16.Func309DC8() && !record->Func3097CC() &&
        record->unk_0x16.Func318A5C() == 8) {
        s32 villager = record->unk_0x16.villager;
        if (static_cast<u32>(villager) < 10 && villager == index) {
            return record->unk_0x16.unk_0x8;
        }
    }

    record = &unk_0x173A0;
    if (record->unk_0x16.Func309DC8() && !record->Func3097CC() &&
        record->unk_0x16.Func318A5C() == 7) {
        s32 villager = record->unk_0x16.villager;
        if (static_cast<u32>(villager) < 10 && villager == index) {
            return record->unk_0x16.unk_0x8;
        }
    }
    return 33;
}

// 0x0030B9F4 (name is ours)
u8 SvVillagers::Func30B9F4(const SvNpcRef* npc) const
{
    if (npc->Func302050()) {
        const SvNpcDataUnk173F0* record = &unk_0x173EC;
        if (record->unk_0x46.unk_0x9 < 4) {
            s32 index = FindVillagerIndex(npc, npcs, 10);
            if (static_cast<u32>(index) < 10) {
                for (s32 i = 0; i < 3; i++) {
                    s32 villager;
                    if (static_cast<u8>(i) < 3 && record->unk_0x46.Func309DC8() &&
                        record->unk_0x46.unk_0x8 == 18) {
                        villager = record->Func318A94(static_cast<u8>(i));
                    } else {
                        villager = -1;
                    }
                    if (index == villager) {
                        return static_cast<u8>(i);
                    }
                }
            }
        }
    }
    return 3;
}

// 0x0030BF78 (name is ours)
void SvVillagers::Func30BF78(BitSet32* set, s32 value)
{
    s32 sick = GetSickVillager(npcs, false);
    for (s32 i = 0; i < 10; i++) {
        SvNpc* npc = static_cast<u32>(i) < 10 ? &npcs[i] : NULL;
        if (npc == NULL || !npc->Func2FE4C0() || npc == NULL || i == sick || FindBirthdayVillager(i) >= 0 ||
            npc->status.isBoxed) {
            RemoveInline(set, i);
            continue;
        }
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record == NULL) {
            continue;
        }
        if (value >= 0) {
            bool isRemoved = false;
            for (u32 j = 0; j < 2; j++) {
                if (static_cast<s32>(j) == value) {
                    continue;
                }
                if (record->IsNpcNmlRecordBit(static_cast<u8>(j + 9))) {
                    RemoveInline(set, i);
                    isRemoved = true;
                    break;
                }
            }
            if (isRemoved) {
                continue;
            }
        }
        NpcNmlRecord::Func309828(record, 8, true);
    }
}

// (the partners of the two villagers of the birthday list: a villager of the set, marked with the NpcNml record bit 9 + slot,
// is taken out of the set; slot -1: both)
// 0x0030C174 (name is ours)
void SvVillagers::Func30C174(BitSet32* villagers, s32 value)
{
    const s32 sick = GetSickVillager(npcs, false);
    s32 missing = 0;
    s32 partners[2];
    s32 birthday[2];
    for (s32 slot = 0; slot < 2; slot++) {
        partners[slot] = -1;
        birthday[slot] = GetBirthdayVillager(slot);
        if (birthday[slot] < 0) {
            continue;
        }
        SvNpc* npc = GetValidVillagerOf(npcs, birthday[slot]);
        if (npc == NULL) {
            birthday[slot] = -1;
            continue;
        }
        if (value >= 0 && value != slot) {
            continue;
        }
        // the partner that the villager has already
        const s32 partner = npc->unk_0x2515;
        if (partner < 0 || !TestInline(villagers, partner)) {
            missing++;
            continue;
        }
        NpcNmlRecord* record = Func2FE4A0(partner);
        if (record == NULL) {
            continue;
        }
        RemoveInline(villagers, partner);
        partners[slot] = partner;
        NpcNmlRecord::Func309828(record, 9 + slot, true);
    }
    if (missing <= 0) {
        return;
    }
    // too few villagers: the sick one may join (sick > 0 as in the original, the villager 0 is never added)
    if (villagers->count < missing && sick > 0) {
        sickness.Reset(time::GetCurrentDate());
        AddInline(villagers, sick);
    }
    for (s32 slot = 0; slot < 2; slot++) {
        if (value >= 0 && value != slot) {
            continue;
        }
        if (partners[slot] >= 0) {
            continue;
        }
        SvNpc* npc = GetValidVillagerOf(npcs, birthday[slot]);
        if (npc == NULL) {
            continue;
        }
        // the villager of the set that likes it most (Func51D96C)
        u32 best = 0;
        s32 chosen = -1;
        for (s32 i = 0; i < 10; i++) {
            if (!TestInline(villagers, i)) {
                continue;
            }
            SvNpc* other = GetValidVillagerOf(npcs, i);
            if (other == NULL) {
                continue;
            }
            const u32 score = Func51D96C(other, npc);
            if (score > best) {
                chosen = i;
                best = score;
            }
        }
        if (chosen == -1) {
            continue;
        }
        NpcNmlRecord* record = Func2FE4A0(chosen);
        if (record == NULL) {
            continue;
        }
        RemoveInline(villagers, chosen);
        NpcNmlRecord::Func309828(record, 9 + slot, true);
    }
}

// 0x0030C3A0 (name is ours)
void SvVillagers::Func30C3A0(u32 id)
{
    if (id >= 399) {
        return;
    }
    u32 index = id >> 3;
    u32 bit = id & 7;
    if (index < 50) {
        // (the two bit sets of the villager ids unk_0x19700 / unk_0x19732)
        unk_0x196FC[index] |= 1 << bit;
        unk_0x1972E[index] |= 1 << bit;
    }
}

// 0x0030C60C (name is ours)
void ClearNpcDataUnk19574List(SvNpcDataUnk19574* list)
{
    for (s32 i = 0; i < 16; i++) {
        SvNpcDataUnk19574* entry = &list[i];
        entry->unk_0x0[0] = 0;
        entry->unk_0x0[1] = 0;
        entry->unk_0x8.year = 0;
        entry->unk_0x8.month = 0;
        entry->unk_0x8.day = 0;
    }
}

// (the daily update of the villagers after the day change: the data of the hide and seek (unk_0x173F0) and of the two
// records unk_0x173A4/0x173CA, the records of the villagers, their states and letters; once a day unless days is not 0)
// 0x0030C97C (name is ours)
void SvVillagers::Func30C97C(u32 a, u32 b)
{
    g_NpcDayState.unk_0x2 = false;
    if (g_NpcDayState.unk_0x1 && a == 0) {
        return;
    }
    g_NpcDayState.unk_0x1 = 1;
    Func30E320(npcs, &unk_0x173C6);
    Func30E320(npcs, &unk_0x173A0);
    SvNpcDataUnk173F0* hide = &unk_0x173EC;
    if (hide->unk_0x46.Func309DC8()) {
        if (!Func2FF70C(&GetGardenData()->players, &hide->unk_0x0) ||
            hide->unk_0x46.unk_0x9 != 4 || hide->unk_0x52.IsEmpty()) {
            hide->ClearNpcDataUnk173F0();
        }
    }
    UpdateVillagerRecordsDay(a);
    UpdateNpcDailyStates(a);
    SendVillagerBirthdayLetters();

    // the letters of the villagers to the players of their records (unk_0x5_6 2 or more; unk_0x7_4: not sent yet)
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!npc->npc.Func302050() || IsVillagerBirthday(npc, NULL)) {
            continue;
        }
        for (u32 j = 0; j < 16; j++) {
            SvNpcHomeHistory* history = j < 16 ? &npc->home[j] : NULL;
            if (history == NULL || !history->unk_0x0.IsValid()) {
                continue;
            }
            const u32 value = history->flags.unk_0x5_6;
            if (value < 2) {
                continue;
            }
            SvMail mail;
            if (value <= 2) {
                mail.Func30D044(npc->npc.villagerId, &history->unk_0x0, 6, SvFgName(SvFgName::s_Empty), 1);
            } else {
                mail.Func30D044(npc->npc.villagerId, &history->unk_0x0, 6, SvFgName(SvFgName::s_Empty), 0);
            }
            const u32 retry = history->flags.unk_0x7_4 ? 2 : 0;
            if (npc->Func30D88C(&mail, &history->unk_0x0, 3, retry, NULL)) {
                history->flags.unk_0x5_6 = 0;
                history->flags.unk_0x7_4 = 0;
            } else {
                history->flags.unk_0x7_4 = 1;
            }
        }
    }
    UpdateVillagersAtHome(b);
    UpdateVillagerDayStates();
    SendNpcBirthdayLetters(a);
    NpcNetPacketMgr::s_pInstance->ClearAll();
}

// 0x0030E404 (name is ours)
void SvVillagers::PairRandomVillagers(BitSet32* set, bool isSecond)
{
    s32 first = set->PickRandom();
    if (static_cast<u32>(first) >= 10) {
        return;
    }
    RemoveInline(set, first);
    s32 second = set->PickRandom();
    if (static_cast<u32>(second) >= 10) {
        return;
    }
    RemoveInline(set, second);
    if (isSecond) {
        npcs[first].unk_0x2516 = second;
        npcs[second].unk_0x2516 = first;
    } else {
        npcs[first].unk_0x2515 = second;
        npcs[second].unk_0x2515 = first;
    }
}

// 0x0030E90C (name is ours)
Bits64 SvVillagers::Func30E90C(SvNpc* npc, u32 a, u32 b, u32 c, u32 d)
{
    // TODO(merge): the result is a bit set of 33 bits (five bytes; Func81501C, SetBit33)
    Bits64 bits;
    Func81501C(bits.bytes, false);
    const s32 index = FindVillagerIndex(&npc->npc, npcs, 10);
    SvNpc* self = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
    if (self != NULL && !self->Func2FE4C0()) {
        return bits;
    }
    if (self == NULL) {
        return bits;
    }
    SvPlayerData* players = &GetGardenData()->players;

    SvPlayer* player = b ? SvGetCurrentPlayer() : Func27AC80(players, &npc->npc);
    if (player != NULL) {
        SvPlayerUnk8E08* request = &player->unk_0x8E08;
        if (request->Func30E838() &&
            request->IsVillagerOfPlayerUnk8E08(&npc->npc)) {
            SetBit33(bits.bytes, request->unk_0x8);
        }
    }
    const u8 slot = Func30B9F4(&npc->npc);
    if (slot != 3 && unk_0x173EC.unk_0x46.unk_0x9 < 4 && !(slot & -static_cast<s32>(c))) {
        SetBit33(bits.bytes, unk_0x173EC.unk_0x46.unk_0x8);
    }
    if (GetSickVillager(npcs, false) == index) {
        SetBit33(bits.bytes, 19);
    }
    if (!netgame::IsHost()) {
        return bits;
    }

    player = b ? SvGetCurrentPlayer() : Func27AFB8(players, &npc->npc, a);
    if (player != NULL) {
        SvPlayerUnk8D84* request = player->Func6BE0A0(&npc->npc, a);
        if (request != NULL && request->Func309DC8() &&
            (c == 0 || Func318B64(request->GetMini(0), &npc->npc))) {
            SetBit33(bits.bytes, request->unk_0x8);
        }
    }
    player = b ? SvGetCurrentPlayer() : Func27AD3C(players, &npc->npc);
    if (player != NULL) {
        SvPlayerUnk8D4C* request = &player->unk_0x8D4C;
        if (request->Func30E498() && request->unk_0xF == index) {
            SetBit33(bits.bytes, request->unk_0x8);
        }
    }
    player = b ? SvGetCurrentPlayer() : Func27AE14(players, &npc->npc);
    if (player != NULL) {
        SvPlayerUnk8D5C* request = &player->unk_0x8D5C;
        if (request->Func30E4C4() && request->unk_0xF == index) {
            SetBit33(bits.bytes, request->unk_0x8);
        }
    }
    player = b ? SvGetCurrentPlayer() : Func27AEEC(players, &npc->npc);
    if (player != NULL) {
        SvPlayerUnk8D6C* request = &player->unk_0x8D6C;
        if (request->Func309DC8() && request->unk_0x14 == index && request->unk_0x9 == 0) {
            SetBit33(bits.bytes, request->unk_0x8);
        }
    }
    player = b ? SvGetCurrentPlayer() : Func30EBF0(players, &npc->npc);
    if (player != NULL) {
        SvPlayerUnk8DFA* request = &player->unk_0x8DFA;
        if (request->Func309DC8()) {
            if ((request->villager == index &&
                 request->Func3097A8()) ||
                (c == 0 && request->unk_0xC == index && (request->unk_0x9 == 1 || request->unk_0x9 == 2))) {
                SetBit33(bits.bytes, request->unk_0x8);
            }
        }
    }
    const u8 kind = Func30B848(&npc->npc);
    if (kind != 33) {
        SetBit33(bits.bytes, kind);
    }
    SvPlayer* current = SvGetCurrentPlayer();
    if (current != NULL) {
        svqst::TimeCapsule* capsule = Func318ED4(&unk_0x17448, &npc->npc, current);
        if ((capsule != NULL && capsule->Func309DC8()) || Func757528(&unk_0x17448, current, self)) {
            if (d == 0 || (capsule != NULL && capsule->Func318FB4())) {
                SetBit33(bits.bytes, 3);
            }
        }
    }
    const s8 villager = unk_0x1764A.villager;
    if (villager != -1 && villager == index) {
        SetBit33(bits.bytes, 13);
    }
    return bits;
}

// 0x0030ECEC (name is ours)
void SvVillagers::Func30ECEC(s32 index, u32 kind)
{
    if (static_cast<u32>(index) >= 10) {
        return;
    }
    SvPlayerData* players = &GetGardenData()->players;
    SvNpc* npc = &npcs[index];
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL || !player->playerInfo.IsValid()) {
            continue;
        }
        switch (kind) {
        case 0: {
            SvPlayerUnk8D4C* request = &player->unk_0x8D4C;
            if (request->Func30E498() &&
                request->unk_0xF == index) {
                request->Func5BDB2C();
            }
            break;
        }
        case 1: {
            SvPlayerUnk8D5C* request = &player->unk_0x8D5C;
            if (request->Func30E4C4() &&
                request->unk_0xF == index) {
                request->Func5BDD70();
            }
            break;
        }
        case 3: {
            SvPlayerUnk8DFA* request = &player->unk_0x8DFA;
            if (request->Func3097A8() &&
                (request->villager == index || request->unk_0xC == index)) {
                request->Func30A834();
            }
            break;
        }
        case 4: {
            SvPlayerUnk8D6C* request = &player->unk_0x8D6C;
            if (Func75873C(request, false) && request->unk_0x14 == index) {
                request->Func5BE334();
            }
            break;
        }
        case 11: {
            SvPlayerUnk8E08* request = &player->unk_0x8E08;
            if (request->Func30E838() &&
                request->IsVillagerOfPlayerUnk8E08(&npc->npc)) {
                request->Func5BD8D4(player);
            }
            break;
        }
        }
    }
}

// 0x00310334 (name is ours)
BitSet32 SvVillagers::Func310334()
{
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    time::Func308EF0(&date);
    BitSet32 villagers;
    villagers.num = 10;
    villagers.bits = 0;
    villagers.count = 0;
    const s32 sick = GetSickVillager(npcs, true);
    const s32 excluded1 = static_cast<s8>(unk_0x19763[0]);
    const s32 excluded2 = static_cast<s8>(unk_0x19762);
    const s32 excluded3 = unk_0x1764A.villager;
    SvTimeCapsuleList* capsules = &unk_0x17448;
    for (s32 i = 0; i < 10; i++) {
        SvNpc* npc = static_cast<u32>(i) < 10 ? &npcs[i] : NULL;
        if (npc != NULL && !npc->Func2FE4C0()) {
            npc = NULL;
        }
        NpcNmlRecord* record = Func2FE4A0(i);
        if (npc == NULL || record == NULL || !npc->npc.Func302050()) {
            continue;
        }
        if (npc->status.isBoxed || npc->status.hasMoved) {
            continue;
        }
        if (i == sick || i == excluded2 || i == excluded1 || i == excluded3) {
            continue;
        }
        if (FindBirthdayVillager(i) >= 0 || Func309A70(record) >= 0) {
            continue;
        }
        // a villager with a state gets a new one only three days after date2
        if (npc->unk_0x2508 != 0) {
            s32 days = Func758C90(&npc->date2, &date, 1);
            if (days < 0) {
                days = -days;
            }
            if (days < 3) {
                continue;
            }
        }
        Bits64 bits = Func30E90C(npc, 0, 1, 0, 0);
        if (CountBits33(bits.bytes, 1) == 0) {
            villagers.Add(i);
        } else if (CountBits33(bits.bytes, 1) == 1 && IsBit33(bits.bytes, 3)) {
            // only the request 3 (a time capsule) that is not running
            svqst::TimeCapsule* capsule = Func318ED4(capsules, &npc->npc, Func3091F0(Func3091E4()));
            if (capsule == NULL || (!capsule->Func318FB4() && capsule->unk_0x9 == 3)) {
                villagers.Add(i);
            }
        }
    }
    return villagers;
}

// 0x003104EC (name is ours)
void SvVillagers::Func3104EC(BitSet32* villagers)
{
    BitSet32 funcs;
    funcs.num = NPC_DAY_STATE_FUNC_NUM;
    funcs.bits = 0x7F;
    funcs.count = NPC_DAY_STATE_FUNC_NUM;
    while (villagers->count != 0) {
        const u32 index = funcs.PickRandom();
        if (index < NPC_DAY_STATE_FUNC_NUM) {
            (npcs->*g_NpcDayStateFuncs[index])(villagers);
            if (index < funcs.num && (funcs.bits & (1 << index))) {
                funcs.bits &= ~(1 << index);
                funcs.count--;
            }
        }
        if (funcs.count == 0) {
            break;
        }
    }
}

// 0x00310A88 (name is ours)
void SvVillagers::ClearVillagers()
{
    for (s32 i = 0; i < 10; i++) {
        npcs[i].ClearVillager();
    }
    unk_0x172F0_0 = 0;
    unk_0x172F0_2 = 0;
    unk_0x172F0_4 = 0;
    isMovingToAnotherTown = 0;
    unk_0x172F0_6 = 0;
    sickness.Clear();
    unk_0x173A0.ClearNpcDataUnk173A4();
    unk_0x173C6.ClearNpcDataUnk173A4();
    unk_0x173EC.ResetNpcDataUnk173F0();
    ClearNpcDataUnk1744C(&unk_0x17448);
    unk_0x1764A.Func5BC8C8();
    for (s32 i = 0; i < 16; i++) {
        unk_0x17656[i] = 0xFFFF;
    }
    unk_0x17676.ClearNpcDataUnk1767A();
    unk_0x185F2.ClearNpcDataUnk1767A();
    ClearNpcDataUnk19574List(unk_0x19570);
    ClearNpcDataUnk19574List(unk_0x19630);
    unk_0x196F0 = 0xFFFF;
    unk_0x196FA = SvFgName::NAME_EMPTY;
    unk_0x19767 = -1;
    memset(unk_0x196FC, 0, 50);
    memset(unk_0x1972E, 0, 50);
    unk_0x19760 = 0;
    unk_0x19761 = 0xFF;
    unk_0x19762 = -1;
    unk_0x19763[0] = -1;
    unk_0x19765 = 0xFF;
    unk_0x19763[1] = -1;
    unk_0x19766 = 0;
    for (s32 i = 0; i < 4; i++) {
        unk_0x196F2[i] = 2011; // (the default year, as in the constructor)
    }
}

// 0x00310C48 (name is ours)
void Func310C48(SvNpc* list, const SvNpc* npc)
{
    if (!Func313844(npc->npc.villagerId)) {
        return;
    }
    SvNpc* second = &list[1];
    SvNpc* target;
    if (!IsSharedPlayerIdSet()) {
        target = &list[0];
    } else if (!list[0].npc.Func302050()) {
        target = second->npc.Func302050() ? &list[0] : &list[Func2FF638(2)];
    } else if (!second->npc.Func302050()) {
        target = second;
    } else {
        // both places are taken: the one with fewer home records, a smaller sum of the fields 0, a smaller band, the
        // longer time since a home record, an earlier date2 is replaced (else one at random)
        const s32 count0 = CountValidHomes(&list[0]);
        const s32 count1 = CountValidHomes(second);
        if (count0 < count1) {
            target = &list[0];
        } else if (count0 > count1) {
            target = second;
        } else {
            const s32 sum0 = SumHomeFlags0(&list[0]);
            const s32 sum1 = SumHomeFlags0(second);
            if (sum0 < sum1) {
                target = &list[0];
            } else if (sum0 > sum1) {
                target = second;
            } else {
                const u32 band0 = GetMaxHomeBand(&list[0]);
                const u32 band1 = GetMaxHomeBand(second);
                if (band0 < band1) {
                    target = &list[0];
                } else if (band0 > band1) {
                    target = second;
                } else {
                    const nn::fnd::DateTimeParameters today = *time::GetCurrentDate();
                    const s32 days0 = GetMinHomeDays(&list[0], &today);
                    const s32 days1 = GetMinHomeDays(second, &today);
                    if (days0 > days1) {
                        target = &list[0];
                    } else if (days0 < days1) {
                        target = second;
                    } else {
                        const s32 order = event::CompareSvDate(&list[0].date2, second->date2.year, second->date2.month,
                                                        second->date2.day);
                        if (order == -1) {
                            target = &list[0];
                        } else if (order == 1) {
                            target = second;
                        } else {
                            target = &list[Func2FF638(2)];
                        }
                    }
                }
            }
        }
    }

    *target = *npc;
    for (u32 i = 0; i < 4; i++) {
        target->birthdayLetterYears[i] = 2011;
    }
    for (u32 i = 0; i < 16; i++) {
        SvNpcHomeHistory* home = &target->home[i];
        if (home != NULL && home->unk_0x0.IsValid()) {
            home->flags.unk_0x7_5 = 0;
        }
    }
    event::Func30F6DC(&target->date2, time::GetCurrentDate());
    target->townId1.AssignTownId(&GetGardenPlus()->data.townData.townData1);
    target->SetNpcMelodyToTownTune();
    if (target == second) {
        target->unk_0x2514 = 0xFF;
        target->letter[4].Clear();
        target->ClearNpcPlayerLetters();
        target->SetDefaultCatchphrase();
        target->ResetNpcDesignShirt();
    } else if (target == list) {
        target->ClearNpcPlayerLetters();
    }
}

// 0x003110F4 (name is ours)
void SvVillagers::Func3110F4(s32 index, SvNpc* npc, bool flag)
{
    SvNpc* self = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
    if (self != NULL && self->Func2FE4C0() && self->npc.Func302050()) {
        // the players give up the kept letters of the villager
        const u16 id = self->npc.villagerId;
        SvPlayerData* players = &GetGardenData()->players;
        for (s32 i = 0; i < 4; i++) {
            SvPlayer* player = players->Get(static_cast<u8>(i));
            if (player != NULL && player->playerInfo.IsValid()) {
                player->filledWithFF.Func5BF314(id);
            }
        }
    }
    SendMoveOutLetters(npc);
    GetGardenData()->townData.history.RemoveVillager(index);
    npc->ClearNpcStatusUnk2_0();
    for (s32 i = 0; i < 16; i++) {
        SvNpcHomeHistoryFlags* flags = &npc->home[i].flags;
        flags->unk_0x2_1 = 0;
        flags->unk_0x2_2 = 0;
        flags->unk_0x6_1 = 0;
        flags->unk_0x6_3 = 0;
    }
    PushMovedOutVillager(npc->npc.villagerId);
    npc->ClearVillager();
    RemoveTownStructureOfKind(static_cast<u8>(index + 8));
    if (!flag) {
        unk_0x19760 = 0;
    }
    GetGardenData()->townData.shops.RemoveReTailVillagerItems(index);
}

namespace {
// the villager of an index of the town when Func2FE4C0 holds for it (NULL for an index from 10 on)
inline SvNpc* GetTownVillager(s32 index)
{
    SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
    if (static_cast<u32>(index) >= 10) {
        return NULL;
    }
    SvNpc* npc = &npcs[index];
    if (npc == NULL || !npc->Func2FE4C0()) {
        return NULL;
    }
    return npc;
}
} // namespace

// 0x00112188 (name is ours)
u16 VillagerQuery::PickNewVillagerOfPersonalities(const u8* usedBits, bool isFlagged) const
{
    u16 id = 0xFFFF;
    BitSet32 left;
    left = *personalities;
    VillagerQuery local;
    local.npcs = npcs;
    local.num = num;
    while (left.count > 0) {
        const u32 personality = left.PickRandom();
        if (personality >= PERSONALITY_NUM) {
            break;
        }
        local.personality = personality;
        const u16 picked = local.PickNewVillager(usedBits, isFlagged);
        if (picked != 0xFFFF) {
            id = picked;
            break;
        }
        RemoveBit(&left, personality);
    }
    return id;
}

namespace event {
// (the villager of an index of the town when Func2FE4C0 holds for it, else NULL; index from 10: NULL)
// 0x00300928
void* Func300928(void* npcData, s32 index)
{
    if (static_cast<u32>(index) >= 10) {
        return NULL;
    }
    SvNpc* npc = static_cast<SvNpc*>(npcData) + index;
    if (npc != NULL && npc->Func2FE4C0()) {
        return npc;
    }
    return NULL;
}
} // namespace event

// 0x0030A760 (name is ours)
s32 AssignRandomVillagerState(BitSet32* villagers, u32 state)
{
    const s32 index = villagers->PickRandom();
    NpcNmlRecord* record = Func2FE4A0(index);
    if (record == NULL) {
        return -1;
    }
    if (state == 20) {
        Func51DE78(Func2FE510(GetTownVillager(index)));
    } else if (state == 5) {
        SvNpc* npc = GetTownVillager(index);
        if (npc == NULL) {
            return -1;
        }
        Func756D88(npc);
    }
    record->unk_0x24 = state;
    if (state == 15 || state == 17) {
        if (Func51D8A4() == index) {
            Func2FE520(-1);
        }
    }
    villagers->Remove(index);
    return index;
}

#pragma arm
