#pragma once

#include "decomp.h"

class AcNpc;

namespace script {
class IWord;
} // namespace script

// The entries of the villagers (g_UnknownA84AEC) by the id of a villager as stage::NpcInfo::villager holds it: the id, the
// index in the town (s8 at +2) and the kind at +3 (0: a villager of the town). Names are ours.

// the entry of a villager in the table g_UnknownA84AEC (34 bytes)
struct VillagerEntry
{
    // the length of a model name
    static const u32 MODEL_NAME_LENGTH = 5;

    u16 id;                                // 0x00
    s8 unk2;                               // 0x02
    s8 birthDay;                           // 0x03 the day of the birthday (MessageFlowEvNpcbdayG/H)
    u8 fashionLooks[2];                    // 0x04 (0: the same as 2)
    u8 unk6;                               // 0x06 (compared with Func769828/Func7699C0 of an item: BranchQ06BCloth)
    u8 unk7;                               // 0x07 (passed to Func769EA8 with a furniture item: BranchQ06BGive)
    u8 _08[2];
    char modelName[MODEL_NAME_LENGTH + 1]; // 0x0A
    // labels of three STR_NNpc_* lists (three characters; the user writes the terminator into the fourth byte)
    char skillLabel[4];                    // 0x10 STR_NNpc_skill
    char dreamLabel[4];                    // 0x14 STR_NNpc_dream
    char familyLabel[4];                   // 0x18 STR_NNpc_family
    u8 kinds;                              // 0x1C (the high four bits: the personality)
    u8 birthMonth;                         // 0x1D (the high four bits: the month of the birthday)
    u8 _1E[4];
};
ASSERT_OFFSET(VillagerEntry, kinds, 0x1C);
ASSERT_SIZE(VillagerEntry, 0x22);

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

// (the villager manager) the villager of the NPC (stage::NpcInfo::KIND_ID; else 399; name is ours)
u16 GetNpcVillagerId(const AcNpc* npc); // 0x0051D288
// (the villager manager) its personality (0 when the NPC is no villager or the value is out of range; name is ours)
u32 GetNpcVillagerPersonality(const AcNpc* npc); // 0x0051FEF8
