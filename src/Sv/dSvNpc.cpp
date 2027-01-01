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
#include "Ac/dAcNpcNmlExtern.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsSvDemo.h"
#include "Npc/dNpcNetShareInfo.h"
#include "Other/dHelpers30.h"
#include "Other/dRegion.h"
#include "Other/dTicketList.h"
#include "Sc/dScStageExtern.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvDayChangeB.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvNpcSickness.h"
#include "Sv/dSvTownTune.h"
#include "event/event_Api.h"
#include "field/dFdInfo.h"
#include "field/dFieldTypes.h"
#include "field/field_Extern.h"
#include "netgame/dNetGameMgr.h"
#include "script/dMailChecker.h"
#include "script/dPhrase.h"
#include "script/dStrCommonLabel.h"
#include "script/dStrMgr.h"
#include "script/dWordNumDigit.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadRandom.h"
#include "stage/stage_Api.h"
#include "weather/weather_Api.h"
#include <string.h>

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
inline void MarkNpcRoomItemChanged(s32 villager, s32 index)
{
    if (static_cast<u32>(villager) < 10) {
        g_UnknownAD655C[villager] |= 1 << index;
    }
}

// the item of the room slot is replaced by item; the old one goes to the list unk_0x8D6
inline void ReplaceNpcRoomItem(SvNpc* npc, s32 index, const SvFgName* item, s32 isSend, s32 villager)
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
void SvNpc::Func312870()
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
    SvPlayer* target = player != NULL ? player : PlayerGetOwnSvPlayer();
    SvPlayer* other = player != NULL ? player : PlayerGetOwnSvPlayer();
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

// A villager of the town (SvNpc, Sv/dSvNpc.h; names are ours). The Thumb part.
#pragma thumb

namespace {

// the villagers of the town
const u32 VILLAGER_NUM = 10;

} // namespace

namespace {
// the items of the room layout that Func319CC8 looks at / the places of their indices
const s32 ROOM_ITEM_NUM = 10;

const s32 ROOM_ITEM_PLACE_NUM = 4;

// the values of Func3054B8 are below this one (0..2)
const u32 ITEM_VALUE_NONE = 3;

// the bit of the player slot in the status bits 3..6 of the villager (SvNpcStatus::unk_0x0_3)
inline void SetStatusPlayerBit(SvNpcStatus* status, u32 slot)
{
    if (slot < 4) {
        status->unk_0x0_3 |= 1 << slot;
    }
}

// a counter of 4 bits goes down by the days (clamped to 0..14)
inline u32 CountDown14(u32 value, s32 delta)
{
    u32 result = value + delta;
    if (result > 14) {
        result = delta > 0 ? 14 : 0;
    }
    return result;
}

// the furniture items of a villager room (the layout of Func318FDC: 10 furniture items, Func30B5A8, then furniture 14
// and 15) and the four slots on them (Func31082C; places 12..15)
const u32 ROOM_FURNITURE_NUM = 10;

const u32 ROOM_LAYOUT_ITEM_NUM = 12;

const u32 ROOM_SLOT_NUM = 4;

const u32 ROOM_SLOT_PLACE_FIRST = 12;

const u32 ROOM_PLACE_NUM = 16;

// the size of the item list of Func318FDC
const u32 ROOM_LAYOUT_SIZE = ROOM_LAYOUT_ITEM_NUM * sizeof(FgDataItem);

// the ids 0x6000..0x6003 of a room layout give the orientation of a place (like dAcNpcNml_TalkRcpt.cpp)
enum RoomLayoutId {
    ROOM_LAYOUT_ID_UNKNOWN_6000 = 0x6000, // orientation 1
    ROOM_LAYOUT_ID_UNKNOWN_6001 = 0x6001, // orientation 3
    ROOM_LAYOUT_ID_UNKNOWN_6002 = 0x6002, // orientation 0
    ROOM_LAYOUT_ID_UNKNOWN_6003 = 0x6003, // orientation 2
};

// no orientation (another id; Func11AC64)
const u8 ORIENTATION_NONE = 4;

const u32 ORIENTATION_NUM = 4;

// the place kinds of an item that holds slot items (Func3054B8; one bit each in the mask)
enum PlaceKind {
    PLACE_KIND_0 = 0,
    PLACE_KIND_1 = 1,
    PLACE_KIND_2 = 2,
};

// the bits of g_UnknownAD655C: the places of the villager whose items are still to be set in its house stage
inline bool TakeNpcPlaceBit(s32 villager, u32 place)
{
    if (static_cast<u32>(villager) >= VILLAGER_NUM) {
        return false;
    }
    const u16 bits = g_UnknownAD655C[villager];
    if ((bits & (1 << place)) == 0) {
        return false;
    }
    g_UnknownAD655C[villager] = bits & ~(1 << place);
    return true;
}

// (inline) the orientation of a place of the layout; false for another id
inline bool GetRoomOrientation(u16 id, u8* orientation)
{
    switch (id) {
    case ROOM_LAYOUT_ID_UNKNOWN_6000:
        *orientation = 1;
        return true;
    case ROOM_LAYOUT_ID_UNKNOWN_6001:
        *orientation = 3;
        return true;
    case ROOM_LAYOUT_ID_UNKNOWN_6002:
        *orientation = 0;
        return true;
    case ROOM_LAYOUT_ID_UNKNOWN_6003:
        *orientation = 2;
        return true;
    }
    return false;
}

// (inline) an item of the room is set into the layer (and, if it waited for it, into the stage of the current stage) or
// into the house stage of the villager
inline void PlaceRoomItem(const SvFgName& item, u8 orientation, s32 x, s32 z, SvFgBlock* layer,
                                        u8 layerIndex, u32 place, s32 villager, u8 houseStage, SvFgName* placed)
{
    const u32 value = item.Func319750();
    if (layer != NULL) {
        placed->Func311860(item, orientation);
        layer->SetFg(*placed, x, z);
        if (TakeNpcPlaceBit(villager, place)) {
            Func319770(x, z, layerIndex, value, stage::GetCurrent());
        }
    } else {
        Func319770(x, z, layerIndex, value, houseStage);
    }
}

// (inline) a record of the history of the villager (home[16])
inline SvNpcHomeHistory* GetNpcHome(SvNpc* npc, u32 index)
{
    return index < 16 ? &npc->home[index] : NULL;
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

// the number of places of the two item lists
const s32 NPC_ITEM_LIST_NUM = 4;

// the empty items of a list of four move to the end (the order of the others stays)
inline void PackItemList(SvFgName* items)
{
    for (s32 i = 0; i < NPC_ITEM_LIST_NUM - 1; i++) {
        SvFgName* item = &items[i];
        if (item->IsEmpty()) {
            s32 j = i + 1;
            for (; j < NPC_ITEM_LIST_NUM; j++) {
                if (!items[j].IsEmpty()) {
                    break;
                }
            }
            if (j >= NPC_ITEM_LIST_NUM) {
                return;
            }
            *item = items[j];
            items[j] = SvFgName::s_Empty;
        }
    }
}

// the records of the players at a villager
const u32 HOME_HISTORY_NUM = 0x10;

// the letters of a villager
const u32 NPC_LETTER_NUM = 5;

// the default of the years birthdayLetterYears of a villager
const u16 NPC_DEFAULT_YEAR = 2011;

// the items of the shop of the Able Sisters (five items, then the items of the eight displays)
const u32 ABLE_DISPLAY_SLOT = 5;

const u32 ABLE_DISPLAY_NUM = 8;

const u32 ABLE_SLOT_NUM = ABLE_DISPLAY_SLOT + ABLE_DISPLAY_NUM;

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
} // namespace

// (in the table of the day states: on a fine day without an event, when the request unk_0x8DFA of the current player is
// not set, a random villager of the set with unk_0x250E 1 gets the state 4 and the request is set up)
// 0x0010D574 (name is ours)
void SvNpc::Func10D574(BitSet32* villagers)
{
    SvNpc* npcs = this;
    if (event::Func308E74() != event::EVENT_ID_NONE) {
        return;
    }
    if (weather::GetTodayForecast() != weather::FORECAST_FINE) {
        return;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    SvPlayerUnk8DFA* request = &player->unk_0x8DFA;
    if (request->Func309DC8()) {
        return;
    }
    BitSet32 set;
    set = *villagers;
    for (u32 i = 0; i < 10; i++) {
        SvNpc* npc = &npcs[i];
        if (!(npc->Func2FE4C0() && npc->unk_0x250E == 1)) {
            set.Remove(i);
        }
    }
    const s32 index = AssignRandomVillagerState(&set, 4);
    if (index == -1) {
        return;
    }
    villagers->Remove(index);
    request->Func30A834();
}

// (the state 0 goes to a random villager when no event is on and the request unk_0x8D4C of the player is not set; in
// the table 0x0095D264)
// 0x0010DA40 (name is ours)
void SvNpc::Func10DA40(BitSet32* villagers)
{
    if (event::Func308E74() != event::EVENT_ID_NONE) {
        return;
    }
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player != NULL && !player->unk_0x8D4C.Func309DC8()) {
        AssignRandomVillagerState(villagers, 0);
    }
}

// (the state 2 goes to a random villager when no event is on, the request unk_0x8D5C of the player is not set and the
// town has a fruit tree with ripe fruit; in the table 0x0095D264)
// 0x0010DA74 (name is ours)
void SvNpc::Func10DA74(BitSet32* villagers)
{
    if (event::Func308E74() != event::EVENT_ID_NONE) {
        return;
    }
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL || player->unk_0x8D5C.Func309DC8()) {
        return;
    }
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return;
    }
    for (s32 z = 16; z < 80; z++) {
        for (s32 x = 16; x < 96; x++) {
            const SvFgName* item = field->GetFg(x, z, 0);
            if (item != NULL && item->IsGrownFruitTree() && item->IsFruitRipe()) {
                AssignRandomVillagerState(villagers, 2);
                return;
            }
        }
    }
}

// (the state 16 or 17 goes to a random villager when the record unk_0x173CA is not set and no event is on; in the
// table 0x0095D264)
// 0x0010DAF4 (name is ours)
void SvNpc::Func10DAF4(BitSet32* villagers)
{
    SvNpc* npcs = this;
    if (!SvVillagers::FromNpcs(npcs)->unk_0x173C6.unk_0x16.Func309DC8() && event::Func308E74() == event::EVENT_ID_NONE) {
        AssignRandomVillagerState(villagers, Func2FF638(2) ? 17 : 16);
    }
}

// 0x0010DEE4 (name is ours)
void SvNpc::Func10DEE4(BitSet32* villagers)
{
    SvNpc* npcs = this;
    if (!SvVillagers::FromNpcs(npcs)->unk_0x173A0.unk_0x16.Func309DC8() && event::Func308E74() == event::EVENT_ID_NONE) {
        AssignRandomVillagerState(villagers, Func2FF638(2) ? 15 : 14);
    }
}

// (a random villager of the villagers gets the talk topic 6 for tomorrow, when no event is on and tomorrow is no event
// day of the kind 0)
// 0x0010E59C (name is ours)
void SvNpc::Func10E59C(BitSet32* villagers)
{
    SvNpc* npcs = this;
    nn::fnd::DateTimeParameters tomorrow = *time::GetCurrentDate();
    event::AddDays(&tomorrow, 1);
    if (event::Func308E74() != event::EVENT_ID_NONE || event::IsEventDayOfKind(tomorrow, 0)) {
        return;
    }
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL || player->unk_0x8D84.Func309DC8()) {
        return;
    }
    BitSet32 left;
    left = *villagers;
    while (left.count != 0) {
        const s32 index = left.PickRandom();
        NpcNmlRecord* record = Func2FE4A0(index);
        SvNpc* npc = GetValidVillager(npcs, index);
        if (record != NULL && npc != NULL) {
            record->unk_0x24 = 6;
            villagers->Remove(index);
            return;
        }
        left.Remove(index);
    }
}

// (the state 5 goes to a random villager when no event is on and the request unk_0x8D6C of the player is not set; in
// the table 0x0095D264)
// 0x0010ED9C (name is ours)
void SvNpc::Func10ED9C(BitSet32* villagers)
{
    if (event::Func308E74() != event::EVENT_ID_NONE) {
        return;
    }
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player != NULL && !player->unk_0x8D6C.Func309DC8()) {
        AssignRandomVillagerState(villagers, 5);
    }
}

// 0x0011262C (name is ours)
void SvNpc::Func11262C(const SvFgName* item)
{
    if (item->IsEmpty()) {
        return;
    }
    Func311AE8();
    SvFgName* items = unk_0x8D6;
    for (s32 i = 0; i < NPC_ITEM_LIST_NUM; i++) {
        if (items[i].IsName(SvFgName::NAME_EMPTY)) {
            items[i] = *item;
            return;
        }
    }
    // full: the oldest item goes
    items[0] = SvFgName::s_Empty;
    Func311AE8();
    items[NPC_ITEM_LIST_NUM - 1] = *item;
}

// 0x00112710 (name is ours)
SvNpcHomeHistory* SvNpc::GetNpcHomeHistory(u32 index)
{
    if (index < 16) {
        return &home[index];
    }
    return NULL;
}

// 0x00112D48 (name is ours)
void SvNpc::Func112D48(s32 index, const SvFgName* item, s32 value)
{
    if (static_cast<u32>(index) >= 16) {
        return;
    }
    if (index >= 12) {
        SetNpcFurnitureB(index - 12, item);
    } else if (index >= 10) {
        if (index == 10) {
            SetNpcFurniture14(item);
        } else {
            SetNpcFurniture15(item);
        }
    } else {
        SetNpcFurnitureA(index, item);
    }
    if (value != 0) {
        ItemBytes bytes;
        Func3121E8(&bytes, FindVillagerIndex(&npc, GetTownVillagers(), VILLAGER_NUM), item, index);
        SendNpcPacket17(netgame::PLAYER_NO_TARGET_ALL, reinterpret_cast<const u32*>(&bytes));
    }
}

// 0x00112DB0 (name is ours)
void SvNpc::ResetNpcForMoveIn()
{
    unk_0x2514 = 0xFF;
    ClearNpcLetters();
    SetDefaultCatchphrase();
    ResetNpcDesignShirt();
}

// 0x00112E1C (name is ours)
bool SvNpc::Func112E1C(const SvFgName* item)
{
    if (item->IsEmpty() || item->Func30BB68()) {
        unk_0x8E6 = *item;
        return true;
    }
    return false;
}

// 0x00112FB0 (name is ours)
void SvNpc::Func112FB0(s32 value, SvPlayer* player, s32 c)
{
    if (player == NULL) {
        player = Func3091F0(Func3091E4());
    }
    if (player == NULL) {
        return;
    }
    s32 points = Func311D04(this, value, &player->playerInfo, c);
    if (points > 0) {
        AddPermitPoints(player, points, true);
    }
}

// 0x00113008 (name is ours)
SvNpcHomeHistory* Func113008(SvNpc* npc, SvPlayer* player, bool a)
{
    SvNpcHomeHistory* history = Func30A1C4(npc, &player->playerInfo);
    if (history != NULL) {
        return history;
    }
    u32 index;
    for (index = 0; index < HOME_HISTORY_NUM; index++) {
        if (!npc->home[index].unk_0x0.IsValid()) {
            break;
        }
    }
    if (index >= HOME_HISTORY_NUM) {
        index = SelectNpcHomeHistory(Func106330, &npc->home[0], &npc->home[HOME_HISTORY_NUM]);
        if (index >= HOME_HISTORY_NUM) {
            index = SelectNpcHomeHistory(Func106204, &npc->home[0], &npc->home[HOME_HISTORY_NUM]);
        }
    }
    if (index >= HOME_HISTORY_NUM) {
        return NULL;
    }
    history = &npc->home[index];
    if (history != NULL) {
        history->SetupNpcHomeHistory(player, a, NULL, NULL);
    }
    return history;
}

// 0x0011309C (name is ours)
void SvNpc::ClearNpcLetters()
{
    letter[NPC_LETTER_NUM - 1].Clear();
    for (s32 i = 0; i < 4; i++) {
        letter[i].Clear();
        GetNpcYears(this)[static_cast<u8>(i)] = NPC_DEFAULT_YEAR;
    }
}

// 0x001130E0 (name is ours)
void SvNpc::ClearNpcRecordFlags()
{
    ClearNpcStatusUnk2_0();
    for (s32 i = 0; i < static_cast<s32>(HOME_HISTORY_NUM); i++) {
        SvNpcHomeHistoryFlags* flags = &home[i].flags;
        flags->unk_0x2_1 = 0;
        flags->unk_0x2_2 = 0;
        flags->unk_0x6_1 = 0;
        flags->unk_0x6_3 = 0;
    }
}

// 0x00113118 (name is ours)
void SvNpc::SetNpcUnk8BE(s32 days, const nn::fnd::DateTimeParameters* date)
{
    nn::fnd::DateTimeParameters day;
    if (date != NULL) {
        day = *date;
    } else {
        day = *time::GetCurrentDate();
    }
    Func312848(&day, days, 0, 0, 0);
    unk_0x8BE = Func31285C(&day);
}

// 0x00113168 (name is ours)
void SvNpc::SetNpcMelodyToTownTune()
{
    reinterpret_cast<SvMailMelody&>(melody) =
        reinterpret_cast<const SvMailMelody&>(GetGardenPlus()->data.townData.townTune);
    Func312870();
}

// 0x00113190 (name is ours)
void SvNpc::UpdateNpcDecemberItem()
{
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    time::Func308EF0(&date);
    SvFgName* item = &unk_0x8EA;
    if (!Func312888(this) || date.month != 12 || date.day > 24) {
        *item = SvFgName::s_Empty;
        return;
    }
    if (!item->IsEmpty() && unk_0x2490 == date.year) {
        return;
    }
    SvFgNameSet set;
    set.AddAllCategories();
    SvNpc* npcs = GetTownVillagers();
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        SvNpc* other = GetVillagerAt(npcs, i);
        if (other == NULL || !other->Func2FE4C0() || other == NULL || other == this) {
            continue;
        }
        if (!other->unk_0x8EA.IsEmpty()) {
            set.RemoveFgName(&other->unk_0x8EA);
        }
    }
    *item = set.PickFgName();
    Func5B8CC0(date.year);
}

// 0x0011328C (name is ours)
void SvNpc::ResetNpcYears()
{
    birthdayLetterYears[0] = NPC_DEFAULT_YEAR;
    birthdayLetterYears[1] = NPC_DEFAULT_YEAR;
    birthdayLetterYears[2] = NPC_DEFAULT_YEAR;
    birthdayLetterYears[3] = NPC_DEFAULT_YEAR;
    for (u32 i = 0; i < HOME_HISTORY_NUM; i++) {
        SvNpcHomeHistory* history = &home[i];
        if (history != NULL && history->unk_0x0.IsValid()) {
            history->flags.unk_0x7_5 = 0;
        }
    }
    date2.Set(time::GetCurrentDate());
}

// 0x001132F8 (name is ours)
void SvNpc::SetCommonCatchphrase()
{
    char16 buffer[11];
    script::WordPtr word(buffer, 11);
    if (script::StrMgr::s_pInstance->GetString(&word, "STR_Common", STR_COMMON_UNKNOWN_39)) {
        script::WordPtrSv catchphrase(GetNpcCatchphrase(this));
        catchphrase.CopyFrom(word);
    }
}

// 0x00113348 (name is ours)
void SvNpc::ResetNpcRecordDailyFlags(s32 days)
{
    const nn::fnd::DateTimeParameters* today = time::GetCurrentDate();
    for (u32 i = 0; i < HOME_HISTORY_NUM; i++) {
        SvNpcHomeHistoryFlags* flags = &home[i].flags;
        flags->unk_0x4_1 = 0;
        flags->unk_0x4_4 = 0;
        flags->unk_0x6_2 = 0;
        flags->unk_0x6_6 = 0;
        flags->unk_0x7_0 = 0;
        // (kept only on New Year's Day after one day)
        if (days != 1 || today->month != 1 || today->day != 1) {
            flags->unk_0x7_1 = 0;
        }
        flags->unk_0x7_2 = 0;
        flags->unk_0x7_6 = 0;
        flags->unk_0x5_2 = 0;
        if (IsVillagerBirthday(this, NULL)) {
            flags->unk_0x5_6 = 0;
        } else if (GetNpcBirthdayYear(7, 0, NULL) == -1) {
            flags->unk_0x5_1 = 0;
        }
        flags->unk_0x5_4 = 0;
        flags->unk_0x5_5 = 0;
        flags->unk_0x6_0 = 0;
        flags->unk_0x7_7 = 0;
        flags->unk_0x8_1 = 0;
        flags->unk_0x8_2 = 0;
    }
}

// 0x00113410 (name is ours)
void SvNpc::SendNpcItemPacket(const SvFgName* item, s32 index)
{
    ItemBytes bytes;
    Func3121E8(&bytes, FindVillagerIndex(&npc, GetTownVillagers(), VILLAGER_NUM), item, index);
    SendNpcPacket17(netgame::PLAYER_NO_TARGET_ALL, reinterpret_cast<const u32*>(&bytes));
}

// 0x00113448 (name is ours)
void SvNpc::ClearNpcPlayerLetters()
{
    for (s32 i = 0; i < 4; i++) {
        letter[i].Clear();
        GetNpcYears(this)[static_cast<u8>(i)] = NPC_DEFAULT_YEAR;
    }
}

// 0x00113480 (name is ours)
void SvNpc::Func113480()
{
    for (u32 i = 0; i < HOME_HISTORY_NUM; i++) {
        SvNpcHomeHistory* history = &home[i];
        if (history->unk_0x0.IsValid()) {
            history->flags.unk_0x6_5 = 0;
        }
    }
}

// 0x001134AC (name is ours)
void SvNpc::Func1134AC(const void* data)
{
    if (status.unk_0x2_2) {
        return;
    }
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc.GetVillagerId());
    if (data != NULL && entry != NULL) {
        sead::FixedSafeString<20> infoModel(sead::SafeStringBase<char>(GetCampingCarInfoModelName(const_cast<NpcCampingCarInfo*>(static_cast<const NpcCampingCarInfo*>(data)))));
        if (infoModel.isEqual(sead::SafeStringBase<char>(GetVillagerModelName(const_cast<VillagerEntry*>(entry))))) {
            u32 takenMask = 0;
            for (s32 i = 0; i < 10; i++) {
                SvFgName item = Func30B5A8(i);
                SvFgName taken = TakeCampingCarItem(&takenMask, &item, static_cast<const NpcCampingCarInfo*>(data));
                SetNpcFurnitureA(i, &taken);
            }
            for (s32 i = 0; i < 4; i++) {
                SvFgName item = Func31082C(i);
                SvFgName taken = TakeCampingCarItem(&takenMask, &item, static_cast<const NpcCampingCarInfo*>(data));
                SetNpcFurnitureB(i, &taken);
            }
            {
                SvFgName item = GetNpcFurniture14();
                SvFgName taken = TakeCampingCarItem(&takenMask, &item, static_cast<const NpcCampingCarInfo*>(data));
                SetNpcFurniture14(&taken);
            }
            {
                SvFgName item = GetNpcFurniture15();
                SvFgName taken = TakeCampingCarItem(&takenMask, &item, static_cast<const NpcCampingCarInfo*>(data));
                SetNpcFurniture15(&taken);
            }
        }
    }
    Func5B8CA8();
}

// 0x001135F4 (name is ours)
s32 SvNpc::DressNpcInAbleDesign(bool isCopyDesign)
{
    SvTownShops* shops = &GetGardenPlus()->data.townData.shops;
    const SvFgName* able = shops->ableSisters.items;
    if (able == NULL) {
        return -1;
    }
    // the displays whose design is for sale
    BitSet32 displays;
    displays.num = ABLE_DISPLAY_NUM;
    displays.bits = 0;
    displays.count = 0;
    for (u32 i = ABLE_DISPLAY_SLOT; i < ABLE_SLOT_NUM; i++) {
        SvFgName item = Func713EC0(able, i);
        if (Func76BEB0(&item)) {
            AddBit(&displays, i - ABLE_DISPLAY_SLOT);
        }
    }
    // not the design the villager wore last
    s32 last = static_cast<s8>(unk_0x2514);
    if (static_cast<u32>(last) < ABLE_DISPLAY_NUM) {
        RemoveBit(&displays, last);
    }
    if (displays.count <= 0) {
        return -1;
    }
    s32 display = displays.PickRandom();
    unk_0x2514 = display;
    s32 villager = FindVillagerIndex(&npc, GetTownVillagers(), VILLAGER_NUM);
    SvFgName shirt(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_SHIRT));
    shirt.Func304EA0(1, villager, 0);
    this->shirt = shirt;
    if (isCopyDesign) {
        pattern.Assign(shops->ableSisters.displays.GetDesign(display));
    }
    return display;
}

// 0x00113704 (name is ours)
void SvNpc::SetNpcBirthdayWords(script::Phrase* phrase) const
{
    script::WordNumDigit month;
    script::WordNumDigit day;
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc.GetVillagerId());
    switch (GetRegion()) {
    case event::REGION_EUROPE_ENGLISH:
    case event::REGION_EUROPE_SPANISH:
    case event::REGION_EUROPE_FRENCH:
    case event::REGION_EUROPE_ITALIAN:
    case event::REGION_EUROPE_GERMAN:
    case event::REGION_AMERICA_SPANISH:
    case event::REGION_AMERICA_FRENCH:
        month.Func312CD4(entry != NULL ? entry->birthMonth >> 4 : 1, 2, 6, 4);
        day.Func312CD4(entry != NULL ? entry->birthDay : 1, 2, 6, 4);
        break;
    default:
        month.Func312CD4(entry != NULL ? entry->birthMonth >> 4 : 1, 10, 10, 4);
        day.Func312CD4(entry != NULL ? entry->birthDay : 1, 10, 10, 4);
        break;
    }
    phrase->SetTag4_6(month, 0);
    phrase->SetTag4_6(day, 1);
}

// 0x001137D4 (name is ours)
void SvNpc::ClearNpcDesign()
{
    pattern.Clear();
    SvFgName shirt = GetNpcShirt();
    if (!shirt.Func30F704()) {
        return;
    }
    if (npc.GetNpcGender() != 0) {
        SvFgName tee(static_cast<SvFgName::ID>(SvFgName::NAME_RED_GYM_TEE));
        SetNpcShirt(&tee);
    } else {
        SvFgName tee(static_cast<SvFgName::ID>(SvFgName::NAME_BLUE_GYM_TEE));
        SetNpcShirt(&tee);
    }
}

// 0x00113840 (name is ours)
SvMail* SvNpc::Func113840(SvPlayer* player)
{
    if (player == NULL) {
        return NULL;
    }
    // a random letter of the villager that is not from the player (the last letter counts first)
    const SvPersonalId* id = &player->playerInfo;
    SvMail* result = NULL;
    s32 num = 0;
    SvMail* last = &this->letter[NPC_LETTER_NUM - 1];
    const SvPersonalId* sender = last->Func311C40();
    if (sender != NULL && !sender->IsSamePersonalId(id)) {
        num = 1;
        result = last;
    }
    for (s32 i = 0; i < 4; i++) {
        SvMail* letter = &this->letter[i];
        sender = letter->Func311C40();
        if (sender != NULL && !sender->IsSamePersonalId(id)) {
            num++;
            if (Func2FF638(num) == 0) {
                result = letter;
            }
        }
    }
    return result;
}

// 0x001138BC (name is ours)
void SvNpc::Func1138BC(s32 index)
{
    u32 villager = FindVillagerIndex(&npc, GetTownVillagers(), VILLAGER_NUM);
    if (villager < VILLAGER_NUM) {
        g_UnknownAD655C[villager] |= 1 << index;
    }
}

// 0x00113CBC (name is ours)
bool SvNpc::Func113CBC(const SvFgName* item)
{
    if (item->IsEmpty()) {
        return false;
    }
    const u16 id = item->GetFgNameId();
    SvFgName* items = unk_0x8C6;
    for (s32 i = 0; i < NPC_ITEM_LIST_NUM; i++) {
        if (items[i].IsName(id)) {
            items[i] = SvFgName::s_Empty;
            Func3132E4();
            return true;
        }
    }
    return false;
}

// 0x00113D14 (name is ours)
// 0x0011B394 (copy)
SvFgName* SvNpc::Func113D14(s32 index)
{
    if (static_cast<u32>(index) < NPC_ITEM_LIST_NUM) {
        return &unk_0x8C6[index];
    }
    return NULL;
}

// the field AddUnk0x4_1 of the record is increased; when the current stage is the house of the villager, also the
// field AddUnk0x4_4 (called by AcNpcNml)
// (the members are built: the design, the melody, the time, the items, the 16 records, the letters, the years ...)
// 0x00113D2C (name is ours)
SvNpc::SvNpc()
{
    this->ClearVillager();
}

// 0x00119900 (name is ours)
bool SvNpc::Func119900() const
{
    return status.hasMoved;
}

// 0x00119910 (name is ours)
SvFgName* SvNpc::Func119910(s32 index)
{
    return static_cast<u32>(index) < 4 ? &unk_0x8D6[index] : NULL;
}

// 0x00119950 (name is ours)
bool SvNpc::HasNpcItem(const SvFgName* item)
{
    for (s32 i = 0; i < static_cast<s32>(ROOM_FURNITURE_NUM); i++) {
        const SvFgName furniture = Func30B5A8(i);
        if (Func2FE704(&furniture, item)) {
            return true;
        }
    }
    for (s32 i = 0; i < static_cast<s32>(ROOM_SLOT_NUM); i++) {
        const SvFgName slot = Func31082C(i);
        if (Func2FE704(&slot, item)) {
            s32 x;
            s32 z;
            s32 orientation;
            return Func11AC64(&x, &z, &orientation, i, false);
        }
    }
    return false;
}

// the items of the room of a villager are set into the layers (layer 0 the layout items, layer 1 the slot items) or into
// its house stage; the places that waited for it (g_UnknownAD655C) are set in the current stage too. A boxed villager
// has moving boxes on some places and no slot items. False for an invalid villager or a layout id that is not a place.
// 0x001199C4 (name is ours)
bool SvNpc::Func1199C4(const FgDataItem* items, SvFgBlock* layer0, SvFgBlock* layer1)
{
    if (!npc.Func302050()) {
        return false;
    }
    const s32 villager = FindVillagerIndex(&npc, GetGardenPlus()->data.npcData.villagers.npcs, VILLAGER_NUM);
    const u8 houseStage = static_cast<u8>(villager + stage::NAME_NPC_HOUSE_0);
    npc.Func319650(false);
    SvFgName item;
    SvFgName placed;
    const bool isBoxed = status.isBoxed;
    u32 recordNum = 0;
    u32 kinds = 0;
    s32 recordItems[ROOM_FURNITURE_NUM];
    u8 recordOrientations[ROOM_FURNITURE_NUM + 2];
    u8 recordKinds[ROOM_FURNITURE_NUM + 2];
    u32 i;
    for (i = 0; i < ROOM_FURNITURE_NUM; i++) {
        u8 orientation;
        if (!GetRoomOrientation(items[i].id, &orientation)) {
            return false;
        }
        if (isBoxed) {
            switch (i) {
            case 0:
                item = SvFgName(SvFgName::NAME_MOVING_BOXES_LARGE);
                break;
            case 2:
                item = SvFgName(SvFgName::NAME_MOVING_BOXES_MEDIUM);
                break;
            case 4:
            case 6:
            case 8:
            case 9:
                item = SvFgName(SvFgName::NAME_MOVING_BOXES);
                break;
            default:
                item = SvFgName::s_Empty;
                break;
            }
        } else {
            item = Func30B5A8(i);
        }
        if (item.IsEmpty()) {
            continue;
        }
        if (item.Func30B658() && item.Func3196E0()) {
            recordItems[recordNum] = i;
            recordOrientations[recordNum] = orientation;
            const u32 kind = item.Func3054B8();
            recordKinds[recordNum] = kind;
            kinds |= 1 << kind;
            recordNum++;
        }
        PlaceRoomItem(item, orientation, items[i].x, items[i].z, layer0, 0, i, villager, houseStage, &placed);
    }
    for (i = ROOM_FURNITURE_NUM; i < ROOM_LAYOUT_ITEM_NUM; i++) {
        u8 orientation;
        if (!GetRoomOrientation(items[i].id, &orientation)) {
            return false;
        }
        if (isBoxed) {
            item = SvFgName::s_Empty;
        } else if (i == ROOM_FURNITURE_NUM) {
            item = GetNpcFurniture14();
        } else {
            item = GetNpcFurniture15();
        }
        if (item.IsEmpty()) {
            continue;
        }
        PlaceRoomItem(item, orientation, items[i].x, items[i].z, layer0, 0, i, villager, houseStage, &placed);
    }
    if (isBoxed || recordNum == 0) {
        return true;
    }
    // the slot items on the items that hold them
    switch (kinds) {
    case 1 << PLACE_KIND_0: {
        u32 record = 0;
        for (u32 slot = 0; slot < ROOM_SLOT_NUM && record < recordNum; slot++) {
            item = Func31082C(slot);
            if (item.IsEmpty()) {
                continue;
            }
            const FgDataItem& base = items[recordItems[record]];
            PlaceRoomItem(item, recordOrientations[record], base.x, base.z, layer1, 1, ROOM_SLOT_PLACE_FIRST + slot,
                          villager, houseStage, &placed);
            record += 2;
        }
        break;
    }
    case 1 << PLACE_KIND_1:
    case 1 << PLACE_KIND_2: {
        const s8(*first)[2];
        const s8(*second)[2];
        if (kinds == 1 << PLACE_KIND_2) {
            first = s_RoomSlotOffsets2A;
            second = s_RoomSlotOffsets2B;
        } else {
            first = s_RoomSlotOffsets1A;
            second = s_RoomSlotOffsets1B;
        }
        u32 count = 0;
        u32 record = 0;
        for (u32 slot = 0; slot < ROOM_SLOT_NUM && record < recordNum; slot++) {
            item = Func31082C(slot);
            if (item.IsEmpty()) {
                continue;
            }
            const u8 orientation = recordOrientations[record];
            const FgDataItem& base = items[recordItems[record]];
            const s8(*offsets)[2] = (count & 1) != 0 ? second : first;
            const s32 x = base.x + offsets[orientation][0];
            const s32 z = base.z + offsets[orientation][1];
            PlaceRoomItem(item, orientation, x, z, layer1, 1, ROOM_SLOT_PLACE_FIRST + slot, villager, houseStage, &placed);
            if (count != 0) {
                record++;
            }
            count++;
        }
        break;
    }
    default: {
        u32 record = 0;
        for (u32 slot = 0; slot < ROOM_SLOT_NUM && record < recordNum; slot++) {
            item = Func31082C(slot);
            if (item.IsEmpty()) {
                continue;
            }
            const u8 orientation = recordOrientations[record];
            const FgDataItem& base = items[recordItems[record]];
            if (orientation >= ORIENTATION_NUM) {
                break;
            }
            s32 x;
            s32 z;
            switch (recordKinds[record]) {
            case PLACE_KIND_0:
                x = base.x;
                z = base.z;
                break;
            case PLACE_KIND_1:
                x = base.x + s_RoomSlotOffsets1B[orientation][0];
                z = base.z + s_RoomSlotOffsets1B[orientation][1];
                break;
            case PLACE_KIND_2:
                x = base.x + s_RoomSlotOffsets2A[orientation][0];
                z = base.z + s_RoomSlotOffsets2A[orientation][1];
                break;
            default:
                continue;
            }
            if (x == -1 || z == -1) {
                continue;
            }
            PlaceRoomItem(item, orientation, x, z, layer1, 1, ROOM_SLOT_PLACE_FIRST + slot, villager, houseStage, &placed);
            record++;
        }
        break;
    }
    }
    return true;
}

// the sleeping hours of the villager by its personality (hour << 8 | minute; isEnd: the end, else the start), with the
// early bird / night owl ordinance (like Func309B70)
// 0x00119FFC (name is ours)
u32 SvNpc::GetNpcSleepHour(u32 isEnd)
{
    const u32 personality = Func2FE510(this);
    if (GetGardenPlus()->data.townData.townFlags.earlyBirdOrdinance) {
        if (isEnd != 0) {
            return s_SleepEndsEarlyBird[personality];
        }
        return s_SleepHours[personality].start;
    }
    if (GetGardenPlus()->data.townData.townFlags.nightOwlOrdinance) {
        if (isEnd != 0) {
            return s_SleepHours[personality].end;
        }
        return s_SleepStartsNightOwl[personality];
    }
    return (&s_SleepHours[personality].start)[isEnd];
}

// 0x0011A068 (name is ours)
SvMail* SvNpc::Func11A068(u32 playerIndex)
{
    return playerIndex < 4 ? &letter[playerIndex] : NULL;
}

// 0x0011A084 (name is ours)
s32 SvNpc::Func11A084() const
{
    SvNpc* self = const_cast<SvNpc*>(this);
    if (!npc.Func302050()) {
        return 2;
    }
    const s32 villager = FindVillagerIndex(&npc, GetGardenPlus()->data.npcData.villagers.npcs, VILLAGER_NUM);
    if (FindBirthdayVillager(villager) >= 0 && self->Func309A14()) {
        return 1;
    }
    if (status.isBoxed || status.hasMoved) {
        return 1;
    }
    SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
    SvPlayer* current = SvGetCurrentPlayer();
    if (current != NULL) {
        SvPlayerUnk8DFA* request = &current->unk_0x8DFA;
        if (request->Func3097A8()) {
            if (request->unk_0xC == villager) {
                return 0;
            }
            if (request->villager == villager) {
                return 1;
            }
        }
    }
    // (an inline of the record of the kind; only its address is tested)
    const SvNpcDataUnk173A4* record;
    switch (SvVillagers::FromNpcs(npcs)->Func30B848(&npc)) {
    case 14:
    case 15:
        record = &SvVillagers::FromNpcs(npcs)->unk_0x173A0;
        break;
    case 16:
    case 17:
        record = &SvVillagers::FromNpcs(npcs)->unk_0x173C6;
        break;
    default:
        record = NULL;
        break;
    }
    if (record != NULL) {
        return 0;
    }
    if (GetSickVillager(npcs, false) == villager) {
        return 1;
    }
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL) {
        return 2;
    }
    SvNpc* villagers = GetGardenPlus()->data.npcData.villagers.npcs;
    const s32 index = FindVillagerIndex(&npc, villagers, VILLAGER_NUM);
    const SvNpcHomeHistory* history = Func309D90(self, &player->playerInfo);
    if (history == NULL) {
        return 2;
    }
    const s32 other = static_cast<s8>(SvVillagers::FromNpcs(villagers)->unk_0x19762);
    const bool flag = history->unk_0xB8_1;
    if (other == index) {
        if (!flag) {
            return 0;
        }
    } else if (!flag) {
        return 2;
    }
    if (other == index) {
        return 2;
    }
    if (history->unk_0xBC_1) {
        return 2;
    }
    if (history->unk_0xBC_3) {
        return 2;
    }
    return 0;
}

// 0x0011A1B8 (name is ours)
s32 SvNpc::Func11A1B8() const
{
    const SvFgName* item = unk_0x8D6;
    s32 count = 0;
    for (s32 i = 0; i < 4; i++) {
        if (!item->IsEmpty()) {
            count++;
        }
        item++;
    }
    return count;
}

// 0x0011A1E0 (name is ours)
bool SvNpc::Func11A1E0() const
{
    return status.isBoxed;
}

// 0x0011A1EE (name is ours)
s32 SvNpc::FindNpcItemIndex(const SvFgName* item)
{
    if (item->IsEmpty()) {
        return -1;
    }
    for (s32 i = 0; i < 16; i++) {
        const SvFgName other = Func310880(i);
        if (Func2FE704(&other, item)) {
            return i;
        }
    }
    return -1;
}

// 0x0011A230 (name is ours)
bool SvNpc::HasNpcGivableItem()
{
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc.GetVillagerId());
    if (entry == NULL || !entry->unk21_7) {
        const SvFgName furniture = GetNpcFurniture14();
        if (!furniture.IsEmpty()) {
            return true;
        }
    }
    if (entry == NULL || !entry->unk21_6) {
        const SvFgName furniture = GetNpcFurniture15();
        if (!furniture.IsEmpty()) {
            return true;
        }
    }
    u32 mask = (1 << ROOM_FURNITURE_NUM) - 1;
    s32 count = ROOM_FURNITURE_NUM;
    for (s32 slot = 0; slot < static_cast<s32>(ROOM_SLOT_NUM); slot++) {
        const SvFgName item = Func31082C(slot);
        if (item.IsEmpty()) {
            continue;
        }
        const s32 place = Func319CC8(slot);
        if (place == -1 || static_cast<u32>(place) >= ROOM_FURNITURE_NUM) {
            continue;
        }
        if ((mask & (1 << place)) != 0) {
            mask &= ~(1 << place);
            count--;
        }
    }
    for (s32 i = 0; i < static_cast<s32>(ROOM_FURNITURE_NUM); i++) {
        bool isTaken;
        if (Func310588(entry, i)) {
            isTaken = true;
        } else {
            const SvFgName item = Func30B5A8(i);
            if (item.IsEmpty()) {
                isTaken = true;
            } else {
                const item::Kind kind = item.GetKind();
                isTaken = kind == item::KIND_INSECT || kind == item::KIND_FISH || item.GetItemPrice() >= 10000 ||
                          item.Func3132A8();
            }
        }
        if (isTaken && (mask & (1 << i)) != 0) {
            mask &= ~(1 << i);
            count--;
        }
    }
    return count > 0;
}

// 0x0011A3A8 (name is ours)
bool SvNpc::Func11A3A8()
{
    if (netgame::IsMultiPlayer()) {
        return false;
    }
    SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
    const s32 index = FindVillagerIndex(&npc, npcs, VILLAGER_NUM);
    const NpcNmlRecord* record = Func2FE4A0(index);
    if (record != NULL && record->IsNpcNmlRecordUnk44Bit(5)) {
        return true;
    }
    if (static_cast<s8>(SvVillagers::FromNpcs(npcs)->unk_0x19763[0]) == index) {
        return false;
    }
    if (FindBirthdayVillager(index) < 0) {
        return false;
    }
    if (!Func309A14()) {
        return false;
    }
    return time::GetCurrentDate()->hour >= 6;
}

// 0x0011A41C (name is ours)
bool SvNpc::IsAfterNpcTime(const nn::fnd::DateTimeParameters* date)
{
    const nn::fnd::DateTimeParameters now = date == NULL ? *time::GetCurrentDate() : *date;
    return Func2FB6DC(now, time::SvTimeToParameters(&unk_0x8BE));
}

// 0x0011A458 (name is ours)
bool SvNpc::Func11A458(script::MailChecker* checker, u32 unused, const nn::fnd::DateTimeParameters* now)
{
    (void)unused;
    const nn::fnd::DateTimeParameters begin = event::Func30A478(&date2);
    nn::fnd::DateTimeParameters end = begin;
    time::Func30A5AC(&end, 14, 0, 0, 0);
    if (unk_0x2508 == 0) {
        return false;
    }
    if (!IsDateInRange(*now, begin, end)) {
        return false;
    }
    if (!IsDateInRange(*time::GetCurrentDate(), begin, end)) {
        return false;
    }
    script::MailChecker::Evaluator* evaluator = checker->GetEvaluator();
    // (the kind 1: a letter about moving)
    evaluator->Start(1);
    evaluator->Evaluate();
    return static_cast<s32>(Func2FF638(100)) < evaluator->GetScore();
}

// 0x0011A504 (name is ours)
bool SvNpc::IsNpcItemType0(s32 index)
{
    const SvFgName item = Func30B5A8(index);
    if (item.IsEmpty() && item.GetFurnitureType() == 0) {
        return true;
    }
    return false;
}

// 0x0011A538 (name is ours)
s32 SvNpc::FindNpcFreeSlot()
{
    for (s32 i = 0; i < static_cast<s32>(ROOM_SLOT_NUM); i++) {
        if (Func31082C(i).IsEmpty()) {
            return i;
        }
    }
    return -1;
}

// 0x0011A56A (name is ours)
bool SvNpc::IsNpcItemType11(s32 index)
{
    const SvFgName item = Func30B5A8(index);
    if (item.IsEmpty() && item.GetFurnitureType() == 11) {
        return true;
    }
    return false;
}

// 0x0011A59E (name is ours)
bool SvNpc::IsNpcItemType8(s32 index)
{
    const SvFgName item = Func30B5A8(index);
    if (item.IsEmpty() && item.GetFurnitureType() == 8) {
        return true;
    }
    return false;
}

// 0x0011A5D2 (name is ours)
bool SvNpc::IsNpcShirtClothes()
{
    const SvFgName& shirt = GetNpcShirt();
    if (shirt.IsEmpty()) {
        return false;
    }
    const item::Kind kind = shirt.GetKind();
    if (kind == item::KIND_TOPS || kind == item::KIND_ONE_PIECE_OUTFIT) {
        return true;
    }
    return false;
}

// a letter of the villager (the fifth first, then the four of the players) has a sender other than the player
// 0x0011A60C (name is ours)
bool SvNpc::Func11A60C(const SvPlayer* player) const
{
    if (player == NULL) {
        return false;
    }
    const SvPersonalId* playerInfo = &player->playerInfo;
    const SvPersonalId* sender = letter[4].Func311C40();
    if (sender != NULL && !sender->IsSamePersonalId(playerInfo)) {
        return true;
    }
    for (s32 i = 0; i < 4; i++) {
        sender = letter[i].Func311C40();
        if (sender != NULL && !sender->IsSamePersonalId(playerInfo)) {
            return true;
        }
    }
    return false;
}

// the place (x, z) and the orientation of the slot item index 12..15 of the villager on the item that holds it (like
// Func1199C4); flag: false for a boxed villager
// 0x0011AC64 (name is ours)
bool SvNpc::Func11AC64(s32* x, s32* z, s32* kind, u32 index, bool flag) const
{
    SvNpc* self = const_cast<SvNpc*>(this);
    if (static_cast<s32>(index) < static_cast<s32>(ROOM_SLOT_PLACE_FIRST) || index >= ROOM_PLACE_NUM) {
        return false;
    }
    if (flag && status.isBoxed) {
        return false;
    }
    SvFgName item;
    FgDataItem items[ROOM_LAYOUT_ITEM_NUM];
    Func318FDC(items, ROOM_LAYOUT_SIZE, roomLayout);
    u32 recordNum = 0;
    u32 kinds = 0;
    s32 recordItems[ROOM_FURNITURE_NUM];
    u8 recordOrientations[ROOM_FURNITURE_NUM + 2];
    u8 recordKinds[ROOM_FURNITURE_NUM + 2];
    for (u32 i = 0; i < ROOM_FURNITURE_NUM; i++) {
        item = self->Func30B5A8(i);
        if (!item.Func30B658() || !item.Func3196E0()) {
            continue;
        }
        u8 orientation;
        if (!GetRoomOrientation(items[i].id, &orientation)) {
            orientation = ORIENTATION_NONE;
        }
        recordItems[recordNum] = i;
        recordOrientations[recordNum] = orientation;
        const u32 placeKind = item.Func3054B8();
        kinds |= 1 << placeKind;
        recordKinds[recordNum] = placeKind;
        recordNum++;
    }
    if (recordNum == 0) {
        return false;
    }
    switch (kinds) {
    case 1 << PLACE_KIND_0: {
        u32 record = 0;
        for (u32 slot = 0; slot < ROOM_SLOT_NUM && record < recordNum; slot++) {
            item = self->Func31082C(slot);
            if (item.IsEmpty() && index != slot + ROOM_SLOT_PLACE_FIRST) {
                continue;
            }
            if (index == slot + ROOM_SLOT_PLACE_FIRST) {
                const FgDataItem& base = items[recordItems[record]];
                *x = base.x;
                *z = base.z;
                *kind = recordOrientations[record];
                return true;
            }
            record += 2;
        }
        break;
    }
    case 1 << PLACE_KIND_1:
    case 1 << PLACE_KIND_2: {
        const s8(*first)[2];
        const s8(*second)[2];
        if (kinds == 1 << PLACE_KIND_2) {
            first = s_RoomSlotOffsets2A;
            second = s_RoomSlotOffsets2B;
        } else {
            first = s_RoomSlotOffsets1A;
            second = s_RoomSlotOffsets1B;
        }
        u32 count = 0;
        u32 record = 0;
        for (u32 slot = 0; slot < ROOM_SLOT_NUM && record < recordNum; slot++) {
            item = self->Func31082C(slot);
            if (item.IsEmpty() && index != slot + ROOM_SLOT_PLACE_FIRST) {
                continue;
            }
            if (index == slot + ROOM_SLOT_PLACE_FIRST) {
                const u8 orientation = recordOrientations[record];
                const FgDataItem& base = items[recordItems[record]];
                *kind = orientation;
                const s8(*offsets)[2] = (count & 1) != 0 ? second : first;
                *x = base.x + offsets[orientation][0];
                *z = base.z + offsets[orientation][1];
                return true;
            }
            if (count != 0) {
                record++;
            }
            count++;
        }
        break;
    }
    default: {
        u32 record = 0;
        for (u32 slot = 0; slot < ROOM_SLOT_NUM && record < recordNum; slot++) {
            item = self->Func31082C(slot);
            if (item.IsEmpty() && index != slot + ROOM_SLOT_PLACE_FIRST) {
                continue;
            }
            if (index != slot + ROOM_SLOT_PLACE_FIRST) {
                record++;
                continue;
            }
            const u8 orientation = recordOrientations[record];
            const FgDataItem& base = items[recordItems[record]];
            if (orientation >= ORIENTATION_NUM) {
                return false;
            }
            s32 placeX;
            s32 placeZ;
            switch (recordKinds[record]) {
            case PLACE_KIND_0:
                placeX = base.x;
                placeZ = base.z;
                break;
            case PLACE_KIND_1:
                placeX = base.x + s_RoomSlotOffsets1B[orientation][0];
                placeZ = base.z + s_RoomSlotOffsets1B[orientation][1];
                break;
            case PLACE_KIND_2:
                placeX = base.x + s_RoomSlotOffsets2A[orientation][0];
                placeZ = base.z + s_RoomSlotOffsets2A[orientation][1];
                break;
            default:
                return false;
            }
            if (placeX == -1 || placeZ == -1) {
                return false;
            }
            *kind = orientation;
            *x = placeX;
            *z = placeZ;
            return true;
        }
        break;
    }
    }
    return false;
}

// the first record of the history of the villager (home) that is valid and has the bit 1 of the byte 0xBC, -1 if none
// 0x0011AF60 (name is ours)
s32 SvNpc::Func11AF60()
{
    for (u32 i = 0; i < 16; i++) {
        SvNpcHomeHistory* history = GetNpcHome(this, i);
        if (history == NULL || !history->unk_0x0.IsValid()) {
            continue;
        }
        if (history->unk_0xBC_1) {
            return i;
        }
    }
    return -1;
}

// the villager is the one of SvNpcData::unk_0x19766 and its record of the person is valid with unk_0xBC_7 and without
// unk_0xB8_1
// 0x0011AFA0 (name is ours)
bool SvNpc::Func11AFA0(const SvPersonalId* person) const
{
    SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
    if (!npc.Func302050()) {
        return false;
    }
    const s32 other = static_cast<s8>(SvVillagers::FromNpcs(npcs)->unk_0x19762);
    if (static_cast<u32>(other) >= VILLAGER_NUM) {
        return false;
    }
    if (FindVillagerIndex(&npc, npcs, VILLAGER_NUM) != other) {
        return false;
    }
    const SvNpcHomeHistory* history =
        Func309D90(const_cast<SvNpc*>(this), const_cast<SvPersonalId*>(person));
    if (history == NULL || !history->unk_0x0.IsValid() || !history->unk_0xBC_7) {
        return false;
    }
    return !history->unk_0xB8_1;
}

// (the villager is cleared to the defaults of its constructor)
// 0x00308CC8 (name is ours)
void SvNpc::ClearVillager()
{
    npc.Func30836C();
    pattern.Clear();
    ClearTownId(&townId1);
    InitTownTune(melody);
    time::SvTimeClear(&unk_0x8BE);
    SvFgName* items = unk_0x8C6;
    for (s32 i = 0; i < 4; i++) {
        items[i] = SvFgName::s_Empty;
    }
    items = unk_0x8D6;
    for (s32 i = 0; i < 4; i++) {
        items[i] = SvFgName::s_Empty;
    }
    unk_0x8E6 = SvFgName::s_Empty;
    unk_0x8EA = SvFgName::s_Empty;
    for (u32 i = 0; i < 16; i++) {
        home[i].ClearNpcHomeHistory();
    }
    for (s32 i = 0; i < 4; i++) {
        letter[i].Clear();
    }
    letter[4].Clear();
    unk_0x2490 = 2011;
    letter[4].Clear();
    u16* years = birthdayLetterYears;
    for (s32 i = 0; i < 4; i++) {
        letter[i].Clear();
        years[static_cast<u8>(i)] = 2011;
    }
    unk_0x2508 = 7;
    date2 = SvDate();
    unk_0x250E = 2;
    unk_0x250F = 24;
    unk_0x2514 = 0xFF;
    unk_0x2515 = -1;
    unk_0x2516 = -1;
    unk_0x2517 = 0;
    status = SvNpcStatus();
}

// 0x00309A14 (name is ours)
bool SvNpc::Func309A14()
{
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL) {
        return false;
    }
    const SvNpcHomeHistory* entry = Func309D90(this, &player->playerInfo);
    if (entry == NULL || !entry->flags.unk_0x5_1) {
        return false;
    }
    const u16 value = Func757124(this, GetGardenPlus()->data.players.GetIndex(player));
    return value == GetNpcBirthdayYear(7, 0, NULL);
}

// 0x00309B70
bool SvNpc::Func309B70(const nn::fnd::DateTimeParameters* date)
{
    nn::fnd::DateTimeParameters now = date != NULL ? *date : *time::GetCurrentDate();
    const u32 personality = Func2FE510(this);
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM || personality >= 8) {
        return false;
    }
    const u32 time = (static_cast<u8>(now.hour) << 8) | static_cast<u8>(now.minute);
    u32 start = s_SleepHours[personality].start;
    u32 end = s_SleepHours[personality].end;
    if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
        end = s_SleepEndsEarlyBird[personality];
    } else if (GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance()) {
        start = s_SleepStartsNightOwl[personality];
    }
    if (start > end) {
        if (time < start && time >= end) {
            return false;
        }
    } else if (time < start || time >= end) {
        return false;
    }
    switch (Func3189EC()) {
    case 2:
        if (now.hour >= 18) {
            return false;
        }
        break;
    case 7:
        return false;
    case 8:
        if (Func309C6C(8, time::GetCurrentDate())) {
            return false;
        }
        break;
    case 15:
        if (static_cast<u32>(now.hour - 2) >= 16) {
            return false;
        }
        break;
    }
    return true;
}

// 0x0030AA74
s32 SvNpc::Func30AA74()
{
    SvPlayerData* players = &GetGardenPlus()->data.players;
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = Func302030(players, static_cast<u8>(i));
        if (player != NULL) {
            const SvNpcHomeHistory* entry = Func309D90(this, &player->playerInfo);
            if (entry != NULL && Func1141BC(entry->flags.unk_0x3_1) <= 3) {
                return true;
            }
        }
    }
    return false;
}

// 0x0030B5A8 (name is ours)
SvFgName SvNpc::Func30B5A8(s32 index)
{
    switch (index) {
    case 0: return furniture[0];
    case 1: return furniture[1];
    case 2: return furniture[2];
    case 3: return furniture[3];
    case 4: return furniture[4];
    case 5: return furniture[5];
    case 6: return furniture[6];
    case 7: return furniture[7];
    case 8: return furniture[8];
    case 9: return furniture[9];
    default: return SvFgName::s_Empty;
    }
}

// 0x0030BE44 (name is ours)
void SvNpc::InitVillager(u16 id, u8 value, const SvTownId* town)
{
    ClearVillager();
    const UnknownA8449CEntry* room = GetVillagerTableEntry(&g_UnknownA8449C, id);
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(id);
    if (room == NULL || entry == NULL) {
        return;
    }
    u8 personality = entry->kinds >> 4;
    npc.SetNpcRef(&id, &personality, town);
    if (value != 2) {
        townId1.AssignTownId(&GetGardenPlus()->data.townData.townData1);
    }
    std::memcpy(&shirt, room, sizeof(UnknownA8449CEntry));
    InitFurnitureFlowerGenes(&shirt);
    unk_0x2508 = value;
    date2.Set(time::GetCurrentDate());
    status.unk_0x0_3 = 0;
    if (value == 0) {
        SvPlayerData* players = &GetGardenPlus()->data.players;
        for (s32 i = 0; i < 4; i++) {
            u32 slot = static_cast<u8>(i);
            SvPlayer* player = Func302030(players, slot);
            if (player != NULL && player->playerInfo.IsValid() && slot < 4) {
                SetStatusPlayerBit(&status, slot);
            }
        }
    }
    SetDefaultCatchphrase();
}

// (the day of one villager: the daily flags of its records, its item and status, the counter unk_0x2517, with isDress a
// chance of 1 % to wear a design of the Able Sisters, the counters unk_0x1_1/unk_0x1_5 of its records go down)
// 0x0030CCD0 (name is ours)
void Func30CCD0(SvNpc* npc, s32 days, bool flag)
{
    if (days != 0) {
        npc->ResetNpcRecordDailyFlags(days);
    }
    SvFgName* empty = &SvFgName::s_Empty;
    if (empty->IsEmpty() || empty->Func30BB68()) {
        npc->unk_0x8E6 = *empty;
    }
    npc->status.unk_0x0_7 = 0;
    npc->UpdateNpcDecemberItem();
    npc->Func5B8184(days);
    npc->Func5B8CE4(0);
    if (days > 0) {
        if (npc->unk_0x2517 != 0) {
            if (npc->unk_0x2517 > days) {
                npc->unk_0x2517 -= days;
            } else {
                npc->unk_0x2517 = 0;
            }
        }
        if (flag && Func2FF638(100) < 1 && Func312888(npc) && !npc->status.isBoxed) {
            SvNpc* townNpcs = GetGardenPlus()->data.npcData.villagers.npcs;
            const s32 index = FindVillagerIndex(&npc->npc, townNpcs, 10);
            const SvNpcSickness* sickness = &SvVillagers::FromNpcs(townNpcs)->sickness;
            // (not the sick villager)
            if (static_cast<u32>(index) >= 10 || (sickness->state & 0xF) == SvNpcSickness::STATE_NONE ||
                sickness->villager != index) {
                npc->DressNpcInAbleDesign(true);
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
            if (!time::SvTimeIsValid(&history->unk_0xD6) || history->unk_0xD6.Func303850(&date, 1, 1) > 1) {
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
bool SvNpc::Func30D88C(SvMail* mail, const SvPersonalId* player, u32 a, u32 b, u8* result)
{
    if (!mail->Func2FF418(a, b, result)) {
        return false;
    }
    SvNpcHomeHistory* record = Func30A1C4(this, player);
    if (record == NULL) {
        return true;
    }
    record->date3.Set(time::GetCurrentDate());
    SvFgName item(*mail->Func311B8C());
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

// 0x0030F298 (name is ours)
s32 SvNpc::GetNpcBirthdayYear(u32 daysBefore, s32 daysAfter, const nn::fnd::DateTimeParameters* date)
{
    if (!npc.Func302050() || daysBefore >= 30 || daysAfter < 0 || daysAfter >= 30) {
        return -1;
    }
    nn::fnd::DateTimeParameters today;
    if (date != NULL) {
        today = *date;
    } else {
        today = *time::GetCurrentDate();
    }
    time::Func308EF0(&today);
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc.GetVillagerId());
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

// 0x0031082C (name is ours)
SvFgName SvNpc::Func31082C(s32 index)
{
    switch (index) {
    case 0: return furniture[10];
    case 1: return furniture[11];
    case 2: return furniture[12];
    case 3: return furniture[13];
    default: return SvFgName::s_Empty;
    }
}

// 0x00310880 (name is ours)
SvFgName SvNpc::Func310880(s32 index)
{
    if (static_cast<u32>(index) < 16) {
        if (index < 10) {
            return Func30B5A8(index);
        }
        if (index == 10) {
            return GetNpcFurniture14();
        }
        if (index == 11) {
            return GetNpcFurniture15();
        }
        return Func31082C(index - 12);
    }
    return SvFgName::s_Empty;
}

// 0x00311AE8 (name is ours)
void SvNpc::Func311AE8()
{
    PackItemList(unk_0x8D6);
}

// 0x00312044 (name is ours)
void SvNpc::SetNpcFurnitureB(s32 index, const SvFgName* item)
{
    SvFgName* items[4] = {&furniture[10], &furniture[11], &furniture[12], &furniture[13]};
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
        SvFgName current = Func31082C(i);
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
void SvNpc::SetNpcFurnitureA(s32 index, const SvFgName* item)
{
    switch (index) {
    case 0: furniture[0] = *item; break;
    case 1: furniture[1] = *item; break;
    case 2: furniture[2] = *item; break;
    case 3: furniture[3] = *item; break;
    case 4: furniture[4] = *item; break;
    case 5: furniture[5] = *item; break;
    case 6: furniture[6] = *item; break;
    case 7: furniture[7] = *item; break;
    case 8: furniture[8] = *item; break;
    case 9: furniture[9] = *item; break;
    }
}

// 0x003123E0 (name is ours)
void SvNpc::SetDefaultCatchphrase()
{
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc.GetVillagerId());
    if (entry != NULL) {
        char16 buffer[11];
        script::WordPtr word(buffer, 11);
        const char* model = GetVillagerModelName(const_cast<VillagerEntry*>(entry));
        if (script::StrMgr::s_pInstance->GetStringByLabel(&word, "STR_NNpc_habit", model)) {
            script::WordPtrSv catchphrase(GetNpcCatchphrase(this));
            catchphrase.CopyFrom(word);
            return;
        }
    }
    char16 buffer[11];
    script::WordPtr word(buffer, 11);
    if (script::StrMgr::s_pInstance->GetString(&word, "STR_Common", STR_COMMON_UNKNOWN_39)) {
        script::WordPtrSv catchphrase(GetNpcCatchphrase(this));
        catchphrase.CopyFrom(word);
    }
}

// 0x003124A0 (name is ours)
void SvNpc::ResetNpcDesignShirt()
{
    pattern.Clear();
    SvFgName shirt = GetNpcShirt();
    if (!shirt.Func30F704()) {
        return;
    }
    const UnknownA8449CEntry* room = GetVillagerTableEntry(&g_UnknownA8449C, npc.villagerId);
    if (room != NULL) {
        this->shirt = *reinterpret_cast<const SvFgName*>(room->tops);
        return;
    }
    pattern.Clear();
    SvFgName other = GetNpcShirt();
    if (!other.Func30F704()) {
        return;
    }
    if (npc.GetNpcGender() != 0) {
        SvFgName tee(static_cast<SvFgName::ID>(SvFgName::NAME_RED_GYM_TEE));
        SetNpcShirt(&tee);
    } else {
        SvFgName tee(static_cast<SvFgName::ID>(SvFgName::NAME_BLUE_GYM_TEE));
        SetNpcShirt(&tee);
    }
}

// 0x00312888 (name is ours)
bool Func312888(const SvNpc* npc)
{
    if (npc->status.hasMoved && !npc->status.isBoxed) {
        return false;
    }
    return !npc->Func30E3E0();
}

// 0x00312BB4 (name is ours)
SvFgName SvNpc::TakeCampingCarItem(u32* takenMask, const SvFgName* item, const NpcCampingCarInfo* info)
{
    (void)this;
    u32 bit = 0;
    for (u32 i = 0; i < TicketList::LIST1_NUM; i++, bit++) {
        SvFgName candidate = info->GetOtherItem(i);
        if (!(*takenMask & (1 << bit)) && Func2FE704(&candidate, item)) {
            *takenMask |= 1 << bit;
            candidate.ClearOrientationIfFurniture();
            return candidate;
        }
    }
    for (u32 i = 0; i < TicketList::LIST0_NUM; i++, bit++) {
        SvFgName candidate;
        candidate = info->GetPlacement(i).item;
        if (!(*takenMask & (1 << bit)) && Func2FE704(&candidate, item)) {
            *takenMask |= 1 << bit;
            candidate.ClearOrientationIfFurniture();
            return candidate;
        }
    }
    return *item;
}

// 0x003132E4 (name is ours)
void SvNpc::Func3132E4()
{
    PackItemList(unk_0x8C6);
}

// 0x00319CC8 (the index-th of the first four items of the room layout of the villager that pass Func30B658 and Func3196E0;
// when all of them have the same value of Func3054B8 and it is not 0, the index 2 and 3 take the item before; -1: none)
s32 SvNpc::Func319CC8(s32 index)
{
    if (static_cast<u32>(index) >= ROOM_ITEM_PLACE_NUM) {
        return -1;
    }
    s32 places[ROOM_ITEM_PLACE_NUM];
    for (s32 i = 0; i < ROOM_ITEM_PLACE_NUM; i++) {
        places[i] = -1;
    }
    bool isSame = true;
    u32 value = ITEM_VALUE_NONE;
    s32 count = 0;
    SvFgName item;
    if (status.isBoxed) {
        return -1;
    }
    for (s32 i = 0; i < ROOM_ITEM_NUM; i++) {
        item = Func30B5A8(i);
        if (!item.Func30B658() || !item.Func3196E0()) {
            continue;
        }
        const u32 itemValue = item.Func3054B8();
        if (value >= ITEM_VALUE_NONE) {
            value = itemValue;
        } else if (value != itemValue) {
            isSame = false;
        }
        places[count++] = i;
        if (count >= ROOM_ITEM_PLACE_NUM) {
            break;
        }
    }
    if (count == 0) {
        return -1;
    }
    if (!isSame || value == 0) {
        return places[index];
    }
    if (index < 2) {
        return places[0];
    }
    return places[index - 1];
}

#pragma arm

// (not in the file of AddPermitPoints, which ARMCC would inline)
// 0x0031254C (name is ours)
bool AddPermitPoint(SvPlayer* player)
{
    return AddPermitPoints(player, 1, false);
}
