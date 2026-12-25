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


namespace script {
class Phrase;
} // namespace script
// the villager is copied
void CopyNpc(SvNpc* dst, const SvNpc* src); // 0x001138F4 (Thumb)
struct SvNpcDataUnk1764E;
// (Thumb, src/Other/dHelpers31.cpp) the villager (when Func313844) is kept in one of the two places of list
// (SvNpcData::unk_0x1976C[0..1]): without Func71ABD4 always the first; else a free place (both free: one at random);
// both taken: the one with fewer home records, then a smaller sum of the flag fields 0, a smaller largest band
// (unk_0xB9_1), the longer time since a home record (unk_0xD6), an earlier date2, else at random. The copy gets the years
// 2011, flag unk_0x7_5 cleared in its records, date2 today, the town and the town tune; the second place also loses
// unk_0x2514, letter 4, the catchphrase and the design shirt, both lose the letters 0..3
void Func310C48(SvNpc* list, const SvNpc* npc); // 0x00310C48 (Thumb)
// (Thumb; names are ours) the places of the kept villagers SvNpcData::unk_0x1976C as two rows of two (row 0: the two
// places of Func310C48): the place / the place is cleared (ClearVillager; nothing out of range); in
// src/Sv/dSvNpcGifts.cpp / src/Sv/dSvNpcMoveThumb.cpp
SvNpc* GetKeptVillager(SvNpc* list, s32 row, s32 index); // 0x0011B424 (Thumb)
void ClearKeptVillager(SvNpc* list, u32 row, u32 index); // 0x00114178 (Thumb)
// (Thumb, name is ours) a villager is kept in the place (row, index; nothing out of range) when Func3111FC or
// Func313844 of its id holds: the place gets a copy; the place (1, 1) then loses unk_0x2514 (0xFF), its letters (4, then
// 0..3), its years (2011), the catchphrase and the design shirt; the copy gets the
// default catchphrase when the region of the town of the villager is not the region of the system
void SetKeptVillager(SvNpc* list, const SvNpc* npc, u32 row, u32 index); // 0x001140A0 (Thumb)
// (ARM, in another part, 0x313xxx) the villager id has an entry and the low four bits of VillagerEntry::kinds are 0
bool Func313844(u16 villagerId); // 0x00313844
// (ARM, template copy, in another part) the 33 bits of a five-byte bit set are all set (on) or all cleared
// (the array is returned; defined in src/Sv/dSvBbsNotice.cpp, the copy of the constructor SmallBitArray<N>(bool))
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
// (ARM, in src/Other/dHelpers31.cpp) a letter paper for a personality (0..7; otherwise the default 0x223F): with 70 % one of the
// papers of the personality, else one by the month
SvFgName Func30DE0C(u32 personality); // 0x0030DE0C
// (ARM, in another part; through the veneer 0x00308DFC) &g_UnknownA84378 (the kept date of the villager manager)
nn::fnd::DateTimeParameters* Func51E368(); // 0x0051E368
struct SvPlayerHouse;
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
// (game code, not decompiled yet; name is ours) the CRC-32 (polynomial 0xEDB88320, the table 0x00AE5E44 is built at the
// first call) of size bytes
u32 CalcCrc32(const void* data, u32 size); // 0x005628C8
// the CRC-32 of a personal id (a copy in the collection area; name is ours)
u32 HashPersonalId(const SvPersonalId* id); // 0x0070CA80
// (Thumb, no reference in code.bin; name is ours) the player (the hashes of its player id and town) is put into a list of
// 16 entries (SvNpcData::unk_0x19574 / unk_0x19634) with the date of today: nothing when it is there; else the
// first entry without a date, else the first entry of the own town whose player is none of the four players of the
// town, else the entry with the oldest date
void AddToNpcDataUnk19574List(SvNpcDataUnk19574* list, const SvPersonalId* player); // 0x001141F4 (Thumb)
// (Thumb, no reference in code.bin; name is ours) a record is copied (memcpy of its 242 bytes)
SvNpcHomeHistory* CopyNpcHomeHistory(SvNpcHomeHistory* dst, const SvNpcHomeHistory* src); // 0x00113FF0 (Thumb)
