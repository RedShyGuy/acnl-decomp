// The Thumb functions of the game helpers of the area 0x30.. (built with -mthumb -mfloat-abi=softfp, see CMakeLists.txt;
// names are ours unless noted).
asm(".eabi_attribute Tag_ABI_VFP_args, 3");

#include "Other/dHelpers30.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Sv/dSvApi.h"
#include "Other/dNoticeLoadAdapt.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvTown.h"
#include "event/event_Extern.h"
#include "field/field_Extern.h"
#include "sead/seadIDelegate1.h"
#include "script/dMailPhrase.h"
#include "script/dScriptExtern.h"
#include "script/dWordPtrSv.h"
#include "script/dWordFix.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "netgame/dGameFunctions.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvNpcRef.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Other/dMailLoadAdapt.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Bs/dBsSvDemo.h"
#include "Npc/dNpcFeeling.h"
#include "Other/dHelpers31.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvTownTune.h"
#include "netgame/dSaveBlock.h"

namespace event {
// (the villager of an index of the town when Func2FE4C0 holds for it, else NULL; index from 10: NULL)
// 0x00300928
void* Func300928(void* npcData, s32 index)
{
    if (static_cast<u32>(index) >= 10) {
        return NULL;
    }
    SvNpc* npc = static_cast<SvNpc*>(npcData) + index;
    if (npc != NULL && Func2FE4C0(npc)) {
        return npc;
    }
    return NULL;
}
} // namespace event

// 0x003011F4 (name is ours)
SvBulletinBoardMessage::SvBulletinBoardMessage() : playerName(), townName(), message(), messageDate(), usedFlag(0)
{
}

// (a message of the bulletin board is written: the receiver of the mail system writes it from the label of the file;
// the callback gets the phrase first to set its words; a and b are the name and the town of the writer, see
// NoticeLoadAdapt::Load)
// 0x003020CC
bool Func3020CC(SvBulletinBoardMessage* message, const char* file, s32 label, const nn::fnd::DateTimeParameters* date,
                const script::IWord* a, const script::IWord* b, sead::IDelegate1<script::Phrase*>* callback)
{
    NoticeLoadAdapt adapt;
    adapt.Begin();
    if (callback != NULL) {
        callback->invoke(adapt.GetPhrase());
    }
    adapt.Load(message, file, label, date, a, b);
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

// 0x00302CAC (name is ours)
void FillGracieShopItems(SvGracieShop* shop, s32 start, s32 num, u8 kind, u32 group)
{
    for (s32 i = 0; i < num; i++) {
        shop->items[start + i] = SvFgName::s_Empty;
    }
    s32 tries = 0;
    s32 placed = 0;
    if (num <= 0) {
        return;
    }
    const s32 half = num / 2;
    do {
        SvFgNameSet set;
        Func302978(&set, kind);
        if (kind == 6) {
            Func302978(&set, 7);
        } else if (kind == 13) {
            Func302978(&set, 12);
            Func302978(&set, 25);
        }
        Func302A90(&set, group);
        SvFgName item;
        Func30031C(&item, 1, &set);
        bool isInShop = false;
        for (s32 i = 0; i < num; i++) {
            if (Func2FE704(&shop->items[start + i], &item)) {
                isInShop = true;
            }
        }
        if (!isInShop) {
            // the items of GetClothesSex 1 (and half of 2) go into the first half of the places, the others into the second
            const u32 value = GetClothesSex(&item);
            if (value == 1 || (GetClothesSex(&item) == 2 && GetRandom(2) == 0)) {
                for (s32 i = 0; i < half; i++) {
                    if (shop->items[start + i].IsEmpty()) {
                        shop->items[start + i] = item;
                        placed++;
                        break;
                    }
                }
            } else {
                for (s32 i = half; i < num; i++) {
                    if (shop->items[start + i].IsEmpty()) {
                        shop->items[start + i] = item;
                        placed++;
                        break;
                    }
                }
            }
        }
        tries++;
        if (tries >= 1000) {
            return;
        }
    } while (placed < num);
}

// 0x00303758 (name is ours)
void SvKicksShop::SetUnlockStatus(u8 status)
{
    switch (status) {
    case 0:
        unk_0x0 = 10;
        unk_0x4 = 7;
        unk_0x8.Set(0);
        break;
    case 1:
        unk_0x0 = 3;
        unk_0x4 = 7;
        break;
    case 2:
        unk_0x0 = 0;
        unk_0x4 = 7;
        GetGardenData()->townData.townFlags.SetUnk_0x3_2(1);
        GetGardenData()->townData.history.AddKindToday(SvTownHistory::KIND_KICKS);
        break;
    }
    unlockStatus = status;
}

// ---- list B2 (0x305000..0x30AFFF) ----

// (a copy of event::Func300928: the villager of an index when Func2FE4C0 holds for it; NULL from index 10 on)
// 0x00305AC0
SvNpc* Func305AC0(SvNpc* npcs, s32 value)
{
    if (static_cast<u32>(value) >= 10) {
        return NULL;
    }
    SvNpc* npc = npcs + value;
    if (npc != NULL && Func2FE4C0(npc)) {
        return npc;
    }
    return NULL;
}

// (the unlock status of Leif's shop (the garden shop) is set, the twin of SvKicksShop::SetUnlockStatus: 0 locked,
// 1 being built, 2 built (town flag and history), 3 / 4 the levels, which renew the shop of the Nooklings to the same
// level when it has another one)
// 0x0030607C
void Func30607C(SvLeifShop* leif, u32 level)
{
    switch (level) {
    case 0:
        leif->unk_0x4 = 30;
        leif->unk_0x0 = 5;
        leif->unk_0x8.Set(0);
        break;
    case 1:
        leif->unk_0x0 = 1;
        leif->unk_0x8.Set(0);
        break;
    case 2:
        leif->unk_0x0 = 0;
        leif->unk_0x8.Set(0);
        GetGardenData()->townData.townFlags.SetUnk_0x4_1(1);
        GetGardenData()->townData.history.AddKindToday(SvTownHistory::KIND_GARDEN_SHOP);
        break;
    case 3:
        if (GetGardenPlus()->data.townData.shops.shopZakka.nooklingState != 3) {
            GetGardenData()->townData.shops.shopZakka.Upgrade(3);
        }
        break;
    case 4:
        if (GetGardenPlus()->data.townData.shops.shopZakka.nooklingState != 4) {
            GetGardenData()->townData.shops.shopZakka.Upgrade(4);
        }
        break;
    }
    leif->unlockStatus = level;
}

// 0x0030816C (name is ours)
void ClearNpcDataUnk1767A(SvNpcDataUnk1767A* data)
{
    Func30836C(&data->unk_0x0);
    for (u32 i = 0; i < 16; i++) {
        ClearNpcHomeHistory(&data->unk_0x30[i]);
    }
    netgame::ClearPlayerId(&data->unk_0xF66);
}

// 0x00308394 (name is ours)
void ClearNpcHomeHistory(SvNpcHomeHistory* entry)
{
    ClearPersonalId(&entry->unk_0x0);
    {
        script::WordPtrSv word(entry->unk_0x2E);
        word.ClearText();
    }
    for (u32 i = 0; i < 8; i++) {
        entry->unk_0x62[i] = SvFgName::s_Empty;
    }
    for (u32 i = 0; i < 8; i++) {
        entry->unk_0x82[i] = SvFgName::s_Empty;
    }
    entry->unk_0xA2 = SvFgName::s_Empty;
    entry->playerLetters[0] = SvNpcPlayerLetter();
    entry->playerLetters[1] = SvNpcPlayerLetter();
    entry->playerLetters[2] = SvNpcPlayerLetter();
    entry->playerLetters[3] = SvNpcPlayerLetter();
    entry->flags.ResetAll();
    ClearTownId(&entry->unk_0xC0);
    time::SvTimeClear(&entry->unk_0xD6);
    entry->date1 = SvDate();
    entry->date2 = SvDate();
    entry->date3 = SvDate();
    entry->date4 = SvDate();
    entry->unk_0xEE = 0xFFFF;
    entry->unk_0xF0 = 49;
}

// 0x00308450 (name is ours)
s32 SelectNpcHomeHistory(bool (*filter)(SvNpcHomeHistory* entry, SvTownId* town, SvPlayerData* players),
                         SvNpcHomeHistory* begin, SvNpcHomeHistory* end)
{
    s32 result = -1;
    u32 count = 0;
    SvTownId* town = &GetGardenData()->townData.townData1;
    SvPlayerData* players = &GetGardenPlus()->data.players;
    if (!town->IsValid()) {
        return result;
    }

    // the records of the players of the session are kept
    s32 kept[4];
    for (s32 i = 0; i < 4; i++) {
        kept[i] = -1;
        SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(i));
        if (player != NULL) {
            const SvPersonalId* id = &player->playerInfo;
            SvNpcHomeHistory* entry = begin;
            for (s32 j = 0; j < 16; j++, entry++) {
                if (entry->unk_0x0.IsValid() && IsSamePersonalId(&entry->unk_0x0, id)) {
                    kept[i] = j;
                    break;
                }
            }
        }
    }

    SvNpcHomeHistory* best = NULL;
    s32 index = 0;
    for (SvNpcHomeHistory* entry = begin; entry < end; entry++, index++) {
        if (!entry->unk_0x0.IsValid()) {
            result = index;
            break;
        }
        if (kept[0] == index || kept[1] == index || kept[2] == index || kept[3] == index) {
            continue;
        }
        if (!filter(entry, town, players)) {
            continue;
        }
        if (best == NULL) {
            best = entry;
            result = index;
            continue;
        }
        if (best->flags.unk_0x0_0 != entry->flags.unk_0x0_0) {
            if (entry->flags.unk_0x0_0 == 0) {
                count = 0;
                best = entry;
                result = index;
            }
            continue;
        }
        const u32 bestValue = best->flags.unk_0x3_1;
        const u32 value = entry->flags.unk_0x3_1;
        if (bestValue != value) {
            if (bestValue > value) {
                count = 0;
                best = entry;
                result = index;
            }
            continue;
        }
        if (time::SvTimeIsValid(&entry->unk_0xD6)) {
            const nn::fnd::DateTimeParameters bestTime = time::SvTimeToParameters(&best->unk_0xD6);
            const nn::fnd::DateTimeParameters entryTime = time::SvTimeToParameters(&entry->unk_0xD6);
            if (Func2FB6DC(entryTime, bestTime)) {
                continue;
            }
        }
        // the same values: one of them at random
        count++;
        if (Func2FF638(count) == 0) {
            best = entry;
            result = index;
        }
    }
    return result;
}

// 0x003085B8 (name is ours)
bool SetupNpcHomeHistory(SvNpcHomeHistory* entry, SvPlayer* player, bool isUpdate, const SvTownId* town,
                         const nn::fnd::DateTimeParameters* date)
{
    const SvPersonalId* id = &player->playerInfo;
    if (!id->IsValid()) {
        return false;
    }
    ClearNpcHomeHistory(entry);
    Func30869C(entry, player, isUpdate, isUpdate, town, date);
    script::WordFix<9> name = GetPlayerNameWord(&id->playerData);
    script::WordPtrSv word(GetNpcHomeHistoryUnk50(entry));
    word.CopyFrom(name);
    return true;
}

// 0x0030869C
void Func30869C(SvNpcHomeHistory* entry, SvPlayer* player, bool isUpdate, bool isCount, const SvTownId* town,
                const nn::fnd::DateTimeParameters* date)
{
    if (town == NULL) {
        town = &GetGardenPlus()->data.townData.townData1;
    }
    SvPersonalId* id = &player->playerInfo;
    const SvTownId oldTown = entry->unk_0x0.townData;
    if (id->IsValid()) {
        netgame::AssignPersonalId(&entry->unk_0x0, id);
    }
    if (IsSameTownId(&id->townData, town)) {
        entry->flags.SetUnk0x0_6(true);
    } else if (entry->flags.unk_0x0_6 && !IsSameTownId(&oldTown, &id->townData)) {
        entry->flags.SetUnk0x0_6(false);
    }
    entry->unk_0xF0 = Func7713C8(player);
    if (date == NULL) {
        date = time::GetCurrentDate();
    }
    if (isUpdate) {
        if (isCount && entry->unk_0x0.IsValid()) {
            if (time::SvTimeIsValid(&entry->unk_0xD6)) {
                nn::fnd::DateTimeParameters last = time::SvTimeToParameters(&entry->unk_0xD6);
                nn::fnd::DateTimeParameters now = *date;
                time::Func308EF0(&last);
                time::Func308EF0(&now);
                const s32 days = time::Func2FD4D8(&now, &last, true);
                if (days <= 0) {
                    goto set_time;
                }
                if (days == 1) {
                    entry->flags.AddUnk0x0_3(1);
                }
            }
            Func113F34(entry, player);
        }
    set_time:
        entry->flags.SetUnk0x6_7(true);
        time::SvTimeSet(&entry->unk_0xD6, *date);
    }
    AssignTownId(&entry->unk_0xC0, town);
}

// (the villager is cleared to the defaults of its constructor)
// 0x00308CC8 (name is ours)
void ClearVillager(SvNpc* npc)
{
    Func30836C(&npc->npc);
    npc->pattern.Clear();
    ClearTownId(&npc->townId1);
    InitTownTune(npc->melody);
    time::SvTimeClear(&npc->unk_0x8BE);
    SvFgName* items = npc->unk_0x8C6;
    for (s32 i = 0; i < 4; i++) {
        items[i] = SvFgName::s_Empty;
    }
    items = npc->unk_0x8D6;
    for (s32 i = 0; i < 4; i++) {
        items[i] = SvFgName::s_Empty;
    }
    npc->unk_0x8E6 = SvFgName::s_Empty;
    npc->unk_0x8EA = SvFgName::s_Empty;
    for (u32 i = 0; i < 16; i++) {
        ClearNpcHomeHistory(&npc->home[i]);
    }
    for (s32 i = 0; i < 4; i++) {
        npc->letter[i].Clear();
    }
    npc->letter[4].Clear();
    npc->unk_0x2490 = 2011;
    npc->letter[4].Clear();
    u16* years = npc->birthdayLetterYears;
    for (s32 i = 0; i < 4; i++) {
        npc->letter[i].Clear();
        years[static_cast<u8>(i)] = 2011;
    }
    npc->unk_0x2508 = 7;
    npc->date2 = SvDate();
    npc->unk_0x250E = 2;
    npc->unk_0x250F = 24;
    npc->unk_0x2514 = 0xFF;
    npc->unk_0x2515 = -1;
    npc->unk_0x2516 = -1;
    npc->unk_0x2517 = 0;
    npc->status = SvNpcStatus();
}

// 0x00309100 (name is ours)
void Func309100(SvNpc* npcs)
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
    Func30BF78(npcs, &villagers, -1);
    Func30C174(npcs, &villagers, -1);
}

// 0x00309A14 (name is ours)
bool Func309A14(SvNpc* npc)
{
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL) {
        return false;
    }
    const SvNpcHomeHistory* entry = Func309D90(npc, &player->playerInfo);
    if (entry == NULL || !entry->flags.unk_0x5_1) {
        return false;
    }
    const u16 value = Func757124(npc, GetGardenPlus()->data.players.GetIndex(player));
    return value == GetNpcBirthdayYear(npc, 7, 0, NULL);
}

// 0x00309B70
bool Func309B70(SvNpc* npc, const nn::fnd::DateTimeParameters* date)
{
    nn::fnd::DateTimeParameters now = date != NULL ? *date : *time::GetCurrentDate();
    const u32 personality = Func2FE510(npc);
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

// 0x00309D90
const SvNpcHomeHistory* Func309D90(SvNpc* npc, SvPersonalId* player)
{
    for (u32 i = 0; i < 16; i++) {
        if (IsSamePlayer(&npc->home[i].unk_0x0.playerData, &player->playerData)) {
            return i < 16 ? &npc->home[i] : NULL;
        }
    }
    return NULL;
}

// (the same code as Func309D90)
// 0x0030A1C4
SvNpcHomeHistory* Func30A1C4(SvNpc* npc, const SvPersonalId* player)
{
    for (u32 i = 0; i < 16; i++) {
        if (IsSamePlayer(&npc->home[i].unk_0x0.playerData, &player->playerData)) {
            return i < 16 ? &npc->home[i] : NULL;
        }
    }
    return NULL;
}

namespace {
// the villager of an index of the town when Func2FE4C0 holds for it (NULL for an index from 10 on)
inline SvNpc* GetTownVillager(s32 index)
{
    SvNpc* npcs = GetGardenPlus()->data.npcData.npcs;
    if (static_cast<u32>(index) >= 10) {
        return NULL;
    }
    SvNpc* npc = &npcs[index];
    if (npc == NULL || !Func2FE4C0(npc)) {
        return NULL;
    }
    return npc;
}
} // namespace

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

// 0x0030AA74
s32 Func30AA74(SvNpc* npc)
{
    SvPlayerData* players = &GetGardenPlus()->data.players;
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = Func302030(players, static_cast<u8>(i));
        if (player != NULL) {
            const SvNpcHomeHistory* entry = Func309D90(npc, &player->playerInfo);
            if (entry != NULL && Func1141BC(entry->flags.unk_0x3_1) <= 3) {
                return true;
            }
        }
    }
    return false;
}

// 0x00308C88 (name is ours)
SvNpc* FindNpcByVillagerId(SvNpc* npcs, u32 villagerId)
{
    for (u32 i = 0; i < 10; i++) {
        SvNpc* npc = &npcs[i];
        if (Func302050(&npc->npc) && npc->npc.villagerId == villagerId) {
            return npc;
        }
    }
    return NULL;
}
