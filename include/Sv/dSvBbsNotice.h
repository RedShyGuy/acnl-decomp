#pragma once

#include "decomp.h"
#include "nn/fnd/fnd_DateTime.h"
#include "Other/dHelpers30.h"
#include "script/dWordFix.h"
#include "sead/seadDelegate1.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvTown.h"
#include "stage/stage_Extern.h"

// The notices of the bulletin board that the day change posts (the town news of BBS_Pworks, the event notices of
// BBS_Event) and the daily stock of the campground and of the shops of Gracie and Kicks, which lie next to them in the
// Thumb code 0x106994..0x108C40. The class names EvBbsNotice and StrcBbsNotice are from the RTTI of their delegates
// (sead::Delegate1<EvBbsNotice, script::Phrase*>, sead::Delegate1<StrcBbsNotice, script::Phrase*>); all other names
// are ours.

namespace script {
class Phrase;
}
struct SvCampground;
struct SvFishingConvention;
struct SvInsectConvention;
struct SvMonthDay;
struct SvPwpProject;
struct SvTownDataUnk1AE50;

// the labels of the message file Script/Bbs/BBS_Pworks (the label numbers; names after the English texts)
enum BbsPworksLabel : u8 {
    BBS_PWORKS_NEW_MAYOR = 1,                   // the new mayor (word: the name of the mayor)
    BBS_PWORKS_FUNDRAISING = 2,                 // a project is being funded (word: the name of the structure)
    BBS_PWORKS_FUNDRAISING_MUSEUM_2F = 3,
    BBS_PWORKS_FUNDRAISING_RESET_CENTER = 4,
    BBS_PWORKS_FUNDRAISING_POLICE_STATION = 5,
    BBS_PWORKS_FUNDRAISING_CAFE = 6,
    BBS_PWORKS_FUNDRAISING_TOWN_HALL = 7,
    BBS_PWORKS_FUNDRAISING_STATION = 8,
    BBS_PWORKS_COMPLETED = 9,                   // a project is completed (word: the name of the structure)
    BBS_PWORKS_COMPLETED_MUSEUM_2F = 10,
    BBS_PWORKS_COMPLETED_RESET_CENTER = 11,
    BBS_PWORKS_COMPLETED_POLICE_STATION = 12,
    BBS_PWORKS_COMPLETED_CAFE = 13,
    BBS_PWORKS_COMPLETED_TOWN_HALL = 14,
    BBS_PWORKS_COMPLETED_STATION = 15,
    BBS_PWORKS_CLUB_LOL_OPENED = 16,
    BBS_PWORKS_EARLY_BIRD_ORDINANCE = 17,
    BBS_PWORKS_NIGHT_OWL_ORDINANCE = 18,
    BBS_PWORKS_BEAUTIFUL_ORDINANCE = 19,
    BBS_PWORKS_BELL_BOOM_ORDINANCE = 20,
};

// the labels of the message file Script/Bbs/BBS_Event that the code uses (the label numbers; names after the English
// texts; the tables of dSvBbsNotice.cpp hold the others as numbers)
enum BbsEventLabel : u8 {
    BBS_EVENT_SUMMER_FIREWORKS = 16,            // the fireworks show starts this Sunday
    BBS_EVENT_HALLOWEEN = 18,                   // October 31st is Halloween
    BBS_EVENT_HARVEST_FESTIVAL = 19,            // the Harvest Festival on Thursday, November <day>
    BBS_EVENT_METEOR_SHOWER = 45,               // today is the meteor shower
    BBS_EVENT_LEAP_DAY = 46,                    // today is February 29th
    BBS_EVENT_VILLAGER_BIRTHDAY = 49,           // 49..51: the birthday of a villager
    BBS_EVENT_MAYOR_BIRTHDAY = 52,              // 52..54: the birthday of the mayor
    BBS_EVENT_PLAYER_BIRTHDAY = 55,             // 55..57: the birthday of another player
};

// A notice of an event (BBS_Event): the date and the names that its words show (the defaults show nothing).
class EvBbsNotice
{
public:
    EvBbsNotice() : m_Year(2012), m_Month(13), m_Day(-1), m_Villager(10), m_Player(4) {}

    // the words of the message: the year (< 2051), the month (< 13), the day (0..31), the name of the villager (index
    // < 10) and of the player (index < 4)
    void SetWords(script::Phrase* phrase); // 0x00106D0C (Thumb)

    SvBulletinBoardMessage m_Message; // 0x000
    s32 m_Year;                       // 0x1AC
    s32 m_Month;                      // 0x1B0
    s32 m_Day;                        // 0x1B4
    u32 m_Villager;                   // 0x1B8 the index of a villager of the town (10: none)
    u32 m_Player;                     // 0x1BC the index of a player of the town (4: none)
};

// A notice of the town (BBS_Pworks): with the structure whose name a word shows.
class StrcBbsNotice
{
public:
    StrcBbsNotice() : m_Structure(STRUCTURE_EMPTY_SPACE) {}

    // the word 2CC of the message is the name of the structure (STR_Fobj_name, without kanji)
    void SetStructureWord(script::Phrase* phrase); // 0x0010A0E8 (Thumb)
    // the word 2B4 of the message is the name of the mayor
    void SetMayorWord(script::Phrase* phrase); // 0x0010A170 (Thumb)

    SvBulletinBoardMessage m_Message; // 0x000
    u32 m_Structure;                  // 0x1AC a StructureId (STRUCTURE_EMPTY_SPACE: none)
};

// a notice on a fixed day of the year (array 0x00AD6470)
struct BbsDateNotice {
    BbsDateNotice(u8 month, u8 day, u8 label, u8 region); // 0x0010A0C8 (Thumb)

    u8 month;  // 0x0
    u8 day;    // 0x1
    u8 label;  // 0x2 BBS_Event
    u8 region; // 0x3 RegionIndex (REGION_INDEX_OTHER: every region)
};
ASSERT_SIZE(BbsDateNotice, 0x4);

// a notice some days before an event (array 0x00AD64CC)
struct BbsEventNotice {
    BbsEventNotice(u8 eventId, s8 daysBefore, u8 label, u8 region); // 0x0010A0D8 (Thumb)

    u8 eventId;    // 0x0 event::EventId
    u8 region;     // 0x1 RegionIndex (REGION_INDEX_OTHER: every region)
    s8 daysBefore; // 0x2 the notice is posted this many days before the event
    u8 label;      // 0x3 BBS_Event
};
ASSERT_SIZE(BbsEventNotice, 0x4);

const s32 BBS_DATE_NOTICE_NUM = 23;
const s32 BBS_EVENT_NOTICE_NUM = 28;
extern BbsDateNotice g_BbsDateNotices[BBS_DATE_NOTICE_NUM];
extern BbsEventNotice g_BbsEventNotices[BBS_EVENT_NOTICE_NUM];

// the delegates of the words of the notice that is being written
extern sead::Delegate1<EvBbsNotice, script::Phrase*> g_EvBbsNoticeDelegate;
extern sead::Delegate1<StrcBbsNotice, script::Phrase*> g_StrcBbsNoticeDelegate;

// the methods of the delegates (.rodata 0x0088FC08..): the words of an event notice, the name of the mayor, the name
// of the structure, and none (for the two delegates)
extern void (EvBbsNotice::*const g_EvBbsNoticeSetWords)(script::Phrase*);
extern void (StrcBbsNotice::*const g_StrcBbsNoticeSetMayorWord)(script::Phrase*);
extern void (StrcBbsNotice::*const g_StrcBbsNoticeSetStructureWord)(script::Phrase*);
extern void (EvBbsNotice::*const g_EvBbsNoticeNone)(script::Phrase*);
extern void (StrcBbsNotice::*const g_StrcBbsNoticeNone)(script::Phrase*);

// (ARM) the object and the method of a delegate are set / cleared (the method becomes none)
DECOMP_NOINLINE void BindEvBbsNotice(sead::Delegate1<EvBbsNotice, script::Phrase*>* delegate, EvBbsNotice* object,
                                     void (EvBbsNotice::*method)(script::Phrase*)); // 0x003021CC
DECOMP_NOINLINE void UnbindEvBbsNotice(sead::Delegate1<EvBbsNotice, script::Phrase*>* delegate); // 0x003021E0
DECOMP_NOINLINE void BindStrcBbsNotice(sead::Delegate1<StrcBbsNotice, script::Phrase*>* delegate, StrcBbsNotice* object,
                                       void (StrcBbsNotice::*method)(script::Phrase*)); // 0x003022BC
DECOMP_NOINLINE void UnbindStrcBbsNotice(sead::Delegate1<StrcBbsNotice, script::Phrase*>* delegate); // 0x003022CC

// TODO(merge): the other members of SmallBitArray (Other/dHelpers30.h): the constructor, SetAll and Get (the ARM copies
// of each N, called through veneers from Thumb), and Set for N = 23 (SmallBitArray<N>::Set is only instantiated for
// 28 and 18 in dHelpers30.cpp)
// all bits are set or cleared (the constructor; returns the array)
template <s32 N>
SmallBitArray<N>* SmallBitArrayInit(SmallBitArray<N>* bits, bool isSet);
// all bits are set or cleared
template <s32 N>
void SmallBitArraySetAll(SmallBitArray<N>* bits, bool isSet);
// a bit is set or cleared (an index from N on does nothing)
template <s32 N>
void SmallBitArraySet(SmallBitArray<N>* bits, s32 index, bool isSet);
// the bit (false from N on)
template <s32 N>
bool SmallBitArrayGet(const SmallBitArray<N>* bits, s32 index);

// ---- the functions of the day change (Thumb) ----

// the campground on a new day: two new items of the shop, the camping cars (the first one after the villager of the
// day), three values picked with weights
void UpdateCampgroundDay(SvCampground* campground); // 0x00106994 (Thumb; declared in Sv/dSvTown.h)
// the event notices of the days since the last day change (at most the last 31 days up to today): the fixed days, the
// notices before events, holidays (Father's Day etc.), the birthdays of the players and villagers, and the meteor
// shower of today
void PostEventNotices(s32 days, const nn::fnd::DateTimeParameters* today); // 0x00107688 (declared in Sv/dSvDayChange.h)
// the notice of the new mayor (once: SvTownFlags::unk_0xB_0)
void PostNewMayorNotice(const nn::fnd::DateTimeParameters* today); // 0x00107ECC
// the town notices: the new mayor, the next ordinance, a project being funded and a completed project
void PostTownNotices(s32 days, const nn::fnd::DateTimeParameters* today); // 0x00107F80 (declared in Sv/dSvDayChange.h)
// the notice that Club LOL has opened (SvTownFlags::unk_0x3_3)
void PostClubLolOpenedNotice(s32 days, const nn::fnd::DateTimeParameters* today); // 0x00107FA8 (declared in Sv/dSvDayChange.h)
// the notice of a changed ordinance (SvTownFlags::nextOrdinance against the ordinance bits)
void PostOrdinanceNotice(s32 days, const nn::fnd::DateTimeParameters* today); // 0x00108014
// the notice of the public works project that is being funded / that is completed (SvTownData::nextPwpToBuild)
void PostPwpFundraisingNotice(s32 days, const nn::fnd::DateTimeParameters* today); // 0x001080E8
void PostPwpCompletedNotice(s32 days, const nn::fnd::DateTimeParameters* today); // 0x001081D4
// the daily stock of Gracie's shop (and its two mannequins; declared in Sv/dSvTown.h) / of Kicks' shop / the days for
// the shop of Kicks (counted down by the days; declared in Sv/dSvTown.h)
void UpdateGracieStock(SvGracieShop* gracie, u32 isForced); // 0x00108450
void UpdateKicksStock(SvKicksShop* kicks); // 0x00108ADC
void UpdateKicksUnlock(SvKicksShop* kicks, s32 days); // 0x00108B84

// ---- game code that the notices call (not decompiled yet; names after the addresses) ----

// the next Bug-Off from a date (defined in dSvInsectConvention.cpp; TODO(merge): declare it in Other/dHelpers30.h next to
// SvFishingConventionGetNextDay)
nn::fnd::DateTimeParameters SvInsectConventionGetNextDay(const nn::fnd::DateTimeParameters* from); // 0x002EB494

// (ARM) the 3-letter name of the villager of the day's weekday for the camping car (SvTownDataUnk1AE50::unk_0x17 of the
// weekday of date, table 0x0095CFA4 of 17 names "plc".."otg"); TODO(merge): a member of SvTownDataUnk1AE50
const char* Func75EB24(const SvTownDataUnk1AE50* data, nn::fnd::DateTimeParameters date); // 0x0075EB24
// (ARM) the name of an NPC id of the group 0x1000 (NULL outside of it; Npc/dNpcId.cpp)
const char* Func70CBE8(const u32* npcId); // 0x0070CBE8
// (ARM) the name of a player of the town / of a villager as a word
script::WordFix<9> Func300AF4(u8 player); // 0x00300AF4
script::WordFix<9> Func56E43C(const void* npc); // 0x0056E43C
// (ARM) the Fishing Tourney / the Bug-Off of the town is held on the date
bool Func7247D8(const SvFishingConvention* convention, const nn::fnd::DateTimeParameters* date); // 0x007247D8
bool Func723FC8(const SvInsectConvention* convention, const nn::fnd::DateTimeParameters* date); // 0x00723FC8
// (ARM) the month and the day are those of the date
bool Func768A44(const SvMonthDay* date, s32 month, s32 day); // 0x00768A44
// (ARM) the project has a cost (SvPwpProject +0x4 != 0); TODO(merge): a member of SvPwpProject next to IsPaid
bool Func70BFDC(const SvPwpProject* project); // 0x0070BFDC
// (ARM, inline copies of SvGracieShop; TODO(merge): members) a sale period (the 15th to the end of February, May,
// August and November) / its discount in percent (15th..20th 20, ..25th 30, then 50; 0 outside) / the item of a place
// (a sold item: the sold-out sign) / the place is sold (or >= 18)
bool Func711270(); // 0x00711270
u32 Func7111F8(); // 0x007111F8
SvFgName Func711584(const SvGracieShop* shop, u32 index); // 0x00711584
bool Func711604(const SvGracieShop* shop, u32 index); // 0x00711604
