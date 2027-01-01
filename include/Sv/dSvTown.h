#pragma once

// Town data: map, shops, museum, bulletin board, island.
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvBgName.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMuseum.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvStrc.h"
#include "Sv/dSvTownFlags.h"
#include "script/dWordPtrSv.h"

namespace nn {
namespace fnd {
struct DateTimeParameters;
} // namespace fnd
} // namespace nn

// (ARM, in another part, not written; name is ours) the bits are set in a 16-bit value (used for usedFlag)
void SetBits16(u16* value, u32 bits); // 0x00318394

struct SvBulletinBoardMessage {
    // (game code of the bulletin board, not decompiled yet) cleared
    SvBulletinBoardMessage(); // 0x003011F4 (Thumb)
    // (empty, in a file of its own: the original calls it from the destructor of BsMenuBbsEditer and armlink put a nop
    // in the place of the call)
    ~SvBulletinBoardMessage();
    // (game code of the bulletin board, not decompiled yet; names are ours) the town name / the player name from a word
    // (NULL: cleared) / cleared, then used with a date / cleared / the bit 0x20 of usedFlag
    void Func1186E4(const script::IWord* town); // 0x001186E4 (Thumb)
    void Func118714(const script::IWord* name); // 0x00118714 (Thumb)
    void Func118750(const nn::fnd::DateTimeParameters* date); // 0x00118750 (Thumb)
    void Func118774(); // 0x00118774 (Thumb)
    void Func1187BC(); // 0x001187BC (Thumb)
    // (no reference in code.bin; name after the address) the bit 0x40 of usedFlag
    void Func118742(); // 0x00118742 (Thumb)
    // (name is ours) the message is posted by a player (the save number)
    void Func118788(u32 saveNo); // 0x00118788 (Thumb)
    // the text as a word of the save data
    script::WordPtrSv GetMessage(); // 0x001187AA (Thumb)
    // (names are ours) a test with the save number of a player (false: the bulletin board marks the message as new) / a
    // test of the message (true: the lines are centered)
    bool Func11B554(u32 saveNo) const; // 0x0011B554 (Thumb)
    bool Func11B582() const; // 0x0011B582 (Thumb)

    // a message of the bulletin board is written from a label with a callback for the words (true: written)
    bool Func3020CC(const char* file, s32 label, const nn::fnd::DateTimeParameters* date, const script::IWord* a, const script::IWord* b, sead::IDelegate1<script::Phrase*>* callback); // 0x003020CC (Thumb)

    /* 0x0000 */ char16 playerName[9]; // Only set when player writes the message
    /* 0x0012 */ char16 townName[9]; // Only set when player from other town writes the message
    /* 0x0024 */ char16 message[0xC1];
    /* 0x01A6 */ SvDate messageDate;
    /* 0x01AA */ u16 usedFlag; // if message is written
};
ASSERT_SIZE(SvBulletinBoardMessage, 0x1AC);

// When a snowmen is built, 0x7FF8 is placed as a town item
// the bits of SvSnowman::topSnowBallSize (the byte holds flags, see there; names are ours)
enum SvSnowmanFlag
{
    SNOWMAN_FLAG_BUILT = 1 << 0,       // the snowman stands (it has an item and an actor)
    SNOWMAN_FLAG_LETTER = 1 << 1,      // a letter was requested (BsSnowBallMgr::RequestSnowmanLetter)
    SNOWMAN_FLAG_UNKNOWN_2 = 1 << 2,
    SNOWMAN_FLAG_UNKNOWN_3 = 1 << 3,   // no snowballs at random places while set (set by Build)
};

// (The code does not fit the names of the research: Build writes the two sizes of the snowballs into +0x8 and +0x9,
// Func7719D0 compares them, and +0xA holds the flags SvSnowmanFlag; the names are kept until checked.)
struct SvSnowman {
    // (the constructor of the save data builds it; names are ours) no time, everything 0
    SvSnowman(); // 0x006F5E8C
    // (called by ModuleWinter) the snowman is built now (dayOfDeath = SvTimeSetNow) from the sizes of its two snowballs:
    // each one minus 0.5, clamped to 0..0.75 and scaled to 0..255 (+0x8 the first, +0x9 the second); the flags become
    // SNOWMAN_FLAG_BUILT and SNOWMAN_FLAG_UNKNOWN_3
    void Build(f32 size0, f32 size1); // 0x006F5DC8
    // (a copy in the shared code; meaning unknown) the two sizes decoded with s_SizeRange: true when the second one is
    // in (0.85, 1] and the first one divided by it in [0.7, 1]; BsInsectFieldMgr lets snowflakes appear in the snow
    // season while a snowman with bit 0 of topSnowBallSize has it set
    bool Func7719D0() const; // 0x007719D0
    // (a copy in the shared code, not decompiled yet; name is ours) the height of the cylinder of the snowman in the
    // movement test of bgcheck: from both sizes and a value of the date (0x0075A344)
    f32 GetCollisionHeight() const; // 0x00771A64

    // the smallest and the largest size of a snowball (the bytes 0..255 are mapped onto it; name is ours; also read by
    // the code 0x00771A64)
    static const f32 s_SizeRange[2];

    /* 0x0000 */ SvTime dayOfDeath; // ctor sets 0x7FFFFFFFFFFFFFFF (max positive U64)
    /* 0x0008 */ u8 bingoNumberOfTheDay; // Will be set when talking to the snowman
    /* 0x0009 */ u8 unk_0x9; // Seems to change when playing bingo?
    /* 0x000A */ u8 topSnowBallSize;
    /* 0x000B */ u8 bottomSnowBallSize;
};
ASSERT_SIZE(SvSnowman, 0xC);

// The weather of the town (names are ours; weather/weather_Api.h): the daily patterns (weather::Pattern) of today and
// tomorrow and the hour of the cumulus clouds of today, made once a day (the Thumb part of the weather module).
#pragma pack(push, 1)
struct SvTownWeather {
    // the time is cleared, then Update (a new town)
    void Init(); // 0x00118A7C
    // the time is cleared, no patterns (weather::PATTERN_NUM), no cumulus clouds
    void Clear(); // 0x00118A8C
    // the patterns of a new day: today becomes the saved tomorrow if the last update was yesterday, else a new pattern
    // (weather::ChoosePattern); tomorrow is chosen; the cumulus clouds only with a pattern up to 4 (weather::
    // CalcCumulusHour). Not twice a day (Func75A6C8) and not in the dream suite; true when made
    bool Update(); // 0x00118AAC

    /* 0x0000 */ SvTime lastUpdate; // the time of the last Update (time::SvTimeSetNow)
    /* 0x0008 */ s8 cumulusHour; // -1: none
    /* 0x0009 */ u8 todayPattern;
    /* 0x000A */ u8 tomorrowPattern;
};
#pragma pack(pop)
ASSERT_SIZE(SvTownWeather, 0xB);

// The part of the town data from 0x5C on: the map (built by its own constructor; the type and the member name are
// ours, the field names after the research).
// one byte per slot of an acre, 16*16 (the grass of the town; name is ours)
struct SvAcreGrass {
    SvAcreGrass(); // 0x001E0928 (empty in the original too)

    // (name is ours) the counter of a slot (x, z) goes up by one, at most 255 (the player walked on it)
    void IncrementSlot(s32 x, s32 z); // 0x001E0910
    // (name is ours) the counter of a slot (x, z 0..15)
    u8 GetSlot(u32 x, u32 z) const; // 0x007101C8

    /* 0x0000 */ u8 slots[16][16]; // [z][x]
};
ASSERT_SIZE(SvAcreGrass, 0x100);

struct SvTownMap {
    SvTownMap(); // 0x0061423C (game code, not decompiled yet)
    // (name is ours) the grass counters of today of an acre of the town (the first acre outside 5 x 4)
    SvAcreGrass* GetGrassToday(u32 x, u32 z);

    SvFgBlock* Func2FAECC(s32 x, s32 z); // 0x002FAECC

    /* 0x0000 */ u8 oceanSide; // [0-1]; 0: Left, 1: Right; Museum and Camping Ground and the starting position of the train driving by are all on the opposite side to this.; Ctor sets to 3
    /* 0x0001 */ u8 townGrassType; // [0-2]; 0: Triangle / Square (Winter) | 1: Circle / Star (Winter) | 2: Square / Circle (Winter); Ctor sets to 2
    /* 0x0002 */ u8 cliffType; // [0-2]; This is unused/scrapped. All 3 cliff texture in the ROM are the exact same.; Ctor sets to 2
    /* 0x0003 */ u8 pad_0x3;
    /* 0x0004 */ SvBgName townAcres[0x2A]; // 42 acres in total; 7 columns, 6 rows. Game reads Acre IDs as u16; ctor sets each to 265 (0x109)
    /* 0x0058 */ SvFgBlock townItems[4][5]; // Items only cover map acres (4 rows of 5)
    /* 0x5058 */ SvAcreGrass mapGrassToday[4][5]; // [z][x]; Grass deterioration only affects map acres
    /* 0x6458 */ u8 unk_0x6458[0x28]; // Town data ctor never initializes this, so likely not used.
    /* 0x6480 */ u8 mapGrass[0x3000];
    /* 0x9480 */ u8 unk_0x9480[0x1000]; // Town data actually includes it with MapGrass (0x8000 in total)
};
ASSERT_SIZE(SvTownMap, 0xA480);

// (types and member names ours) parts of the town data that are built by their own constructors
// The lost and found of the town (src/Sv/dSvLostAndFound.cpp; names are ours): 16 items, each with a byte.
struct SvLostAndFound {
    // all items empty
    SvLostAndFound(); // 0x001B2968
    // the items move to the front into the empty slots (with their bytes; the slots they leave become empty)
    void Compact(); // 0x001B2118
    // the item of the slot is removed (index outside 0..15: nothing), also on the current field at the unit (x, z)
    // (the object of the unit refreshed); isIgnoreMaster is not read (ApplyShopItemBought passes it like to the shops)
    void RemoveAt(s32 index, s32 x, s32 z, bool isIgnoreMaster); // 0x001B21B4
    // (a copy in the collection area; name is ours) the item of the slot that the police station shows (the empty item
    // for a slot whose value is set; no range test)
    const SvFgName* GetDisplayItem(u32 index) const; // 0x0070C294
    // (from 0x00243DCC) while fewer than three slots are used, a piece of furniture of the most common town group
    // (SvFgNameSet::PICK_RANK_0) is added (three are picked at once; the Yutaro lamp is skipped)
    void AddRandomFurniture(); // 0x001B222C
    // (no caller in code.bin) only with a police station: count times an item is added while fewer than five slots are
    // used (without the slots whose byte is set): by a random number below 100 furniture of the most common town group
    // (10), a shirt (10), a flower bag (10), a pitfall seed (7), a mail paper (5), an umbrella (5), a tricky pitfall
    // seed (3), nothing (50); the bytes are cleared first
    void AddRandomItems(s32 count); // 0x001B2354
    // the item into the first empty slot (after Compact) with the byte; false when all slots are used. A Yutaro lamp
    // is not added (true)
    bool Add(const SvFgName* item, u32 value); // 0x001B26D0
    // all items empty, all bytes 0
    void Clear(); // 0x001B2740
    // SvFgName::ClearCommon on all items
    void ClearCommonAll(); // 0x001B2778
    // (no caller in code.bin; ARMCC falls through into SetAt) SetAt with the byte of the slot (0 or 1)
    bool SetAtKeepValue(u32 index, const SvFgName& item); // 0x001B279C
    // the item into the slot (money without the flag 0 (SvFgName::ClearUnkFlag0), the common flags cleared) with the
    // byte. A lost item (item::KIND_LOST_QUEST) only clears the record of the lost item of the villagers (false). Not
    // taken (false): an index of 16 or more, items that are neither Func769190 nor Func769CE4, buried fossils, fish and
    // insects; mushroom furniture becomes Func6BA7E8
    bool SetAt(u32 index, const SvFgName& item, u8 value); // 0x001B27B0

    /* 0x0000 */ SvFgName lostAndFoundItems[0x10];
    // one byte per item: 1 for the items that Func6FC05C took from the field, 0 otherwise (meaning unknown)
    /* 0x0040 */ u8 values[0x10];
};
ASSERT_SIZE(SvLostAndFound, 0x50);

struct SvTownDataUnkEE28 {
    // (inline) Init; it is also called when the town data is cleared (game code, not decompiled yet; name is ours)
    SvTownDataUnkEE28() { Init(); }
    void Init(); // 0x001B20E8
    SvTownDataUnkEE28(const SvTownDataUnkEE28& other); // 0x001B20FC
    // (from ModuleIncSave; names are ours) a byte whose four ranks are not 0..3 once each becomes the default
    // DEFAULT_RANKS / each byte becomes one of the 24 orders of the ranks at random (s_RandomRanks)
    void Validate(); // 0x001B2038
    void InitRandom(); // 0x001B20B4
    // group 0 rank 0, group 1 rank 1, group 2 rank 2, group 3 rank 3
    static const u8 DEFAULT_RANKS = 0x1B;
    // the 24 orders of the four ranks (name is ours)
    static const u8 s_RandomRanks[24];
    // (game code, not decompiled yet; names are ours) the item::Group (item::GROUP_TOWN_0..3) of a rank (0 the most
    // common, 3 the rarest) for a kind (item::KIND_DUMMY_WALL / KIND_CARPET / KIND_DUMMY_FTR) and the share in
    // percent (55, 30, 13 or 2 by the rank, table 0x0088F7A4) of each group
    u32 GetGroupOfRank0(u8 kind) const; // 0x0070C060
    u32 GetGroupOfRank1(u8 kind) const; // 0x0070C138
    u32 GetGroupOfRank2(u8 kind) const; // 0x0070BFEC
    u32 GetGroupOfRank3(u8 kind) const; // 0x0070C0C4
    u32 GetShareOfGroup0(u8 kind) const; // 0x0070C1AC
    u32 GetShareOfGroup1(u8 kind) const; // 0x0070C1E4
    u32 GetShareOfGroup2(u8 kind) const; // 0x0070C220
    u32 GetShareOfGroup3(u8 kind) const; // 0x0070C25C

    // one byte per kind (walls, carpets, furniture; other kinds use the value 27): the ranks of the groups
    // item::GROUP_TOWN_0..3 in two bits each (bits 6-7 group 0, 4-5 group 1, 2-3 group 2, 0-1 group 3)
    // (name is ours; 0 walls, 1 carpets, 2 furniture)
    /* 0x0000 */ u8 ranks[3];
    /* 0x0003 */ u8 pad_0x3;
};
ASSERT_SIZE(SvTownDataUnkEE28, 0x4);

struct SvAbleDisplays {
    SvAbleDisplays(); // 0x001E0738
    // all displays get the template of the town flag (22) / are cleared
    void ResetToTemplate(); // 0x001E06A0
    void Clear(); // 0x001E06D0
    // the display of index (the first one for 8 or more; name is ours)
    // 0x0071006C (copy)
    SvMyDesign* GetDesign(u32 index) // 0x00304CE0
    {
        if (index < 8) {
            return &ableDisplayPattern[index];
        }
        return ableDisplayPattern;
    }

    /* 0x0000 */ SvMyDesign ableDisplayPattern[8];
};
ASSERT_SIZE(SvAbleDisplays, 0x4380);

#pragma pack(push, 1)
struct SvTownDataUnk1AE50 {
    SvTownDataUnk1AE50(); // 0x00614130

    /* 0x0000 */ SvTime unk_0x0;
    /* 0x0008 */ u8 unk_0x8[7];
    /* 0x000F */ SvTime unk_0xF;
    /* 0x0017 */ u8 unk_0x17[7];
};
#pragma pack(pop)
ASSERT_SIZE(SvTownDataUnk1AE50, 0x1E);

struct SvBulletinBoard {
    static const s32 MESSAGE_NUM = 15;

    SvBulletinBoard(); // 0x00108430 (Thumb)
    // (game code of the bulletin board, not decompiled yet; name is ours) a message is posted
    void Func302120(const SvBulletinBoardMessage* message); // 0x00302120 (Thumb)
    // (names are ours) the message of an index (NULL for an index from MESSAGE_NUM)
    SvBulletinBoardMessage* GetMessage(s32 index); // 0x0010841C (Thumb)
    // the message of an index is removed, the ones behind it move up (BsMenuBulletinBoard)
    void RemoveMessage(s32 index); // 0x00107630 (Thumb)
    // the last g_BulletinBoardPostCount messages (posted during the day change) are sorted into the others by their date
    void SortPostedMessages(); // 0x00107540 (Thumb)

    /* 0x0000 */ SvBulletinBoardMessage bBoardMessages[MESSAGE_NUM];
};
ASSERT_SIZE(SvBulletinBoard, 0x1914);

// The Fishing Tourney of the town (the counterpart of SvInsectConvention; the binary has the namespace svfscnve for its
// classes, the class name is ours): the fish of the tourney, the three best places with a player or a villager each,
// the size points and the fish.
#pragma pack(push, 1)
struct SvFishingConvention {
    // (functions in the shared area 0x2FF000-0x305000; names are ours, see the SvInsectConvention counterparts) the
    // daily update / a place is removed / a villager / a player enters / a villager catches a fish at random (two ways)
    // / the time passes / cleared / the tourney starts / a villager may take part / the prizes / the result notice
    void UpdateDaily(); // 0x002FFF68
    void RemovePlace(u32 place); // 0x00300658
    bool EnterVillager(const SvNpcRef* npc, const SvFgName* fish, u16 points); // 0x0030096C
    // the villager / the player of a place (place 0 for a place from 3)
    SvNpcRef* GetPlaceVillager(s32 place); // 0x00300C98
    SvPersonalId* GetPlacePlayer(s32 place); // 0x00300E70
    void EnterPlayer(const SvPersonalId* player, const SvFgName* fish, u16 points); // 0x00300CAC
    bool VillagerCatch(const SvNpcRef* npc); // 0x00300E90
    void VillagerCatchAtTime(const SvNpcRef* npc, const nn::fnd::DateTimeParameters* date, bool isLimited); // 0x00301BDC
    void AdvanceTime(bool a, bool b, bool c); // 0x003022F8
    void Clear(bool isReset); // 0x00303000
    void Start(); // 0x0030329C
    bool CanVillagerTakePart(s32 index, bool a, bool b, bool c); // 0x003039D0
    void GivePrizes(s32 value); // 0x00303C6C
    void PostResultNotice(); // 0x0030454C
    // the time passes by one step, the prizes are given and, when on and bit 7 is clear, the result notice is
    // posted (the twin of SvInsectConvention::UpdateResults)
    void UpdateResults(u32 value); // 0x00300848

    /* 0x0000 */ u8 flags; // bit 0: on; bit 3: a villager entered; bits 4-6: a random value 1..2 of the start
    /* 0x0001 */ u8 unk_0x1;
    /* 0x0002 */ SvFgName targetFish;   // the fish of the tourney (empty: any fish)
    /* 0x0006 */ SvTime progressTime;
    /* 0x000E */ SvTime startTime;     // the start
    /* 0x0016 */ SvTime endTime;    // the end
    /* 0x001E */ SvPersonalId placePlayers[3]; // the players of the places (or none)
    /* 0x00A8 */ SvNpcRef placeVillagers[3];     // the villagers of the places (or none)
    /* 0x0138 */ u16 placePoints[3];         // the points of the places
    /* 0x013E */ SvFgName placeFish[3];    // the fish of the places
};
#pragma pack(pop)
ASSERT_SIZE(SvFishingConvention, 0x14A);

#pragma pack(push, 1)
struct SvTownDataUnk1C7A8 {
    // (inline in the constructor of the save data)
    SvTownDataUnk1C7A8()
    {
        fishingConvention.Clear(true);
        fishingConvention.flags = 0;
    }

    void Func32CE3C(); // 0x0032CE3C
    // the designs of the fireworks show (copies in the collection area; names are ours): the entries with a player
    // (below 4), the player and the design of an entry, an entry of another player than the own one, an entry is used
    s32 GetDesignNum() const; // 0x00725C1C
    s32 GetDesignPlayer(s32 index) const; // 0x00725C48
    s32 GetDesign(s32 index) const; // 0x00725C54
    bool HasOtherPlayerDesign() const; // 0x00725C60
    bool IsDesignUsed(s32 index) const; // 0x00725CB4

    /* 0x0000 */ SvTime unk_0x0;
    // the designs of the fireworks show (BsFireworkMgr, Func725C1C..Func725CB4; names are ours): for ten entries the
    // player (read signed; below 4 the entry is used, Func32CE3C sets all to -1) and the design of the player (0)
    /* 0x0008 */ s8 designPlayers[10];
    /* 0x0012 */ s8 designs[10];
    /* 0x001C */ SvFishingConvention fishingConvention;
};
#pragma pack(pop)
ASSERT_SIZE(SvTownDataUnk1C7A8, 0x166);

// The Bug-Off of the town (the class name is from the original file dSvInsectConvention.cpp; all other names are ours):
// the three best places are a player or a villager each, with the points and the insect.
#pragma pack(push, 1)
struct SvInsectConvention {
    // (inline in the constructor of the save data)
    SvInsectConvention()
    {
        Clear(true);
        flags = 0;
    }

    // (game code of dSvInsectConvention.cpp; names are ours) a place is removed (the places below move up) / the
    // update with a value / a villager enters with points and an insect (false: not entered) / a player enters /
    // a villager catches an insect at random (two ways)
    // the daily update (before: from the start of the day of the Bug-Off on a reset of the Bug-Off of the last day)
    void UpdateDaily(); // 0x002EA430
    void RemovePlace(u32 place); // 0x002EA5B0
    void UpdateResults(u32 value); // 0x002EA68C
    bool EnterVillager(const SvNpcRef* npc, const SvFgName* item, u16 points); // 0x002EA6D8
    void EnterPlayer(const SvPersonalId* player, const SvFgName* item, u16 points); // 0x002EA888
    bool VillagerCatch(const SvNpcRef* npc); // 0x002EAA1C
    void VillagerCatchAtTime(const SvNpcRef* npc, const nn::fnd::DateTimeParameters* date, bool isLimited); // 0x002EACF4
    // the villager / the insect / the player of a place (place 0 for a place from 3)
    SvNpcRef* GetPlaceVillager(s32 place); // 0x002EA860
    SvFgName* GetPlaceInsect(s32 place); // 0x002EA874
    SvPersonalId* GetPlacePlayer(s32 place); // 0x002EA9FC
    // the time passes: in steps of 3 minutes from progressTime to now (until the end endTime) villagers that may take part
    // catch insects (a: also before the first 30 minutes, b: the villager check of the first step, c: the points are
    // limited) / cleared (with the prize flags of the players) / the Bug-Off starts (on its day: start and end times,
    // a villager takes the places until all three are set) / a villager may take part (not for index >= 10; a: it must
    // have the state 1, b: unused, c: it must be an NPC of the stage that the KameyamaForeachFunction marks) / the
    // prizes: the players of the places get the prize flag, then (value > 0) the letters "Mail_SP_Kameyama" with the
    // prizes / the result notice on the bulletin board after the end
    void AdvanceTime(bool a, bool b, bool c); // 0x002EB0CC
    void Clear(bool isReset); // 0x002EB558
    void Start(); // 0x002EB680
    bool CanVillagerTakePart(s32 index, bool a, bool b, bool c); // 0x002EB97C
    void GivePrizes(s32 value); // 0x002EBB9C
    void PostResultNotice(); // 0x002EBDFC

    /* 0x0000 */ u8 flags; // bit 0: on; bit 3: a villager entered (VillagerCatchAtTime)
    /* 0x0001 */ SvTime progressTime;
    /* 0x0009 */ SvTime startTime;
    /* 0x0011 */ SvTime endTime;
    /* 0x0019 */ u8 unk_0x19;
    /* 0x001A */ SvPersonalId placePlayers[3]; // the players of the places (or none)
    /* 0x00A4 */ SvNpcRef placeVillagers[3];     // the villagers of the places (or none)
    /* 0x0134 */ u16 placePoints[3];         // the points of the places
    /* 0x013A */ SvFgName placeInsects[3];    // the insects of the places
};
#pragma pack(pop)
ASSERT_SIZE(SvInsectConvention, 0x146);

struct SvTownDataUnk1CA92 {
    // the number of the buildings of the island
    static const u32 ISLAND_BUILDING_NUM = 2;

    SvTownDataUnk1CA92(); // 0x002EC2B0
    // (name is ours) a building of the island (index 0 for 2 or more)
    SvStrc* GetBuilding(u32 index); // 0x0072419C
    // (name is ours) the item block (x, z) of the 2 x 2, NULL outside
    SvFgBlock* GetItemBlock(s32 x, s32 z); // 0x002FF210

    /* 0x0000 */ u8 islandGrassType; // [0-2]; 0: Triangle | 1: Circle | 2: Square;
    /* 0x0001 */ u8 pad_0x1;
    /* 0x0002 */ SvBgName islandAcres[0x10]; // 16 acres in total; 4 columns, 4 rows. Game reads Acre IDs as u16;
    /* 0x0022 */ SvFgBlock islandItems[4]; // Items only cover map acres (2*2)
    /* 0x1022 */ SvStrc islandBuildings[ISLAND_BUILDING_NUM]; // Island Hut and Lloid
};
ASSERT_SIZE(SvTownDataUnk1CA92, 0x102A);

// The history of the town (shown by the credits BsMenuWhatTreeIsThisTree under "The History of <town>"; the texts of
// the kinds are SYS_Tree 9..25): sorted by date, the newest entries last, at most HISTORY_NUM. All names are ours.
struct SvTownHistory {
    // what happened (the text of the credits, SYS_Tree)
    enum Kind
    {
        KIND_NONE = -1,
        KIND_PLAYER_MOVED_IN = 0,     // index: the save number of the player
        KIND_VILLAGER_MOVED_IN = 1,   // index: the villager (SvNpcData::npcs)
        KIND_POLICE_STATION = 2,
        KIND_ROOST = 3,
        KIND_RESET_CENTER = 4,
        KIND_FORTUNE_TELLER = 5,
        KIND_DREAM_SUITE = 6,
        KIND_CLUB_LOL = 7,
        KIND_MUSEUM_2F = 8,
        KIND_TT_MART = 9,             // 9..12: the renewals of the shop of the Nooklings (SvShopZakka)
        KIND_SUPER_TT = 10,
        KIND_TIY = 11,
        KIND_TT_EMPORIUM = 12,
        KIND_GARDEN_SHOP = 13,
        KIND_KICKS = 14,
        KIND_SHAMPOODLE = 15,
        // 16..21: other completed public works projects ("The <project> was completed")
        KIND_CAMPSITE = 16,
        KIND_ILLUMINATED_TREE = 17,
        KIND_WINDMILL = 18,
        KIND_LIGHTHOUSE = 19,
        KIND_TOWER = 20,
        KIND_FLOWER_CLOCK = 21,
        KIND_NUM = 22,
    };

    struct Entry {
        // (inline, a copy for the array: 0x001B6BA4) only the date is cleared
        Entry() {}

        /* 0x0000 */ SvDate date;
        /* 0x0004 */ s8 kind;   // Kind
        /* 0x0005 */ s8 index;  // the player or the villager of the kind
    };

    // the history kind of a structure (a public works project or a shop) and back (table 0x0089098C)
    struct StructureKind {
        u8 structure; // StructureId
        s8 kind;      // Kind
    };
    static const s32 STRUCTURE_KIND_NUM = 18;

    static const u32 HISTORY_NUM = 35;

    SvTownHistory(); // 0x001B6BD4
    // an entry is inserted after all entries of the same or an earlier date (date NULL: today; for the players the
    // calendar day, for the rest the game day, which begins at 6:00); nothing when the history is full
    void Add(s8 kind, s8 index, const SvDate* date); // 0x001B6834
    // a kind without a player, a villager or one of KIND_FORTUNE_TELLER/KIND_DREAM_SUITE/KIND_MUSEUM_2F (the renewals
    // of the Nooklings' shop)
    void AddKind(u32 kind, const SvDate* date); // 0x001B6680
    // (name is ours) AddKind with today's date (a copy of it outside the file)
    void AddKindToday(u32 kind); // 0x00303720
    void AddPlayer(u32 saveNo); // 0x001B6BB8
    void AddVillager(u32 index); // 0x001B6818
    // the kind of a structure (s_StructureKinds; none: not added) with today's date
    void AddStructure(u32 structure); // 0x001B67AC
    // the entry of a player / a villager / the (first) entry of the kind of a structure is removed
    // (the numbers are signed: the original compares with bge)
    void RemovePlayer(s32 saveNo); // 0x001B66B8
    void RemoveVillager(s32 index); // 0x001B6970
    void RemoveStructure(u32 structure); // 0x001B6A64
    // (copies in the area 0x0070Cxxx) the entry of the index (NULL behind the last) / the structure of a kind
    // (StructureId; STRUCTURE_EMPTY_SPACE: none)
    const Entry* GetEntry(s32 index) const; // 0x0070CDF8
    u8 GetStructureOfKind(s8 kind) const; // 0x0070CDA8

    static const StructureKind s_StructureKinds[STRUCTURE_KIND_NUM]; // 0x0089098C

    /* 0x0000 */ Entry entries[HISTORY_NUM];
    /* 0x00D2 */ u8 count;
    /* 0x00D3 */ u8 pad_0xD3;
};
ASSERT_SIZE(SvTownHistory, 0xD4);

struct SvTownDataUnk1E448 {
    SvTownDataUnk1E448(); // 0x0024AB04

    /* 0x0000 */ u8 unk_0x0[0x14];
    /* 0x0014 */ u32 unk_0x14[6]; // (cleared with the town data)
    /* 0x002C */ u8 unk_0x2C[0x68];
};
ASSERT_SIZE(SvTownDataUnk1E448, 0x94);

// The shop of the Nooklings (the class name is from the original file dSvShopZakka.cpp; "zakka" = general goods). All
// names but the research names are ours.
struct SvShopZakka {
    // (game code of dSvShopZakka.cpp; names are ours) the bells spent go up (at most to the value of the level) / an
    // item is bought: it becomes a sold-out sign on the field / the shop is renewed to a level (times, values, notices)
    // / one day passes (the values go down, a renewal is started) / the daily update with a flag / the notices are
    // posted on the bulletin board
    void AddBellsSpent(u32 value); // 0x001E5238
    // (a copy in the collection area; name is ours) the item shown at the sales place index (index >= 24: the empty item):
    // the Nooklings' sold-out sign (for walls with Func303BD4) when it is sold
    SvFgName GetDisplayItem(u32 index) const; // 0x0071240C
    void BuyItem(u32 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster); // 0x001E5280
    void Upgrade(u8 level); // 0x001E545C
    void UpdateUpgrade(s32 days); // 0x001E57AC
    void UpdateDay(s32 days); // 0x001E5A28
    void PostNotices(); // 0x001E5BBC
    // (Thumb part) the shop is cleared / it gets new items (with the notice of a featured item) / a seasonal rug in the
    // place 6 or wallpaper in the place 4: harvest (Harvest Festival), Jingle (Toy Day), spooky (Halloween)
    void Clear(); // 0x00109610 (Thumb)
    void Restock(); // 0x00108C40 (Thumb)
    void SetHarvestItems(); // 0x001094FC (Thumb)
    void SetJingleItems(); // 0x00109558 (Thumb)
    void SetSpookyItems(); // 0x001095B4 (Thumb)

    // (copies of the inline functions of the shop in the shared area; names are ours)
    // the night owl ordinance (a bit of the town flags; the shop is not read)
    bool IsNightOwlOrdinance() const; // 0x00759E24
    // the early bird ordinance (a bit of the town flags; the shop is not read)
    bool IsEarlyBirdOrdinance() const; // 0x00759E00
    // the hour of the time service (the half price sale, timeServiceTime; 0: none)
    u32 GetTimeServiceHour() const; // 0x0071224C
    // the days from renovationDate to today are 1 / -1 / 0 (false without a time)
    bool IsDayAfterRenovation() const; // 0x00711C14
    bool IsDayBeforeRenovation() const; // 0x00711C7C
    bool IsRenovationDay() const; // 0x00711D04
    // the time service (the half price sale) is on (timeServiceTime is valid and Func75A6C8 holds)
    bool IsTimeService() const; // 0x00711DE0
    // (copies in the shared area; names are ours) the shop is open at the current hour (by the level and the early bird /
    // night owl ordinance) / and the date of the game is the current date (time::IsDateChanged) / the half price sale runs
    // now: not on the renovation day, the shop is open, the own player finished the first day and the time service hour
    // has come (IsTimeService, Func316C28 of timeServiceTime is 1)
    bool IsOpenHour() const; // 0x007118A0
    bool IsOpen() const; // 0x00711BEC
    bool IsTimeServiceNow() const; // 0x00711E18
    // the first item that is not bought and has the value 9 of Func769264 (empty: none)
    SvFgName Func71228C() const; // 0x0071228C
    // the number of items of a group of places at the level (the row of s_NumItems; 0 from the level 5) / of the group of
    // the place 8 (always 1)
    template <u32 ROW>
    u8 GetNumItems() const
    {
        if (nooklingState >= 5) {
            return 0;
        }
        return s_NumItems[ROW][nooklingState];
    }
    u8 GetNumItems8() const; // 0x00712284

    // the numbers of items per group of places and level (rows: the places 0, 2, 4, 6, 9, 11, 12, 13, 15, 17, 19, 21, 23
    // and the featured item)
    static const u8 s_NumItems[14][5];

    // the date of the renovation: set to tomorrow when the conditions of the next level are met, the level goes up on the
    // day after it (the shop is closed on that day); none: 0x7FFFFFFFFFFFFFFF (the constructor 0x005CEA18)
    /* 0x0000 */ SvTime renovationDate;
    // the time service (the game's name, RTTI NoticeTimeService): the half price sale of the day, "all items in the store
    // will be half price" (BBS_Kodanuki); with a chance of 1 in 10 per day from a random hour (10..13), not on the days
    // before, of and after the renovation; none: 0x7FFFFFFFFFFFFFFF (the constructor 0x005CEA18)
    /* 0x0008 */ SvTime timeServiceTime;
    /* 0x0010 */ s32 unk_0x10; // a value per level (0x00890774), goes down (UpdateUpgrade)
    /* 0x0014 */ u8 nooklingState; // level of nookling shop
    /* 0x0015 */ u8 nooklingStateUnknown;
    /* 0x0016 */ u8 unk_0x16[2];
    /* 0x0018 */ SvEncValue nooklingBellsSpent;
    /* 0x0020 */ SvFgName nooklingsItems[0x18];
    /* 0x0080 */ u8 unk_0x80[0x18]; // per item: set to 1 when the item is bought (BuyItem)
    /* 0x0098 */ s32 unk_0x98; // 15 on a renewal to level 0, one less per bought item
};
ASSERT_SIZE(SvShopZakka, 0x9C);

// Club LOL in the shops of the town (names are ours): its state, the petition for it that Shrunk (AcNpcSpPreSisyo)
// hands out on the Signature Sheet, and its gyroids. The game code of the club (0x7176C4..0x717DA4, the meanings open)
// gets a pointer to this struct.
struct SvClubLol {
    // (game code, not decompiled yet; names are ours) everything is cleared (the struct, the state 0, the signatures and
    // the gyroids) / the state (0: unk_0x1 = 0, 1: unk_0x1 = 5, 2: unk_0x1 = 0 and two town flags)
    void Clear(); // 0x0010A3FC (Thumb)
    void SetUnlockState(u8 state); // 0x00305254
    static const s32 SIGNATURE_NUM = 6;
    static const u16 SIGNATURE_NONE = 0xFFFF;
    // the number of the signatures (name is ours) / all signatures are cleared (0xFFFF) / (names after the addresses,
    // meanings unknown)
    s32 GetSignatureCount() const; // 0x007178D0
    void Func24E3A8(); // 0x0024E3A8
    bool Func7176C4(); // 0x007176C4
    bool Func717934(); // 0x00717934
    bool Func717BD4(); // 0x00717BD4
    // (name is ours) the hour of the game date is in the opening hours of Club LOL (the struct is not read)
    bool IsOpenHour() const; // 0x007177B0
    // (names are ours) the petition can take a signature: the host, the current player with playerSetNameAndTownName
    // and unk_0x13_7, the club not yet unlocked (unlockState below 2) and fewer than six signatures / the villager has
    // signed
    bool CanSign(); // 0x007179B8
    bool HasSigned(u16 villagerId); // 0x00717DA4
    // (name is ours) the villager signs: its id goes into the first free entry of petitionSignatures (none: nothing)
    void AddSignature(u16 villagerId); // 0x0024E370
    // (name is ours; does not read the struct) the game date (time::Func3004A8) is a Saturday
    bool IsSaturday() const; // 0x00717DDC
    // (only ModuleDowntown calls it; values unknown, probably message numbers) 104 before the first day is finished;
    // with the closed camping car (npc NPC_ID_SP_FIRST + 7) 86 in the opening hours or from 6:00; then in the opening
    // hours 90 on Saturdays, else 91; outside 100 (opening hours after a date change), 102 with the early bird
    // ordinance, 103 with the night owl ordinance, else 101
    u32 Func717A74(); // 0x00717A74
    // (name is ours) the gyroids of a new town: Buzzoid, Mega Plinkoid, Mini Dekkoid, Tall Strumboid
    void SetupNewTownGyroids(); // 0x0010A2FC (Thumb)

    void Func10A448(s32 days); // 0x0010A448

    /* 0x00 */ u8 unlockState; // (research name clubLolUnlockState; 2: open)
    /* 0x01 */ u8 unk_0x1;
    /* 0x02 */ u8 isPetitionHandedIn; // set when Shrunk takes the Signature Sheet back (NpcTalkRecept::Event::KIND_NPC_PUT_AWAY)
    /* 0x03 */ u8 unk_0x3;
    /* 0x04 */ u16 petitionSignatures[6]; // the villagers that signed (npc ids; 0xFFFF: none)
    /* 0x10 */ SvFgName gyroids[4]; // (research name clubLolGyroids)
};
ASSERT_SIZE(SvClubLol, 0x20);

// The campground of the town (in SvTownShops; one object for the clear function Func106BAC and the functions below; names
// are ours)
struct SvCampground {
    // the shop item index is sold (index >= 2: nothing): marked as sold and, when the current stage is stage, replaced by
    // the sold-out sign at the unit x, z (a furniture item of Func30B658: ftr::PutSoldOutSign with the sign 2 for an
    // item of Func303BD4, else 1; otherwise the sign is placed on the field)
    void SellShopItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster); // 0x001B5A30
    // (a copy in the collection area; name is ours) the item shown at the sales place index (index >= 2: the empty item):
    // the sold-out sign when it is sold
    SvFgName GetDisplayItem(u32 index) const; // 0x0070CC80
    // (a copy in the collection area; name is ours) the shop item index (index >= 2: the empty item)
    SvFgName GetShopItem(u32 index) const; // 0x0070CBCC
    // the right camping car gets the character npcId; unk_0x10 = HashPersonalId(data) (the CRC-32 of the personal id), SvTownFlags::unk_0xF_1 is set, Func4DE31C(0) and stage::SetOffset(0, 1) (ModuleIndoor
    // imports it)
    void SetRightCampingCar(u16 npcId, const SvPersonalId* data); // 0x001B5FEC

    // (clears the whole SvCampground, 0x1C bytes)
    void Func106BAC(); // 0x00106BAC (Thumb)
    // the campground on a new day: two new items of the shop, the camping cars (the first one after the villager of the
    // day), three values picked with weights
    void UpdateCampgroundDay(); // 0x00106994 (Thumb; declared in Sv/dSvTown.h)

    /* 0x00 */ SvFgName shopItems[2];
    /* 0x08 */ u8 isShopItemSold[2]; // (SellShopItem: the sold-out sign stands in the place of the item)
    /* 0x0A */ u8 unk_0xA; // (ScStage::EndInitialize: !HasPlayerMetSpNpc of the right camping car)
    /* 0x0B */ u8 unk_0xB;
    /* 0x0C */ u16 campingCars[2]; // left and right camping car (an NPC id, see Npc/dNpcId.h); 0xFFFF if empty
    /* 0x10 */ u32 unk_0x10; // (SetRightCampingCar)
    /* 0x14 */ u8 unk_0x14[3]; // three values 0..7, picked every day with weights (UpdateCampgroundDay; meaning unknown)
    /* 0x17 */ u8 unk_0x17;
    /* 0x18 */ SvDate date; // the day of the last daily update (UpdateCampgroundDay; cleared with the 0x1C bytes by Func106BAC)
};
ASSERT_SIZE(SvCampground, 0x1C);

// The shops of the town (one object that the daily update and the loading get; names are ours). The Nooklings are the
// first one.
// The shop of Kicks (in SvTownShops; type and the names without research name are ours)
struct SvKicksShop {
    // an item is sold (index >= 6: nothing): it is marked as sold and, when the current stage is stage, replaced by
    // the sold-out sign at the unit x, z (like SvCampground::SellShopItem)
    void SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster); // 0x001E4CA4
    // (name is ours) the bells spent in the shop are added to unk_0x8 (a nop entry into SvEncValue::Add)
    void AddBellsSpent(u32 bells); // 0x00614758
    // (a copy in the collection area; name is ours) the item shown at the sales place index (index >= 6: the empty item):
    // the sold-out sign when it is sold
    SvFgName GetDisplayItem(u32 index) const; // 0x00711860
    // (name is ours) the unlock status is set: 0 sets unk_0x0 to 10 and unk_0x8 to 0, 1 sets unk_0x0 to 3, 2 sets
    // it to 0 and adds the shop to the town flags and the history; unk_0x4 always becomes 7
    void SetUnlockStatus(u8 status); // 0x00303758 (Thumb)

    void Func108B54(); // 0x00108B54 (Thumb)
    void Func313B28(); // 0x00313B28 (ARM)
    // (a copy in the shared area, of an inline function of the shop of Kicks) the unlock status is 2 and unk_0x4 is not
    // above 0 (the condition for Shampoodle, Func10B444)
    bool Func71178C() const; // 0x0071178C
    void UpdateKicksStock(); // 0x00108ADC

    /* 0x00 */ s32 unk_0x0; // 10/3/0 by the unlock status; the daily update 0x108C16 counts it down by the days
    /* 0x04 */ s32 unk_0x4; // SetUnlockStatus always sets 7
    /* 0x08 */ SvEncValue unk_0x8;
    /* 0x10 */ u8 unlockStatus; // (research name kickUnlockStatus) 0 = locked; 1 = Being Built; 2 = Built/Unlocked
    /* 0x11 */ u8 pad_0x11;
    /* 0x12 */ SvFgName items[6]; // (research name kicksItems)
    /* 0x2A */ u8 isItemSold[6];
};
ASSERT_SIZE(SvKicksShop, 0x30);

// The shop of Gracie (in SvTownShops; type and the names without research name are ours)
struct SvGracieShop {
    // an item is sold (index >= 18: nothing): it is marked as sold and, when the current stage is stage, replaced by
    // Gracie's sold-out sign (a wall item of Func303BD4: the wall sign) at the unit x, z
    void SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster); // 0x001E4B34
    // (a copy in the collection area; name is ours) the item shown at the sales place index (index >= 18: the empty item):
    // Gracie's sold-out sign (for walls with Func303BD4) when it is sold
    SvFgName GetDisplayItem(u32 index) const; // 0x00711584

    // the places [start, start + num) of the items of Gracie's shop are filled with different items of a kind (6 also 7,
    // 13 also 12 and 25; item::Kind) and a group (Func302A90): the items with GetClothesSex 1 (and with 2 half of them) go into
    // the first half of the places, the others into the second half (at most 1000 tries; the places start empty)
    void FillGracieShopItems(s32 start, s32 num, u8 kind, u32 group); // 0x00302CAC (Thumb)
    void Func108A98(); // 0x00108A98 (Thumb)
    // a state of the shop of Gracie: SvGracieShop::unk_0x1 is set and the byte +0x14 of the object 0x00062250 of the garden
    // plus data is at least 4 (the bargain room; meaning unknown)
    bool Func302940() const; // 0x00302940
    // (a copy in the shared area; name is ours) the Nooklings spent 70000 Bells at the level 3 (SvTownFlags::unk_0x1_0,
    // set by SvShopZakka::UpdateUpgrade), the shop has the level 3 and today is not its renovation day (the shop is not
    // read; Func6137F4 asks it while unlockStatus is 2)
    bool IsZakkaLevel3SpendingReached() const; // 0x00711414

    /* 0x00 */ u8 unlockStatus; // (research name gracieUnlockStatus) 0 = locked??; 1 = Unlocked??
    /* 0x01 */ u8 unk_0x1; // (Func302940 reads it: the bargain room of the shop, see there)
    /* 0x02 */ SvFgName items[0x12]; // (research name gracieItems)
    /* 0x4A */ u8 isItemSold[0x12]; // (the research took it for padding)
    /* 0x5C */ SvMannequin mannequins[2]; // the mannequins in Gracie's shop (UpdateGracieStock dresses them, Func108A98 clears 0x8C bytes)
};
ASSERT_SIZE(SvGracieShop, 0x8C);

// The shop of the Able Sisters (in SvTownShops; the names without research name are ours). The daily stock (Func109DA4)
// and the clear function (Func109FF4, all 0x43CC bytes) get the struct.
struct SvAbleSistersShop {
    // (name is ours) the sales place index is bought on the stage: it is marked as sold and, on the current stage (not
    // for an item of Func30F704), replaced at the unit x, z by the general sold-out sign (the wall sign of the Nooklings
    // for an item of Func303BD4); called by the packet handler 0x00564674
    void SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster); // 0x0020DA64
    // (name is ours) the bells spent in the shop are added to unk_0x34
    void AddBellsSpent(u32 bells); // 0x0020DA58
    // (a copy in the collection area; name is ours) the item shown at the sales place index (index >= 13: the empty item):
    // the sold-out sign when it is sold
    SvFgName GetDisplayItem(u32 index) const; // 0x00713EC0

    // (names after the addresses) the parts of SvTownShops::UpdateStock / UpdateDay, with the shop part they belong to
    // (Thumb unless noted; the definitions are in dSvTownShopsDay*.cpp, dSvBbsNotice.cpp and dSvShopZakka.cpp)
    void Func109DA4(); // 0x00109DA4
    // the clear functions of the shop parts that SvTownShops::Clear calls
    void Func109FF4(); // 0x00109FF4 (Thumb)
    void Func20DBBC(); // 0x0020DBBC (ARM)
    void Func20DC64(); // 0x0020DC64 (ARM)
    void Func20DD38(); // 0x0020DD38 (ARM)
    void Func20DDB0(); // 0x0020DDB0 (ARM)
    // the shop parts of a new town (SvTownShops::SetupNewTown; names are ours): the displays of the Able Sisters get the template of
    // the town flag and the pattern items the item of the kind of their design; Re-Tail sells one item of each of the first
    // four villagers in the slots 4..7 (a Common Bed, a random storage item, a Common Chair, a random plant)
    void ResetAbleSistersDisplays(); // 0x00109E60 (Thumb)
    // the item index (0..12: the five items, then the eight pattern items) of the Able Sisters is set; on the current
    // stage ModuleShop shows it at the unit x, z (isIgnoreMaster is not read)
    void SetAbleSistersItem(u8 stage, u32 index, SvFgName item, s32 x, s32 z, bool isIgnoreMaster); // 0x0020DCD8

    // the 13 sales places (SetAbleSistersItem 0x20DCD8 indexes all of them): 0..4 the clothes (research name ablesItems;
    // tops / one-piece outfits in 0..2, bottoms in 3..4), 5..12 the custom design items (research name ablesPatternItems)
    /* 0x0000 */ SvFgName items[13];
    // (meaning unknown; read as s32) with SvLabelleShop::unk_0x24 the sum that SvKicksShop needs to be built (8000,
    // UpdateKicksUnlock) and, with SvKicksShop::unk_0x8, Shampoodle (10000, Func10B444)
    /* 0x0034 */ SvEncValue unk_0x34;
    /* 0x003C */ u8 isItemSold[13]; // one per sales place (the research took it for padding; read by 0x20DA64)
    /* 0x0049 */ u8 pad_0x49[3];
    /* 0x004C */ SvAbleDisplays displays; // (research name ableDisplays)
};
ASSERT_SIZE(SvAbleSistersShop, 0x43CC);

// The accessory part of the shop of the Able Sisters (Labelle; in SvTownShops; the names without research name are
// ours). The daily stock (Func2A7C8C) and the clear function (Func2A809C, 44 bytes) get the struct.
struct SvLabelleShop {
    // the item index is bought on the stage: it is marked as sold and, on the current stage, replaced at the unit x, z by
    // the sold-out sign of Gracie (like SvGracieShop::SellItem)
    void SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster); // 0x002A7D88
    // (name is ours) the bells spent in the shop are added to unk_0x24
    void AddBellsSpent(u32 bells); // 0x002A7D7C
    // (a copy in the collection area; name is ours) the item shown at the sales place index (index >= 7: the empty item):
    // Gracie's sold-out sign when it is sold
    SvFgName GetDisplayItem(u32 index) const; // 0x0071CDEC

    void Func2A7C8C(); // 0x002A7C8C (ARM)
    void Func2A7ECC(); // 0x002A7ECC (ARM)
    void Func2A7EFC(); // 0x002A7EFC (ARM)
    void Func2A7F68(); // 0x002A7F68 (ARM)
    void Func2A7FB0(); // 0x002A7FB0 (ARM)
    void Func2A7FE0(); // 0x002A7FE0 (ARM)
    void Func2A8048(); // 0x002A8048 (ARM)
    void Func2A809C(); // 0x002A809C

    /* 0x00 */ SvFgName items[7]; // (research name labellesItems) hats in 0..2, accessories in 3..5, an umbrella in 6
    /* 0x1C */ u8 isItemSold[7]; // (the research took it for padding)
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ SvEncValue unk_0x24; // (meaning unknown; see SvAbleSistersShop::unk_0x34)
};
ASSERT_SIZE(SvLabelleShop, 0x2C);

// The shop of Leif (the garden shop, SvTownHistory::KIND_GARDEN_SHOP; in SvTownShops; the names without research name
// are ours). The daily stock (Func10B20C), the update after days (Func10B3AC) and the clear function (Func10B38C, 76
// bytes) get the struct; Func30607C sets the unlock status.
struct SvLeifShop {
    void Func10B20C(); // 0x0010B20C
    // (game code, not decompiled yet; names are ours) the item index (below 11) is bought on the stage (marked as sold,
    // the sold-out sign on the current stage at the unit x, z) / the bells spent in the shop are added to unk_0x8 (at
    // most 5000)
    void SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster); // 0x002A8240
    void AddBellsSpent(u32 bells); // 0x002A8204
    // (a copy in the collection area; name is ours) the item shown at the sales place index (index >= 11: the empty item):
    // the sold-out sign (for walls with Func303BD4) when it is sold
    SvFgName GetDisplayItem(u32 index) const; // 0x0071D364
    void Func10B38C(); // 0x0010B38C (Thumb)
    void Func10B3AC(s32 days); // 0x0010B3AC
    // an entry of the town for a day (the ids 9..12 are the renewals of the Nooklings to the levels 1..4)
    // the unlock status of the shop of Leif (0 locked, 1 being built, 2 built, 3 / 4 the levels; the shop of the Nooklings
    // sets 0, 3 and 4)
    void Func30607C(u32 level); // 0x0030607C (Thumb)
    s32 Func71D078() const; // 0x0071D078
    // (names are ours) the shop of Leif is open and the date has not changed (only ModuleShop and Func1132E4 use it) /
    // it is being built (unlock status 1, or the renovation day of the shop of the Nooklings from its level 2 on; the
    // building "rebuilding_00") / it is built (status 2 or above) and SvTownFlags::unk_0x4_1 is not set (Weeding Day is
    // only held then) / the number of the sold sales places (only ModuleShop imports it)
    bool IsLeifShopOpenNow() const; // 0x0071CFB0
    bool IsUnderConstruction() const; // 0x0071D010
    bool CanHoldWeedingDay() const; // 0x0071D24C
    s32 CountSoldItems() const; // 0x0071D28C
    // (name is ours) the sales place is sold (true for index >= 11)
    inline bool IsItemSold(u32 index) const
    {
        if (index >= 11) {
            return true;
        }
        return isItemSold[index] != 0;
    }
    // (ARM, in another part; called through the veneers 0x00309768 / 0x0030976C) tests of the shop of Leif (meaning
    // unknown; both test 0x0056CBCC and 0x00711B1C first)
    bool Func71D2D8() const; // 0x0071D2D8
    // the number of the places of a category of the items of Leif's shop at its level (the tables 0x00890468.. of five
    // bytes; copies in the shared area): furniture of item::GROUP_UNKNOWN_28 / GROUP_AXE_AND_WATERING_CAN / seedlings /
    // bushes / flower bags / fertilizer
    u8 GetLeifItemNum890468() const; // 0x0071D1EC
    u8 GetLeifItemNum89046D() const; // 0x0071D2C4
    u8 GetLeifItemNum890472() const; // 0x0071D200
    // the number of the places of a category of the items of Leif's shop at its level (one of the tables 0x00890468..;
    // this one is the table 0x00890477: one place from level 4 on)
    u8 GetLeifItemNum890477() const; // 0x00306064
    u8 GetLeifItemNum89047C() const; // 0x0071CFE8
    u8 GetLeifItemNum890481() const; // 0x0071CFFC
    u8 GetLeifItemNum890486() const; // 0x0071D064
    bool IsLeifShopOpen() const; // 0x00711B1C

    // (research: scrappedString[4]) 5 / 1 / 0 by the unlock status 0 / 1 / 2 (Func30607C); with the status 0 counted
    // down by the days (the shop is being built when it and unk_0x4 are not above 0), with 1 by one per day change (2
    // at 0), with 2 counted up by the days to at most 10 (SvShopZakka::Upgrade tests it against 10)
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4; // 30 by the unlock status 0 (Func30607C)
    /* 0x08 */ SvEncValue unk_0x8; // 0 by the unlock status 0..2 (Func30607C)
    /* 0x10 */ u8 unlockStatus; // (research name leifUnlockStatus) 0 locked, 1 being built, 2 built, 3 / 4 the levels
    /* 0x11 */ u8 unk_0x11;
    /* 0x12 */ SvFgName items[11]; // (research name leifItems)
    /* 0x3E */ u8 isItemSold[11]; // (the research took it for padding)
    /* 0x49 */ u8 unk_0x49[3];
};
ASSERT_SIZE(SvLeifShop, 0x4C);

// The shop of Redd (in SvTownShops; the names without research name are ours). The daily stock (Func10A4B4) and the
// clear function (Func10A7FC, 0xEC bytes) get the struct.
struct SvReddShop {
    void Func10A4B4(); // 0x0010A4B4
    // (game code, not decompiled yet; names are ours) the item index (below 4) is taken off: the empty item, no buyer,
    // the price 0, marked as sold / the item index is bought by the buyer (marked as sold, the buyer set; more for the
    // current player)
    void RemoveItem(u8 stage, u32 index, s32 x, s32 z); // 0x0024E4B8
    void SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster, const SvPersonalId* buyer); // 0x0024E510
    // (a copy in the collection area; name is ours) the item shown at the sales place index (index >= 4: the empty item):
    // the item, also when it is sold
    SvFgName GetDisplayItem(u32 index) const; // 0x007184B4
    void Func10A7FC(); // 0x0010A7FC (Thumb)
    void Func10A83C(s32 days); // 0x0010A83C

    /* 0x00 */ SvFgName items[4]; // (research name reddItems) real and fake art (item::GROUP_ART, GROUP_FAKE_ART)
    /* 0x10 */ u8 isItemSold[4]; // (the research took it for padding)
    /* 0x14 */ SvPersonalId buyers[4]; // (cleared with the stock; set by the buying code)
    /* 0xCC */ SvEncValue prices[4]; // the prices of the items (at least 1500, Func10A4B4)
};
ASSERT_SIZE(SvReddShop, 0xEC);

// A part of the shops (in SvTownShops; meaning unknown, names are ours): four items that disappear after a number of
// days (Func20D838; 0x0020D948 sets a slot with the count 1500); ScStage reads the items when the next stage is
// RecycleShop. Func20D8E4 clears its 0x54 bytes.
struct SvTownShopsUnk13428 {
    // (the items of SvTownShops::unk_0x13428 when the next stage is RecycleShop)
    void Func20D838(); // 0x0020D838
    // (a copy in the collection area) the slot (below 4) has no item but an item in unk_0x10
    bool Func713BC4(u32 slot) const; // 0x00713BC4
    // (a copy in the collection area; name is ours) the item shown at the sales place index (index >= 4: the empty item):
    // the item when the slot is active, else unk_0x10
    SvFgName GetDisplayItem(u32 index) const; // 0x00713C00
    // (a copy in the collection area; name is ours) unk_0x10 of the slot (index >= 4: the empty item); AcNpcSpShop asks it
    // for the giant item box/sign on the counter
    SvFgName GetUnk10Item(u32 index) const; // 0x00713BA4
    // (game code, not decompiled yet) the item of the slot (below 4) is taken from the counter of the stage (unk_0x10
    // becomes item 0x7FFE; ApplyShopItemBought calls it for the empty item)
    void Func20D6C0(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster); // 0x0020D6C0
    void Func20D8E4(); // 0x0020D8E4
    // (names are ours) the remake of the shop (PROC_AC_NPC_SP_SHOP_REMAKE stands at UNIT_KIND_HOME_2 when it holds) is
    // available to the current player: not in multiplayer, finishedFirstDay, unk_0xB_0 and cyrusIntroduced are set,
    // unk_0x17_7 >= 7, bellsFromReeseAmount >= 100000 and at least 10 tops and 50 furniture items (KIND_DUMMY_FTR) are
    // unlocked with the mark (CountOfKind); the struct itself is not read (the callers test its address against NULL)
    bool IsRemakeUnlocked() const; // 0x00713984 (ModuleShop imports it; the island 0x003037D8 branches here)
    // the same conditions while cyrusIntroduced is not set yet, the previous stage is not stage::NAME_SAVE and the right
    // camping car holds neither NPC_ID_SP_FIRST + 2 nor + 3 (only ModuleShop imports it)
    bool CanUnlockRemake() const; // 0x00713A84
    // the slot is active (slot >= 4: true; ModuleIndoor and ModuleShop import it)
    bool IsSlotUsed(u32 slot) const; // 0x00713A64
    // (names are ours; only ModuleShop calls the first) the slot gets item and unk (unk_0x10), the time and the count 1500;
    // the item is placed on the counter of the current stage (AcNpcSpShop::UNIT_KIND_COUNTER)
    void SetCounterItem(u32 slot, const SvFgName* unk, const SvFgName* item); // 0x0020D948

    /* 0x00 */ SvFgName items[4];
    /* 0x10 */ SvFgName unk_0x10[4]; // (only cleared here)
    /* 0x20 */ u8 isActive[4];
    /* 0x24 */ SvTime times[4]; // the time of the last update of the slot
    /* 0x44 */ s32 counts[4]; // counted down by the days
};
ASSERT_SIZE(SvTownShopsUnk13428, 0x54);

// Re-Tail (in SvTownShops; the names without research name are ours). The daily stock (Func24E690), the update after
// days (Func10ABC4) and the clear function (Func10AB28, 0x441C bytes) get the struct.
struct SvReTailShop {
    // the items that the player put up for sale are removed (sold-out sign, no seller, price 0, design cleared) and the
    // payout of the player is cleared
    void RemovePlayerItems(s32 player); // 0x0024EABC
    // the item index is bought on the stage (not for a sold-out sign): the seller (a player) gets payout, the place gets
    // the sold-out sign and, on the current stage, the sign is placed at the unit x, z
    void SellItem(u8 stage, u32 index, s32 x, s32 z, u32 payout, bool isIgnoreMaster); // 0x0024EB80
    // (game code, not decompiled yet; name is ours) the player saveNo puts the item up for sale in the slot index (below
    // 8) for the price; on the current stage the furniture actor of the item is created
    void SetPlayerItem(u8 stage, u32 index, const SvFgName* item, u32 saveNo, u32 price, bool isIgnoreMaster); // 0x0024ED44
    // (a copy in the collection area; name is ours) the item shown at the sales place index (index >= 8: the empty item):
    // Re-Tail's sold-out sign for a sold-out slot, else the item without its orientation
    SvFgName GetDisplayItem(u32 index) const; // 0x00718DC0
    // (name is ours) the items that the villager (index 0..9; the sellers 4 and up) put up for sale are removed
    // (sold-out sign, no seller, price 0, design cleared)
    void RemoveVillagerItems(s32 villager); // 0x0024EE94

    s32 CountReTailItems() const; // 0x00718B60
    // who put a slot up for sale (GetSellerKind)
    enum SellerKind {
        SELLER_NONE = 0,
        SELLER_PLAYER = 1,   // sellers 0..3
        SELLER_VILLAGER = 2, // sellers 4 and up (the villager index + 4)
    };
    // (names are ours; copies in the collection area) the kind of the seller of the slot (slot >= 8: none) / the villager
    // index of the seller (-1: none or a player) / the id of the seller: the player of the town slot, else the current
    // player (no caller in code.bin) / the slot has the sold-out sign (slot >= 8: true) / the position of the slot on the
    // current field (the place index of kind 40 of Func3007BC; false without a field)
    SellerKind GetSellerKind(u32 slot) const; // 0x007185FC
    s32 GetSellerVillager(u32 slot) const; // 0x0071853C
    const SvPlayerId* GetSellerId(u32 slot) const; // 0x00718564
    bool IsSoldOut(u32 slot) const; // 0x00718E40
    bool GetSlotPosition(ssys::ma::Vec3* position, u32 slot) const; // 0x007184F0
    // (names are ours; only called by the CRO modules) the number of the counted premium items; the first slot with the
    // sold-out sign; the kind of a premium item matched by its kind (KIND_END else); the slots without the sold-out sign;
    // a premium item matched by its name (s_Empty else); a premium item matches by its kind; the price of a slot
    // (GetReTailPremiumItemNum 0x007189CC is an inline function of src/Other/dDayHelpers2.cpp)
    s32 FindReTailSoldOutSlot() const; // 0x0071888C
    void Func10AB28(); // 0x0010AB28 (Thumb)
    void Func10ABC4(s32 days); // 0x0010ABC4
    void Func24E690(); // 0x0024E690 (ARM)
    u32 GetReTailItemPrice(u32 slot) const; // 0x00718DA4
    u32 GetReTailPremiumItemKind(s32 index) const; // 0x00718A30
    SvFgName GetReTailPremiumNameItem(s32 index) const; // 0x00718BA0
    // the item is a premium item of Re-Tail (one of the active premiumItems has its kind or its name; Func76A6D0 doubles
    // the price then)
    bool IsReTailPremiumItem(const SvFgName* item) const; // 0x00718644 (name is ours)
    bool IsReTailPremiumKindItem(s32 index) const; // 0x00718CE4
    // the item of a slot (below 8) of Re-Tail is put up for sale by a villager (index below 10; the seller byte becomes
    // index + 4) at a price
    void SetReTailVillagerItem(u32 slot, const SvFgName* item, u32 villager, u32 price); // 0x00305AEC
    void SetupNewTownReTail(); // 0x0010A9B8 (Thumb)

    // (research name reTailPremiumItems) if wealthy town, 2 items are shown, if people on streetpass are seen, even more
    /* 0x0000 */ SvFgName premiumItems[5];
    /* 0x0014 */ SvFgName items[8]; // (research name reTailItems) the sold-out sign (NAME_RETAIL_SOLD_OUT_SIGN) when empty
    // (research name reTailItemsPlayerIndex) who put the item up for sale: 0xFF none, a villager (index + 4,
    // SetReTailVillagerItem)
    /* 0x0034 */ u8 sellers[8];
    /* 0x003C */ SvEncValue prices[8]; // (research name reTailItemPrices)
    // (research name reTailItemDesign) if furniture was customized with a design, the design will be stored here if the
    // item is put for sale
    /* 0x007C */ SvMyDesign designs[8];
    // the Bells of the sold items per player slot; the day change moves them to the savings (Func10ABC4)
    /* 0x43FC */ SvEncValue payouts[4];
};
ASSERT_SIZE(SvReTailShop, 0x441C);

// The shop of the museum (the second floor; in SvTownShops; the names without research name are ours). The daily stock
// (Func10ACB4), the update after days (Func10AF6E) and the clear function (Func10AF5C, 0x12 bytes) get the struct.
struct SvMuseumShop {
    void Func10ACB4(); // 0x0010ACB4
    // (game code, not decompiled yet; name is ours) the item index (below 3) is bought on the stage: marked as sold, the
    // sold-out sign on the current stage at the unit x, z
    void SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster); // 0x0027BAE4
    // (a copy in the collection area; name is ours) the item shown at the sales place index (index >= 3: the empty item):
    // the sold-out sign when it is sold
    SvFgName GetDisplayItem(u32 index) const; // 0x0071B4BC
    void Func10AF5C(); // 0x0010AF5C (Thumb)
    void Func10AF6E(s32 days); // 0x0010AF6E
    void SetMuseumShopUnlockState(u8 value); // 0x0010AF0C (Thumb)

    /* 0x00 */ u8 unlockState; // (research name museumShopUnlockState; SetMuseumShopUnlockState; 1: open)
    /* 0x01 */ u8 unk_0x1;
    /* 0x02 */ SvFgName items[3]; // (research name museumItems)
    /* 0x0E */ u8 isItemSold[3]; // (the research took it for padding)
    /* 0x11 */ u8 days; // the days until the shop opens (7 by the state 1, counted down by Func10AF6E)
};
ASSERT_SIZE(SvMuseumShop, 0x12);

// Nook's Homes (in SvTownShops; the names without research name are ours). The daily stock (Func10B540), the update
// after days (Func10B6D8) and the clear function (Func10B6CC, 40 bytes) get the struct.
struct SvNooksHomesShop {
    void Func10B540(); // 0x0010B540
    // (a copy in the collection area; name is ours) the item shown at the sales place index (index >= 8: the empty item):
    // the sold-out sign when it is sold
    SvFgName GetDisplayItem(u32 index) const; // 0x0071F664
    void Func10B6CC(); // 0x0010B6CC (Thumb)
    void Func10B6D8(s32 days); // 0x0010B6D8
    // the item (a house part) takes the place of its kind in the stock of Nook's Homes
    void Func2FC8A4(const SvFgName* item); // 0x002FC8A4
    // the letters of the Happy Home Academy to the players (the first letter when SvPlayerFlags::unk_0x12_4 is set and
    // unk_0x12_5 not (only on a day change; it also sets SvTownFlags::hhsStandUnlocked), the second when unk_0x13_1 is set
    // and the day changes during play); the shop is not used
    void SendHappyHomeAcademyLetters(s32 days); // 0x0010B72C (Thumb)

    // (research name nooksHomeItems) one place per house part: mat, roof, wall, fence, post, rectangle door, circle
    // door, model (Func2FC8A4)
    /* 0x00 */ SvFgName items[8];
    /* 0x20 */ u8 isItemSold[8]; // (the research took it for padding)
};
ASSERT_SIZE(SvNooksHomesShop, 0x28);

// Shampoodle (in SvTownShops; the names without research name are ours). The update after days (Func10B444) and the
// clear function (Func10B438, 8 bytes) get the struct.
struct SvShampoodleShop {
    void Func10B438(); // 0x0010B438 (Thumb)
    void Func10B444(s32 days); // 0x0010B444

    /* 0x0 */ s32 days; // the days until the shop opens (3 when it is announced)
    /* 0x4 */ u8 unlockStatus; // (research name shampoodleUnlockStatus) 0 locked, 1 being built, 2 open
    /* 0x5 */ u8 unk_0x5[3];
};
ASSERT_SIZE(SvShampoodleShop, 0x8);

// The hats of the New Year of the town (in SvTownShops; names are ours): Func2A80D4 picks the pair of the year
// (s_NewYearsHats), Func10B1E0 clears the 12 bytes, GetHat reads a hat.
struct SvNewYearHats {
    // (name is ours) the hat index (the empty item for index >= 2)
    SvFgName GetHat(u32 index) const; // 0x0071CE28

    /* 0x0 */ SvFgName unk_0x0; // (only cleared)
    /* 0x4 */ SvFgName hats[2];
};
ASSERT_SIZE(SvNewYearHats, 0xC);

// (name is ours; only ModuleRealVillage imports it) the New Year's item of the region of the town (SvTownData::region):
// the table s_NewYearsItems by the region index, a twelve grape plate in the Spanish regions and a Berliner in Germany
SvFgName GetNewYearsItemOfTown(); // 0x0071CE48

// (name is ours) the unlock status of the Dream Suite (SvTownShops::dreamSuiteUnlockStatus) is set; for 1 also
// SvTownFlags::unk_0x3_5, and the history of the town gets KIND_DREAM_SUITE through SvTownHistory::AddKindToday, which
// leaves out this kind (so the entry is never added; as in the original)
void SetDreamSuiteUnlockStatus(u8* status, u8 value); // 0x001E4AE0
// (game code, not decompiled yet; names are ours) the same for the fortune teller's shop (for 1: SvTownFlags and the
// history kind 5) / for the shop of the museum (Thumb; for 1: the history kind 8 and two other calls)
void SetFortuneTellerUnlockStatus(u8* status, u8 value); // 0x0024E464

// (names are ours) the turnip prices of a week (SvTownShops+0x8B78; Func314144 clears it and picks a pattern,
// Func31416C fills a new week): the price of Daisy Mae on Sunday, 14 prices (Sunday morning / afternoon = the base
// price, then Monday morning .. Saturday afternoon), the pattern of the week and the half day of the peak
struct SvTurnipPrices {
    // (game code, not decompiled yet; names after the addresses) the clear functions of the shops that
    // SvTownShops::Clear calls, with the first field of each shop
    void Func314144(); // 0x00314144 (clears the turnip prices and picks a pattern)
    // (a copy in the collection area; name is ours) the bells for bundles of ten turnips at the price of Daisy Mae
    u32 GetBundlesCost(u32 bundles) const; // 0x0070CCBC

    /* 0x00 */ SvEncValue basePrice;  // 90..110
    /* 0x08 */ SvEncValue prices[14];
    /* 0x78 */ u8 pattern;            // 0 random, 1 big spike, 2 decreasing, 3 small spike (Func314144: 0..3)
    /* 0x79 */ u8 pad_0x79[3];
    /* 0x7C */ u32 peakStart;         // the index of prices where the spike begins (patterns 1 and 3)
};
ASSERT_SIZE(SvTurnipPrices, 0x80);
ASSERT_OFFSET(SvTurnipPrices, pattern, 0x78);
ASSERT_OFFSET(SvTurnipPrices, peakStart, 0x7C);

struct SvTownShops {
    // (game code of the shops, not decompiled yet; names are ours) the daily update of all shops / after a load with
    // the save number / (Thumb) / (Thumb) with a value
    // all shops are cleared: the Nooklings and the clear functions of the other shops, then the last values (name is ours)
    void Clear(); // 0x005CE224
    void Func20D640(u32 saveNo); // 0x0020D640
    // (name is ours) the shops of a new town: ResetAbleSistersDisplays, SetupNewTownReTail and the gyroids of Club LOL
    void SetupNewTown(); // 0x0010A2C8
    // (names are ours) the stock of the shops on a new day (or always with isForced), then the stock of the seasons
    void UpdateStock(u32 isForced); // 0x001144A0 (Thumb)
    // the turnip prices of a new week (also when the clock went back)
    void UpdateTurnipWeek(const nn::fnd::DateTimeParameters* today,
                          const nn::fnd::DateTimeParameters* last); // 0x001146AC (Thumb)
    // the shops after days have passed
    void UpdateDay(s32 days); // 0x00114714 (Thumb)
    // (ARM, in another part; a nop entry into SvReTailShop::RemoveVillagerItems) the Re-Tail items of a villager are removed
    void RemoveReTailVillagerItems(s32 villager); // 0x0024EE88

    /* 0x0000 */ SvShopZakka shopZakka;
    /* 0x009C */ SvAbleSistersShop ableSisters;
    /* 0x4468 */ SvLabelleShop labelle;
    /* 0x4494 */ SvLeifShop leif;
    /* 0x44E0 */ SvReddShop redd;
    /* 0x45CC */ SvKicksShop kicks;
    // (the constructor sets the times to 0x7FFFFFFFFFFFFFFF = none, like a time, 0x005CEA18)
    /* 0x45FC */ SvTownShopsUnk13428 unk_0x13428;
    /* 0x4650 */ SvReTailShop reTail;
    /* 0x8A6C */ SvMuseumShop museumShop;
    /* 0x8A7E */ SvNooksHomesShop nooksHomes;
    /* 0x8AA6 */ SvGracieShop gracie;
    /* 0x8B32 */ SvClubLol clubLol;
    /* 0x8B52 */ u8 dreamSuiteUnlockStatus;
    /* 0x8B53 */ u8 unk_0x1797F;
    /* 0x8B54 */ u8 fortuneTellerUnlockStatus;
    /* 0x8B55 */ u8 unk_0x17981[0xB];
    /* 0x8B60 */ SvShampoodleShop shampoodle;
    /* 0x8B68 */ SvFgName islandShopItems[4];
    /* 0x8B78 */ SvTurnipPrices turnipPrices;
    /* 0x8BF8 */ SvNewYearHats newYearHats;
    /* 0x8C04 */ SvCampground campground;
    /* 0x8C20 */ SvDate unk_0x17A4C;
    // 1 while the current player has finished the first day and it is 7:00 to 21:59 (SvUpdateShopsUnk17A50, at the
    // daily update), else 0
    /* 0x8C24 */ u32 unk_0x17A50;
    /* 0x8C28 */ u32 unk_0x17A54[16];
};
ASSERT_SIZE(SvTownShops, 0x8C68);
ASSERT_OFFSET(SvTownShops, ableSisters, 0x009C);
ASSERT_OFFSET(SvTownShops, labelle, 0x4468);
ASSERT_OFFSET(SvTownShops, leif, 0x4494);
ASSERT_OFFSET(SvTownShops, redd, 0x44E0);
ASSERT_OFFSET(SvTownShops, kicks, 0x45CC);
ASSERT_OFFSET(SvTownShops, unk_0x13428, 0x45FC);
ASSERT_OFFSET(SvTownShops, reTail, 0x4650);
ASSERT_OFFSET(SvTownShops, museumShop, 0x8A6C);
ASSERT_OFFSET(SvTownShops, nooksHomes, 0x8A7E);
ASSERT_OFFSET(SvTownShops, gracie, 0x8AA6);
ASSERT_OFFSET(SvTownShops, shampoodle, 0x8B60);
ASSERT_OFFSET(SvTownShops, turnipPrices, 0x8B78);
ASSERT_OFFSET(SvTownShops, newYearHats, 0x8BF8);
ASSERT_OFFSET(SvTownShops, campground, 0x8C04);

// (name is ours) SvTownShops::unk_0x17A50 of the garden data becomes 1 while the current player has finished the first
// day and the hour is 7 to 21, else 0
void SvUpdateShopsUnk17A50(); // 0x001CDEF0

// (the next function, Func314144 falls into it) the turnip prices of a new week
void Func31416C(SvTurnipPrices* turnips); // 0x0031416C
void UpdateGracieStock(SvGracieShop* gracie, u32 isForced); // 0x00108450
void Func20D450(SvFgName* islandShopItems, u32 value); // 0x0020D450 (ARM)
void Func2A80D4(SvNewYearHats* hats); // 0x002A80D4 (ARM)
void UpdateKicksUnlock(SvKicksShop* kicks, s32 days); // 0x00108B84
void Func108444(u8* data); // 0x00108444 (Thumb; dreamSuiteUnlockStatus)
void Func10A4A4(u8* data); // 0x0010A4A4 (Thumb; fortuneTellerUnlockStatus and the 11 bytes behind it)
void Func20D628(SvFgName* items); // 0x0020D628 (islandShopItems)
void Func10B1E0(SvNewYearHats* hats); // 0x0010B1E0 (Thumb)

#pragma pack(push, 1)
// the day state of the town (townData +0xEE0E; all names except savedTime/townFruit/daysPlayed are ours)
struct SvTownDayInfo {
    enum Flag {
        // Bunny Day (event::EVENT_ID_BUNNY_DAY) was active at the last day change (UpdateBunnyDayFlag)
        FLAG_BUNNY_DAY = 1 << 0,
        // it rained or snowed in the town today (BsGrowUp)
        FLAG_RAINED_TODAY = 1 << 1,
        // it rained or snowed yesterday (the day change moves FLAG_RAINED_TODAY here)
        FLAG_RAINED_YESTERDAY = 1 << 2,
        FLAG_UNKNOWN_8 = 1 << 3,
        FLAG_UNKNOWN_10 = 1 << 4,
        FLAG_UNKNOWN_20 = 1 << 5,
        FLAG_UNKNOWN_40 = 1 << 6,
    };
    static const u32 BYTE_PAIR_NUM = 3;
    static const u16 DAYS_PLAYED_MAX = 10000;

    void UpdateBunnyDayFlag(); // 0x0052B160
    // keeps the last three byte pairs of fgobj::BytePairPacket (a ring)
    void AddBytePair(u8 a, u8 b); // 0x0052B188
    void ClearBytePairs(); // 0x0052B1E0
    // one more day played (at most DAYS_PLAYED_MAX)
    void AddDayPlayed(); // 0x0052B1F0
    // a new town: no saved time, a random town fruit (one of the five native fruits)
    void SetupNewTown(); // 0x0052B20C
    void Clear(); // 0x0052B260
    SvFgName* GetTownFruit(); // 0x002FE6FC
    // (name is ours; in src/Other/dHelpers31.cpp) the tree of the town fruit (townFruit 0..4: apple, orange, pear,
    // peach, cherry tree from the table 0x0095CFE8), the apple tree for anything else
    u16 GetTownFruitTree(); // 0x00314AA8
    // (game code, not decompiled yet; name is ours) the byte pair with the index (NULL when there are not as many;
    // the pairs are the unit x and z, GrowTownField places dandelions around them)
    const u8* GetBytePair(u32 index) const; // 0x00748D10
    bool HasFlag(u32 bits) const; // 0x002FD624
    void SetFlag(u32 bits); // 0x002FF88C
    void ClearFlag(u32 bits); // 0x002FF89C

    /* 0x00 */ SvTime savedTime; // ctor sets 0x7FFFFFFFFFFFFFFF (none); time::GetSavedTime returns it when valid
    /* 0x08 */ SvFgName townFruit;
    /* 0x0C */ u16 daysPlayed;
    /* 0x0E */ u16 unk_0xE; // (the test of the initiative GardenGrooming wants at least 50; cleared with the day state)
    /* 0x10 */ u8 bytePairs[BYTE_PAIR_NUM][2];
    /* 0x16 */ u8 bytePairNum;
    /* 0x17 */ u8 bytePairIndex;
    /* 0x18 */ u8 flags; // Flag
    /* 0x19 */ u8 unk_0x19;
};
ASSERT_SIZE(SvTownDayInfo, 0x1A);

// the clock of the town (in SvTownData; names are ours): the offset of the time of the game (time::LoadOffset reads it)
// and a flag that mirrors time::FLAG_BEFORE_FIRST_DAY
struct SvTownClock {
    // the flag is set when the date of the console is before 2012-01-01 06:00 (game code, not decompiled yet), then the offset
    // is loaded (time::LoadOffset)
    void Setup(); // 0x0020DE60
    // (a copy in the shared code) the flag is set
    bool IsBeforeFirstDay() const; // 0x00713EFC
    void ClearBeforeFirstDay(); // 0x0020DEC0
    void SetBeforeFirstDay(); // 0x0020DED0
    // (the same body as ClearBeforeFirstDay; armlink kept both)
    void ResetBeforeFirstDay(); // 0x0020DEE0

    /* 0x0 */ SvS64 time;
    /* 0x8 */ u8 flags; // bit 0: before the first day
    /* 0x9 */ u8 unk_0x9[7];
};
ASSERT_SIZE(SvTownClock, 0x10);
#pragma pack(pop)

struct SvTownData {
    // (inline in the constructor of the save data: the members and these values)
    inline SvTownData() : unk_0x1DABC(0), unk_0x1DAC6(0), unk_0x1DAC7(0), unk_0x1DAC8(0) {}

    /* 0x0000 */ u32 checksum; // Checksum of the 0x1E4D8 of this data
    /* 0x0004 */ u8 unk_0x4[0x58];
    /* 0x005C */ SvTownMap townMap;
    /* 0xA4DC */ SvPlayerHouseList playerHouses;
    /* 0xED7C */ SvTownClock clock;
    /* 0xED8C */ SvS64 playtime;
    /* 0xED94 */ SvTownId townData1;
    /* 0xEDAA */ u8 region; // the region of the console the town was made on: low four bits the region of the game (event::Region), high four bits its GetRegionIndexOf
    /* 0xEDAB */ SvTownFlags townFlags;
    /* 0xEDBD */ u8 pad_0xEDBD;
    /* 0xEDBE */ SvLostAndFound lostAndFound;
    /* 0xEE0E */ SvTownDayInfo dayInfo;
    /* 0xEE28 */ SvTownDataUnkEE28 unk_0xEE28;
    /* 0xEE2C */ SvTownShops shops;
    /* 0x17A94 */ SvMuseum museum;
    /* 0x1AE50 */ SvTownDataUnk1AE50 unk_0x1AE50;
    /* 0x1AE6E */ SvTime unk_0x1AE6E __attribute__((packed)); // ctor sets 0x7FFFFFFFFFFFFFFF (none; the constructor sets it like a time, 0x005CEA18)
    // the town tune: 16 notes of 4 bits (SoundMelody, PackMelody/UnpackMelody); read by SoundMgr::SUpdateTownMelody
    /* 0x1AE76 */ u8 townTune[0x8];
    /* 0x1AE7E */ u8 unk_0x1AE7E[0x2];
    /* 0x1AE80 */ SvPwpProject nextPwpToBuild;
    /* 0x1AE90 */ SvTownDataUnk1AE90 unk_0x1AE90;
    /* 0x1AE94 */ SvBulletinBoard bulletinBoard;
    /* 0x1C7A8 */ SvTownDataUnk1C7A8 unk_0x1C7A8;
    /* 0x1C90E */ SvInsectConvention insectConvention;
    /* 0x1CA54 */ SvSnowman snowmen[4];
    /* 0x1CA84 */ SvTownWeather weather;
    /* 0x1CA8F */ u8 unk_0x1CA8F;
    // (name is ours) the flags of the weeding of the town (Func2A7220, BsTimeBelWindow MODE_WEED, the packet of the
    // weeds): bits 0..2 a counter of days, 0x08 the weeding has started, 0x10 it was stopped, 0x20 it ends, 0x40 it has
    // ended, 0x80 meaning unknown (set when the counter ran out, no event is near and dayInfo.unk_0xE is at least 50;
    // BsNpcMgr reads and clears it)
    /* 0x1CA90 */ u8 weedingFlags;
    /* 0x1CA91 */ u8 unk_0x1CA91;
    /* 0x1CA92 */ SvTownDataUnk1CA92 unk_0x1CA92;
    /* 0x1DABC */ u16 unk_0x1DABC; // flags of special NPCs, set byte-wise by Func2D4BC0 (cleared as one halfword)
    /* 0x1DABE */ SvTime unk_0x1DABE __attribute__((packed)); // set to the current time when the town data is cleared
    /* 0x1DAC6 */ u8 unk_0x1DAC6; // high four bits: a counter up to 10 (counted up after a load)
    /* 0x1DAC7 */ u8 unk_0x1DAC7; // bits 0 and 2 are read by netgame::JoinMgr
    /* 0x1DAC8 */ u8 unk_0x1DAC8;
    /* 0x1DAC9 */ u8 pad_0x1DAC9;
    /* 0x1DACA */ SvPersonalId unk_0x1DACA;
    /* 0x1DAF8 */ SvMyDesign townFlag; // the design of the town flag (cleared with SvMyDesign's clear 0x00305B40)
    /* 0x1E368 */ SvTownHistory history;
    /* 0x1E43C */ SvTime unk_0x1E43C; // (read after a load: set as the current date when valid)
    /* 0x1E444 */ SvDate unk_0x1E444;
    /* 0x1E448 */ SvTownDataUnk1E448 unk_0x1E448;
};
ASSERT_SIZE(SvTownData, 0x1E4DC);

