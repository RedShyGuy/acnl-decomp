// The record of a player at a villager (SvNpcHomeHistory, Sv/dSvNpc.h; names are ours). The Thumb part (built with
// -mthumb -mfloat-abi=softfp, see CMakeLists.txt).
asm(".eabi_attribute Tag_ABI_VFP_args, 3");

#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Other/dHelpers30.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcGifts2.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "field/dFieldBuilderUtil.h"
#include "netgame/dGameFunctions.h"
#include "script/dScriptExtern.h"
#include "sead/seadRandom.h"
#include "stage/stage_Api.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include <cstring>

namespace {
// the villagers of a town
const u32 VILLAGER_NUM = 10;

// the records of the players at a villager
const u32 HOME_HISTORY_NUM = 0x10;

// (inline) the villager of the index (NULL: out of range)
DECOMP_ALWAYS_INLINE SvNpc* GetVillagerAt(SvNpc* npcs, u32 index)
{
    return index < VILLAGER_NUM ? &npcs[index] : NULL;
}

// (inline) the villagers of the save data
DECOMP_ALWAYS_INLINE SvNpc* GetTownVillagers()
{
    return GetGardenPlus()->data.npcData.villagers.npcs;
}
} // namespace

// (the filters of SelectNpcHomeHistory; they lie between the field placers of the original)
// a record of another town
// 0x00106204 (name is ours)
bool Func106204(SvNpcHomeHistory* entry, SvTownId* town, SvPlayerData* players)
{
    (void)players;
    return !IsSameTownId(town, &entry->unk_0x0.townData);
}

// a record of the town whose player is not one of the players
// 0x00106330 (name is ours)
bool Func106330(SvNpcHomeHistory* entry, SvTownId* town, SvPlayerData* players)
{
    if (!IsSameTownId(town, &entry->unk_0x0.townData) || Func2FF70C(players, &entry->unk_0x0.playerData)) {
        return false;
    }
    return true;
}

// 0x00113EE4 (name is ours)
void SvNpcHomeHistory::Func113EE4(SvNpc* npc)
{
    flags.AddUnk0x4_1(1);
    // (the original searches the villager twice; the first result is not used)
    FindVillagerIndex(&npc->npc, GetTownVillagers(), VILLAGER_NUM);
    if (stage::GetNpcHouseIndex(stage::GetCurrent()) == FindVillagerIndex(&npc->npc, GetTownVillagers(), VILLAGER_NUM)) {
        flags.AddUnk0x4_4(1);
    }
}

// 0x00113F34 (name is ours)
void SvNpcHomeHistory::Func113F34(SvPlayer* player)
{
    u32 value = unk_0xB6_3 + 1;
    if (value > 3) {
        value = 3;
    }
    SvNpc* npcs = GetGardenData()->GetNpcData()->villagers.npcs;
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        SvNpc* npc = GetVillagerAt(npcs, i);
        if (npc == NULL || !npc->Func2FE4C0() || npc == NULL) {
            continue;
        }
        for (u32 j = 0; j < HOME_HISTORY_NUM; j++) {
            if ((j < HOME_HISTORY_NUM ? &npc->home[j] : NULL) != this) {
                continue;
            }
            // the record belongs to this villager: the points with the player
            SvPlayer* target = player;
            if (target == NULL) {
                target = Func3091F0(Func3091E4());
            }
            if (target != NULL) {
                const s32 points = Func311D04(npc, value, &target->playerInfo, 1);
                if (points > 0) {
                    AddPermitPoints(target, points, true);
                }
            }
            return;
        }
    }
}

// 0x00113FF0 (name is ours)
SvNpcHomeHistory* CopyNpcHomeHistory(SvNpcHomeHistory* dst, const SvNpcHomeHistory* src)
{
    return static_cast<SvNpcHomeHistory*>(std::memcpy(static_cast<void*>(dst), src, sizeof(SvNpcHomeHistory)));
}

// (the original builds the members: the two item lists by __aeabi_vec_ctor (they become empty), the item, the letters
// (cleared like ClearPlayerLetters, which it embeds), the flags (their constructor 0x001E0684, not written), the time and
// the dates; then the record is cleared)
// 0x00113FFC (name is ours)
SvNpcHomeHistory::SvNpcHomeHistory()
{
    for (u32 i = 0; i < 8; i++) {
        unk_0x62[i] = SvFgName::s_Empty;
    }
    for (u32 i = 0; i < 8; i++) {
        unk_0x82[i] = SvFgName::s_Empty;
    }
    ClearPlayerLetters(playerLetters);
    this->ClearNpcHomeHistory();
}

// 0x00308394 (name is ours)
void SvNpcHomeHistory::ClearNpcHomeHistory()
{
    ClearPersonalId(&unk_0x0);
    {
        script::WordPtrSv word(unk_0x2E);
        word.ClearText();
    }
    for (u32 i = 0; i < 8; i++) {
        unk_0x62[i] = SvFgName::s_Empty;
    }
    for (u32 i = 0; i < 8; i++) {
        unk_0x82[i] = SvFgName::s_Empty;
    }
    unk_0xA2 = SvFgName::s_Empty;
    playerLetters[0] = SvNpcPlayerLetter();
    playerLetters[1] = SvNpcPlayerLetter();
    playerLetters[2] = SvNpcPlayerLetter();
    playerLetters[3] = SvNpcPlayerLetter();
    flags.ResetAll();
    ClearTownId(&unk_0xC0);
    time::SvTimeClear(&unk_0xD6);
    date1 = SvDate();
    date2 = SvDate();
    date3 = SvDate();
    date4 = SvDate();
    unk_0xEE = 0xFFFF;
    unk_0xF0 = 49;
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
                if (entry->unk_0x0.IsValid() && entry->unk_0x0.IsSamePersonalId(id)) {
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
bool SvNpcHomeHistory::SetupNpcHomeHistory(SvPlayer* player, bool isUpdate, const SvTownId* town, const nn::fnd::DateTimeParameters* date)
{
    const SvPersonalId* id = &player->playerInfo;
    if (!id->IsValid()) {
        return false;
    }
    ClearNpcHomeHistory();
    Func30869C(player, isUpdate, isUpdate, town, date);
    script::WordFix<9> name = id->playerData.GetPlayerNameWord();
    script::WordPtrSv word(GetNpcHomeHistoryUnk50(this));
    word.CopyFrom(name);
    return true;
}

// 0x0030869C
void SvNpcHomeHistory::Func30869C(SvPlayer* player, bool isUpdate, bool isCount, const SvTownId* town, const nn::fnd::DateTimeParameters* date)
{
    if (town == NULL) {
        town = &GetGardenPlus()->data.townData.townData1;
    }
    SvPersonalId* id = &player->playerInfo;
    const SvTownId oldTown = unk_0x0.townData;
    if (id->IsValid()) {
        netgame::AssignPersonalId(&unk_0x0, id);
    }
    if (IsSameTownId(&id->townData, town)) {
        flags.SetUnk0x0_6(true);
    } else if (flags.unk_0x0_6 && !IsSameTownId(&oldTown, &id->townData)) {
        flags.SetUnk0x0_6(false);
    }
    unk_0xF0 = Func7713C8(player);
    if (date == NULL) {
        date = time::GetCurrentDate();
    }
    if (isUpdate) {
        if (isCount && unk_0x0.IsValid()) {
            if (time::SvTimeIsValid(&unk_0xD6)) {
                nn::fnd::DateTimeParameters last = time::SvTimeToParameters(&unk_0xD6);
                nn::fnd::DateTimeParameters now = *date;
                time::Func308EF0(&last);
                time::Func308EF0(&now);
                const s32 days = time::Func2FD4D8(&now, &last, true);
                if (days <= 0) {
                    goto set_time;
                }
                if (days == 1) {
                    flags.AddUnk0x0_3(1);
                }
            }
            Func113F34(player);
        }
    set_time:
        flags.SetUnk0x6_7(true);
        time::SvTimeSet(&unk_0xD6, *date);
    }
    unk_0xC0.AssignTownId(town);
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
