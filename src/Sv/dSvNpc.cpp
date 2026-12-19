// A villager of the town (SvNpc, Sv/dSvNpc.h; names are ours).

#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Item/item_Api.h"
#include "Npc/dNpcFeeling.h"
#include "Npc/dNpcVillager.h"
#include "Other/dAddressBook.h"
#include "Other/dDayHelpers.h"
#include "Other/dHelpers2F.h"
#include "Other/dMailLoadAdapt.h"
#include "Player/dPlayerWork.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcGifts.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvTown.h"
#include "decomp.h"
#include "event/dEventBase.h"
#include "event/event_Extern.h"
#include "field/dFieldBuilderUtil.h"
#include "math/dRandom.h"
#include "netgame/netgame_Api.h"
#include "nn/fnd/fnd_DateTime.h"
#include "sead/seadCheckedArray.h"
#include "ssys/ma/dFileData.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvPersonalId.h"
#include "script/dScriptExtern.h"

namespace {
const u32 PERSONALITY_NUM = 8;

const u32 ZODIAC_SIGN_NUM = 12;

const u32 ELEMENT_NUM = 4;

// (names are ours) pairs of races (in either order)
// 0x00881548 (64)
const u8 s_FairRacePairs[4][2] = {
    {RACE_SQUIRREL, RACE_MOUSE}, {RACE_SQUIRREL, RACE_HAMSTER}, {RACE_MOUSE, RACE_HAMSTER}, {RACE_HORSE, RACE_DEER},
};

// the value of two personalities
// 0x008815D0
const u8 s_PersonalityCompatibility[PERSONALITY_NUM][PERSONALITY_NUM] = {
    {0x60, 0x08, 0x28, 0x3C, 0x08, 0x28, 0x3C, 0x60}, {0x08, 0x60, 0x3C, 0x28, 0x28, 0x60, 0x08, 0x3C},
    {0x28, 0x3C, 0x60, 0x08, 0x3C, 0x08, 0x60, 0x28}, {0x3C, 0x28, 0x08, 0x60, 0x60, 0x3C, 0x28, 0x08},
    {0x08, 0x28, 0x3C, 0x60, 0x3C, 0x08, 0x60, 0x28}, {0x28, 0x60, 0x08, 0x3C, 0x08, 0x60, 0x28, 0x3C},
    {0x3C, 0x08, 0x60, 0x28, 0x60, 0x28, 0x3C, 0x08}, {0x60, 0x3C, 0x28, 0x08, 0x28, 0x3C, 0x08, 0x60},
};

// the element of a star sign
// 0x00881610
const u8 s_ZodiacElements[ZODIAC_SIGN_NUM] = {1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0};

// the value of two elements
// 0x0088161C
const u8 s_ElementCompatibility[ELEMENT_NUM][ELEMENT_NUM] = {
    {0x80, 0x30, 0x30, 0x00}, {0x30, 0x80, 0x00, 0x30}, {0x30, 0x00, 0x80, 0x30}, {0x00, 0x30, 0x30, 0x80},
};

// 0x0088162C (128)
const u8 s_GoodRacePairs[6][2] = {
    {RACE_DOG, RACE_WOLF},   {RACE_BULL, RACE_COW},  {RACE_KANGAROO, RACE_KOALA},
    {RACE_BEAR, RACE_BEAR_CUB}, {RACE_GOAT, RACE_SHEEP}, {RACE_TIGER, RACE_CAT},
};

// 0x00881638 (0)
const u8 s_BadRacePairs[5][2] = {
    {RACE_DOG, RACE_GORILLA}, {RACE_DOG, RACE_MONKEY}, {RACE_WOLF, RACE_SHEEP}, {RACE_CAT, RACE_MOUSE},
    {RACE_CAT, RACE_HAMSTER},
};

// the pair of the two races in a table (NULL: none, or an invalid race)
inline const u8* FindRacePair(const u8 (*pairs)[2], s32 num, u32 race, u32 other)
{
    if (race >= RACE_NUM || other >= RACE_NUM) {
        return NULL;
    }
    for (s32 i = 0; i < num; i++) {
        const u8* pair = pairs[i];
        if ((pair[0] == race && pair[1] == other) || (pair[0] == other && pair[1] == race)) {
            return pair;
        }
    }
    return NULL;
}

// the room item slot of the villager changed (g_UnknownAD655C, one bit per slot)
DECOMP_ALWAYS_INLINE void MarkNpcRoomItemChanged(s32 villager, s32 index)
{
    if (static_cast<u32>(villager) < 10) {
        g_UnknownAD655C[villager] |= 1 << index;
    }
}

// the item of the room slot is replaced by item; the old one goes to the list unk_0x8D6
DECOMP_ALWAYS_INLINE void ReplaceNpcRoomItem(SvNpc* npc, s32 index, const SvFgName* item, s32 isSend, s32 villager)
{
    SvFgName old = npc->Func310880(index);
    npc->Func11262C(&old);
    npc->Func112D48(index, item, isSend);
    MarkNpcRoomItemChanged(villager, index);
}
} // namespace

// 0x002FC9B8 (name is ours)
SvFgName SvNpc::GetNpcUmbrella() const
{
    return umbrella;
}

// 0x002FE4C0 (name is ours)
bool SvNpc::Func2FE4C0() const
{
    return npc.villagerId < 0x18F && npc.villagerPersonality < 8 && npc.townData2.IsValid() &&
           npc.townData1.IsValid();
}

// 0x0030A86C (name is ours)
void SvNpc::ClearNpcStatusUnk2_0()
{
    status.unk_0x2_0 = 0;
}

// 0x0030C75C (name is ours)
NpcNmlRecord* SvNpc::FindNpcNmlRecord() const
{
    u32 index = GetGardenData()->GetNpcData()->villagers.Func1193E8(npc.villagerId);
    if (index < 10) {
        return &g_NpcNmlRecords[index];
    }
    return NULL;
}

// 0x0030E3E0 (name is ours)
bool SvNpc::Func30E3E0() const
{
    return status.unk_0x1_1 == 2;
}

// 0x0030F6F8 (name is ours)
SvFgName SvNpc::GetNpcShirt() const
{
    return shirt;
}

// 0x00310814 (name is ours)
SvFgName SvNpc::GetNpcFurniture14() const
{
    return furniture[14];
}

// 0x00310820 (name is ours)
SvFgName SvNpc::GetNpcFurniture15() const
{
    return furniture[15];
}

// 0x003111FC (name is ours)
bool SvNpc::Func3111FC() const
{
    return status.unk_0x1_1 != 0;
}

// 0x00312114 (name is ours)
void SvNpc::SetNpcFurniture15(const SvFgName* item)
{
    furniture[15] = *item;
}

// 0x00312120 (name is ours)
void SvNpc::SetNpcFurniture14(const SvFgName* item)
{
    furniture[14] = *item;
}

// 0x00312870 (name is ours)
DECOMP_NOINLINE void SvNpc::Func312870()
{
    status.unk_0x1_0 = 1;
}

// 0x003128B0 (name is ours)
void SvNpc::SetNpcShirt(const SvFgName* shirt)
{
    this->shirt = *shirt;
}

// 0x0051D96C
u32 Func51D96C(const SvNpc* npc, const SvNpc* other)
{
    u32 value = 0;
    if (npc != NULL && other != NULL) {
        value = npc->GetVillagerCompatibility(other);
    }
    return value;
}

// 0x0051FF20 (name is ours)
u32 GetRaceCompatibility(u32 race, u32 other)
{
    if (race >= RACE_NUM || other >= RACE_NUM) {
        return 0;
    }
    if (FindRacePair(s_GoodRacePairs, 6, race, other) != NULL) {
        return 128;
    }
    if (race == other || FindRacePair(s_FairRacePairs, 4, race, other) != NULL) {
        return 64;
    }
    if (FindRacePair(s_BadRacePairs, 5, race, other) != NULL) {
        return 0;
    }
    return 32;
}

// 0x00520078 (name is ours)
u32 SvNpc::GetVillagerCompatibility(const SvNpc* other) const
{
    u32 value = 0;
    if (npc.Func302050() && other->npc.Func302050()) {
        u32 personality = Func2FE510(this);
        u32 otherPersonality = Func2FE510(other);
        if (personality < PERSONALITY_NUM && otherPersonality < PERSONALITY_NUM) {
            value = s_PersonalityCompatibility[personality][otherPersonality];
        } else {
            value = 0;
        }
        const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc.villagerId);
        const VillagerEntry* otherEntry = event::g_UnknownA84AEC.GetEntry(other->npc.villagerId);
        if (entry != NULL && otherEntry != NULL) {
            u32 sign = time::GetZodiacSign(entry->birthMonth >> 4, entry->birthDay);
            u32 otherSign = time::GetZodiacSign(otherEntry->birthMonth >> 4, otherEntry->birthDay);
            u32 element = sign < ZODIAC_SIGN_NUM ? s_ZodiacElements[sign] : ELEMENT_NUM;
            u32 otherElement = otherSign < ZODIAC_SIGN_NUM ? s_ZodiacElements[otherSign] : ELEMENT_NUM;
            u32 elementValue;
            if (element < ELEMENT_NUM && otherElement < ELEMENT_NUM) {
                elementValue = s_ElementCompatibility[element][otherElement];
            } else {
                elementValue = 0;
            }
            value += elementValue;
            value += GetRaceCompatibility(static_cast<u8>(entry->race), static_cast<u8>(otherEntry->race));
        }
    }
    return value;
}

// 0x005B8184 (name is ours)
void SvNpc::Func5B8184(s32 days)
{
    if (days < 0) {
        days = 1;
    }
    const s32 value = status.unk_0x1_3 + days;
    if (value < 7) {
        status.unk_0x1_3 = value;
    } else {
        status.unk_0x1_3 = 7;
    }
}

// 0x005B81BC (name is ours)
void SvNpc::PlaceItemInNpcRoom(const SvFgName* item, s32 isSend)
{
    if (item->IsEmpty() || !item->Func30B658() || !item->Func76BFD8()) {
        return;
    }
    const s32 villager = GetGardenPlus()->data.npcData.villagers.Func118CB4(&npc);
    const u32 kind = item->Func3054B8();
    if (kind >= 3) {
        return;
    }
    SvFgName current;

    if (item->Func303BD4()) {
        // the two slots 10 and 11
        const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc.villagerId);
        bool isFirst = false;
        bool isKept;
        if (kind != 0) {
            current = SvFgName(this->furniture[15]);
            isKept = Func112798(entry);
        } else {
            current = SvFgName(this->furniture[14]);
            isKept = Func1127A6(entry);
            isFirst = true;
        }
        if (Func2FE704(&current, item)) {
            return;
        }
        if (isKept) {
            if (current.IsEmpty()) {
                return;
            }
            if (!current.IsFurnitureOfType(item->GetFurnitureType())) {
                return;
            }
        }
        const s32 index = isFirst ? 10 : 11;
        Func112D48(index, item, isSend);
        MarkNpcRoomItemChanged(villager, index);
        if (current.PrepareForInventory()) {
            Func11262C(&current);
        }
        Func113CBC(item);
        return;
    }

    const u32 type = item->GetFurnitureType();
    const s8* range = s_NpcRoomItemRanges[kind][roomLayout >= 49 ? 1 : 0];
    const s32 start = range[0];
    const s32 end = range[1];
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc.villagerId);

    // a random slot with furniture of the same type
    {
        s32 found = -1;
        u32 num = 0;
        bool isInRoom = false;
        bool isSkipped = false;
        for (s32 i = start; i < end; i++) {
            current = Func310880(i);
            const bool isSame = Func2FE704(&current, item);
            if (!isInRoom) {
                isInRoom = isSame;
            }
            if (Func310588(entry, i) && !current.IsEmpty() && current.IsFurnitureOfType(type)) {
                if (isSame) {
                    if (type == 0 || type == 1 || type == 2 || type == 3 || type == 4) {
                        return;
                    }
                    isSkipped = true;
                    break;
                }
                num++;
                if (math::GetRandomF32(static_cast<f32>(num)) < 1.0f) {
                    found = i;
                }
            }
        }
        if (!isSkipped && found >= 0) {
            ReplaceNpcRoomItem(this, found, item, isSend, villager);
            Func113CBC(item);
            return;
        }

        // a random empty slot
        found = -1;
        num = 0;
        for (s32 i = start; i < end; i++) {
            if (!Func310588(entry, i)) {
                SvFgName slot = Func310880(i);
                if (slot.IsEmpty()) {
                    num++;
                    if (math::GetRandomF32(static_cast<f32>(num)) < 1.0f) {
                        found = i;
                    }
                }
            }
        }
        if (found >= 0) {
            SetNpcFurnitureA(found, item);
            MarkNpcRoomItemChanged(villager, found);
            Func113CBC(item);
            return;
        }
        if (isInRoom) {
            return;
        }
    }

    // a random free slot with furniture of the same type
    {
        s32 found = -1;
        u32 num = 0;
        for (s32 i = start; i < end; i++) {
            if (!Func310588(entry, i)) {
                current = Func310880(i);
                if (current.IsFurnitureOfType(type)) {
                    num++;
                    if (math::GetRandomF32(static_cast<f32>(num)) < 1.0f) {
                        found = i;
                    }
                }
            }
        }
        if (found >= 0) {
            ReplaceNpcRoomItem(this, found, item, isSend, villager);
            Func113CBC(item);
            return;
        }
    }

    // the items of the slots that came from the former homes of the villager (unk_0x82[0])
    BitSet32 free(10, ((1 << (end - start)) - 1) << start);
    SvFgName homeItems[5];
    s32 homeItemNum = 0;
    for (u32 h = 0; h < 16; h++) {
        SvNpcHomeHistory* home = GetNpcHomeHistory(h);
        if (home == NULL || !home->unk_0x0.IsValid()) {
            continue;
        }
        SvFgName homeItem(home->unk_0x82[0]);
        if (homeItem.IsEmpty()) {
            continue;
        }
        for (s32 i = start; i < end; i++) {
            SvFgName slot = Func310880(i);
            if (!Func2FE704(&homeItem, &slot)) {
                continue;
            }
            if (free.Test(i)) {
                homeItems[homeItemNum] = homeItem;
                homeItemNum++;
                free.Remove(i);
            } else {
                for (s32 k = 0; k < homeItemNum; k++) {
                    if (Func2FE704(&homeItem, &homeItems[k])) {
                        // (the original takes the home history of the index k of homeItems and drops the result)
                        SvNpcHomeHistory* other = GetNpcHomeHistory(k);
                        if (other != NULL && other->unk_0x0.IsValid() && time::SvTimeIsValid(&other->unk_0xD6)) {
                            Func2FB6DC(time::SvTimeToParameters(&home->unk_0xD6),
                                       time::SvTimeToParameters(&other->unk_0xD6));
                        }
                        break;
                    }
                }
            }
        }
    }
    for (s32 i = start; i < end; i++) {
        if (Func310588(entry, i)) {
            free.Remove(i);
        }
    }
    if (free.count > 0) {
        const s32 index = free.PickRandom();
        ReplaceNpcRoomItem(this, index, item, isSend, villager);
        Func113CBC(item);
        return;
    }

    // the oldest of them (the home history of the index of homeItems; no time counts as the oldest)
    nn::fnd::DateTimeParameters oldest = time::MakeDate(2150, 12, 31, 0, 0, 0);
    s32 oldestIndex = -1;
    for (s32 k = 0; k < homeItemNum; k++) {
        SvNpcHomeHistory* home = GetNpcHomeHistory(k);
        if (home == NULL || !home->unk_0x0.IsValid()) {
            continue;
        }
        if (!time::SvTimeIsValid(&home->unk_0xD6)) {
            oldestIndex = k;
        } else if (Func2FB6DC(oldest, time::SvTimeToParameters(&home->unk_0xD6))) {
            oldestIndex = k;
            oldest = time::SvTimeToParameters(&home->unk_0xD6);
        }
    }
    if (oldestIndex < 0) {
        return;
    }
    SvFgName target(homeItems[oldestIndex]);
    s32 found = -1;
    u32 num = 0;
    for (s32 i = start; i < end; i++) {
        if (!Func310588(entry, i)) {
            current = Func310880(i);
            if (Func2FE704(&current, &target)) {
                num++;
                if (math::GetRandomF32(static_cast<f32>(num)) < 1.0f) {
                    found = i;
                }
            }
        }
    }
    if (found >= 0) {
        ReplaceNpcRoomItem(this, found, item, isSend, villager);
        Func113CBC(item);
    }
}

// 0x005B8C58 (name is ours)
void SvNpc::Func5B8C58()
{
    status.movingToAnotherTown = 1;
}

// 0x005B8C70 (name is ours)
void SvNpc::Func5B8C70()
{
    status.unk_0x1_1 = 0;
}

// 0x005B8C88 (name is ours)
void SvNpc::Func5B8C88(bool isSet)
{
    status.unk_0x1_7 = isSet ? 1 : 0;
}

// 0x005B8CA8 (name is ours)
void SvNpc::Func5B8CA8()
{
    status.unk_0x2_2 = 1;
}

// 0x005B8CC0 (name is ours)
void SvNpc::Func5B8CC0(u16 year)
{
    unk_0x2490 = year;
}

// 0x005B8CCC (name is ours)
void SvNpc::Func5B8CCC()
{
    status.unk_0x0_3 = 0;
}

// 0x005B8CE4 (name is ours)
void SvNpc::Func5B8CE4(s32 value)
{
    if (!npc.Func302050()) {
        return;
    }
    if (!netgame::IsHost()) {
        return;
    }
    if (!netgame::IsStageControl()) {
        return;
    }
    if (status.isBoxed) {
        return;
    }

    // at half of the times one of the songs of the list unk_0x8C6 (at random) becomes the song of the villager
    SvFgName* song = &this->song;
    SvFgName old(*song);
    SvFgName newSong;
    if (math::GetRandomF32(100.0f) < 50.0f) {
        SvFgName chosen(SvFgName::s_Empty);
        u32 num = 0;
        for (s32 i = 0; i < 4; i++) {
            SvFgName* got = Func113D14(i);
            if (got->IsUsual() && !Func2FE704(got, &old) && got->GetKind() == item::KIND_MUSIC) {
                num++;
                if (!(math::GetRandomF32(num * 100.0f) > 100.0f)) {
                    chosen = *got;
                }
            }
        }
        newSong = chosen;
        if (!newSong.IsEmpty()) {
            *song = newSong;
            Func113CBC(&newSong);
            Func11262C(&old);
            if (value != 0) {
                SendNpcItemPacket(&newSong, -1);
            }
        }
    }

    // the furniture of the list unk_0x8C6 in three groups (ARMCC calls the implicit constructor of the arrays, a Thumb
    // copy at 0x0010C654 that builds the four SvFgName with __aeabi_vec_ctor_nocookie_nodtor; GCC inlines it, so the
    // copy has no counterpart here)
    sead::CheckedArray<SvFgName, 4> slotItems;
    sead::CheckedArray<SvFgName, 4> slotRoomItems;
    sead::CheckedArray<SvFgName, 4> roomItems;
    u32 slotItemNum = 0;
    u32 slotRoomItemNum = 0;
    u32 roomItemNum = 0;
    for (s32 i = 0; i < 4; i++) {
        SvFgName* got = Func113D14(i);
        if (got == NULL || !got->Func30B658() || !got->Func1126A0()) {
            continue;
        }
        if (got->Func31B2A0() && got->Func3054B8() == 0) {
            if (got->Func76BFD8()) {
                slotRoomItems[slotRoomItemNum++] = *got;
            } else {
                slotItems[slotItemNum++] = *got;
            }
        } else if (got->Func76BFD8()) {
            roomItems[roomItemNum++] = *got;
        }
    }

    // the first two groups may go into one of the four slots 12..15 (Func31082C)
    const s32 villager = GetGardenPlus()->data.npcData.villagers.Func118CB4(&npc);
    for (s32 pass = 0; pass < 2; pass++) {
        SvFgName* items;
        s32 num;
        if (pass == 0) {
            items = &slotItems[0];
            num = slotItemNum;
        } else {
            items = &slotRoomItems[0];
            num = slotRoomItemNum;
        }
        for (s32 i = 0; i < num; i++) {
            SvFgName* entry = &items[i];
            SvFgName item(*entry);
            BitSet32 places;
            places.Init(4, false);
            for (s32 j = 0; j < 4; j++) {
                SvFgName slot = this->Func31082C(j);
                if (!Func2FE704(&slot, &item)) {
                    // (the original adds the index of the item, not the one of the slot)
                    places.Add(i);
                }
            }
            s32 index;
            if (places.count - 4 == 0) {
                index = FindNpcFreeSlot();
                if (index < 0) {
                    index = Func2FF638(4);
                    if (index < 0) {
                        continue;
                    }
                }
            } else {
                if (!(math::GetRandomF32(static_cast<f32>(places.count - 4 + 1)) < 1.0f)) {
                    continue;
                }
                index = FindNpcFreeSlot();
                if (index < 0) {
                    index = places.PickRandom();
                    if (index < 0) {
                        continue;
                    }
                }
            }
            old = this->Func31082C(index);
            Func112D48(index + 12, &item, value);
            *entry = SvFgName::s_Empty;
            Func11262C(&old);
            if (static_cast<u32>(villager) < 10 && static_cast<u32>(index + 12) < 16) {
                g_UnknownAD655C[villager] |= 1 << (index + 12);
            }
            Func113CBC(&item);
        }
    }

    // the room items (the second group again, then the third)
    for (u32 i = 0; i < slotRoomItemNum; i++) {
        PlaceItemInNpcRoom(&slotRoomItems[i], value);
    }
    for (u32 i = 0; i < roomItemNum; i++) {
        PlaceItemInNpcRoom(&roomItems[i], value);
    }

    // the rest of the list unk_0x8C6 goes to the list unk_0x8D6
    for (s32 i = 0; i < 4; i++) {
        SvFgName* got = &this->unk_0x8C6[i];
        if (!got->IsEmpty()) {
            Func11262C(got);
            *got = SvFgName::s_Empty;
        }
    }
}

// 0x0030C798 (name is ours)
void Func30C798(u8* counter, SvNpc* npc, SvPlayer* player)
{
    SvPlayer* target = player != NULL ? player : g_pSvCurrentPlayer;
    SvPlayer* other = player != NULL ? player : g_pSvCurrentPlayer;
    s32 delta = 0;
    *counter = 0;
    if (npc->npc.Func302050() && other != NULL &&
        Func2FF70C(&GetGardenPlus()->data.players, &other->playerInfo.playerData)) {
        const SvNpcHomeHistory* history = Func309D90(npc, &other->playerInfo);
        if (history != NULL && history->unk_0x0.IsValid() && history->unk_0xBC_7) {
            const u32 value = history->unk_0xB9_1;
            const u32 random = GetRandom(10) + 1;
            delta = static_cast<s32>((static_cast<f32>(value) + 256.0f) * static_cast<f32>(random) * (1.0f / 128.0f) +
                                     0.5f);
        }
    }
    s32 value = *counter + delta;
    if (value < 0) {
        value = 0;
    } else if (value >= 32) {
        value = 32;
    }
    *counter = value;
    if ((npc->npc.Func302050() && target != NULL && npc->Func11AFA0(&target->playerInfo)) ||
        (npc->npc.Func302050() && target != NULL && Func11ABE0(npc, &target->playerInfo) != NULL)) {
        *counter = 32;
    }
}
