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

#include <cstring>

namespace {
// the region of the town in the garden data (the high four bits)
const u32 TOWN_REGION_OFFSET = 0x6214E;
// the length of a model name
const u32 MODEL_NAME_LENGTH = 5;

// the entry of a villager
struct VillagerEntry
{
    u16 id;                          // 0x00
    s8 unk2;                         // 0x02
    u8 unk3;                         // 0x03
    u8 fashionLooks[2];              // 0x04 (0: the same as 2)
    u8 _06[4];
    char modelName[MODEL_NAME_LENGTH + 1]; // 0x0A
    u8 _10[0xC];
    u8 kinds;                        // 0x1C (the high four bits: the personality)
};
ASSERT_OFFSET(VillagerEntry, kinds, 0x1C);

// (the original copies the table of the pointers onto the stack)
DECOMP_ALWAYS_INLINE VillagerEntry* GetEntry(const u16* villager)
{
    u8* entries[399];
    std::memcpy(entries, event::g_UnknownA84AEC.entries, sizeof(entries));
    return reinterpret_cast<VillagerEntry*>(entries[*villager]);
}

DECOMP_ALWAYS_INLINE const char* GetModelName(const u16* villager)
{
    VillagerEntry* entry = GetEntry(villager);
    entry->modelName[MODEL_NAME_LENGTH] = 0;
    return entry->modelName;
}

DECOMP_ALWAYS_INLINE s32 GetTownIndex(const u16* villager)
{
    return reinterpret_cast<const s8*>(villager)[2];
}

DECOMP_ALWAYS_INLINE bool IsInTown(const u16* villager)
{
    return reinterpret_cast<const u8*>(villager)[3] == 0;
}
} // namespace

// 0x0071C158 (name is ours)
void GetVillagerCatchphrase(const u16* villager, script::IWord* word)
{
    if (IsInTown(villager) &&
        GetRegionIndex() == static_cast<u32>(reinterpret_cast<const u8*>(GetGardenData())[TOWN_REGION_OFFSET] >> 4)) {
        const SvNpc* npc =
            static_cast<SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.npcs, GetTownIndex(villager)));
        if (npc != NULL) {
            const script::WordCPtrSv catchphrase(npc->catchphrase, 11);
            word->Copy(catchphrase);
        }
        return;
    }
    script::StrMgr::s_pInstance->GetStringByLabel(word, "STR_NNpc_habit", GetModelName(villager));
}

// 0x0071C258 (name is ours)
void GetVillagerDefaultCatchphrase(const u16* villager, script::IWord* word)
{
    script::StrMgr::s_pInstance->GetStringByLabel(word, "STR_NNpc_habit", GetModelName(villager));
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

// 0x0071C38C
s32 Func71C38C(const u16* villager)
{
    return GetEntry(villager)->unk2;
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
