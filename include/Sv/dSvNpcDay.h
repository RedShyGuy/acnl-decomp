#pragma once

// The daily update of the villagers (game code, Thumb at 0x0010CBD0..0x00110174; all names are ours unless noted).

#include "decomp.h"
#include "Sv/dSvNpc.h"

struct BitSet32;
class SvPlayer;

// ---- the functions of the daily update (Thumb) ----

// on a day without an event, when nobody has the record unk_0x1764E yet (unk_0x1764E.villager is -1): the chance in percent grows
// with the days since its time ((days - 2) * 5, at most 50; with unk_0x9 2: (days - 7) * 20), then a random villager of the
// set gets it (Func5BCAE0) and is removed from the set; nothing without a free unit in the town (the lost item is placed
// on the field)
void Func10CBD0(SvNpc* npcs, BitSet32* villagers, bool hasFreeUnit); // 0x0010CBD0 (Thumb)
// the place of each villager of the day (SvNpc::unk_0x250F: 0, 2 at home, 3, 5 Re-Tail, 6 the cafe, 23 asleep, 24 none, or a
// state of Func30A270): the fixed cases first (records, birthdays, asleep, moving), then a random kind of 0..4
void UpdateVillagerDayStates(SvNpc* npcs); // 0x0010CCB8 (Thumb)

// the ten fields of the bits at 0x1E of the records of the villagers on the field are cleared (after days also the bits of
// Func51E8B8); with Func51D728 the bit 18 is set (npcs is not used)
void ResetNpcNmlRecordBits(SvNpc* npcs, s32 days); // 0x0010D8CC (Thumb)
// the day change of the records of the villagers (the sickness, unk_0x173CA, unk_0x173A4, unk_0x173F0, unk_0x1764E) and of
// the records of the valid players (unk_0x8D4C .. unk_0x8E08)
void UpdateVillagerRecordsDay(SvNpc* npcs, s32 days); // 0x0010D980 (Thumb)

// the villagers who stay at home today (SvNpc::unk_0x250E 0): with isNewDay the bits unk_0x44 of their records are cleared;
// half of the villagers (rounded up) are picked, the ones of Func110E38 first; then the bits unk_0x44 of their records are
// set (1 on an event of Func308E74 0/5/8/12, 4 for the villager of unk_0x173CA (then unk_0x250F 2 with Func309DDC), 2 for
// the one of unk_0x173A4) and Func10F458, Func110A7C (not on such an event), Func309100 and Func10F568 run
void UpdateVillagersAtHome(SvNpc* npcs, bool isNewDay); // 0x0010DBA0 (Thumb)

void Func10F458(SvNpc* npcs); // 0x0010F458 (Thumb)
void Func10F568(SvNpc* npcs); // 0x0010F568 (Thumb)

// (SvNpc::Func10DEE4 0x0010DEE4: the villager states 14/15 are given to a random villager when the record unk_0x173A4
// is not set and no event is active; called through g_NpcDayStateFuncs)
// the record unk_0x173F0 is cleared unless it is set, its player is one of the town and unk_0x9 is 4 with an item
// (IslandMgr, on the departure to the island)
void Func10DEA0(SvNpc* npcs); // 0x0010DEA0 (Thumb)
// the villagers that moved in are boxed and enter the town history (days: at least 1)
void UpdateMovedInVillagers(SvNpc* npcs, s32 days); // 0x0010DF60 (Thumb)
// the daily places of the villagers (unk_0x250F): who is not busy stays in the town, at most three free ones go out
void UpdateVillagersStayAtHome(SvNpc* npcs); // 0x0010DFE0 (Thumb)
void Func10E20C(SvNpc* npcs); // 0x0010E20C (Thumb)

void Func10E22C(SvNpc* npcs); // 0x0010E22C (Thumb)
class AcNpcNml;
struct SvNpcDataUnk173A4;
SvNpcDataUnk173A4* Func10E310(SvNpc* npcs, AcNpcNml* npc); // 0x0010E310 (Thumb; a copy of Func119010)
// the item the villager carries for the day (0: nothing to do, 1: already carried, 2: changed)
u32 UpdateVillagerHeldItem(SvNpc* npcs, s32 index); // 0x0010E388 (Thumb)
// (SvNpc::Func10E59C 0x0010E59C: a random villager of the set gets the talk topic 6 for tomorrow)
// (a list of ten villager ids, 0xFFFF: none; Func10E35C, written by 0x00119318)
extern u16 g_Unknown95D250[10];

// (Func10CCA8 is declared in Sv/dSvProcExtern.h)
// (the functions of the table 0x0095D264 g_NpcDayStateFuncs are members of SvNpc, see Sv/dSvNpc.h)
// clears the values Func10E22C sets
void Func10DB28(SvNpc* npcs); // 0x0010DB28 (Thumb)

// a villager with a time capsule of the player is chosen (SvNpcData::unk_0x1744C.unk_0x200)
// (nothing without a free unit in the town)
void Func10E694(SvNpc* npcs, BitSet32* villagers, bool hasFreeUnit); // 0x0010E694 (Thumb)
void Func10E770(SvNpc* npcs); // 0x0010E770 (Thumb)
// the day data of the villagers are cleared (called by 0x005CB3B8)
// (Func10E7A8, declared in Sv/dSvProcExtern.h)
bool Func10E958(); // 0x0010E958 (Thumb)


// the index of a villager for the player (10 or more: none)
u32 Func10F1E4(SvNpc* npcs, SvPlayer* player); // 0x0010F1E4 (Thumb)

void Func10F11C(SvNpc* npcs); // 0x0010F11C (Thumb)
// unk_0x19764 counts the days (up to 127), unk_0x19765 counts down (called by 0x005B7F24)
void Func10F134(SvNpc* npcs, u32 days); // 0x0010F134 (Thumb)
void Func10F3CC(SvNpc* npcs, s8 index); // 0x0010F3CC (Thumb)

// (hidden start, no caller in code.bin) a villager starts to move out (isToAnotherTown: it moves to another town, the bit
// 5 of SvNpcData+0x172F4 and Func5B8C58): boxed, unk_0x19767[0] = index, its NpcNml record and the birthday marks
// (record bits 9/10, the birthday list) are cleared, and the things of the bit set of Func30E90C(2) that belong to it
// (requests of players, the data unk_0x1764E/0x173A4/0x173CA/0x173F0, the sickness) are cancelled
void StartVillagerMoveOut(SvNpc* npcs, s32 index, bool isToAnotherTown); // 0x0010F678 (Thumb)
// each player of the town (finishedFirstDay, unk_0x8F28 set) whose record at a villager has unk_0x6_7 gets the letter
// "Mail_<personality>_Npcbday" of the villager in the week before its birthday (once a birthday year: SvNpc::birthdayLetterYears
// of the player and the record flag unk_0x5_1); not the villagers unk_0x19766 / unk_0x19767[0], not moving or boxed
void SendVillagerBirthdayLetters(SvNpc* npcs); // 0x0010FF58 (Thumb)

// ---- callees of StartVillagerMoveOut ----
// (ARM, in another part) the bit 14 of the status word of the villager (SvNpcStatus::movingToAnotherTown) is set
void Func5B8C58(SvNpc* npc); // 0x005B8C58
struct SvPlayerUnk8D84;
struct SvNpcRef;
// (ARM, in another part) a test of unk_0x8 (a table 0x0089036C, the index 5) and unk_0x9 (3 or more) / one of mini1 and
// mini2 is the villager / (meaning unknown) the data with the player
bool Func758A18(const SvPlayerUnk8D84* data); // 0x00758A18
bool Func758790(const SvPlayerUnk8D84* data, const SvNpcRef* npc); // 0x00758790
void Func5BEB3C(SvPlayerUnk8D84* data, SvPlayer* player); // 0x005BEB3C
struct SvNpcDataUnk1764E;
// (ARM, in another part; the first ignores the data: it removes the lost item (KIND_LOST_QUEST) from the town field, true:
// found)
bool Func5BC914(SvNpcDataUnk1764E* data); // 0x005BC914
void Func5BC9B0(SvNpcDataUnk1764E* data); // 0x005BC9B0
struct SvNpcDataUnk173F0;
// (ARM, in another part) Func309DC8 of the state at +0x46 and the byte +0x4F below 4
bool Func757CA0(const SvNpcDataUnk173F0* data); // 0x00757CA0
// (Thumb, in another part) a thing of the villager is cancelled (kind 0, 1, 3, 4 or 11)
void Func30ECEC(SvNpc* npcs, s32 index, u32 kind); // 0x0030ECEC (Thumb)

// ---- called functions of other parts (not written; names after the address) ----

// (ARM; through the veneer 0x00306C8C) the record unk_0x1764E is set up for a villager: unk_0x8 33, unk_0x9 1, the villager
// at unk_0x1764E.villager (+0xB of the record), then a place on the field is searched
void Func5BCAE0(SvNpcDataUnk1764E* record, s32 villager); // 0x005BCAE0
struct NpcNmlRecord;
struct SvNpcDataUnk173F0;
struct SvPlayerUnk8D4C;
struct SvPlayerUnk8D5C;
struct SvPlayerUnk8D6C;
struct SvPlayerUnk8DFA;
struct SvPlayerUnk8E08;
class SvPlayer;
// (ARM; through the veneer 0x00307138) the bits 8, 9, 10 and 14 of the bit set at the start of the record are cleared, ...
void Func51E8B8(NpcNmlRecord* record); // 0x0051E8B8
// (ARM; through the veneer 0x0030713C) a test of the current player (flags.finishedFirstDay) and the date
bool Func51D728(); // 0x0051D728
// (ARM; through the veneers 0x00307140.., names after the address) the day changes of the records of the villagers and of
// the players (days: the days since the last day change)
void Func5BC7D4(SvNpcDataUnk173F0* data, s32 days); // 0x005BC7D4
void Func5BCCCC(SvNpcDataUnk1764E* data); // 0x005BCCCC
void Func5BDC5C(SvPlayerUnk8D4C* data, s32 days); // 0x005BDC5C
void Func5BE444(SvPlayerUnk8D6C* data); // 0x005BE444
void Func5BDE58(SvPlayerUnk8D5C* data, s32 days); // 0x005BDE58
void Func5BD81C(SvPlayerUnk8E08* data, s32 days, SvPlayer* player); // 0x005BD81C
// (ARM, in the Thumb area) the day change of the request unk_0x8DFA of the player of the index
void Func112E48(SvPlayerUnk8DFA* data, s32 days, s32 player); // 0x00112E48
// (Thumb, in another part) on the birthday of the player, once a year: the three villagers the current player gets
// along best with are marked (see Sv/dSvNpcMove.h)
void MarkTopVillagersOfYear(SvNpc* npcs); // 0x00110218 (Thumb)
// (Thumb, in another part) the candidates and the chosen ones of the villagers who stay at home (left: the number still to
// pick)
void Func110E38(SvNpc* npcs, BitSet32* candidates, BitSet32* chosen, s32* left); // 0x00110E38 (Thumb)
// (Thumb, in another part) called by UpdateVillagersAtHome without an event
void Func110A7C(SvNpc* npcs); // 0x00110A7C (Thumb)

// (the day change of the villagers; names are ours) 0x0095D238 (.data, zero); the Thumb day change from 0x0010DBA0
// to 0x0011AB0C and 0x0030CB10 use it
struct NpcDayState {
    /* 0x0 */ u8 unk_0x0; // cleared by UpdateVillagersAtHome
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ bool unk_0x2; // (read before Func30C97C, which clears it)
    /* 0x3 */ u8 unk_0x3;
    /* 0x4 */ u16 unk_0x4; // a bit for each villager (the mask of GetNpcDayStateMask, dSvDayChangeBThumb.cpp)
    /* 0x6 */ u8 pad_0x6[2];
    /* 0x8 */ u32 unk_0x8; // a bit for each villager (Func319650)
};
ASSERT_SIZE(NpcDayState, 0xC);
extern NpcDayState g_NpcDayState;
struct SvNpcDataUnk173F0;
// (ARM, template copies of a bit array of 10 bits in u8[2]; names after the address)
void Func814E7C(u8* bits, bool on); // 0x00814E7C (all bits)
void Func814E98(u8* bits, s32 index); // 0x00814E98 (set a bit)
void Func814EC0(u8* bits, s32 index); // 0x00814EC0 (clear a bit)
// (ARM) the index 0..2 of the villager in unk_0x56 of the record, 3 if it is not there
u32 Func757A98(const SvNpcDataUnk173F0* data, s32 villager); // 0x00757A98
void Func1ADB80(); // 0x001ADB80 (ARM)
void Func30916C(SvNpc* npcs); // 0x0030916C (Thumb, in another part)
struct SvTimeCapsuleList;
// (ARM) the villagers of the set without a time capsule are removed; some are left / the earliest time of the time
// capsules (true: none)
bool Func757640(SvTimeCapsuleList* capsules, BitSet32* villagers); // 0x00757640
bool Func757434(SvTimeCapsuleList* capsules, nn::fnd::DateTimeParameters* date); // 0x00757434
class AcNpc;
// (ModuleIndoor or another module, import thunk; a test of an NPC)
bool Func14FCC8(AcNpc* npc); // 0x0014FCC8 (import thunk)
struct SvPlayerUnk8EBE;
struct SvFgName;
// (ARM, in another part; no function start in symbols.json) per player and index 0..10 of the data unk_0x8EBE
void Func5BECC4(SvPlayerUnk8EBE* data, SvPlayer* player, u8 index, s32 days); // 0x005BECC4
// (ARM) the day change of the four letters of the player (SvNpcHomeHistory::playerLetters) to a villager with the band
// of unk_0xB9_1: the villager may answer (true: a reply was sent; see the definition)
bool AnswerPlayerLetters(SvNpcPlayerLetter* letters, s32 days, u8 band, SvNpc* npc, SvPlayer* player); // 0x005B9310
// (Thumb, in another part) with the mask of the villagers of Func10EA0C
void Func1119C0(SvNpc* npcs, SvPlayer* player, u32 villagers); // 0x001119C0 (Thumb)
// (ARM) the Public Works Project of SvTownData::nextPwpToBuild has the state 1 (byte +2 of garden data + 0x6E2A4)
bool Func767228(); // 0x00767228

// (data of the day change chain; src/Sv/dSvNpcDayTable.cpp) the six limits of the bands of unk_0xB9_1 (also read by
// Func1141BC, Func11B3EC and others) and the empty item that the chain copies as a word (0x7FFE)
extern const u8 g_Unknown88FC68[6];
extern const SvFgName g_Unknown88FC64;
// (ARM; the moved-in villagers, Func10F134 and more with days at least 1) / (ARM) / (ARM, the time capsules)
bool Func5B7F24(SvNpc* npcs, s32 days); // 0x005B7F24
void Func5B7CA4(SvNpc* npcs, s32 days); // 0x005B7CA4
void Func5BBD8C(SvTimeCapsuleList* capsules, s32 days); // 0x005BBD8C

// (src/Sv/dSvNpcDayTable.cpp) the letter papers of the four seasons for each personality (Func30DE0C)
extern const u32 s_LetterPaperSpringCounts[];
extern const u32 s_LetterPaperSummerCounts[];
extern const u32 s_LetterPaperAutumnCounts[];
extern const u32 s_LetterPaperWinterCounts[];
extern const u16* s_LetterPaperSpringTables[];
extern const u16* s_LetterPaperSummerTables[];
extern const u16* s_LetterPaperAutumnTables[];
extern const u16* s_LetterPaperWinterTables[];
// (src/Sv/dSvNpcDayTable.cpp) the kinds of PickVillagerGift for the presents of the letters NPC_LETTER_Q08 by the label
extern const u8 s_Q08PresentKinds[12];
