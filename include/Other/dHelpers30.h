#pragma once

#include "decomp.h"
#include "nn/fnd/fnd_DateTime.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvFgName.h"

// Game helpers of the area 0x30.. (names are ours unless noted).
struct SvFgName;
struct SvFgNameSet;
struct SvPwpProject;
struct SvStrc;

// the region of the console (nn::cfg; the start code 0x11DA38 sets it; read by GetRegionIndex and GetRegion)
extern u8 g_ConsoleRegion;

// the time of date is in [begin, end) (when end is before begin, the range wraps: date >= begin or date < end)
bool IsDateInRange(nn::fnd::DateTimeParameters date, nn::fnd::DateTimeParameters begin,
                   nn::fnd::DateTimeParameters end); // 0x00301394

struct SvGracieShop;
// the places [start, start + num) of the items of Gracie's shop are filled with different items of a kind (6 also 7,
// 13 also 12 and 25; item::Kind) and a group (Func302A90): the items with GetClothesSex 1 (and with 2 half of them) go into
// the first half of the places, the others into the second half (at most 1000 tries; the places start empty)
void FillGracieShopItems(SvGracieShop* shop, s32 start, s32 num, u8 kind, u32 group); // 0x00302CAC (Thumb)

// A small array of bits on the stack of the daily update (0x107540..; template and names are ours): a bit is set or
// cleared; an index from N on does nothing. ARMCC made one out-of-line copy per N.
template <s32 N>
struct SmallBitArray {
    void Set(s32 index, bool isSet);

    u8 bits[(N + 7) / 8];
};

struct SvMonthDay;
// the month and the day of a date are copied (the local array of 0x104B54; Thumb callers)
void SetSvMonthDay(SvMonthDay* out, const nn::fnd::DateTimeParameters* date); // 0x00301B70

// the next Fishing Tourney from a date: the next Saturday on the day of the event (the twin of
// SvInsectConventionGetNextDay 0x002EB494; called from Thumb 0x107C7A)
nn::fnd::DateTimeParameters SvFishingConventionGetNextDay(const nn::fnd::DateTimeParameters* from); // 0x00302E18

// (game code, not decompiled yet; name after the address) a comparison of the time with another time (a, b: two values;
// the result -1/0/1 like Func303850)
s32 Func75A408(const SvTime* time, s64 other, s32 a, s32 b); // 0x0075A408

// only the items of the set whose value of the high four bits of byte 0x15 of the item parameters (values 0..6) is
// value stay (isWith4: also those of the value 4); false when none stays (then a random item of the set is kept)
bool KeepByte15High(SvFgNameSet* set, u32 value, bool isWith4); // 0x00304B2C
// the value of byte 0x13 of the item parameters (values 0..33, else 0) of an item with Func749394 (0 for others)
u32 GetByte13OfFunc749394Item(const SvFgName* item); // 0x00305414

// ---- list B2 (0x305000..0x30AFFF) ----

struct SvMuseum;
// (0x00305B98..0x00305C84: SvMuseum::CountDonatedInsects/Fish/Fossils, Sv/dSvMuseum.h)

struct SvLeifShop;
struct SvReTailShop;
// the number of the places of a category of the items of Leif's shop at its level (one of the tables 0x00890468..;
// this one is the table 0x00890477: one place from level 4 on)
u8 GetLeifItemNum890477(const SvLeifShop* shop); // 0x00306064

// the item of a slot (below 8) of Re-Tail is put up for sale by a villager (index below 10; the seller byte becomes
// index + 4) at a price
void SetReTailVillagerItem(SvReTailShop* shop, u32 slot, const SvFgName* item, u32 villager, u32 price); // 0x00305AEC

struct SvNpcRef;
struct SvNpcHomeHistory;
struct SvNpcDataUnk1767A;
struct SvTownId;
struct SvPlayer;
struct SvPlayerId;
struct SvPlayerData;
struct VillagerEntry;
namespace script {
template <u32 N>
class WordFix;
}
// a SvNpcDataUnk1767A is cleared: the villager (Func30836C), the 16 records (ClearNpcHomeHistory) and the player
void ClearNpcDataUnk1767A(SvNpcDataUnk1767A* data); // 0x0030816C (Thumb)
// the villager of a reference is set: both town ids, the villager id and the personality
void SetNpcRef(SvNpcRef* npc, const u16* villagerId, const u8* personality, const SvTownId* town); // 0x003081A8
// the model name of the entry of a villager (terminated after five characters; the label of STR_NNpc_habit)
char* GetVillagerModelName(VillagerEntry* entry); // 0x00308200
// a record of a player at a villager is cleared (the defaults of the constructor)
void ClearNpcHomeHistory(SvNpcHomeHistory* entry); // 0x00308394 (Thumb)
// the index of the record of [begin, end) that a new player gets: the first free one; else, of the records that are not
// the ones of the players of the session and that the filter accepts (called with the town id of the town and the
// players of the save data), the one with the lowest unk_0x0_0, then the lowest unk_0x3_1, then the oldest time
// (equal ones: a random pick); -1 when the town is not set
s32 SelectNpcHomeHistory(bool (*filter)(SvNpcHomeHistory* entry, SvTownId* town, SvPlayerData* players), SvNpcHomeHistory* begin,
                         SvNpcHomeHistory* end); // 0x00308450 (Thumb)
// a new record of a player at a villager (false without a valid personal id): cleared, updated (Func30869C) and the
// name of the player is written into unk_0x50
bool SetupNpcHomeHistory(SvNpcHomeHistory* entry, SvPlayer* player, bool isUpdate, const SvTownId* town,
                         const nn::fnd::DateTimeParameters* date); // 0x003085B8 (Thumb)
// the record of a player at a villager is updated: the personal id, unk_0x0_6 (the player is of the town), unk_0xF0,
// with isUpdate the time (with isCount the days since the last time: one day adds to unk_0x0_3, then Func113F34) and
// the town; town NULL: the town of the save data, date NULL: the current date
void Func30869C(SvNpcHomeHistory* entry, SvPlayer* player, bool isUpdate, bool isCount, const SvTownId* town,
                const nn::fnd::DateTimeParameters* date); // 0x0030869C (Thumb)
// (main's day change chain, not written) called by Func30869C with the record and the player
void Func113F34(SvNpcHomeHistory* entry, SvPlayer* player); // 0x00113F34 (Thumb)
// the name of a player as a word (MakePlayerName with the name and the gender bit)
script::WordFix<9> GetPlayerNameWord(const SvPlayerId* player); // 0x003087CC
// the buffer of nine characters of a record (unk_0x50)
char16 (&GetNpcHomeHistoryUnk50(SvNpcHomeHistory* entry))[9]; // 0x0030884C

struct SvNpc;

// the villager is cleared to the defaults of its constructor (also the villager of netgame::SaveBlock)
void ClearVillager(SvNpc* npc); // 0x00308CC8 (Thumb)
struct SvNpcDataUnk173A4;
struct SvNpcDataUnk1764E;
struct NpcNmlRecord;
struct BitSet32;
// (0x00308870: BitSet32::Clear, Sv/dSvInsectConventionExtern.h)
// (outside this list, not written) two functions of the day change with the villagers, the bit set of the villagers and -1
void Func30BF78(SvNpc* npcs, BitSet32* villagers, s32 value); // 0x0030BF78 (Thumb)
void Func30C174(SvNpc* npcs, BitSet32* villagers, s32 value); // 0x0030C174 (Thumb)
// with a birthday villager: the bits 8, 9 and 10 of the records of the villagers on the field are cleared, then
// Func30BF78/Func30C174 run with all ten villagers
void Func309100(SvNpc* npcs); // 0x00309100 (Thumb)
// the current player has finished the first day and Func309378 holds (false in a dream town)
bool Func30929C(); // 0x0030929C
// the hour of the current date is in the hours of the ordinances: 6..22 with the early bird ordinance, not 2..8 with
// the night owl ordinance, else 9..22
bool Func309378(); // 0x00309378
// the record is set (Func309DC8) and its unk_0x9 is not 3
bool Func3097A8(const SvNpcDataUnk1764E* data); // 0x003097A8
// the bit of unk_0x44 of a record of a villager on the field
bool IsNpcNmlRecordUnk44Bit(const NpcNmlRecord* record, u32 bit); // 0x00309A00
// the current player has a record at the villager (Func309D90) with flags.unk_0x5_1, and the value of Func757124 of the
// player is the one of GetNpcBirthdayYear(npc, 7, 0, NULL) (Other/dHelpers31.h)
bool Func309A14(SvNpc* npc); // 0x00309A14 (Thumb)
// (copy in the shared area, not written) the u16 of a player index at SvNpc::birthdayLetterYears
u16 Func757124(const SvNpc* npc, u32 player); // 0x00757124
// the villager is asleep at the date (date NULL: the current date): the sleeping hours by the personality (the
// tables 0x0088FE30.., with the early bird / night owl ordinance), not in a dream town, then the exceptions of Func3189EC
bool Func309B70(SvNpc* npc, const nn::fnd::DateTimeParameters* date); // 0x00309B70 (Thumb)
// an event (event::EventId) or a day of the date (see the definition)
bool Func309C6C(u8 id, const nn::fnd::DateTimeParameters* date); // 0x00309C6C
// the sleeping hours of a personality (hour << 8 | minute; name is ours)
struct SleepHours {
    u32 start;
    u32 end;
};
extern const SleepHours s_SleepHours[8];
extern const u32 s_SleepEndsEarlyBird[8];
extern const u32 s_SleepStartsNightOwl[8];

// an object of another file (0x00614xxx; names are ours)
struct Unknown94E948 {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
    /* 0x4 */ s32 unk_0x4;
};
extern Unknown94E948 g_Unknown94E948;
// unk_0x0 0, unk_0x4 -1
void ResetUnknown94E948(); // 0x0030A254
// (main's day change chain, not written) a villager may be in the state 22 (like Func112104..Func112004)
bool Func1122AC(); // 0x001122AC (Thumb)
// (not written; called through the veneer 0x00405A60) a function of the villager for the state 5
void Func756D88(SvNpc* npc); // 0x00756D88
// (not written) the villager manager 0x00A83B90 gets a random value of the table 0x00881644 of the personality (+2044)
void Func51DE78(u32 personality); // 0x0051DE78
// (main's day change chain, not written) the band 0..5 of a value by the limits of the table 0x0088FC68
u8 Func1141BC(u32 value); // 0x001141BC (Thumb)
// a random villager of the bit set gets the state (the topic unk_0x24 of its record; 20 and 5 call functions of the
// villager, 15 and 17 clear the villager of Func51D8A4) and is removed from the set; -1 without a record
s32 AssignRandomVillagerState(BitSet32* villagers, u32 state); // 0x0030A760 (Thumb)
// the bits 16 and 17 of the status of the villager are cleared (status.unk_0x2_0)
void ClearNpcStatusUnk2_0(SvNpc* npc); // 0x0030A86C
// (Thumb) the villager of the ten whose villager id is the id (Func302050 must hold); NULL if there is none
SvNpc* FindNpcByVillagerId(SvNpc* npcs, u32 villagerId); // 0x00308C88 (Thumb)
// the day change of the record of a villager: it is cleared (Func5BE0E4) without a kind, with state 3, the bit 0 of
// unk_0x24, when its day is not today or its villager has a birthday (or with the flag, when Func75863C of today with 15
// holds); otherwise the kinds 14/15 (state below 2) and 16/17 (state below 3) call Func30B944(data, 0), and state 1 too
void Func30AAE4(SvNpcDataUnk173A4* data, bool flag); // 0x0030AAE4
struct SvPlayerUnk8D84;
// the day change of the record of a player (days since the last update): a mail item of the inventory that is the item
// of the record is wrapped (appearance 3) and both minis get Func112FB0 (-7 and -1) - at once when going back in time,
// otherwise only after 18 hours (one day more with unk_0xA 4) from the time of the record; then Func5BEBCC
void Func30AC84(SvPlayerUnk8D84* data, SvPlayer* player, s32 days); // 0x0030AC84
