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

// (game code, not decompiled yet) the index (0..11) of the first value of the table 0x0089036C above unk_0x8 (12: none)
u8 Func318A5C(const SvNpcDataUnk1764E* data); // 0x00318A5C
// (game code, not decompiled yet) the signed byte unk_0x56[index] (-1 for an index from 3 on)
s8 Func318A94(const SvNpcDataUnk173F0* data, u32 index); // 0x00318A94
// (game code, not decompiled yet; called with 15 and the player) a value of a player is changed
void Func24BE64(SvPlayerBadges* badges, u32 index, u32 value); // 0x0024BE64
void RaiseFirstReachedBadgeLevel(SvPlayerBadges* badges); // 0x0024BE84
void AddBadgesUnkE0(SvPlayerBadges* badges, u32 value); // 0x0024BEE0
class SvFgName;
bool AnyTownFgItem(bool (*filter)(SvFgName* item)); // 0x00314B00 (Thumb)

// the record is cleared (the bytes 33, 0xFF, 9 like the constructor; unk_0x56 0xFF, unk_0x59 0)
void ClearNpcDataUnk173F0(SvNpcDataUnk173F0* data); // 0x0030B260
// (no caller in code.bin) with the kind 14 (unk_0x9 below 2) or 16 (unk_0x9 below 3) of unk_0x16: Func30B944(data, 0)
// if Func75863C of today is true, else the bit 2 of unk_0x24 is set
void Func30B3B4(SvNpcDataUnk173A4* data); // 0x0030B3B4
// (no caller in code.bin) with the kind 16 of unk_0x16 (unk_0x9 below 3) the bit 2 of unk_0x24 is cleared
void Func30B4E8(SvNpcDataUnk173A4* data); // 0x0030B4E8
// the furniture type of the item (ParamItemEntry::type, low four bits; 14 and more count as 0); 13 for an item without
// Func749394
u32 GetFurnitureType(const SvFgName* item); // 0x0030B678
// (Thumb; no caller in code.bin) the kind (unk_0x8 of unk_0x16) of unk_0x173CA with Func318A5C 8 or of unk_0x173A4 with
// Func318A5C 7 if it is valid, not Func3097CC and its villager (unk_0x16.villager) is the villager; 33 for none
u8 Func30B848(const SvNpc* npcs, const SvNpcRef* npc); // 0x0030B848 (Thumb)
// the record is cleared (the bytes 33, 0xFF, 9 like the constructor; the villager -1, unk_0x22..unk_0x24 0)
void ClearNpcDataUnk173A4(SvNpcDataUnk173A4* data); // 0x0030B8DC
// the bit of unk_0x24 (false for a bit from 8 on)
bool IsNpcDataUnk173A4Bit(const SvNpcDataUnk173A4* data, u32 bit); // 0x0030B92C
// (Thumb; no caller in code.bin) the first index 0..2 of unk_0x56 of unk_0x173F0 whose villager is the villager (with the
// kind 18 of unk_0x46); 3 for none
u8 Func30B9F4(const SvNpc* npcs, const SvNpcRef* npc); // 0x0030B9F4 (Thumb)

class SvPlayer;
// the villager of the index 0/1 of the list of the villagers whose birthday is today (-1 for another index)
s32 GetBirthdayVillager(s32 index); // 0x0030BF44
// the shirt (the clothes) of the villager
SvFgName GetNpcShirt(const SvNpc* npc); // 0x0030F6F8
// the number of the bits 0..32 of the bit set with the value (0 or 1)
s32 CountBits33(const u8* bits, u32 value); // 0x0030F88C
// the birthday of the player (with the flag of a set birthday) is the date; the 29th of February counts as the 28th in
// other years
bool IsPlayerBirthday(const SvPlayer* player, const nn::fnd::DateTimeParameters* date); // 0x0030FA34
// the entry of the villager id in the table (NULL: no table or an id from 399 on)
const UnknownA8449CEntry* GetVillagerTableEntry(const UnknownA8449C* table, u32 id); // 0x00311814
char16 (&GetNpcCatchphrase(SvNpc* npc))[11]; // 0x00312604
void SetNpcShirt(SvNpc* npc, const SvFgName* shirt); // 0x003128B0

struct SvTownId;
// (Thumb) the villager slot is set up as the villager id: cleared, the reference, the town (not for value 2), the clothes,
// song, room and furniture from the table g_UnknownA8449C, unk_0x2508 = value, date2 = today; with value 0 the status
// bits 3..6 mark the players of the town; then the default catchphrase
void InitVillager(SvNpc* npc, u16 id, u8 value, const SvTownId* town); // 0x0030BE44 (Thumb)
// (Thumb) the catchphrase becomes the default one of the villager (STR_NNpc_habit by its model name, else STR_Common 39)
void SetDefaultCatchphrase(SvNpc* npc); // 0x003123E0 (Thumb)
// (Thumb) the design of the villager is cleared; a villager wearing a design (Func30F704) gets its default shirt of the
// table g_UnknownA8449C (without an entry: the red / blue gym tee by the gender)
void ResetNpcDesignShirt(SvNpc* npc); // 0x003124A0 (Thumb)

// (Thumb; the day change code 0x103A18..0x11AC64, not decompiled yet) the index of the villager id in the town (10: none)
u32 Func1193E8(const SvNpc* npcs, u16 villagerId); // 0x001193E8 (Thumb)
// (Thumb) the bit of the villager id is set in both bit sets SvNpcData::unk_0x19700 / unk_0x19732
void Func30C3A0(SvNpc* npcs, u32 id); // 0x0030C3A0 (Thumb)
// the record is cleared (ClearNpcDataUnk173F0) with unk_0x59 0xFE and unk_0x46.unk_0x9 5 (like the constructor 0x005BC85C)
void ResetNpcDataUnk173F0(SvNpcDataUnk173F0* data); // 0x0030C538
// the four records of the players (SvNpcData::unk_0x1744C) are cleared, unk_0x1744C.unk_0x200 becomes 0xFF
void ClearNpcDataUnk1744C(SvTimeCapsuleList* list); // 0x0030C55C
// (Thumb) the 16 entries are cleared (SvNpcData::unk_0x19634)
void ClearNpcDataUnk19574List(SvNpcDataUnk19574* list); // 0x0030C60C (Thumb)

struct BitSet32;
struct NpcNmlRecord;
// a bit (0..28) of the bit set at the start of the record (NpcNmlRecord::Func309828 sets it)
bool IsNpcNmlRecordBit(const NpcNmlRecord* record, u32 bit); // 0x0030E8C4
// a bit of unk_0x44 of the record is set / cleared
void SetNpcNmlRecordFlag(NpcNmlRecord* record, u32 bit); // 0x0030E8E4
void ClearNpcNmlRecordFlag(NpcNmlRecord* record, u32 bit); // 0x0030E8F8

// (the object at 0x00958234: empty, see Func30CEDC)
extern u8 g_Unknown958234;
// (game code, not decompiled yet) the four bit sets of 50 bytes at the start of the villager manager are cleared
void Func51F95C(UnknownA83B90* mgr); // 0x0051F95C
// the four bit sets of the villager manager are cleared (Func51F95C)
void Func30DC88(); // 0x0030DC88
// the status bits 9..10 of the villager as one value are 2
bool Func30E3E0(const SvNpc* npc); // 0x0030E3E0
// the state is valid (Func309DC8) and unk_0x9 is 0 / below 2 / below 3
bool Func30E498(SvNpcDataUnk1764E* data); // 0x0030E498
bool Func30E4C4(SvNpcDataUnk1764E* data); // 0x0030E4C4
bool Func30E838(SvNpcDataUnk1764E* data); // 0x0030E838
// (Thumb; the first argument is not used) a record of a player who is not in the town any more is cleared; with the kind
// 14 or 16 (unk_0x9 0) and the bit 0 or 1 Func30B944(data, 2), with the kind 15 or 17 and unk_0x9 not 1 it is cleared
void Func30E320(void* unused, SvNpcDataUnk173A4* data); // 0x0030E320 (Thumb)
// (Thumb) two villagers are picked from the set (and removed) and become each other's partner (unk_0x2515, with isSecond
// unk_0x2516)
void PairRandomVillagers(SvNpc* npcs, BitSet32* set, bool isSecond); // 0x0030E404 (Thumb)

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
// the letter of the villager is written with MailLoadAdapt::LoadNpc (the callback gets the phrase first, then the words of
// the villager are set); true: written
bool Func30DFEC(SvMail* mail, const char* file, s32 label, const void* npc, const SvPersonalId* player,
                const SvFgName* paper, sead::IDelegate1<script::Phrase*>* callback); // 0x0030DFEC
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
// the furniture items 14 / 15 of the villager (Func310880: the indices 10 / 11)
SvFgName GetNpcFurniture14(const SvNpc* npc); // 0x00310814
SvFgName GetNpcFurniture15(const SvNpc* npc); // 0x00310820

namespace netgame {
enum PlayerNo : u8;
} // namespace netgame
// a status bit 9 or 10 of the villager is set
bool Func3111FC(const SvNpc* npc); // 0x003111FC
// the furniture items 15 / 14 of the villager are set
void SetNpcFurniture15(SvNpc* npc, const SvFgName* item); // 0x00312114
void SetNpcFurniture14(SvNpc* npc, const SvFgName* item); // 0x00312120
// (no caller in code.bin) four bytes: the name of the item and two values
struct ItemBytes {
    /* 0x0 */ u16 id;
    /* 0x2 */ u8 a;
    /* 0x3 */ u8 b;
};
void Func3121E8(ItemBytes* out, u8 a, const SvFgName* item, u8 b); // 0x003121E8
// (no caller in code.bin) in the multi player game the value is sent as the NPC sub-packet 17 (PACKET_UNKNOWN_65)
void SendNpcPacket17(netgame::PlayerNo target, const u32* value); // 0x00312210
// (no caller in code.bin) the status bit 8 of the villager is set
void Func312870(SvNpc* npc); // 0x00312870

// (game code, not decompiled yet; calls GetItemPrice) a value of the item (negative: the item is excluded by Func3105F8)
s32 Func76A6D0(const SvFgName* item, u32 value); // 0x0076A6D0

// (Thumb; no caller in code.bin) the furniture item 10 + index (0..3) of the villager is set, then the four items 10..13
// are moved together (the empty ones last)
void SetNpcFurnitureB(SvNpc* npc, s32 index, const SvFgName* item); // 0x00312044 (Thumb)
// (Thumb; called by the move-in chain and the requests 0x5B..) the furniture item index (0..9) of the villager is set
void SetNpcFurnitureA(SvNpc* npc, s32 index, const SvFgName* item); // 0x0031212C (Thumb)
// (Thumb) the item of the camping car info info that equals item (ignoring bit 15) and is not taken yet (takenMask: one
// bit per item of the info, first the 16 of the list Func720184, then the 24 of Func71FF94), with its orientation
// cleared; it is marked as taken. Without one: item itself. npc is not used.
SvFgName TakeCampingCarItem(SvNpc* npc, u32* takenMask, const SvFgName* item, const void* info); // 0x00312BB4 (Thumb)

// ---- (dSvNpcMove) helpers of the move-in chain ----

// (Thumb) the year of the birthday of the villager whose window [birthday - daysBefore, birthday + daysAfter] holds the date
// (NULL: the current date; daysBefore below 30, daysAfter 0..29; with both 0 the date must be the birthday); -1 for none
s32 GetNpcBirthdayYear(SvNpc* npc, u32 daysBefore, s32 daysAfter, const nn::fnd::DateTimeParameters* date); // 0x0030F298 (Thumb)
// (Thumb) the villagers that may move or get a state of the day (see the definition)
BitSet32 Func310334(SvNpc* npcs); // 0x00310334 (Thumb)
// the functions that give a random villager of a set a state of the day (members of SvNpc, called on the villager array)
const u32 NPC_DAY_STATE_FUNC_NUM = 7;
extern void (SvNpc::*g_NpcDayStateFuncs[NPC_DAY_STATE_FUNC_NUM])(BitSet32* villagers);
// (Thumb) while the set has villagers, the seven functions of g_NpcDayStateFuncs are called once each in a random order
void Func3104EC(SvNpc* npcs, BitSet32* villagers); // 0x003104EC (Thumb)
// (Thumb) the villagers and the data after them are cleared (ClearVillager for the ten, the sickness, the records of
// unk_0x173A4.., the two bit sets of the villager ids, the indices unk_0x19765.. -1, the years 2011)
void ClearVillagers(SvNpc* npcs); // 0x00310A88 (Thumb)
struct SvPlayerUnk8E08;
// the villager is the one of the data unk_0x8E08 of a player (its town and villager id after the state)
bool IsVillagerOfPlayerUnk8E08(const SvPlayerUnk8E08* data, const SvNpcRef* npc); // 0x0030E864
// the search of a new villager (the callers 0x00111624 / 0x00112188 / 0x0010FE3A build it on the stack; names are ours)
struct VillagerQuery
{
    const BitSet32* personalities; // 0x00 (not read by PickNewVillager)
    SvNpc* npcs;                   // 0x04 the villagers of the town
    u32 num;                       // 0x08 their number
    u32 personality;               // 0x0C the personality of the new villager (VillagerEntry::kinds >> 4)
};
// a random villager id of the table g_UnknownA8449C with the personality of the query that is not in the town, is a villager
// (VillagerEntry::kinds & 15 == 0), not in the bit set usedBits (50 bytes, one bit for each id) and, with isFlagged, has
// bit 2 of VillagerEntry::unk1F (each candidate replaces the pick with a chance of 1 / n); 0xFFFF for none
u16 PickNewVillager(const VillagerQuery* query, const u8* usedBits, bool isFlagged); // 0x0030F17C
// (Thumb) PickNewVillager for random personalities of the set query->personalities until one gives a villager (the
// personality of the query is not read); 0xFFFF for none
u16 PickNewVillagerOfPersonalities(const VillagerQuery* query, const u8* usedBits, bool isFlagged); // 0x00112188 (Thumb)

// ---- (dSvNpcDay) helpers of the daily update of the villagers ----

class SvPlayer;
// the counter of the record of the villager is set again: 0 plus, for a player of the town with a record at the villager
// that has unk_0xBC_7, ((unk_0xB9_1 + 256) * (1 + random 0..9)) / 128 rounded (0..32); 32 when Func11AFA0 or Func11ABE0
// holds for the player (NULL: the current player)
void Func30C798(u8* counter, SvNpc* npc, SvPlayer* player); // 0x0030C798
// (Thumb) the day change of one villager
void Func30CCD0(SvNpc* npc, s32 days, bool flag); // 0x0030CCD0 (Thumb)
// (ARM, in another part) the value SvNpcStatus::unk_0x1_3 grows by the days (at least 1), up to 7 / (meaning unknown)
void Func5B8184(SvNpc* npc, s32 days); // 0x005B8184
void Func5B8CE4(SvNpc* npc, s32 value); // 0x005B8CE4
class SvMail;
// (ARM, in another part; a getter that ARMCC kept out of line) &mail->attachedItem
const SvFgName* Func311B8C(const SvMail* mail); // 0x00311B8C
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
