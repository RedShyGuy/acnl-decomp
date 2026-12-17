#pragma once

#include "decomp.h"

namespace sead {
template <typename T>
class SafeStringBase;
template <typename T>
class BufferedSafeStringBase;
} // namespace sead
struct SvPlayer;
struct SvEncValue;

// The ids of the characters (all names are ours): the villagers are 0..398 (their entries in event::g_UnknownA84AEC), the
// characters of two more groups have ids from 0x1000 and from 0x2000. Each of the two groups has an enum text (sead
// EnumText, parsed on the first use) with the model name of each id ("xxx_h"); the group from 0x2000 is the one of the
// table UnknownA8513C (the special NPCs, AcNpcSp). The characters themselves are not named here.
enum NpcIdRange : u32 {
    NPC_ID_VILLAGER_NUM = 399,
    // the group from 0x1000 (16 ids)
    NPC_ID_OTHER_FIRST = 0x1000,
    NPC_ID_OTHER_NUM = 16,
    // the group from 0x2000 (17 ids)
    NPC_ID_SP_FIRST = 0x2000,
    NPC_ID_SP_NUM = 17,
    // the last one of the group from 0x2000: the camping car loads the model "szb" for it (GetCampingCarModelName)
    NPC_ID_SP_LAST = NPC_ID_SP_FIRST + NPC_ID_SP_NUM - 1,
    // FindNpcIdByModelName: no character has the model name
    NPC_ID_NOT_FOUND = NPC_ID_OTHER_FIRST + NPC_ID_OTHER_NUM,
};

// a valid id (a villager or one of the two groups)
bool IsValidNpcId(u16 npcId); // 0x001B6350
// a villager (id below 399)
bool IsVillagerNpcId(u16 npcId); // 0x001B5A18
// one of the group from 0x1000 / from 0x2000 (ModuleIndoor imports both)
bool IsOtherNpcId(u32 npcId); // 0x001B5CC4
bool IsSpNpcId(u32 npcId); // 0x001B5CD8
// the model name of the character: the five characters of the entry of a villager or the enum text of the groups
// ("xxx_h"; NULL for an invalid id)
const char* GetNpcModelName(u16 npcId); // 0x001B5B74
// like GetNpcModelName, but for the group from 0x2000 the three characters of its entry in UnknownA8513C ("lrn" is
// looked up as "LRN"; NULL when the table does not have it)
const char* GetNpcTableModelName(u16 npcId); // 0x001B5360
// the model name of which the camping car loads the info file (NPC_ID_SP_LAST: "szb", else GetNpcModelName)
const char* GetCampingCarModelName(u16 npcId); // 0x001B6330
// appends the model name of the character to str (the first three characters only for the two groups), then makes all
// of str upper case (over a wide string; ModuleIndoor imports it)
void AppendUpperNpcModelName(sead::BufferedSafeStringBase<char>* str, u16 npcId); // 0x001B5668
// the id of the two groups whose model name starts with the first three characters of model (NPC_ID_NOT_FOUND: none;
// ModuleIndoor imports it)
u16 FindNpcIdByModelName(const sead::SafeStringBase<char>& model); // 0x001B6038

// a character given by its id or by its model name (ModuleIndoor; the size is unknown)
struct NpcIdOrModelName {
    u8 isModelName; // 0x0
    u8 _1[3];
    union {
        u16 id;            // 0x4
        char modelName[1]; // 0x4 (terminated)
    };
};
// the id of the character (by the model name: FindNpcIdByModelName of its first six characters; ModuleIndoor imports it)
u16 GetNpcId(const NpcIdOrModelName* npc); // 0x001B5EC8

// the player has met the character of the group from 0x2000 (a flag of the player per character, a state of the town
// or of NpcNetShareInfo; the ids 4, 9 and 12 always; other ids: false; ScStage keeps the right camping car on the
// campground when it is false; ModuleIndoor imports it)
bool HasPlayerMetSpNpc(const u32* npcId, const SvPlayer* player); // 0x001B5CEC

// (no caller in code.bin, no import; meaning unknown)
void Func1B6328(u32* p, u32 value); // 0x001B6328

// the value times a random factor from [min, max), rounded up (called eight times by Func314144, which fills the
// SvEncValues before the turnip prices; name is ours)
u32 GetRandomScaledValue(const SvEncValue* value, f32 max, f32 min); // 0x001B6380

// (game code that SvCampground::SetRightCampingCar calls, not decompiled yet; names after the addresses, meanings unknown)
// the CRC-32 (0x005628C8) of 46 bytes of data
u32 Func70CA80(const void* data); // 0x0070CA80
void Func4DE31C(u32 unknown); // 0x004DE31C
