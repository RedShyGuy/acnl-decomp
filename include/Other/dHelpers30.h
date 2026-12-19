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



// ---- list B2 (0x305000..0x30AFFF) ----

struct SvMuseum;
// (0x00305B98..0x00305C84: SvMuseum::CountDonatedInsects/Fish/Fossils, Sv/dSvMuseum.h)

struct SvLeifShop;
struct SvReTailShop;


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
// the model name of the entry of a villager (terminated after five characters; the label of STR_NNpc_habit)
char* GetVillagerModelName(VillagerEntry* entry); // 0x00308200
// the index of the record of [begin, end) that a new player gets: the first free one; else, of the records that are not
// the ones of the players of the session and that the filter accepts (called with the town id of the town and the
// players of the save data), the one with the lowest unk_0x0_0, then the lowest unk_0x3_1, then the oldest time
// (equal ones: a random pick); -1 when the town is not set
s32 SelectNpcHomeHistory(bool (*filter)(SvNpcHomeHistory* entry, SvTownId* town, SvPlayerData* players), SvNpcHomeHistory* begin,
                         SvNpcHomeHistory* end); // 0x00308450 (Thumb)
// the buffer of nine characters of a record (unk_0x50)
char16 (&GetNpcHomeHistoryUnk50(SvNpcHomeHistory* entry))[9]; // 0x0030884C

struct SvNpc;

struct SvNpcDataUnk173A4;
struct SvNpcDataUnk1764E;
struct NpcNmlRecord;
struct BitSet32;
// the current player has finished the first day and Func309378 holds (false in a dream town)
bool Func30929C(); // 0x0030929C
// the hour of the current date is in the hours of the ordinances: 6..22 with the early bird ordinance, not 2..8 with
// the night owl ordinance, else 9..22
bool Func309378(); // 0x00309378
// (copy in the shared area, not written) the u16 of a player index at SvNpc::birthdayLetterYears
u16 Func757124(const SvNpc* npc, u32 player); // 0x00757124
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
struct SvPlayerUnk8D84;
