#pragma once

// The daily update of the villagers (game code, Thumb at 0x0010CBD0..0x00110174; all names are ours unless noted).

#include "decomp.h"
#include "Sv/dSvNpc.h"

struct BitSet32;
class SvPlayer;

// ---- the functions of the daily update (Thumb) ----






class AcNpcNml;
struct SvNpcDataUnk173A4;
// (SvNpc::Func10E59C 0x0010E59C: a random villager of the set gets the talk topic 6 for tomorrow)
// (a list of ten villager ids, 0xFFFF: none; Func10E35C, written by 0x00119318)
extern u16 g_Unknown95D250[10];


// the day data of the villagers are cleared (called by 0x005CB3B8)
// (Func10E7A8, declared in Sv/dSvProcExtern.h)
bool Func10E958(); // 0x0010E958 (Thumb)





struct SvPlayerUnk8D84;
struct SvNpcRef;
// (ARM, in another part) a test of unk_0x8 (a table 0x0089036C, the index 5) and unk_0x9 (3 or more) / one of mini1 and
// mini2 is the villager / (meaning unknown) the data with the player
bool Func758A18(const SvPlayerUnk8D84* data); // 0x00758A18
bool Func758790(const SvPlayerUnk8D84* data, const SvNpcRef* npc); // 0x00758790
struct SvNpcDataUnk1764E;
// (ARM, in another part; the first ignores the data: it removes the lost item (KIND_LOST_QUEST) from the town field, true:
// found)
bool Func5BC914(SvNpcDataUnk1764E* data); // 0x005BC914
struct SvNpcDataUnk173F0;
// (ARM, in another part) Func309DC8 of the state at +0x46 and the byte +0x4F below 4
bool Func757CA0(const SvNpcDataUnk173F0* data); // 0x00757CA0

// ---- called functions of other parts (not written; names after the address) ----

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
// (ARM) the day change of the four letters of the player (SvNpcHomeHistory::playerLetters) to a villager with the band
// of unk_0xB9_1: the villager may answer (true: a reply was sent; see the definition)
bool AnswerPlayerLetters(SvNpcPlayerLetter* letters, s32 days, u8 band, SvNpc* npc, SvPlayer* player); // 0x005B9310
// (ARM) the Public Works Project of SvTownData::nextPwpToBuild has the state 1 (byte +2 of garden data + 0x6E2A4)
bool Func767228(); // 0x00767228

// (data of the day change chain; src/Sv/dSvNpcDayTable.cpp) the six limits of the bands of unk_0xB9_1 (also read by
// Func1141BC, Func11B3EC and others) and the empty item that the chain copies as a word (0x7FFE)
extern const u8 g_Unknown88FC68[6];
extern const SvFgName g_Unknown88FC64;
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
