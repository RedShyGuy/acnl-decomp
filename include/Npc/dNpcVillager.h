#pragma once

#include "decomp.h"

class AcNpc;

namespace script {
class IWord;
} // namespace script

// The entries of the villagers (g_UnknownA84AEC) by the id of a villager as stage::NpcInfo::villager holds it: the id, the
// race (s8 at +2) and the kind at +3 (0: a villager of the town). Names are ours.

// the race of a villager (VillagerEntry::race; names after the texts of romfs Script/Str/STR_Race, which it
// indexes)
enum VillagerRace : u8 {
    RACE_CAT = 0,
    RACE_ELEPHANT = 1,
    RACE_SHEEP = 2,
    RACE_BEAR = 3,
    RACE_DOG = 4,
    RACE_SQUIRREL = 5,
    RACE_RABBIT = 6,
    RACE_DUCK = 7,
    RACE_HIPPO = 8,
    RACE_WOLF = 9,
    RACE_MOUSE = 10,
    RACE_PIG = 11,
    RACE_CHICKEN = 12,
    RACE_BULL = 13,
    RACE_COW = 14,
    RACE_BIRD = 15,
    RACE_FROG = 16,
    RACE_ALLIGATOR = 17,
    RACE_GOAT = 18,
    RACE_TIGER = 19,
    RACE_ANTEATER = 20,
    RACE_KOALA = 21,
    RACE_HORSE = 22,
    RACE_OCTOPUS = 23,
    RACE_LION = 24,
    RACE_BEAR_CUB = 25,
    RACE_RHINOCEROS = 26,
    RACE_GORILLA = 27,
    RACE_OSTRICH = 28,
    RACE_KANGAROO = 29,
    RACE_EAGLE = 30,
    RACE_PENGUIN = 31,
    RACE_MONKEY = 32,
    RACE_HAMSTER = 33,
    RACE_DEER = 34,
    RACE_NUM = 35,
};

// the entry of a villager in the table g_UnknownA84AEC (34 bytes)
struct VillagerEntry
{
    // the length of a model name
    static const u32 MODEL_NAME_LENGTH = 5;

    u16 id;                                // 0x00
    s8 race;                               // 0x02 VillagerRace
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
    u8 _1E;
    u8 unk1F;                              // 0x1F (bit 3: the column of the tables of GetVillagerValueA/B/C)
    u8 unk20;                              // 0x20 (the flags 2..9 of Func310588, bit 7 first)
    u8 unk21_0 : 6;                        // 0x21
    u8 unk21_6 : 1;                        // (no furniture 15 to give: HasNpcGivableItem, Func112798)
    u8 unk21_7 : 1;                        // (no furniture 14 to give: HasNpcGivableItem, Func1127A6)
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
// the race of the villager (VillagerRace; name is ours)
s32 GetVillagerRace(const u16* villager); // 0x0071C38C
// the villager lives in the town
bool IsTownVillager(const u16* villager); // 0x0071C3C8
// the model name of the villager (the five characters of its entry)
const char* GetVillagerModelName(const u16* villager); // 0x0071C3DC
// the personality of the villager (0..3: male, 4..7: female)
u32 GetVillagerPersonality(const u16* villager); // 0x0071C420

// three values (0..3) of a villager from tables by its race, its personality and bit 3 of VillagerEntry::unk1F (0: the
// id is no villager or a value is out of range); the modules ModuleCafe and ModuleNpcDt import them (what the values
// mean is open; names are ours)
u8 GetVillagerValueA(u32 villager); // 0x00179888 (table 0x00880A30)
u8 GetVillagerValueB(u32 villager); // 0x00176700 (table 0x00880C60)
u8 GetVillagerValueC(u32 villager); // 0x0017990C (table 0x00880E90)

// (the villager manager) the villager of the NPC (stage::NpcInfo::KIND_ID; else 399; name is ours)
u16 GetNpcVillagerId(const AcNpc* npc); // 0x0051D288
// (the villager manager) its personality (0 when the NPC is no villager or the value is out of range; name is ours)
u32 GetNpcVillagerPersonality(const AcNpc* npc); // 0x0051FEF8
