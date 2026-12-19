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
