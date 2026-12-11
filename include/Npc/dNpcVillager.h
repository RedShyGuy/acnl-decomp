#pragma once

#include "decomp.h"

namespace script {
class IWord;
} // namespace script

// The entries of the villagers (g_UnknownA84AEC) by the id of a villager as stage::NpcInfo::villager holds it: the id, the
// index in the town (s8 at +2) and the kind at +3 (0: a villager of the town). Names are ours.

// the catchphrase of the villager: the current one in the town (when the console has the region of the town), else the
// default one
void GetVillagerCatchphrase(const u16* villager, script::IWord* word); // 0x0071C158
// the default catchphrase (STR_NNpc_habit)
void GetVillagerDefaultCatchphrase(const u16* villager, script::IWord* word); // 0x0071C258
// the style of clothes of the villager (STR_Fashion_Looks; index 0 or 1: the two styles of its entry, else nothing)
void GetVillagerFashionLooks(const u16* villager, script::IWord* word, u32 index); // 0x0071C2EC
// (the byte 2 of the entry; meaning unknown)
s32 Func71C38C(const u16* villager); // 0x0071C38C
// the villager lives in the town
bool IsTownVillager(const u16* villager); // 0x0071C3C8
// the model name of the villager (the five characters of its entry)
const char* GetVillagerModelName(const u16* villager); // 0x0071C3DC
// the personality of the villager (0..3: male, 4..7: female)
u32 GetVillagerPersonality(const u16* villager); // 0x0071C420
