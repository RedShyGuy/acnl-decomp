#include "Other/dHelpers31.h"
#include "field/field_Extern.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvFgName.h"
#include "time/time_Extern.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvProcExtern.h"
#include "Npc/dNpcNetPacketMgr.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpcSickness.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Bs/dBsSvDemo.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Npc/dNpcFeeling.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvNpcRequests.h"
#include "field/dStrcMap.h"
#include "Npc/dNpcVillager.h"
#include "Other/dHelpers2F.h"
#include "Other/dHelpers30.h"
#include "Other/dTicketList.h"
#include "event/event_Extern.h"
#include "netgame/dSaveBlock.h"
#include "script/dStrCommonLabel.h"
#include "script/dStrMgr.h"
#include "script/dWordPtrSv.h"
#include "time/time_Api.h"
#include <cstring>

// Thumb game helpers of the area 0x30B000..0x316000 (names are ours unless noted).

// 0x0030B5A8 (name is ours)
SvFgName Func30B5A8(SvNpc* npc, s32 index)
{
    switch (index) {
    case 0: return npc->furniture[0];
    case 1: return npc->furniture[1];
    case 2: return npc->furniture[2];
    case 3: return npc->furniture[3];
    case 4: return npc->furniture[4];
    case 5: return npc->furniture[5];
    case 6: return npc->furniture[6];
    case 7: return npc->furniture[7];
    case 8: return npc->furniture[8];
    case 9: return npc->furniture[9];
    default: return SvFgName::s_Empty;
    }
}

// 0x0030B848 (name is ours)
u8 Func30B848(const SvNpc* npcs, const SvNpcRef* npc)
{
    if (!Func302050(npc)) {
        return 33;
    }
    s32 index = FindVillagerIndex(npc, npcs, 10);
    const SvNpcData* data = SvNpcData::FromNpcs(npcs);

    const SvNpcDataUnk173A4* record = &data->unk_0x173CA;
    if (Func309DC8(&record->unk_0x16) && !Func3097CC(record) &&
        Func318A5C(&record->unk_0x16) == 8) {
        s32 villager = record->unk_0x16.villager;
        if (static_cast<u32>(villager) < 10 && villager == index) {
            return record->unk_0x16.unk_0x8;
        }
    }

    record = &data->unk_0x173A4;
    if (Func309DC8(&record->unk_0x16) && !Func3097CC(record) &&
        Func318A5C(&record->unk_0x16) == 7) {
        s32 villager = record->unk_0x16.villager;
        if (static_cast<u32>(villager) < 10 && villager == index) {
            return record->unk_0x16.unk_0x8;
        }
    }
    return 33;
}

// 0x0030B9F4 (name is ours)
u8 Func30B9F4(const SvNpc* npcs, const SvNpcRef* npc)
{
    if (Func302050(npc)) {
        const SvNpcDataUnk173F0* record = &SvNpcData::FromNpcs(npcs)->unk_0x173F0;
        if (record->unk_0x46.unk_0x9 < 4) {
            s32 index = FindVillagerIndex(npc, npcs, 10);
            if (static_cast<u32>(index) < 10) {
                for (s32 i = 0; i < 3; i++) {
                    s32 villager;
                    if (static_cast<u8>(i) < 3 && Func309DC8(&record->unk_0x46) &&
                        record->unk_0x46.unk_0x8 == 18) {
                        villager = Func318A94(record, static_cast<u8>(i));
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

namespace {
// the bit of the player slot in the status bits 3..6 of the villager (SvNpcStatus::unk_0x0_3)
DECOMP_ALWAYS_INLINE void SetStatusPlayerBit(SvNpcStatus* status, u32 slot)
{
    if (slot < 4) {
        status->unk_0x0_3 |= 1 << slot;
    }
}
} // namespace

// 0x0030BE44 (name is ours)
void InitVillager(SvNpc* npc, u16 id, u8 value, const SvTownId* town)
{
    ClearVillager(npc);
    const UnknownA8449CEntry* room = GetVillagerTableEntry(&g_UnknownA8449C, id);
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(id);
    if (room == NULL || entry == NULL) {
        return;
    }
    u8 personality = entry->kinds >> 4;
    SetNpcRef(&npc->npc, &id, &personality, town);
    if (value != 2) {
        AssignTownId(&npc->townId1, &GetGardenPlus()->data.townData.townData1);
    }
    std::memcpy(&npc->shirt, room, sizeof(UnknownA8449CEntry));
    InitFurnitureFlowerGenes(&npc->shirt);
    npc->unk_0x2508 = value;
    event::Func30F6DC(&npc->date2, time::GetCurrentDate());
    npc->status.unk_0x0_3 = 0;
    if (value == 0) {
        SvPlayerData* players = &GetGardenPlus()->data.players;
        for (s32 i = 0; i < 4; i++) {
            u32 slot = static_cast<u8>(i);
            SvPlayer* player = Func302030(players, slot);
            if (player != NULL && player->playerInfo.IsValid() && slot < 4) {
                SetStatusPlayerBit(&npc->status, slot);
            }
        }
    }
    SetDefaultCatchphrase(npc);
}

// 0x003123E0 (name is ours)
void SetDefaultCatchphrase(SvNpc* npc)
{
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.GetVillagerId());
    if (entry != NULL) {
        char16 buffer[11];
        script::WordPtr word(buffer, 11);
        const char* model = GetVillagerModelName(const_cast<VillagerEntry*>(entry));
        if (script::StrMgr::s_pInstance->GetStringByLabel(&word, "STR_NNpc_habit", model)) {
            script::WordPtrSv catchphrase(GetNpcCatchphrase(npc));
            catchphrase.CopyFrom(word);
            return;
        }
    }
    char16 buffer[11];
    script::WordPtr word(buffer, 11);
    if (script::StrMgr::s_pInstance->GetString(&word, "STR_Common", STR_COMMON_UNKNOWN_39)) {
        script::WordPtrSv catchphrase(GetNpcCatchphrase(npc));
        catchphrase.CopyFrom(word);
    }
}

// 0x003124A0 (name is ours)
void ResetNpcDesignShirt(SvNpc* npc)
{
    npc->pattern.Clear();
    SvFgName shirt = GetNpcShirt(npc);
    if (!Func30F704(&shirt)) {
        return;
    }
    const UnknownA8449CEntry* room = GetVillagerTableEntry(&g_UnknownA8449C, npc->npc.villagerId);
    if (room != NULL) {
        npc->shirt = *reinterpret_cast<const SvFgName*>(room->tops);
        return;
    }
    npc->pattern.Clear();
    SvFgName other = GetNpcShirt(npc);
    if (!Func30F704(&other)) {
        return;
    }
    if (GetNpcGender(&npc->npc) != 0) {
        SvFgName tee(static_cast<SvFgName::ID>(SvFgName::NAME_RED_GYM_TEE));
        SetNpcShirt(npc, &tee);
    } else {
        SvFgName tee(static_cast<SvFgName::ID>(SvFgName::NAME_BLUE_GYM_TEE));
        SetNpcShirt(npc, &tee);
    }
}

// 0x0030C3A0 (name is ours)
void Func30C3A0(SvNpc* npcs, u32 id)
{
    if (id >= 399) {
        return;
    }
    u32 index = id >> 3;
    u32 bit = id & 7;
    if (index < 50) {
        // (the two bit sets of the villager ids unk_0x19700 / unk_0x19732)
        SvNpcData* data = SvNpcData::FromNpcs(npcs);
        data->unk_0x19700[index] |= 1 << bit;
        data->unk_0x19732[index] |= 1 << bit;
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

namespace {
// the index is cleared (BitSet32::Remove inline)
DECOMP_ALWAYS_INLINE void RemoveInline(BitSet32* set, u32 index)
{
    if (index < set->num && (set->bits & (1 << index))) {
        set->bits &= ~(1 << index);
        set->count--;
    }
}
} // namespace

// 0x0030BF78 (name is ours)
void Func30BF78(SvNpc* npcs, BitSet32* set, s32 value)
{
    s32 sick = GetSickVillager(npcs, false);
    for (s32 i = 0; i < 10; i++) {
        SvNpc* npc = static_cast<u32>(i) < 10 ? &npcs[i] : NULL;
        if (npc == NULL || !Func2FE4C0(npc) || npc == NULL || i == sick || FindBirthdayVillager(i) >= 0 ||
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
                if (IsNpcNmlRecordBit(record, static_cast<u8>(j + 9))) {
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

// 0x0030E320 (name is ours)
void Func30E320(void* unused, SvNpcDataUnk173A4* data)
{
    SvNpcDataUnk1764E* state = &data->unk_0x16;
    if (!Func309DC8(state)) {
        return;
    }
    if (!Func2FF70C(&GetGardenData()->players, &data->unk_0x0)) {
        ClearNpcDataUnk173A4(data);
        return;
    }
    switch (state->unk_0x8) {
    case 14:
        if (state->unk_0x9 == 0 && (IsNpcDataUnk173A4Bit(data, 0) || IsNpcDataUnk173A4Bit(data, 1))) {
            Func30B944(data, 2);
        }
        break;
    case 15:
        if (state->unk_0x9 != 1) {
            ClearNpcDataUnk173A4(data);
        }
        break;
    case 16:
        if (state->unk_0x9 == 0 && (IsNpcDataUnk173A4Bit(data, 0) || IsNpcDataUnk173A4Bit(data, 1))) {
            Func30B944(data, 2);
        }
        break;
    case 17:
        if (state->unk_0x9 != 1) {
            ClearNpcDataUnk173A4(data);
        }
        break;
    }
}

// 0x0030E404 (name is ours)
void PairRandomVillagers(SvNpc* npcs, BitSet32* set, bool isSecond)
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

// 0x0031082C (name is ours)
SvFgName Func31082C(SvNpc* npc, s32 index)
{
    switch (index) {
    case 0: return npc->furniture[10];
    case 1: return npc->furniture[11];
    case 2: return npc->furniture[12];
    case 3: return npc->furniture[13];
    default: return SvFgName::s_Empty;
    }
}

// 0x00310880 (name is ours)
SvFgName Func310880(SvNpc* npc, s32 index)
{
    if (static_cast<u32>(index) >= 16) {
        return SvFgName::s_Empty;
    }
    if (index < 10) {
        return Func30B5A8(npc, index);
    }
    if (index == 10) {
        return GetNpcFurniture14(npc);
    }
    if (index == 11) {
        return GetNpcFurniture15(npc);
    }
    return Func31082C(npc, index - 12);
}

// 0x00312888 (name is ours)
bool Func312888(const SvNpc* npc)
{
    if (npc->status.hasMoved && !npc->status.isBoxed) {
        return false;
    }
    return !Func30E3E0(npc);
}

// 0x00310588 (name is ours)
bool Func310588(const VillagerEntry* entry, s32 index)
{
    if (entry == NULL) {
        return false;
    }
    // (ten flags: the bits 1 and 0 of unk1F, then the bits 7..0 of unk20)
    switch (index) {
    case 0: return (entry->unk1F >> 1) & 1;
    case 1: return entry->unk1F & 1;
    case 2: return entry->unk20 >> 7;
    case 3: return (entry->unk20 >> 6) & 1;
    case 4: return (entry->unk20 >> 5) & 1;
    case 5: return (entry->unk20 >> 4) & 1;
    case 6: return (entry->unk20 >> 3) & 1;
    case 7: return (entry->unk20 >> 2) & 1;
    case 8: return (entry->unk20 >> 1) & 1;
    case 9: return entry->unk20 & 1;
    default: return false;
    }
}

// 0x00312044 (name is ours)
void SetNpcFurnitureB(SvNpc* npc, s32 index, const SvFgName* item)
{
    SvFgName* items[4] = {&npc->furniture[10], &npc->furniture[11], &npc->furniture[12], &npc->furniture[13]};
    switch (index) {
    case 0: *items[0] = *item; break;
    case 1: *items[1] = *item; break;
    case 2: *items[2] = *item; break;
    case 3: *items[3] = *item; break;
    }
    // the items are moved to the front (the empty ones last)
    SvFgName packed[4];
    s32 count = 0;
    for (s32 i = 0; i < 4; i++) {
        packed[i] = SvFgName::s_Empty;
        SvFgName current = Func31082C(npc, i);
        if (!current.IsEmpty()) {
            packed[count] = current;
            count++;
        }
    }
    *items[0] = packed[0];
    *items[1] = packed[1];
    *items[2] = packed[2];
    *items[3] = packed[3];
}

// 0x0031212C (name is ours)
void SetNpcFurnitureA(SvNpc* npc, s32 index, const SvFgName* item)
{
    switch (index) {
    case 0: npc->furniture[0] = *item; break;
    case 1: npc->furniture[1] = *item; break;
    case 2: npc->furniture[2] = *item; break;
    case 3: npc->furniture[3] = *item; break;
    case 4: npc->furniture[4] = *item; break;
    case 5: npc->furniture[5] = *item; break;
    case 6: npc->furniture[6] = *item; break;
    case 7: npc->furniture[7] = *item; break;
    case 8: npc->furniture[8] = *item; break;
    case 9: npc->furniture[9] = *item; break;
    }
}

// 0x00312BB4 (name is ours)
SvFgName TakeCampingCarItem(SvNpc* npc, u32* takenMask, const SvFgName* item, const void* info)
{
    (void)npc;
    u32 bit = 0;
    for (u32 i = 0; i < TicketList::LIST1_NUM; i++, bit++) {
        SvFgName candidate = Func720184(info, i);
        if (!(*takenMask & (1 << bit)) && Func2FE704(&candidate, item)) {
            *takenMask |= 1 << bit;
            candidate.ClearOrientationIfFurniture();
            return candidate;
        }
    }
    for (u32 i = 0; i < TicketList::LIST0_NUM; i++, bit++) {
        SvFgName candidate;
        candidate = Func71FF94(info, i).item;
        if (!(*takenMask & (1 << bit)) && Func2FE704(&candidate, item)) {
            *takenMask |= 1 << bit;
            candidate.ClearOrientationIfFurniture();
            return candidate;
        }
    }
    return *item;
}

#include "Bs/dBsGrowUpExtern.h"

// ---- (dSvNpcMove) helpers of the move-in chain ----

#include "time/time_Extern.h"

// 0x0030F298 (name is ours)
s32 GetNpcBirthdayYear(SvNpc* npc, u32 daysBefore, s32 daysAfter, const nn::fnd::DateTimeParameters* date)
{
    if (!Func302050(&npc->npc) || daysBefore >= 30 || daysAfter < 0 || daysAfter >= 30) {
        return -1;
    }
    nn::fnd::DateTimeParameters today;
    if (date != NULL) {
        today = *date;
    } else {
        today = *time::GetCurrentDate();
    }
    time::Func308EF0(&today);
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.GetVillagerId());
    s32 month;
    s32 day;
    if (entry != NULL) {
        day = entry->birthDay;
        month = entry->birthMonth >> 4;
    } else {
        day = 1;
        month = 1;
    }
    nn::fnd::DateTimeParameters birthday = time::MakeDate(today.year, month, day, 0, 0, 0);
    if ((daysBefore | daysAfter) == 0) {
        if (event::Func314104(today, birthday)) {
            return birthday.year;
        }
        return -1;
    }
    nn::fnd::DateTimeParameters begin = birthday;
    Func312848(&begin, -daysBefore, 0, 0, 0);
    nn::fnd::DateTimeParameters end = birthday;
    Func312848(&end, daysAfter, 0, 0, 0);
    const s32 year = today.year;
    if (begin.year == end.year) {
        if (event::IsNotBefore(today, begin) && event::IsNotBefore(end, today)) {
            return year;
        }
        return -1;
    }
    // the window crosses the turn of the year
    if (today.month > begin.month || (today.month == begin.month && today.day >= begin.day)) {
        return birthday.month >= begin.month ? year : year + 1;
    }
    if (today.month < end.month || (today.month == end.month && today.day <= end.day)) {
        return birthday.month <= end.month ? year : year - 1;
    }
    return -1;
}

// ---- (dSvNpcDay) helpers of the daily update of the villagers ----

namespace {
// the villager of the index if it is a valid villager (NULL otherwise)
DECOMP_ALWAYS_INLINE SvNpc* GetValidVillagerOf(SvNpc* npcs, s32 index)
{
    SvNpc* npc = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
    if (npc == NULL || !Func2FE4C0(npc)) {
        return NULL;
    }
    return npc;
}

// the index is set (BitSet32::Test inline)
DECOMP_ALWAYS_INLINE bool TestInline(const BitSet32* set, u32 index)
{
    return index < set->num && (set->bits & (1 << index));
}

// the index is set (BitSet32::Add inline)
DECOMP_ALWAYS_INLINE void AddInline(BitSet32* set, u32 index)
{
    if (index < set->num && !(set->bits & (1 << index))) {
        set->bits |= 1 << index;
        set->count++;
    }
}
} // namespace

// (the partners of the two villagers of the birthday list: a villager of the set, marked with the NpcNml record bit 9 + slot,
// is taken out of the set; slot -1: both)
// 0x0030C174 (name is ours)
void Func30C174(SvNpc* npcs, BitSet32* villagers, s32 value)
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
        SvNpcData::FromNpcs(npcs)->sickness.Reset(time::GetCurrentDate());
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

// (the daily update of the villagers after the day change: the data of the hide and seek (unk_0x173F0) and of the two
// records unk_0x173A4/0x173CA, the records of the villagers, their states and letters; once a day unless days is not 0)
// 0x0030C97C (name is ours)
void Func30C97C(SvNpc* npcs, u32 a, u32 b)
{
    g_NpcDayState.unk_0x2 = false;
    if (g_NpcDayState.unk_0x1 && a == 0) {
        return;
    }
    g_NpcDayState.unk_0x1 = 1;
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    Func30E320(npcs, &data->unk_0x173CA);
    Func30E320(npcs, &data->unk_0x173A4);
    SvNpcDataUnk173F0* hide = &data->unk_0x173F0;
    if (Func309DC8(&hide->unk_0x46)) {
        if (!Func2FF70C(&GetGardenData()->players, &hide->unk_0x0) ||
            hide->unk_0x46.unk_0x9 != 4 || hide->unk_0x52.IsEmpty()) {
            ClearNpcDataUnk173F0(hide);
        }
    }
    UpdateVillagerRecordsDay(npcs, a);
    UpdateNpcDailyStates(npcs, a);
    SendVillagerBirthdayLetters(npcs);

    // the letters of the villagers to the players of their records (unk_0x5_6 2 or more; unk_0x7_4: not sent yet)
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!Func302050(&npc->npc) || IsVillagerBirthday(npc, NULL)) {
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
                Func30D044(&mail, npc->npc.villagerId, &history->unk_0x0, 6, SvFgName(SvFgName::s_Empty), 1);
            } else {
                Func30D044(&mail, npc->npc.villagerId, &history->unk_0x0, 6, SvFgName(SvFgName::s_Empty), 0);
            }
            const u32 retry = history->flags.unk_0x7_4 ? 2 : 0;
            if (Func30D88C(npc, &mail, &history->unk_0x0, 3, retry, NULL)) {
                history->flags.unk_0x5_6 = 0;
                history->flags.unk_0x7_4 = 0;
            } else {
                history->flags.unk_0x7_4 = 1;
            }
        }
    }
    UpdateVillagersAtHome(npcs, b);
    UpdateVillagerDayStates(npcs);
    SendNpcBirthdayLetters(npcs, a);
    NpcNetPacketMgr::s_pInstance->ClearAll();
}

namespace {
// a counter of 4 bits goes down by the days (clamped to 0..14)
DECOMP_ALWAYS_INLINE u32 CountDown14(u32 value, s32 delta)
{
    u32 result = value + delta;
    if (result > 14) {
        result = delta > 0 ? 14 : 0;
    }
    return result;
}
} // namespace

// (the day of one villager: the daily flags of its records, its item and status, the counter unk_0x2517, with isDress a
// chance of 1 % to wear a design of the Able Sisters, the counters unk_0x1_1/unk_0x1_5 of its records go down)
// 0x0030CCD0 (name is ours)
void Func30CCD0(SvNpc* npc, s32 days, bool flag)
{
    if (days != 0) {
        ResetNpcRecordDailyFlags(npc, days);
    }
    SvFgName* empty = &SvFgName::s_Empty;
    if (empty->IsEmpty() || Func30BB68(empty)) {
        npc->unk_0x8E6 = *empty;
    }
    npc->status.unk_0x0_7 = 0;
    UpdateNpcDecemberItem(npc);
    Func5B8184(npc, days);
    Func5B8CE4(npc, 0);
    if (days > 0) {
        if (npc->unk_0x2517 != 0) {
            if (npc->unk_0x2517 > days) {
                npc->unk_0x2517 -= days;
            } else {
                npc->unk_0x2517 = 0;
            }
        }
        if (flag && Func2FF638(100) < 1 && Func312888(npc) && !npc->status.isBoxed) {
            SvNpc* townNpcs = GetGardenPlus()->data.npcData.npcs;
            const s32 index = FindVillagerIndex(&npc->npc, townNpcs, 10);
            const SvNpcSickness* sickness = &SvNpcData::FromNpcs(townNpcs)->sickness;
            // (not the sick villager)
            if (static_cast<u32>(index) >= 10 || (sickness->state & 0xF) == SvNpcSickness::STATE_NONE ||
                sickness->villager != index) {
                DressNpcInAbleDesign(npc, true);
            }
        }
        const s32 delta = -days;
        for (u32 j = 0; j < 16; j++) {
            SvNpcHomeHistory* history = j < 16 ? &npc->home[j] : NULL;
            if (history == NULL || !history->unk_0x0.IsValid()) {
                continue;
            }
            if (history->flags.unk_0x1_1 != 0) {
                history->flags.unk_0x1_1 = CountDown14(history->flags.unk_0x1_1, delta);
            }
            if (history->flags.unk_0x1_5 != 0) {
                history->flags.unk_0x1_5 = CountDown14(history->flags.unk_0x1_5, delta);
            }
            nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
            time::Func308EF0(&date);
            if (!time::SvTimeIsValid(&history->unk_0xD6) || Func303850(&history->unk_0xD6, &date, 1, 1) > 1) {
                history->flags.unk_0x0_3 = 0;
            }
        }
    } else if (days < 0) {
        for (u32 j = 0; j < 16; j++) {
            SvNpcHomeHistory* history = j < 16 ? &npc->home[j] : NULL;
            if (history == NULL || !history->unk_0x0.IsValid()) {
                continue;
            }
            // (the original clears the bits in a copy of the flags that it does not store: no effect)
            SvNpcHomeHistoryFlags flags = history->flags;
            flags.unk_0x6_4 = 0;
            flags.unk_0x0_3 = 0;
            (void)flags;
        }
    }
}

// (a letter of the villager is sent to the player; the record of the player at the villager gets today as date3 and the
// attached item of some kinds at the front of the list unk_0x62; false: not sent)
// 0x0030D88C (name is ours)
bool Func30D88C(SvNpc* npc, SvMail* mail, const SvPersonalId* player, u32 a, u32 b, u8* result)
{
    if (!mail->Func2FF418(a, b, result)) {
        return false;
    }
    SvNpcHomeHistory* record = Func30A1C4(npc, player);
    if (record == NULL) {
        return true;
    }
    event::Func30F6DC(&record->date3, time::GetCurrentDate());
    SvFgName item(*Func311B8C(mail));
    if (!item.IsEmpty()) {
        switch (item.GetKind()) {
        case item::KIND_DUMMY_WALL:
        case item::KIND_CARPET:
        case item::KIND_DUMMY_FTR:
        case item::KIND_TOPS:
        case item::KIND_CAP:
        case item::KIND_ACCE:
        case item::KIND_UMBRELLA:
        case item::KIND_INSECT:
        case item::KIND_FISH:
        case item::KIND_FOSSIL:
        case item::KIND_HANIWA:
        case item::KIND_SEED:
        case item::KIND_SEEDLING:
        case item::KIND_SEEDLING_BUSH:
        case item::KIND_FLOWER:
        case item::KIND_PICTURE:
        case item::KIND_FAKE_PICTURE:
        case item::KIND_SCULPTURE:
        case item::KIND_FAKE_SCULPTURE: {
            SvFgName* items = record->unk_0x62;
            for (u32 i = 0; i < 7; i++) {
                items[7 - i] = items[6 - i];
            }
            items[0] = item;
            break;
        }
        default:
            break;
        }
    }
    return true;
}

// 0x00310A88 (name is ours)
void ClearVillagers(SvNpc* npcs)
{
    for (s32 i = 0; i < 10; i++) {
        ClearVillager(&npcs[i]);
    }
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    data->unk_0x172F4_0 = 0;
    data->unk_0x172F4_2 = 0;
    data->unk_0x172F4_4 = 0;
    data->isMovingToAnotherTown = 0;
    data->unk_0x172F4_6 = 0;
    data->sickness.Clear();
    ClearNpcDataUnk173A4(&data->unk_0x173A4);
    ClearNpcDataUnk173A4(&data->unk_0x173CA);
    ResetNpcDataUnk173F0(&data->unk_0x173F0);
    ClearNpcDataUnk1744C(&data->unk_0x1744C);
    Func5BC8C8(&data->unk_0x1764E);
    for (s32 i = 0; i < 16; i++) {
        data->unk_0x1765A[i] = 0xFFFF;
    }
    ClearNpcDataUnk1767A(&data->unk_0x1767A);
    ClearNpcDataUnk1767A(&data->unk_0x185F6);
    ClearNpcDataUnk19574List(data->unk_0x19574);
    ClearNpcDataUnk19574List(data->unk_0x19634);
    data->unk_0x196F4 = 0xFFFF;
    data->unk_0x196FE = SvFgName::NAME_EMPTY;
    data->unk_0x1976B = -1;
    memset(data->unk_0x19700, 0, 50);
    memset(data->unk_0x19732, 0, 50);
    data->unk_0x19764 = 0;
    data->unk_0x19765 = 0xFF;
    data->unk_0x19766 = -1;
    data->unk_0x19767[0] = -1;
    data->unk_0x19769 = 0xFF;
    data->unk_0x19767[1] = -1;
    data->unk_0x1976A = 0;
    for (s32 i = 0; i < 4; i++) {
        data->unk_0x196F6[i] = 2011; // (the default year, as in the constructor)
    }
}

namespace {
// (inline) the number of the valid home records of the villager
DECOMP_ALWAYS_INLINE s32 CountValidHomes(const SvNpc* npc)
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
DECOMP_ALWAYS_INLINE s32 SumHomeFlags0(const SvNpc* npc)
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
DECOMP_ALWAYS_INLINE u32 GetMaxHomeBand(const SvNpc* npc)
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
DECOMP_ALWAYS_INLINE s32 GetMinHomeDays(const SvNpc* npc, const nn::fnd::DateTimeParameters* today)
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
} // namespace

// 0x00310C48 (name is ours)
void Func310C48(SvNpc* list, const SvNpc* npc)
{
    if (!Func313844(npc->npc.villagerId)) {
        return;
    }
    SvNpc* second = &list[1];
    SvNpc* target;
    if (!Func71ABD4()) {
        target = &list[0];
    } else if (!Func302050(&list[0].npc)) {
        target = Func302050(&second->npc) ? &list[0] : &list[Func2FF638(2)];
    } else if (!Func302050(&second->npc)) {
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
    AssignTownId(&target->townId1, &GetGardenPlus()->data.townData.townData1);
    SetNpcMelodyToTownTune(target);
    if (target == second) {
        target->unk_0x2514 = 0xFF;
        target->letter[4].Clear();
        ClearNpcPlayerLetters(target);
        SetDefaultCatchphrase(target);
        ResetNpcDesignShirt(target);
    } else if (target == list) {
        ClearNpcPlayerLetters(target);
    }
}

// 0x003110F4 (name is ours)
void Func3110F4(SvNpc* npcs, s32 index, SvNpc* npc, bool flag)
{
    SvNpc* self = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
    if (self != NULL && Func2FE4C0(self) && Func302050(&self->npc)) {
        // the players give up the kept letters of the villager
        const u16 id = self->npc.villagerId;
        SvPlayerData* players = &GetGardenData()->players;
        for (s32 i = 0; i < 4; i++) {
            SvPlayer* player = players->Get(static_cast<u8>(i));
            if (player != NULL && player->playerInfo.IsValid()) {
                Func5BF314(&player->filledWithFF, id);
            }
        }
    }
    SendMoveOutLetters(npcs, npc);
    GetGardenData()->townData.history.RemoveVillager(index);
    ClearNpcStatusUnk2_0(npc);
    for (s32 i = 0; i < 16; i++) {
        SvNpcHomeHistoryFlags* flags = &npc->home[i].flags;
        flags->unk_0x2_1 = 0;
        flags->unk_0x2_2 = 0;
        flags->unk_0x6_1 = 0;
        flags->unk_0x6_3 = 0;
    }
    PushMovedOutVillager(npcs, npc->npc.villagerId);
    ClearVillager(npc);
    RemoveTownStructureOfKind(static_cast<u8>(index + 8));
    if (!flag) {
        SvNpcData::FromNpcs(npcs)->unk_0x19764 = 0;
    }
    GetGardenData()->townData.shops.RemoveReTailVillagerItems(index);
}

// 0x0030E90C (name is ours)
Bits64 Func30E90C(SvNpc* npcs, SvNpc* npc, u32 a, u32 b, u32 c, u32 d)
{
    // TODO(merge): the result is a bit set of 33 bits (five bytes; Func81501C, SetBit33)
    Bits64 bits;
    Func81501C(bits.bytes, false);
    const s32 index = FindVillagerIndex(&npc->npc, npcs, 10);
    SvNpc* self = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
    if (self != NULL && !Func2FE4C0(self)) {
        return bits;
    }
    if (self == NULL) {
        return bits;
    }
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    SvPlayerData* players = &GetGardenData()->players;

    SvPlayer* player = b ? SvGetCurrentPlayer() : Func27AC80(players, &npc->npc);
    if (player != NULL) {
        SvPlayerUnk8E08* request = &player->unk_0x8E08;
        if (Func30E838(request) &&
            IsVillagerOfPlayerUnk8E08(request, &npc->npc)) {
            SetBit33(bits.bytes, request->unk_0x8);
        }
    }
    const u8 slot = Func30B9F4(npcs, &npc->npc);
    if (slot != 3 && data->unk_0x173F0.unk_0x46.unk_0x9 < 4 && !(slot & -static_cast<s32>(c))) {
        SetBit33(bits.bytes, data->unk_0x173F0.unk_0x46.unk_0x8);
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
        if (request != NULL && Func309DC8(request) &&
            (c == 0 || Func318B64(request->GetMini(0), &npc->npc))) {
            SetBit33(bits.bytes, request->unk_0x8);
        }
    }
    player = b ? SvGetCurrentPlayer() : Func27AD3C(players, &npc->npc);
    if (player != NULL) {
        SvPlayerUnk8D4C* request = &player->unk_0x8D4C;
        if (Func30E498(request) && request->unk_0xF == index) {
            SetBit33(bits.bytes, request->unk_0x8);
        }
    }
    player = b ? SvGetCurrentPlayer() : Func27AE14(players, &npc->npc);
    if (player != NULL) {
        SvPlayerUnk8D5C* request = &player->unk_0x8D5C;
        if (Func30E4C4(request) && request->unk_0xF == index) {
            SetBit33(bits.bytes, request->unk_0x8);
        }
    }
    player = b ? SvGetCurrentPlayer() : Func27AEEC(players, &npc->npc);
    if (player != NULL) {
        SvPlayerUnk8D6C* request = &player->unk_0x8D6C;
        if (Func309DC8(request) && request->unk_0x14 == index && request->unk_0x9 == 0) {
            SetBit33(bits.bytes, request->unk_0x8);
        }
    }
    player = b ? SvGetCurrentPlayer() : Func30EBF0(players, &npc->npc);
    if (player != NULL) {
        SvPlayerUnk8DFA* request = &player->unk_0x8DFA;
        if (Func309DC8(request)) {
            if ((request->villager == index &&
                 Func3097A8(request)) ||
                (c == 0 && request->unk_0xC == index && (request->unk_0x9 == 1 || request->unk_0x9 == 2))) {
                SetBit33(bits.bytes, request->unk_0x8);
            }
        }
    }
    const u8 kind = Func30B848(npcs, &npc->npc);
    if (kind != 33) {
        SetBit33(bits.bytes, kind);
    }
    SvPlayer* current = SvGetCurrentPlayer();
    if (current != NULL) {
        svqst::TimeCapsule* capsule = Func318ED4(&data->unk_0x1744C, &npc->npc, current);
        if ((capsule != NULL && Func309DC8(capsule)) || Func757528(&data->unk_0x1744C, current, self)) {
            if (d == 0 || (capsule != NULL && Func318FB4(capsule))) {
                SetBit33(bits.bytes, 3);
            }
        }
    }
    const s8 villager = data->unk_0x1764E.villager;
    if (villager != -1 && villager == index) {
        SetBit33(bits.bytes, 13);
    }
    return bits;
}

// 0x0030ECEC (name is ours)
void Func30ECEC(SvNpc* npcs, s32 index, u32 kind)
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
            if (Func30E498(request) &&
                request->unk_0xF == index) {
                Func5BDB2C(request);
            }
            break;
        }
        case 1: {
            SvPlayerUnk8D5C* request = &player->unk_0x8D5C;
            if (Func30E4C4(request) &&
                request->unk_0xF == index) {
                Func5BDD70(request);
            }
            break;
        }
        case 3: {
            SvPlayerUnk8DFA* request = &player->unk_0x8DFA;
            if (Func3097A8(request) &&
                (request->villager == index || request->unk_0xC == index)) {
                Func30A834(request);
            }
            break;
        }
        case 4: {
            SvPlayerUnk8D6C* request = &player->unk_0x8D6C;
            if (Func75873C(request, false) && request->unk_0x14 == index) {
                Func5BE334(request);
            }
            break;
        }
        case 11: {
            SvPlayerUnk8E08* request = &player->unk_0x8E08;
            if (Func30E838(request) &&
                IsVillagerOfPlayerUnk8E08(request, &npc->npc)) {
                Func5BD8D4(request, player);
            }
            break;
        }
        }
    }
}

// 0x00310334 (name is ours)
BitSet32 Func310334(SvNpc* npcs)
{
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    time::Func308EF0(&date);
    BitSet32 villagers;
    villagers.num = 10;
    villagers.bits = 0;
    villagers.count = 0;
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    const s32 sick = GetSickVillager(npcs, true);
    const s32 excluded1 = static_cast<s8>(data->unk_0x19767[0]);
    const s32 excluded2 = static_cast<s8>(data->unk_0x19766);
    const s32 excluded3 = data->unk_0x1764E.villager;
    SvTimeCapsuleList* capsules = &data->unk_0x1744C;
    for (s32 i = 0; i < 10; i++) {
        SvNpc* npc = static_cast<u32>(i) < 10 ? &npcs[i] : NULL;
        if (npc != NULL && !Func2FE4C0(npc)) {
            npc = NULL;
        }
        NpcNmlRecord* record = Func2FE4A0(i);
        if (npc == NULL || record == NULL || !Func302050(&npc->npc)) {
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
        Bits64 bits = Func30E90C(npcs, npc, 0, 1, 0, 0);
        if (CountBits33(bits.bytes, 1) == 0) {
            villagers.Add(i);
        } else if (CountBits33(bits.bytes, 1) == 1 && IsBit33(bits.bytes, 3)) {
            // only the request 3 (a time capsule) that is not running
            svqst::TimeCapsule* capsule = Func318ED4(capsules, &npc->npc, Func3091F0(Func3091E4()));
            if (capsule == NULL || (!Func318FB4(capsule) && capsule->unk_0x9 == 3)) {
                villagers.Add(i);
            }
        }
    }
    return villagers;
}

// 0x003104EC (name is ours)
void Func3104EC(SvNpc* npcs, BitSet32* villagers)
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

// 0x00314B00 (name is ours; no caller in code.bin)
// the filter is true for one of the items of the town map (the 4 x 5 acre blocks of 16 x 16 items)
bool AnyTownFgItem(bool (*filter)(SvFgName* item))
{
    SvTownMap* map = &GetGardenData()->townData.townMap;
    for (s32 z = 0; z < 4; z++) {
        for (s32 x = 0; x < 5; x++) {
            SvFgBlock* block = Func2FAECC(map, x, z);
            if (block == NULL) {
                continue;
            }
            SvFgName* item = block->GetFg(0, 0);
            for (s32 i = 0; i < 16; i++) {
                for (s32 j = 0; j < 16; j++) {
                    if (filter(item)) {
                        return true;
                    }
                    item++;
                }
            }
        }
    }
    return false;
}
