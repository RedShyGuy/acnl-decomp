#pragma once

// More daily functions of the villagers (game code, mostly Thumb at 0x00110218..0x00113904 and 0x00113F34..0x001141E8;
// all names are ours unless noted): the villagers moving in and out, the records of the players at the villagers, the
// villager data, the queries of the villager table entries.

#include "decomp.h"
#include "nn/fnd/fnd_DateTime.h"
#include "Sv/dSvNpc.h"
#include "sead/seadDelegate1.h"

struct BitSet32;
struct SvPlayerData;
struct SvPlayerUnk8DFA;
struct VillagerEntry;
class SvPlayer;
namespace script {
class Phrase;
} // namespace script
struct SvTownId;

// ---- the villager table entries (Thumb; NULL gives the default) ----

// the month of the birthday (VillagerEntry::birthMonth >> 4; 1 without an entry)
// (declared as s32 Func112FE8(const void* npc) in event/event_Extern.h)
// the day of the birthday (VillagerEntry::birthDay; 1 without an entry)
// (declared as s32 Func112788(const void* npc) in event/event_Extern.h)

// ---- the villagers (Thumb) ----

// once a year (the year in SvPlayer::unk_0x8F2A differs; between 6:00 and 23:59, with the player flag unk_0x12_1 and a
// house that is not the tent) the three villagers with the highest value unk_0xB9_1 in the record of the current player
// are marked: the NpcNml record flag 5 for the first (not a villager with a birthday today), 6 for the other two (with
// fewer than three villagers nothing is marked, without a record of one of them the flags are cleared again)
// (MarkTopVillagersOfYear, declared in Sv/dSvNpcDay.h; called on the birthday of the player)
// a random villager (not the ones of SvNpcData::unk_0x19767[1] / unk_0x19769, not moved out and not boxed, not
// Func30E3E0, no bit of Func30E90C(2, 0, 0, 1), no birthday in the week up to today + 7 days; preferably one whose
// unk_0x2508 is not 4 or 5; -1: none) is passed to Func10F3CC
void Func110448(SvNpc* npcs); // 0x00110448 (Thumb)
// the record (Func2FE4A0) of the villager SvNpcData::unk_0x1744C.unk_0x200 gets the topic 3; without an event (Func308E74) and
// with friends (FriendList::m_FriendNum), when the current player's unk_0x8E08 is not set and one player has the flag
// unk_0xC_6 and one unk_0xC_7: with 20 % a random villager of the set gets the state 20; without an event (also
// Func30BA74) and with unk_0x173F0.unk_0x46 not set: with 25 % the state 18 (AssignRandomVillagerState)
void Func110580(SvNpc* npcs, BitSet32* villagers); // 0x00110580 (Thumb)
// the birthday letters of the villagers (isClearSent: first the flag unk_0x7_3 of all records is cleared): for each player
// whose birthday is today (IsPlayerBirthday) and who got none this year (SvNpcData::unk_0x196F6), the (up to) two villagers
// with the highest value unk_0x3_1 in the record of the player (a band of Func1141BC up to 2; the record of the current
// player with unk_0x6_7, without unk_0x5_2 / unk_0x8_1 / unk_0x8_2, a band up to 3, from 6:00; not a villager with a
// birthday today, not boxed, not sick, without the NpcNml record bits 5/6) write "Mail_<personality>_Bday" (label 1..3)
// with a paper of Func30DE0C and the present PickVillagerGift(1); a sent letter sets unk_0x7_3 of the record and the year
void SendNpcBirthdayLetters(SvNpc* npcs, bool isClearSent); // 0x00110668 (Thumb)
// with 10 % (current player with finishedFirstDay and without unk_0x8F77.unk_0x1_0, no active event, not the events 36 and
// 35 (unless Func30FCCC >= 10)): of the villagers with a partner (unk_0x2515; not boxed or moved, not sick, not asleep, no
// bit of Func30E90C(0, 1, 0, 0), NpcNmlRecord::unk_0x44 0) a random villager and its partner both in the set get
// unk_0x250F 2 and 3 and the NpcNml record flags 4 and 3
// (declared in Sv/dSvNpcDay.h as Func110A7C)
// the day states of the villagers (not with the events 2 / 36): the topics are cleared, SvNpcData::unk_0x1744C.unk_0x200 becomes
// -1, the candidates of Func310334; with days the sickness is rolled and Func10E694 / Func10CBD0 get whether the town has a
// free unit (16..95 x 16..79: empty, not HasPart95E93E / IsAttribute02_03_04_A2_A5_F8); then Func110580, Func3104EC and
// the date is kept (Func31055C)
void UpdateNpcDailyStates(SvNpc* npcs, s32 days); // 0x00110CFC (Thumb)
// (Func110E38 is declared in Sv/dSvNpcDay.h; Func111064 in Bs/dBsNpcMgrExtern.h:371: an hour after the kept date the day
// states of the villagers without a topic are rolled again)
// a random villager (not moved, boxed or sick; outIndex, -1: none) gives an item (outItem; true: one): a slot of its
// furniture (Func310880; the slot becomes empty) when it has enough (6 for the personalities 3/4/6/7, else 8), sometimes
// a random item of the group 138 (5 %, then 30 %; not for 3/4/6/7), else a random item of the kind 5 it does not have
// (declared in Sv/dSvTownShopsDay.h as Func111114)
// (declared in Ac/dAcNpcNml_TalkRcptExtern.h:209 as Func110DD4) the records of the current player at the villagers (with a
// valid player) that have unk_0x4_7 get unk_0x0_7 instead
// the delegate that sets the words of a villager into a phrase (sead::Delegate1<svnpc::Animal, script::Phrase*> after the
// RTTI: svnpc::Animal is SvNpc; built by the static initializer 0x00784E40 with the method 0x00113704)
extern sead::Delegate1<SvNpc, script::Phrase*> g_NpcPhraseDelegate;

// the villager slot is cleared for a new villager: no partner (unk_0x2514), the letters and the four years of
// birthdayLetterYears (2011), the default catchphrase and no design shirt
void ResetNpcForMoveIn(SvNpc* npc); // 0x00112DB0 (Thumb)
// the five letters of the villager are cleared (the last one first) and the four years of birthdayLetterYears are 2011
void ClearNpcLetters(SvNpc* npc); // 0x0011309C (Thumb)
// the status bits 16..17 and the flags 7, 8, 23 and 25 of the 16 records of the villager are cleared
void ClearNpcRecordFlags(SvNpc* npc); // 0x001130E0 (Thumb)
// SvNpc::unk_0x8BE becomes the time of the date (NULL: the current date) plus days
void SetNpcUnk8BE(SvNpc* npc, s32 days, const nn::fnd::DateTimeParameters* date); // 0x00113118 (Thumb)
// the villager hums the town tune (its melody becomes the town tune, the status bit 8 is set)
void SetNpcMelodyToTownTune(SvNpc* npc); // 0x00113168 (Thumb)
// the item unk_0x8EA of the villager: from the 1st to the 24th of December (Func312888) a new random item of all categories
// that no other villager has, once a year (the year in unk_0x2490); otherwise it is empty
void UpdateNpcDecemberItem(SvNpc* npc); // 0x00113190 (Thumb)
// the four years of birthdayLetterYears are 2011, the flag 35 of the valid records is cleared and date2 becomes today
void ResetNpcYears(SvNpc* npc); // 0x0011328C (Thumb)
// the catchphrase becomes the common one (STR_Common 39)
void SetCommonCatchphrase(SvNpc* npc); // 0x001132F8 (Thumb)

// the flags of the 16 records of the villager that hold for a day are cleared (the flag 31 stays after one day on New
// Year's Day, the flag 21 stays on the birthday of the villager, the flag 16 in the week before it)
void ResetNpcRecordDailyFlags(SvNpc* npc, s32 days); // 0x00113348 (Thumb)
// in the multi player game the item of a furniture slot of the villager (index 0..15) is sent to all (NPC sub-packet 17)
void SendNpcItemPacket(SvNpc* npc, const SvFgName* item, s32 index); // 0x00113410 (Thumb)
// the letters 0..3 of the villager are cleared and the four years of birthdayLetterYears are 2011
void ClearNpcPlayerLetters(SvNpc* npc); // 0x00113448 (Thumb)
// the villager wears a design of a display of the Able Sisters that is for sale (not the one it wore last, unk_0x2514):
// the shirt becomes NAME_CUSTOM_SHIRT, with isCopyDesign the design is copied; the index of the display (-1: none)
s32 DressNpcInAbleDesign(SvNpc* npc, bool isCopyDesign); // 0x001135F4 (Thumb)
namespace script {
class Phrase;
} // namespace script
// the month and the day of the birthday of the villager are the number words 0 and 1 of the phrase (two digits in the
// regions of Europe and the Spanish and French Americas)
void SetNpcBirthdayWords(const SvNpc* npc, script::Phrase* phrase); // 0x00113704 (Thumb)
// the design of the villager is cleared; a villager wearing a design gets the red / blue gym tee by the gender
void ClearNpcDesign(SvNpc* npc); // 0x001137D4 (Thumb)
// the villager is copied
void CopyNpc(SvNpc* dst, const SvNpc* src); // 0x001138F4 (Thumb)
struct SvNpcDataUnk1764E;
// (ARM, in another part) the data is reset (unk_0x8 33, the time cleared, unk_0x9 0xFF, unk_0xA 9, then the current date)
void Func5BC8C8(SvNpcDataUnk1764E* data); // 0x005BC8C8
// (Thumb, src/Other/dHelpers31Thumb.cpp) the villager (when Func313844) is kept in one of the two places of list
// (SvNpcData::unk_0x1976C[0..1]): without Func71ABD4 always the first; else a free place (both free: one at random);
// both taken: the one with fewer home records, then a smaller sum of the flag fields 0, a smaller largest band
// (unk_0xB9_1), the longer time since a home record (unk_0xD6), an earlier date2, else at random. The copy gets the years
// 2011, flag unk_0x7_5 cleared in its records, date2 today, the town and the town tune; the second place also loses
// unk_0x2514, letter 4, the catchphrase and the design shirt, both lose the letters 0..3
void Func310C48(SvNpc* list, const SvNpc* npc); // 0x00310C48 (Thumb)
// (Thumb, src/Other/dHelpers31Thumb.cpp) the villager leaves the town: the players give up its kept letters (when
// npcs[index] is a valid villager), SendMoveOutLetters, the town history, ClearNpcStatusUnk2_0, four flags of its records,
// PushMovedOutVillager, ClearVillager, its house (structure index + 8), unk_0x19764 = 0 unless flag, its Re-Tail items
void Func3110F4(SvNpc* npcs, s32 index, SvNpc* npc, bool flag); // 0x003110F4 (Thumb)
// (Thumb; names are ours) the places of the kept villagers SvNpcData::unk_0x1976C as two rows of two (row 0: the two
// places of Func310C48): the place / the place is cleared (ClearVillager; nothing out of range); in
// src/Sv/dSvNpcGiftsThumb.cpp / src/Sv/dSvNpcMoveThumb.cpp
SvNpc* GetKeptVillager(SvNpc* list, s32 row, s32 index); // 0x0011B424 (Thumb)
void ClearKeptVillager(SvNpc* list, u32 row, u32 index); // 0x00114178 (Thumb)
// (Thumb, name is ours) a villager is kept in the place (row, index; nothing out of range) when Func3111FC or
// Func313844 of its id holds: the place gets a copy; the place (1, 1) then loses unk_0x2514 (0xFF), its letters (4, then
// 0..3), its years (2011), the catchphrase and the design shirt; the copy gets the
// default catchphrase when the region of the town of the villager is not the region of the system
void SetKeptVillager(SvNpc* list, const SvNpc* npc, u32 row, u32 index); // 0x001140A0 (Thumb)
// (Thumb, src/Sv/dSvNpcGiftsThumb.cpp; name is ours) another villager can come to the town: unk_0x196F4 is 0xFFFF and fewer
// than ten of the villagers, unk_0x1767A (with unk_0x172F4_4), the kept villager unk_0x1976C[2] (with Func3111FC) and
// unk_0x185F6 are set
bool HasRoomForVillager(SvNpc* npcs); // 0x00118BDC (Thumb)
// (ARM, in another part, 0x313xxx) the villager id has an entry and the low four bits of VillagerEntry::kinds are 0
bool Func313844(u16 villagerId); // 0x00313844
// (Thumb, src/Sv/dSvNpcDayThumb.cpp) called by Func3110F4 with the villagers and the leaving villager / its id: the
// players with a record at the villager get its letter NPC_LETTER_MOVE (npcs is not used) / the id goes to the front of
// SvNpcData::unk_0x1765A, the list of the villagers that left (newest first)
void SendMoveOutLetters(SvNpc* npcs, SvNpc* npc); // 0x0010EDD0 (Thumb)
void PushMovedOutVillager(SvNpc* npcs, u16 villagerId); // 0x0010D68C (Thumb)
// (ARM, in another part; H4 listed it as without callers) a present of a villager for a letter to the player by its
// personality (below 8) and a row 0..9 of the table 0x0088FCC0 (else SvFgName::s_Empty); paper is the letter paper
SvFgName Func166CE8(const SvPersonalId* player, u32 personality, u32 row, const SvFgName* paper); // 0x00166CE8
struct SvLeifShop;
// (ARM, in another part; called through the veneers 0x00309768 / 0x0030976C) tests of the shop of Leif (meaning
// unknown; both test 0x0056CBCC and 0x00711B1C first)
bool Func71D2D8(const SvLeifShop* shop); // 0x0071D2D8
bool Func71CFB0(const SvLeifShop* shop); // 0x0071CFB0
// (ARM, template copy, in another part) the 33 bits of a five-byte bit set are all set (on) or all cleared
// (the array is returned; defined in src/Sv/dSvBbsNotice.cpp next to SmallBitArrayInit<N>)
u8* Func81501C(u8* bits, bool on); // 0x0081501C
struct SvPlayerData;
// (ARM, in another part) the player whose request data (unk_0x8E08 / unk_0x8D84 of the index / unk_0x8D4C / unk_0x8D5C /
// unk_0x8D6C) is about the villager (NULL: none)
SvPlayer* Func27AC80(SvPlayerData* players, const SvNpcRef* npc); // 0x0027AC80
SvPlayer* Func27AFB8(SvPlayerData* players, const SvNpcRef* npc, u32 index); // 0x0027AFB8
SvPlayer* Func27AD3C(SvPlayerData* players, const SvNpcRef* npc); // 0x0027AD3C
SvPlayer* Func27AE14(SvPlayerData* players, const SvNpcRef* npc); // 0x0027AE14
SvPlayer* Func27AEEC(SvPlayerData* players, const SvNpcRef* npc); // 0x0027AEEC
// (ARM, in another part) the two villager references are the same
// (the villager id and the town)
bool Func318B64(const SvNpcRef* a, const SvNpcRef* b); // 0x00318B64
struct SvTimeCapsuleList;
// (ARM, in another part; through the veneer 0x00407ADC) a test of the time capsules of the villager with the player
bool Func757528(SvTimeCapsuleList* capsules, SvPlayer* player, SvNpc* npc); // 0x00757528
struct SvPlayerUnk8D6C;
// (ARM, in another part; through the veneer 0x00407D78) the request is valid and unk_0x9 is 0 (isAny: unk_0x9 is not 1,
// also for an invalid one)
bool Func75873C(const SvPlayerUnk8D6C* data, bool isAny); // 0x0075873C

// a bit for each villager of the town (Func1138BC sets the bit index of a villager)
extern u16 g_UnknownAD655C[10];

// the day change of the request unk_0x8DFA of a player (the third argument is not used): with days the request is cleared
// (a running one, unk_0x9 below 3, costs the villager unk_0xB two points with the player); on the same day it is cleared
// when its day is over (time::IsFlagBit3), and the state 1 becomes 6 (the villager unk_0xC loses a point)
// (declared in Sv/dSvNpcDay.h as Func112E48)

// villagers move in: the ids of the villagers that moved here from another town (SvGetMovePlayerPlsNpcInfo) are marked
// as used, then five times a random new villager (PickNewVillager, not used yet, with bit 2 of VillagerEntry::unk1F) of
// a personality with the fewest villagers (not 3 and 7) takes the first free slot (or one with unk_0x2508 6) of town;
// called by 0x0051D3F4 with the town id of the town data after ClearVillagers
void AddNewVillagers(SvNpc* npcs, const SvTownId* town); // 0x00111624 (Thumb)
// the villager of SvNpcData::unk_0x19767[0] (then -1) and the first one that is boxed and has not moved (or Func3111FC)
// are removed from the town (Func3110F4; with the move state 0 first kept in GetNpcData()->unk_0x1976C by Func310C48);
// the second one only when unk_0x19764 is 1 or more (a move state sets it to 1); true: one was removed
bool RemoveMovingOutVillager(SvNpc* npcs); // 0x001118A0 (Thumb)

// the bit of the villager id (below 399) in the bit set (50 bytes; NULL: false)
bool IsVillagerBitSet(u16 id, const u8* bits); // 0x00111F60 (Thumb)
// the index of the villager id in the villagers (a valid SvNpcRef; -1: none)
s32 FindVillagerIndexById(u16 id, const SvNpc* npcs, u32 num); // 0x00112204 (Thumb)

// ---- called functions of other parts (not written; names after the address) ----

// (Thumb, in another part) the points of a villager with a player change by value (the result: the points the player
// gets; the last argument is passed on)
s32 Func311D04(SvNpc* npc, s32 value, SvPersonalId* player, s32 c); // 0x00311D04 (Thumb)
// (Thumb, in another part) the filters of SelectNpcHomeHistory: a record of the town whose player is not one of the
// players (0x00106330) / a record of another town (0x00106204)
bool Func106330(SvNpcHomeHistory* entry, SvTownId* town, SvPlayerData* players); // 0x00106330 (Thumb)
bool Func106204(SvNpcHomeHistory* entry, SvTownId* town, SvPlayerData* players); // 0x00106204 (Thumb)
// (ARM, in another part; through the veneer 0x0030A1AC) the item of a slot (0..12) of the shop of the Able Sisters (from
// SvTownShops::ableSisters on): NAME 0x2083 when it is sold (the flags at +60), empty for another slot
SvFgName Func713EC0(const SvFgName* able, u32 index); // 0x00713EC0
// (ARM, in another part; through the veneer 0x0030A19C) SvNpc::unk_0x2490 becomes the year
void Func5B8CC0(SvNpc* npc, u16 year); // 0x005B8CC0
// (ARM, in src/Other/dHelpers31.cpp) a letter paper for a personality (0..7; otherwise the default 0x223F): with 70 % one of the
// papers of the personality, else one by the month
SvFgName Func30DE0C(u32 personality); // 0x0030DE0C
// (ARM, in another part; through the veneer 0x003089E4) SvNpcData::unk_0x196F6[player] becomes the year
void Func5B7F10(SvNpc* npcs, u32 player, u16 year); // 0x005B7F10
// (ARM, in another part; through the veneer 0x00308DFC) &g_UnknownA84378 (the kept date of the villager manager)
nn::fnd::DateTimeParameters* Func51E368(); // 0x0051E368
struct SvPlayerHouse;
// (Thumb, in another part) SvNpcData::unk_0x19765 becomes 0xFF and unk_0x19766 the index; for a valid villager
// (Func2FE4C0) Func30A86C is called and the bits 2 and 3 (and 5 by Func2FBE08) of the byte 0xBC of its 16 records are
// cleared
void Func10F3CC(SvNpc* npcs, s8 index); // 0x0010F3CC (Thumb)
// (ARM, in another part; through the veneer 0x0030861C) an empty function (`bx lr`, gives the house back)
SvPlayerHouse* Func7172B0(SvPlayerHouse* house); // 0x007172B0
// (ARM, in another part; through the veneer 0x00308620) exterior1.houseSize of the house (0: the tent)
u8 Func726180(const SvPlayerHouse* house); // 0x00726180
struct SvShopZakka;
struct SvAbleSistersShop;
// (ARM, inline copies in another part, through the veneers 0x00309758 / 0x00309760 / 0x00309764; not written) tests of
// the shops by the time (all test time::IsDateChanged first): of the Nooklings (with IsRenovationDay) and two of the
// shop of the Able Sisters (with the early bird ordinance)
bool Func7123A8(const SvShopZakka* shop); // 0x007123A8
bool Func713E34(const SvAbleSistersShop* shop); // 0x00713E34
bool Func713C34(const SvAbleSistersShop* shop); // 0x00713C34
// (Thumb, no reference in code.bin; name is ours) a test of the camper unk_0x1767A by the days unk_0x1976A and the hour:
// on the first day before 17:00, otherwise (not with unk_0x172F4_4 and days) from 9:00
bool Func112044(); // 0x00112044 (Thumb)
struct SvPlayerId;
// (ARM, in another part; through the veneers 0x0030A754 / direct) the CRC-32 (0x005628C8) of the 22 bytes of a player id /
// a town id (names are ours; not written: 0x005628C0 falls through a nop into the CRC-32)
u32 HashPlayerId(const SvPlayerId* player); // 0x005628C0
u32 HashTownId(const SvTownId* town); // 0x00313AE0
// (Thumb, no reference in code.bin; name is ours) the player (the hashes of its player id and town) is put into a list of
// 16 entries (SvNpcData::unk_0x19574 / unk_0x19634) with the date of today: nothing when it is there; else the
// first entry without a date, else the first entry of the own town whose player is none of the four players of the
// town, else the entry with the oldest date
void AddToNpcDataUnk19574List(SvNpcDataUnk19574* list, const SvPersonalId* player); // 0x001141F4 (Thumb)
// (Thumb, no reference in code.bin; name is ours) a record is copied (memcpy of its 242 bytes)
SvNpcHomeHistory* CopyNpcHomeHistory(SvNpcHomeHistory* dst, const SvNpcHomeHistory* src); // 0x00113FF0 (Thumb)
