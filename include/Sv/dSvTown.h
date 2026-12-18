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

struct SvBulletinBoardMessage {
    // (game code of the bulletin board, not decompiled yet) cleared
    SvBulletinBoardMessage(); // 0x003011F4 (Thumb)
    // (game code of the bulletin board, not decompiled yet; names are ours) the town name / the player name from a word
    // (NULL: cleared) / cleared, then used with a date / cleared / the bit 0x20 of usedFlag
    void Func1186E4(const script::IWord* town); // 0x001186E4 (Thumb)
    void Func118714(const script::IWord* name); // 0x00118714 (Thumb)
    void Func118750(const nn::fnd::DateTimeParameters* date); // 0x00118750 (Thumb)
    void Func118774(); // 0x00118774 (Thumb)
    void Func1187BC(); // 0x001187BC (Thumb)
    // (name is ours) the message is posted by a player (the save number)
    void Func118788(u32 saveNo); // 0x00118788 (Thumb)
    // the text as a word of the save data
    script::WordPtrSv GetMessage(); // 0x001187AA (Thumb)
    // (names are ours) a test with the save number of a player (false: the bulletin board marks the message as new) / a
    // test of the message (true: the lines are centered)
    bool Func11B554(u32 saveNo) const; // 0x0011B554 (Thumb)
    bool Func11B582() const; // 0x0011B582 (Thumb)

    /* 0x0000 */ char16 playerName[9]; // Only set when player writes the message
    /* 0x0012 */ char16 townName[9]; // Only set when player from other town writes the message
    /* 0x0024 */ char16 message[0xC1];
    /* 0x01A6 */ SvDate messageDate;
    /* 0x01AA */ u16 usedFlag; // if message is written
};
ASSERT_SIZE(SvBulletinBoardMessage, 0x1AC);

// When a snowmen is built, 0x7FF8 is placed as a town item
// the bits of SvSnowman::topSnowBallSize (the byte holds flags, see there; names are ours)
enum SvSnowmanFlag : u8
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
    DECOMP_EMIT_COPY SvAcreGrass() {} // 0x001E0928 (empty in the original too)

    // (name is ours) the counter of a slot (x, z) goes up by one, at most 255 (the player walked on it)
    void IncrementSlot(s32 x, s32 z); // 0x001E0910

    /* 0x0000 */ u8 slots[0x100];
};
ASSERT_SIZE(SvAcreGrass, 0x100);

struct SvTownMap {
    SvTownMap(); // 0x0061423C (game code, not decompiled yet)

    /* 0x0000 */ u8 oceanSide; // [0-1]; 0: Left, 1: Right; Museum and Camping Ground and the starting position of the train driving by are all on the opposite side to this.; Ctor sets to 3
    /* 0x0001 */ u8 townGrassType; // [0-2]; 0: Triangle / Square (Winter) | 1: Circle / Star (Winter) | 2: Square / Circle (Winter); Ctor sets to 2
    /* 0x0002 */ u8 cliffType; // [0-2]; This is unused/scrapped. All 3 cliff texture in the ROM are the exact same.; Ctor sets to 2
    /* 0x0003 */ u8 pad_0x3;
    /* 0x0004 */ SvBgName townAcres[0x2A]; // 42 acres in total; 7 columns, 6 rows. Game reads Acre IDs as u16; ctor sets each to 265 (0x109)
    /* 0x0058 */ SvFgBlock townItems[20]; // Items only cover map acres (5*4)
    /* 0x5058 */ SvAcreGrass mapGrassToday[20]; // Grass deterioration only affects map acres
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
    // (the object of the unit refreshed); the caller 0x00564C18 also passes a float on the stack that is not read
    void RemoveAt(s32 index, s32 x, s32 z); // 0x001B21B4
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
    DECOMP_EMIT_COPY DECOMP_NOINLINE SvMyDesign* GetDesign(u32 index) // 0x00304CE0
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
    // (game code, not decompiled yet; name is ours) the message of an index
    SvBulletinBoardMessage* GetMessage(s32 index); // 0x0010841C (Thumb)
    // (game code, not decompiled yet; name is ours) the message of an index is removed (BsMenuBulletinBoard)
    void Func107630(s32 index); // 0x00107630 (Thumb)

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

    /* 0x0000 */ SvTime unk_0x0;
    /* 0x0008 */ u8 unk_0x8[0x14];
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
    DECOMP_NOINLINE SvStrc* GetBuilding(u32 index); // 0x0072419C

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
    enum Kind : s8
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
    static const u32 STRUCTURE_KIND_NUM = 18;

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
    void RemovePlayer(u32 saveNo); // 0x001B66B8
    void RemoveVillager(u32 index); // 0x001B6970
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
    // the hour of the time service (the half price sale, timeServiceTime; 0: none)
    u32 GetTimeServiceHour() const; // 0x0071224C
    // the days from renovationDate to today are 1 / -1 / 0 (false without a time)
    bool IsDayAfterRenovation() const; // 0x00711C14
    bool IsDayBeforeRenovation() const; // 0x00711C7C
    bool IsRenovationDay() const; // 0x00711D04
    // the time service (the half price sale) is on (timeServiceTime is valid and Func75A6C8 holds)
    bool IsTimeService() const; // 0x00711DE0
    // the first item that is not bought and has the value 9 of Func769264 (empty: none)
    SvFgName Func71228C() const; // 0x0071228C
    // the number of items of a group of places at the level (the row of s_NumItems; 0 from the level 5) / of the group of
    // the place 8 (always 1)
    template <u32 ROW>
    DECOMP_NOINLINE u8 GetNumItems() const
    {
        return nooklingState < 5 ? s_NumItems[ROW][nooklingState] : 0;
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
    // (game code, not decompiled yet) the number of the signatures / all signatures are cleared (0xFFFF) / (names after
    // the addresses, meanings unknown)
    s32 Func7178D0() const; // 0x007178D0
    void Func24E3A8(); // 0x0024E3A8
    bool Func7176C4(); // 0x007176C4
    bool Func717934(); // 0x00717934
    bool Func7179B8(); // 0x007179B8
    bool Func717DA4(u16 villagerId); // 0x00717DA4
    // (name is ours) the villager signs: its id goes into the first free entry of petitionSignatures (none: nothing)
    void AddSignature(u16 villagerId); // 0x0024E370
    // (does not read the struct: the weekday of the game date is 6; meaning unknown)
    bool Func717DDC() const; // 0x00717DDC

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
    // the right camping car gets the character npcId; unk_0x10 = Func70CA80(data) (a CRC-32 of its 46 bytes, the size
    // of an SvPersonalId), SvTownFlags::unk_0xF_1 is set, Func4DE31C(0) and stage::SetOffset(0, 1) (ModuleIndoor
    // imports it)
    void SetRightCampingCar(u16 npcId, const void* data); // 0x001B5FEC

    /* 0x00 */ SvFgName shopItems[2];
    /* 0x08 */ u8 isShopItemSold[2]; // (SellShopItem: the sold-out sign stands in the place of the item)
    /* 0x0A */ u8 unk_0xA; // (ScStage::EndInitialize: !HasPlayerMetSpNpc of the right camping car)
    /* 0x0B */ u8 unk_0xB;
    /* 0x0C */ u16 campingCars[2]; // left and right camping car (an NPC id, see Npc/dNpcId.h); 0xFFFF if empty
    /* 0x10 */ u32 unk_0x10; // (SetRightCampingCar)
    /* 0x14 */ u8 unk_0x14[4];
};
ASSERT_SIZE(SvCampground, 0x18);

// The shops of the town (one object that the daily update and the loading get; names are ours). The Nooklings are the
// first one.
// The shop of Kicks (in SvTownShops; type and the names without research name are ours)
struct SvKicksShop {
    // an item is sold (index >= 6: nothing): it is marked as sold and, when the current stage is stage, replaced by
    // the sold-out sign at the unit x, z (like SvCampground::SellShopItem)
    void SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster); // 0x001E4CA4

    /* 0x00 */ u8 unk_0x0[8];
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

    /* 0x00 */ u8 unlockStatus; // (research name gracieUnlockStatus) 0 = locked??; 1 = Unlocked??
    /* 0x01 */ u8 unk_0x1; // (Func302940 reads it: the bargain room of the shop, see there)
    /* 0x02 */ SvFgName items[0x12]; // (research name gracieItems)
    /* 0x4A */ u8 isItemSold[0x12]; // (the research took it for padding)
};
ASSERT_SIZE(SvGracieShop, 0x5C);

// (name is ours) the unlock status of the Dream Suite (SvTownShops::dreamSuiteUnlockStatus) is set; for 1 also
// SvTownFlags::unk_0x3_5, and the history of the town gets KIND_DREAM_SUITE through SvTownHistory::AddKindToday, which
// leaves out this kind (so the entry is never added; as in the original)
void SetDreamSuiteUnlockStatus(u8* status, u8 value); // 0x001E4AE0

struct SvTownShops {
    // (game code of the shops, not decompiled yet; names are ours) the daily update of all shops / after a load with
    // the save number / (Thumb) / (Thumb) with a value
    // all shops are cleared: the Nooklings and the clear functions of the other shops, then the last values (name is ours)
    void Clear(); // 0x005CE224
    void Func20D640(u32 saveNo); // 0x0020D640
    void Func10A2C8(); // 0x0010A2C8
    void Func1144A0(u32 value); // 0x001144A0 (Thumb)

    /* 0x0000 */ SvShopZakka shopZakka;
    /* 0x009C */ SvFgName ablesItems[5];
    /* 0x00B0 */ SvFgName ablesPatternItems[8];
    /* 0x00D0 */ SvEncValue unk_0xEEFC;
    /* 0x00D8 */ u8 unk_0xEF04[0x10]; // likely padding
    /* 0x00E8 */ SvAbleDisplays ableDisplays;
    /* 0x4468 */ SvFgName labellesItems[7]; // Accessories in right of shop
    /* 0x4484 */ u8 unk_0x132B0[8]; // likely padding
    /* 0x448C */ SvEncValue unk_0x132B8;
    // (research: scrappedString[4]; the shop reads the first word as a number, UpdateUpgrade)
    /* 0x4494 */ s32 unk_0x132C0;
    /* 0x4498 */ u8 unk_0x132C4[4];
    /* 0x449C */ SvEncValue unk_0x132C8;
    /* 0x44A4 */ u8 leifUnlockStatus; // 0 = locked; 1 = Being Built; X = Levels
    /* 0x44A5 */ u8 unk_0x132D1;
    /* 0x44A6 */ SvFgName leifItems[0xB];
    /* 0x44D2 */ u8 unk_0x132FE[0xE]; // likely padding
    /* 0x44E0 */ SvFgName reddItems[4];
    /* 0x44F0 */ u8 unk_0x1331C[4]; // likely padding
    /* 0x44F4 */ SvPersonalId unk_0x13320[4]; // unused?
    /* 0x45AC */ SvEncValue unk_0x133D8;
    /* 0x45B4 */ SvEncValue unk_0x133E0;
    /* 0x45BC */ SvEncValue unk_0x133E8;
    /* 0x45C4 */ SvEncValue unk_0x133F0;
    /* 0x45CC */ SvKicksShop kicks;
    /* 0x45FC */ SvFgName unk_0x13428[4]; // ctor does this and below separately, 4 at a time
    /* 0x460C */ SvFgName unk_0x13438[4];
    /* 0x461C */ u32 pad_0x13448;
    /* 0x4620 */ SvTime unk_0x1344C; // ctor sets 0x7FFFFFFFFFFFFFFF (none; the constructor sets it like a time, 0x005CEA18)
    /* 0x4628 */ SvTime unk_0x13454; // ctor sets 0x7FFFFFFFFFFFFFFF (none; the constructor sets it like a time, 0x005CEA18)
    /* 0x4630 */ SvTime unk_0x1345C; // ctor sets 0x7FFFFFFFFFFFFFFF (none; the constructor sets it like a time, 0x005CEA18)
    /* 0x4638 */ SvTime unk_0x13464; // ctor sets 0x7FFFFFFFFFFFFFFF (none; the constructor sets it like a time, 0x005CEA18)
    /* 0x4640 */ u8 unk_0x1346C[0x10]; // likely padding
    /* 0x4650 */ SvFgName reTailPremiumItems[5]; // if wealthy town, 2 items are shown, if people on streetpass are seen, even more
    /* 0x4664 */ SvFgName reTailItems[8];
    /* 0x4684 */ u8 reTailItemsPlayerIndex[8]; // Which player put the item up for sale, unsure what the values are for villagers
    /* 0x468C */ SvEncValue reTailItemPrices[8];
    /* 0x46CC */ SvMyDesign reTailItemDesign[8]; // if furniture was customized with a design, the design will be stored here if the item is put for sale
    /* 0x8A4C */ SvEncValue unk_0x17878;
    /* 0x8A54 */ SvEncValue unk_0x17880;
    /* 0x8A5C */ SvEncValue unk_0x17888;
    /* 0x8A64 */ SvEncValue unk_0x17890;
    /* 0x8A6C */ u8 museumShopUnlockState;
    /* 0x8A6D */ u8 unk_0x17899;
    /* 0x8A6E */ SvFgName museumItems[3];
    /* 0x8A7A */ u8 unk_0x178A6[4]; // likely padding
    /* 0x8A7E */ SvFgName nooksHomeItems[8];
    /* 0x8A9E */ u8 unk_0x178CA[8]; // likely padding
    /* 0x8AA6 */ SvGracieShop gracie;
    /* 0x8B02 */ SvMannequin gracieMannequins[2]; // the mannequins in Gracie's shop (one array in the constructor)
    /* 0x8B32 */ SvClubLol clubLol;
    /* 0x8B52 */ u8 dreamSuiteUnlockStatus;
    /* 0x8B53 */ u8 unk_0x1797F;
    /* 0x8B54 */ u8 fortuneTellerUnlockStatus;
    /* 0x8B55 */ u8 unk_0x17981[0xF];
    /* 0x8B64 */ u8 shampoodleUnlockStatus;
    /* 0x8B65 */ u8 unk_0x17991[3];
    /* 0x8B68 */ SvFgName islandShopItems[4];
    /* 0x8B78 */ SvEncValue unk_0x179A4;
    /* 0x8B80 */ SvEncValue unk_0x179AC[2];
    /* 0x8B90 */ SvEncValue turnipPrices[0xC]; // first 6 are AM, second 6 are PM
    /* 0x8BF0 */ u8 unk_0x17A1C[8];
    /* 0x8BF8 */ SvFgName unk_0x17A24;
    /* 0x8BFC */ SvFgName unk_0x17A28[2]; // new year hats?
    /* 0x8C04 */ SvCampground campground;
    /* 0x8C1C */ SvDate unk_0x17A48;
    /* 0x8C20 */ SvDate unk_0x17A4C;
    // 1 while the current player has finished the first day and it is 7:00 to 21:59 (SvUpdateShopsUnk17A50, at the
    // daily update), else 0
    /* 0x8C24 */ u32 unk_0x17A50;
    /* 0x8C28 */ u32 unk_0x17A54[16];
};
ASSERT_SIZE(SvTownShops, 0x8C68);

// (name is ours) SvTownShops::unk_0x17A50 of the garden data becomes 1 while the current player has finished the first
// day and the hour is 7 to 21, else 0
void SvUpdateShopsUnk17A50(); // 0x001CDEF0

// (game code, not decompiled yet; names after the addresses) the clear functions of the shops that
// SvTownShops::Clear calls, with the first field of each shop
void Func314144(SvEncValue* turnips); // 0x00314144 (unk_0x179A4, before the turnip prices)
void Func109FF4(SvFgName* items); // 0x00109FF4 (Thumb; ablesItems)
void Func2A809C(SvFgName* items); // 0x002A809C (labellesItems)
void Func10B38C(s32* data); // 0x0010B38C (Thumb; unk_0x132C0, before leifUnlockStatus)
void Func10A7FC(SvFgName* items); // 0x0010A7FC (Thumb; reddItems)
void Func108B54(SvKicksShop* shop); // 0x00108B54 (Thumb; kicks)
void Func20D8E4(SvFgName* items); // 0x0020D8E4 (unk_0x13428)
void Func10AB28(SvFgName* items); // 0x0010AB28 (Thumb; reTailPremiumItems)
void Func10AF5C(u8* data); // 0x0010AF5C (Thumb; museumShopUnlockState)
void Func10B6CC(SvFgName* items); // 0x0010B6CC (Thumb; nooksHomeItems)
void Func108A98(SvGracieShop* shop); // 0x00108A98 (Thumb; gracie)
void Func108444(u8* data); // 0x00108444 (Thumb; dreamSuiteUnlockStatus)
void Func10A4A4(u8* data); // 0x0010A4A4 (Thumb; fortuneTellerUnlockStatus)
void Func10B438(u8* data); // 0x0010B438 (Thumb; unk_0x17981 + 0xB)
void Func20D628(SvFgName* items); // 0x0020D628 (islandShopItems)
void Func10B1E0(SvFgName* item); // 0x0010B1E0 (Thumb; unk_0x17A24)
void Func106BAC(SvFgName* items); // 0x00106BAC (Thumb; campground.shopItems)

#pragma pack(push, 1)
struct SvTownData {
    // (inline in the constructor of the save data: the members and these values)
    DECOMP_ALWAYS_INLINE SvTownData() : unk_0x1DABC(0), unk_0x1DAC6(0), unk_0x1DAC7(0), unk_0x1DAC8(0) {}

    /* 0x0000 */ u32 checksum; // Checksum of the 0x1E4D8 of this data
    /* 0x0004 */ u8 unk_0x4[0x58];
    /* 0x005C */ SvTownMap townMap;
    /* 0xA4DC */ SvPlayerHouseList playerHouses;
    /* 0xED7C */ SvS64 currentTime;
    /* 0xED84 */ SvS64 unk_0xED84;
    /* 0xED8C */ SvS64 playtime;
    /* 0xED94 */ SvTownId townData1;
    /* 0xEDAA */ u8 region; // the region of the console the town was made on: low four bits the region of the game (event::Region), high four bits its GetRegionIndexOf
    /* 0xEDAB */ SvTownFlags townFlags;
    /* 0xEDBD */ u8 pad_0xEDBD;
    /* 0xEDBE */ SvLostAndFound lostAndFound;
    /* 0xEE0E */ SvTime savedTime; // ctor sets 0x7FFFFFFFFFFFFFFF (none); time::GetSavedTime returns it when valid
    /* 0xEE16 */ SvFgName townFruit;
    /* 0xEE1A */ u16 daysPlayed;
    /* 0xEE1C */ u16 unk_0xEE1C; // (the test of the initiative GardenGrooming wants at least 50)
    /* 0xEE1E */ u8 unk_0xEE1E[0xA];
    /* 0xEE28 */ SvTownDataUnkEE28 unk_0xEE28;
    /* 0xEE2C */ SvTownShops shops;
    /* 0x17A94 */ SvMuseum museum;
    /* 0x1AE50 */ SvTownDataUnk1AE50 unk_0x1AE50;
    /* 0x1AE6E */ SvTime unk_0x1AE6E; // ctor sets 0x7FFFFFFFFFFFFFFF (none; the constructor sets it like a time, 0x005CEA18)
    // the town tune: 16 notes of 4 bits (SoundMelody, PackMelody/UnpackMelody); read by SoundMgr::SUpdateTownMelody
    /* 0x1AE76 */ u8 townTune[0x8];
    /* 0x1AE7E */ u8 unk_0x1AE7E[0x2];
    /* 0x1AE80 */ SvPwpProject nextPwpToBuild;
    /* 0x1AE90 */ SvStrc unk_0x1AE90;
    /* 0x1AE94 */ SvBulletinBoard bulletinBoard;
    /* 0x1C7A8 */ SvTownDataUnk1C7A8 unk_0x1C7A8;
    /* 0x1C90E */ SvInsectConvention insectConvention;
    /* 0x1CA54 */ SvSnowman snowmen[4];
    /* 0x1CA84 */ SvTownWeather weather;
    /* 0x1CA8F */ u8 unk_0x1CA8F;
    /* 0x1CA90 */ u8 unk_0x1CA90; // flags 0x08, 0x40 (dSvSaveMemory), 0x80 (BsNpcMgr)
    /* 0x1CA91 */ u8 unk_0x1CA91;
    /* 0x1CA92 */ SvTownDataUnk1CA92 unk_0x1CA92;
    /* 0x1DABC */ u16 unk_0x1DABC; // flags of special NPCs, set byte-wise by Func2D4BC0 (cleared as one halfword)
    /* 0x1DABE */ SvTime unk_0x1DABE; // set to the current time when the town data is cleared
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
#pragma pack(pop)
ASSERT_SIZE(SvTownData, 0x1E4DC);

