#include "Npc/dNpcVillager.h"
#include "Bs/dBsBalloonChatExtern.h"
#include "event/event_Extern.h"
#include "Other/dRegion.h"
#include "script/dIWord.h"
#include "script/dStrMgr.h"
#include "script/dWordCPtrSv.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvNpc.h"

#include <string.h>
#include "Other/dHelpers31.h"
#include "Sound/sound_Extern.h"
#include "Other/dAddressBook.h"
#include "decomp.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Sv/dSvPlayer.h"

namespace {
const char HABIT_LABEL[] = "STR_NNpc_habit";

// the region of the town in the garden data (the high four bits)
const u32 TOWN_REGION_OFFSET = 0x6214E;
// the length of a model name
const u32 MODEL_NAME_LENGTH = VillagerEntry::MODEL_NAME_LENGTH;

// (the original copies the table of the pointers onto the stack)
inline VillagerEntry* GetEntry(const u16* villager)
{
    u8* entries[399];
    std::memcpy(entries, event::g_UnknownA84AEC.entries, sizeof(entries));
    return reinterpret_cast<VillagerEntry*>(entries[*villager]);
}

inline const char* GetModelName(const u16* villager)
{
    VillagerEntry* entry = GetEntry(villager);
    entry->modelName[MODEL_NAME_LENGTH] = 0;
    return entry->modelName;
}

inline s32 GetTownIndex(const u16* villager)
{
    return reinterpret_cast<const s8*>(villager)[2];
}

inline bool IsInTown(const u16* villager)
{
    return reinterpret_cast<const u8*>(villager)[3] == 0;
}
} // namespace

// 0x0071C158 (name is ours)
void GetVillagerCatchphrase(const u16* villager, script::IWord* word)
{
    if (!IsInTown(villager) ||
        GetRegionIndex() != static_cast<u32>(reinterpret_cast<const u8*>(GetGardenData())[TOWN_REGION_OFFSET] >> 4)) {
        script::StrMgr::s_pInstance->GetStringByLabel(word, HABIT_LABEL, GetModelName(villager));
        return;
    }
    const SvNpc* npc =
        static_cast<SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, GetTownIndex(villager)));
    if (npc != NULL) {
        const script::WordCPtrSv catchphrase(npc->catchphrase, 11);
        word->Copy(catchphrase);
    }
}

// 0x0071C258 (name is ours)
void GetVillagerDefaultCatchphrase(const u16* villager, script::IWord* word)
{
    script::StrMgr::s_pInstance->GetStringByLabel(word, HABIT_LABEL, GetModelName(villager));
}

// 0x0071C2EC (name is ours)
void GetVillagerFashionLooks(const u16* villager, script::IWord* word, u32 index)
{
    const VillagerEntry* entry = GetEntry(villager);
    u32 looks;
    if (index == 0) {
        looks = entry->fashionLooks[0];
    } else if (index == 1) {
        looks = entry->fashionLooks[1];
    } else {
        return;
    }
    script::StrMgr::s_pInstance->GetString(word, "STR_Fashion_Looks", looks != 0 ? looks - 1 : 1);
}

// 0x0071C38C (name is ours)
s32 GetVillagerRace(const u16* villager)
{
    return GetEntry(villager)->race;
}

// 0x0071C3C8 (name is ours)
bool IsTownVillager(const u16* villager)
{
    return IsInTown(villager);
}

// 0x0071C3DC (name is ours)
const char* GetVillagerModelName(const u16* villager)
{
    return GetModelName(villager);
}

// 0x0071C420 (name is ours)
u32 GetVillagerPersonality(const u16* villager)
{
    return GetEntry(villager)->kinds >> 4;
}

// 0x0056E590 (name is ours)
void GetSpecialNpcName(script::IWord* word, u32 number)
{
    script::StrMgr::s_pInstance->GetStringNumbered(word, "STR_SPNpc_name", number);
}

// 0x00311814 (name is ours)
const UnknownA8449CEntry* GetVillagerTableEntry(const UnknownA8449C* table, u32 id)
{
    if (table->entries == NULL || id >= 399) {
        return NULL;
    }
    return &table->entries[id];
}

// 0x00308200 (name is ours)
char* GetVillagerModelName(VillagerEntry* entry)
{
    entry->modelName[VillagerEntry::MODEL_NAME_LENGTH] = '\0';
    return entry->modelName;
}

// The table of the villagers (VillagerEntry, Npc/dNpcVillager.h; names are ours). The Thumb part.
#pragma thumb

// 0x00112788 (name is ours)
s32 Func112788(const void* npc)
{
    if (npc == NULL) {
        return 1;
    }
    return static_cast<const VillagerEntry*>(npc)->birthDay;
}

// 0x00112798 (name is ours)
bool Func112798(const VillagerEntry* entry)
{
    if (entry == NULL) {
        return false;
    }
    return entry->unk21_6;
}

// 0x001127A6 (name is ours)
bool Func1127A6(const VillagerEntry* entry)
{
    if (entry == NULL) {
        return false;
    }
    return entry->unk21_7;
}

// 0x001127B2 (name is ours)
bool Func1127B2(const VillagerEntry* entry)
{
    if (entry == NULL) {
        return false;
    }
    return (entry->unk1F >> 3) & 1;
}

// 0x00112E0C (name is ours)
u8 Func112E0C(const VillagerEntry* entry)
{
    if (entry == NULL) {
        return 0;
    }
    return entry->fashionLooks[0];
}

// 0x00112FE8 (name is ours)
s32 Func112FE8(const void* npc)
{
    const VillagerEntry* entry = static_cast<const VillagerEntry*>(npc);
    return entry != NULL ? entry->birthMonth >> 4 : 1;
}

// 0x00112FF6 (name is ours)
u8 Func112FF6(const VillagerEntry* entry)
{
    if (entry == NULL) {
        return 0;
    }
    return entry->unk6;
}

// 0x00112FFE (name is ours)
u8 Func112FFE(const VillagerEntry* entry)
{
    if (entry == NULL) {
        return 0;
    }
    return entry->unk7;
}

// 0x00310588 (name is ours)
bool Func310588(const VillagerEntry* entry, s32 index)
{
    if (entry == NULL) {
        goto invalid;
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
    default: goto invalid;
    }
invalid:
    return false;
}

#pragma arm
