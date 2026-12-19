#pragma once

#include "decomp.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvNpc.h"
#include "Sound/sound_Extern.h"

struct SvPlayerBadges;

// Game helpers of the area 0x30B000..0x316000 (names are ours unless noted).

struct SvNpcRef;

// (the villager manager of the game at 0x00A83B90, not decompiled yet; its records of the villagers on the field are
// g_NpcNmlRecords at +200, Other/dHelpers2F.h) only the part before the records
struct UnknownA83B90 {
    /* 0x00 */ u8 unk_0x0[200];
};
extern UnknownA83B90 g_UnknownA83B90;
// (game code, not decompiled yet) a function of the villager manager with a value
void Func51EE80(UnknownA83B90* mgr, u32 value); // 0x0051EE80

void RaiseFirstReachedBadgeLevel(SvPlayerBadges* badges); // 0x0024BE84
class SvFgName;
bool AnyTownFgItem(bool (*filter)(SvFgName* item)); // 0x00314B00 (Thumb)


class SvPlayer;
// the villager of the index 0/1 of the list of the villagers whose birthday is today (-1 for another index)
s32 GetBirthdayVillager(s32 index); // 0x0030BF44
// the number of the bits 0..32 of the bit set with the value (0 or 1)
s32 CountBits33(const u8* bits, u32 value); // 0x0030F88C
// the birthday of the player (with the flag of a set birthday) is the date; the 29th of February counts as the 28th in
// other years
bool IsPlayerBirthday(const SvPlayer* player, const nn::fnd::DateTimeParameters* date); // 0x0030FA34
// the entry of the villager id in the table (NULL: no table or an id from 399 on)
const UnknownA8449CEntry* GetVillagerTableEntry(const UnknownA8449C* table, u32 id); // 0x00311814
char16 (&GetNpcCatchphrase(SvNpc* npc))[11]; // 0x00312604

struct SvTownId;

// the four records of the players (SvNpcData::unk_0x1744C) are cleared, unk_0x1744C.unk_0x200 becomes 0xFF
void ClearNpcDataUnk1744C(SvTimeCapsuleList* list); // 0x0030C55C
// (Thumb) the 16 entries are cleared (SvNpcData::unk_0x19634)
void ClearNpcDataUnk19574List(SvNpcDataUnk19574* list); // 0x0030C60C (Thumb)

struct BitSet32;
struct NpcNmlRecord;

// (the object at 0x00958234: empty, see Func30CEDC)
extern u8 g_Unknown958234;
// (game code, not decompiled yet) the four bit sets of 50 bytes at the start of the villager manager are cleared
void Func51F95C(UnknownA83B90* mgr); // 0x0051F95C
// the four bit sets of the villager manager are cleared (Func51F95C)
void Func30DC88(); // 0x0030DC88
// (Thumb; the first argument is not used) a record of a player who is not in the town any more is cleared; with the kind
// 14 or 16 (unk_0x9 0) and the bit 0 or 1 Func30B944(data, 2), with the kind 15 or 17 and unk_0x9 not 1 it is cleared
void Func30E320(void* unused, SvNpcDataUnk173A4* data); // 0x0030E320 (Thumb)

class SvMail;
struct SvPersonalId;
struct SvPlayerData;
namespace script {
class Phrase;
} // namespace script
namespace sead {
template <typename T>
class IDelegate1;
} // namespace sead
// a bit (0..32) of a bit set of 33 / the bit is set
bool IsBit33(const u8* bits, u32 bit); // 0x0030EBD0
void SetBit33(u8* bits, u32 bit); // 0x0030ECC4
// the player whose record unk_0x8DFA (valid, unk_0x9 not 3) has the villager as unk_0xB or unk_0xC (NULL: none)
SvPlayer* Func30EBF0(SvPlayerData* players, const SvNpcRef* npc); // 0x0030EBF0

// the topics of the villagers on the field are cleared (33; without isAll not the topic 18 or one with Func5BE604 11)
void ClearNpcTopics(bool isAll); // 0x003102C4
// a date of the villager manager (0x00A83B90 +0x7E8)
extern nn::fnd::DateTimeParameters g_UnknownA84378;
// the current date is kept in g_UnknownA84378
void Func31055C(); // 0x0031055C

namespace netgame {
enum PlayerNo : u8;
} // namespace netgame
// (no caller in code.bin) four bytes: the name of the item and two values
struct ItemBytes {
    /* 0x0 */ u16 id;
    /* 0x2 */ u8 a;
    /* 0x3 */ u8 b;
};
void Func3121E8(ItemBytes* out, u8 a, const SvFgName* item, u8 b); // 0x003121E8
// (no caller in code.bin) in the multi player game the value is sent as the NPC sub-packet 17 (PACKET_UNKNOWN_65)
void SendNpcPacket17(netgame::PlayerNo target, const u32* value); // 0x00312210



// ---- (dSvNpcMove) helpers of the move-in chain ----

// the functions that give a random villager of a set a state of the day (members of SvNpc, called on the villager array)
const u32 NPC_DAY_STATE_FUNC_NUM = 7;
extern void (SvNpc::*g_NpcDayStateFuncs[NPC_DAY_STATE_FUNC_NUM])(BitSet32* villagers);
struct SvPlayerUnk8E08;
// the search of a new villager (the callers 0x00111624 / 0x00112188 / 0x0010FE3A build it on the stack; names are ours)
struct VillagerQuery
{
    const BitSet32* personalities; // 0x00 (not read by PickNewVillager)
    SvNpc* npcs;                   // 0x04 the villagers of the town
    u32 num;                       // 0x08 their number
    u32 personality;               // 0x0C the personality of the new villager (VillagerEntry::kinds >> 4)
    // a random villager id of the table g_UnknownA8449C with the personality of the query that is not in the town, is a villager
    // (VillagerEntry::kinds & 15 == 0), not in the bit set usedBits (50 bytes, one bit for each id) and, with isFlagged, has
    // bit 2 of VillagerEntry::unk1F (each candidate replaces the pick with a chance of 1 / n); 0xFFFF for none
    u16 PickNewVillager(const u8* usedBits, bool isFlagged) const; // 0x0030F17C
    // (Thumb) PickNewVillager for random personalities of the set query->personalities until one gives a villager (the
    // personality of the query is not read); 0xFFFF for none
    u16 PickNewVillagerOfPersonalities(const u8* usedBits, bool isFlagged) const; // 0x00112188 (Thumb)

};

// ---- (dSvNpcDay) helpers of the daily update of the villagers ----

class SvPlayer;
// the counter of the record of the villager is set again: 0 plus, for a player of the town with a record at the villager
// that has unk_0xBC_7, ((unk_0xB9_1 + 256) * (1 + random 0..9)) / 128 rounded (0..32); 32 when Func11AFA0 or Func11ABE0
// holds for the player (NULL: the current player)
void Func30C798(u8* counter, SvNpc* npc, SvPlayer* player); // 0x0030C798
// (Thumb) the day change of one villager
void Func30CCD0(SvNpc* npc, s32 days, bool flag); // 0x0030CCD0 (Thumb)
class SvMail;
// the kinds of the letters of Func30D044, after the files "Mail_<personality>_<suffix>" (names are ours)
enum NpcLetterKind : u8 {
    NPC_LETTER_Q03 = 0,
    NPC_LETTER_Q04 = 1,
    NPC_LETTER_Q08 = 2,
    NPC_LETTER_Q09 = 3,
    NPC_LETTER_Q10 = 4,
    NPC_LETTER_Q11 = 5,
    NPC_LETTER_NPC_BDAY = 6,
    NPC_LETTER_PC_BDAY = 7,
    NPC_LETTER_MOVE = 8,
    NPC_LETTER_VALENTINE = 9,
};
// (Thumb, in another part; meaning unknown) the present of a letter with the villager
void Func112730(SvNpc* npc, const SvFgName* present); // 0x00112730 (Thumb)
