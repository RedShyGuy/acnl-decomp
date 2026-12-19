#pragma once

#include <cstring>

#include "decomp.h"
#include "field/dFieldTypes.h"

struct RandomPlacerUsual;
struct SvFgBlock;
struct SvFgName;

// A bit for every unit of the item part of the town (five blocks wide, four blocks deep: one u16 word for the sixteen
// units of a block row, unit coordinates start at 16) and the number of set bits. The day change marks the units where
// something may grow or appear and then picks some of them at random (names after libgarden: RandomPlacer, Info,
// UpdateCount, Find, DoRandom, DoEach, Remove; the others are ours).
struct RandomPlacer {
    typedef u16 Word;

    // the first unit of the item part (x and z)
    static const u32 UNIT_ORIGIN = 16;
    static const u32 BLOCK_COLUMN_NUM = 5;
    static const u32 BLOCK_ROW_NUM = 4;
    static const u32 UNITS_PER_BLOCK = 16;
    // the words of one unit row / all words
    static const u32 ROW_WORD_NUM = BLOCK_COLUMN_NUM;
    static const u32 WORD_NUM = ROW_WORD_NUM * BLOCK_ROW_NUM * UNITS_PER_BLOCK;
    // the end of the unit x coordinates (UNIT_ORIGIN + 5 blocks)
    static const u32 UNIT_X_END = UNIT_ORIGIN + BLOCK_COLUMN_NUM * UNITS_PER_BLOCK;

    // a set bit
    struct Info {
        /* 0x00 */ u32 index;      // the word (bits)
        /* 0x04 */ u32 localIndex; // the bit in the word (0..15)
        /* 0x08 */ u32 x;          // the unit
        /* 0x0C */ u32 z;
        /* 0x10 */ Word bit;       // 1 << localIndex
    };

    typedef void (*Func)(RandomPlacerUsual& usual, RandomPlacer& placer, const Info& info);
    // (name is ours) the function of FindNeighbor: true stops the search
    typedef bool (*NeighborFunc)(void* arg, const Info* info);

    // (inline) all bits clear
    RandomPlacer() { Clear(); }
    void Clear()
    {
        std::memset(bits, 0, sizeof(bits));
        count = 0;
    }

    // the word index of a unit
    static u32 GetIndex(u32 x, u32 z) { return (x - UNIT_ORIGIN) / UNITS_PER_BLOCK + z * ROW_WORD_NUM - UNIT_ORIGIN * ROW_WORD_NUM; }

    // counts the set bits (count; the original calls it and Find out of line)
    DECOMP_NOINLINE u32 UpdateCount(); // 0x002FBAE4
    // counts the set bits of one block (count; the block column 0..4 and row 0..3)
    u32 UpdateCount(s32 blockX, s32 blockZ); // 0x002FE160
    // the set bit with the number (0: the first), false if there are fewer
    DECOMP_NOINLINE bool Find(Info& out, s32 number) const; // 0x002FDDAC
    // calls the function for random set bits until none is left (the function removes them)
    void DoRandom(Func func, RandomPlacerUsual* usual); // 0x002FBC74
    // the same for at most maxCount random set bits (the index of the turn in RandomPlacerUsual::currentIndex)
    void DoRandom(Func func, RandomPlacerUsual* usual, u32 maxCount); // 0x002FDBD8
    // calls the function for every set bit
    void DoEach(Func func, RandomPlacerUsual* usual) const; // 0x002FBB40
    // (name is ours) calls the function for the eight units around the one of the info until it returns true
    static bool FindNeighbor(NeighborFunc func, void* arg, const Info& info); // 0x002FF138

    // (inline) sets the bit of a unit
    void Set(u32 x, u32 z) { bits[GetIndex(x, z)] |= 1 << (x % UNITS_PER_BLOCK); }
    // (inline; name is ours) the same for a unit given in its block (0..15) and the block (0..4, 0..3)
    void SetInBlock(s32 x, s32 z, s32 blockX, s32 blockZ)
    {
        bits[(blockZ * UNITS_PER_BLOCK + z) * ROW_WORD_NUM + blockX] |= static_cast<Word>(1 << (x & (UNITS_PER_BLOCK - 1)));
    }
    // (inline; name is ours) clears the bit of a unit
    void Reset(u32 x, u32 z) { bits[GetIndex(x, z)] &= ~(1 << (x % UNITS_PER_BLOCK)); }
    // (inline; name is ours) the bit of a unit is set
    bool IsSet(u32 x, u32 z) const { return (bits[GetIndex(x, z)] & (1 << (x % UNITS_PER_BLOCK))) != 0; }
    void Remove(const Info& info)
    {
        bits[info.index] &= ~info.bit;
        count--;
    }

    // the set bits of a nibble (name is ours)
    static const u8 s_NibbleBitCounts[16];

    /* 0x000 */ Word bits[WORD_NUM];
    /* 0x280 */ s32 count;
};
ASSERT_SIZE(RandomPlacer, 0x284);

// The units of the town by what is on them, for the growth of the day change (names of the placers after libgarden).
struct RandomPlacerUsual {
    RandomPlacerUsual(); // 0x002FD0D0

    // the growth of the saplings (name is ours)
    void GrowSaplings(); // 0x002FD754

    // (inline; names are ours) the work placers, see workA / workB
    RandomPlacer& GetWorkA() { return *reinterpret_cast<RandomPlacer*>(workA); }
    RandomPlacer& GetWorkB() { return *reinterpret_cast<RandomPlacer*>(workB); }
    RandomPlacer& GetMisc() { return *reinterpret_cast<RandomPlacer*>(misc); }
    // (inline) copies the bits of a placer / adds them / keeps only the common ones
    static void CopyBits(RandomPlacer& to, const RandomPlacer& from) { std::memcpy(to.bits, from.bits, sizeof(to.bits)); }
    static void OrBits(RandomPlacer& to, const RandomPlacer& from)
    {
        for (u32 i = 0; i < RandomPlacer::WORD_NUM; i++) {
            to.bits[i] |= from.bits[i];
        }
    }
    static void AndBits(RandomPlacer& to, const RandomPlacer& from)
    {
        for (u32 i = 0; i < RandomPlacer::WORD_NUM; i++) {
            to.bits[i] &= from.bits[i];
        }
    }

    // (names are ours) a depth-first search over a group of neighboring units (eight directions), see
    // WiltSaplingsNextToLargeGroup: the units found so far and the stack of the search
    struct GroupSearch {
        // the most units of a group
        static const u32 UNIT_NUM = 13;
        // a unit of the stack: the next of the eight directions and the unit
        struct Node {
            u8 dir;
            u8 x;
            u8 z;
        };

        /* 0x00 */ u8 units[UNIT_NUM][2]; // x, z
        /* 0x1A */ Node stack[UNIT_NUM];
        /* 0x41 */ u8 depth; // the top of the stack
        /* 0x42 */ u8 unitNum;
        /* 0x43 */ u8 pad_0x43;
    };
    typedef bool (*GroupSearchFunc)(void* arg, const RandomPlacer::Info* info);
    // (name is ours) one step of the group search: checks the next direction of the top unit; a new unit of the group
    // (the function returns true for it) is marked in the work placer A and pushed; false when the search is over (the
    // stack is empty or the group is full)
    bool StepGroupSearch(GroupSearchFunc func); // 0x00315430 (Thumb)

    /* 0x0000 */ GroupSearch groupSearch;
    /* 0x0044 */ RandomPlacer rock;
    /* 0x02C8 */ RandomPlacer specialRock;
    /* 0x054C */ RandomPlacer placeable;
    /* 0x07D0 */ RandomPlacer treeSapling;
    /* 0x0A54 */ RandomPlacer cedarSapling;
    /* 0x0CD8 */ RandomPlacer palmSapling;
    /* 0x0F5C */ RandomPlacer bushSapling;
    /* 0x11E0 */ RandomPlacer bambooSapling;
    /* 0x1464 */ RandomPlacer allTreeSaplings;
    /* 0x16E8 */ RandomPlacer allTree;
    /* 0x196C */ RandomPlacer soilTree;
    /* 0x1BF0 */ RandomPlacer bush;
    /* 0x1E74 */ RandomPlacer cutTree;
    /* 0x20F8 */ RandomPlacer specialStump;
    /* 0x237C */ RandomPlacer nonFruitTree;
    /* 0x2600 */ RandomPlacer cedar;
    /* 0x2884 */ RandomPlacer xmas;
    /* 0x2B08 */ RandomPlacer fruitTree;
    /* 0x2D8C */ RandomPlacer treeGrowUp;
    /* 0x3010 */ RandomPlacer bamboo;
    /* 0x3294 */ RandomPlacer bambooShoot;
    /* 0x3518 */ RandomPlacer deadTree;
    /* 0x379C */ RandomPlacer flower;
    /* 0x3A20 */ RandomPlacer flowerForWilt;
    /* 0x3CA4 */ RandomPlacer randomFlowers;
    /* 0x3F28 */ RandomPlacer wiltedFlower;
    /* 0x41AC */ RandomPlacer usualFlower;
    /* 0x4430 */ RandomPlacer dandelions;
    /* 0x46B4 */ RandomPlacer dandelionPuffs;
    /* 0x4938 */ RandomPlacer empty;
    /* 0x4BBC */ RandomPlacer manure;
    /* 0x4E40 */ RandomPlacer specialManure;
    // (the constructor does not clear these three; the object is cleared before it)
    // (two work placers of GrowSaplings: units already taken / the saplings that are checked)
    /* 0x50C4 */ u8 workA[sizeof(RandomPlacer)];
    /* 0x5348 */ u8 workB[sizeof(RandomPlacer)];
    /* 0x55CC */ u8 misc[sizeof(RandomPlacer)];
    // the item that BuryItem buries (an item id, SvFgName::NAME_*: fossils, pitfall seeds; the constructor sets the empty
    // item 0x7FFE; name is ours)
    /* 0x5850 */ u16 buriedItem;
    /* 0x5852 */ u8 pad_0x5852[2];
    // the counts of the classification (Func10455C, names are ours)
    enum Count {
        COUNT_FOSSIL,         // buried item::KIND_BEFORE_FOSSIL
        COUNT_MUSHROOM,       // item::KIND_MUSHROOM
        COUNT_MUSH_FTR,       // item::KIND_MUSH_FTR
        COUNT_PITFALL,        // buried item::KIND_PITFALL_SEED
        COUNT_ITEM_TREE,      // item trees (NAME_TREE_ITEM, NAME_CEDAR_ITEM)
        COUNT_JACOBS_LADDER,  // FG_KIND_JACOBS_LADDER
        COUNT_NUM
    };

    /* 0x5854 */ s32 counts[COUNT_NUM];
    /* 0x586C */ s32 passedDays;
    /* 0x5870 */ s32 unk4;
    /* 0x5874 */ s32 flowerMax;
    /* 0x5878 */ s32 currentIndex;
    // per block column: a tree with bees (NAME_TREE_BEES, NAME_CEDAR_BEES) stands in it
    /* 0x587C */ u8 hasBeeTreeColumn[RandomPlacer::BLOCK_COLUMN_NUM];
    // per block (5 x 4): the block is one where shells are placed (IsShellBlock); cleared by a Jacob's ladder
    /* 0x5881 */ u8 isShellBlock[RandomPlacer::BLOCK_COLUMN_NUM][RandomPlacer::BLOCK_ROW_NUM];
    // per block: a tree with money (NAME_TREE_MONEY_1/2, NAME_CEDAR_MONEY_1/2) stands in it
    /* 0x5895 */ u8 hasMoneyTree[RandomPlacer::BLOCK_COLUMN_NUM][RandomPlacer::BLOCK_ROW_NUM];
    // it rained (the island: rain or snow) on the last day, all flowers count as watered
    /* 0x58A9 */ u8 isRained;
    // a rafflesia was kept because the byte 0x00A15B1C is 4
    /* 0x58AA */ u8 isRafflesiaKept;
    // a rock with an ore stands in the town (ResetRock); else PlaceOreRock places one (name is ours)
    /* 0x58AB */ u8 hasOreRock;
};
ASSERT_SIZE(RandomPlacerUsual::GroupSearch, 0x44);
ASSERT_SIZE(RandomPlacerUsual, 0x58AC);

// (Thumb; names are ours) the function of every item unit of the town / the island: the item, the argument, its block,
// the unit in the block and the block
typedef void (*FieldItemFunc)(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z, s32 blockX, s32 blockZ);
// calls the function for every unit of the item blocks of the town (5 x 4 blocks of 16 x 16)
void ForEachTownItem(FieldItemFunc func, void* arg); // 0x002FAF04
// calls the function for every unit of the item blocks of the island (2 x 2; the original passes only the first five
// arguments)
void ForEachIslandItem(FieldItemFunc func, void* arg); // 0x002FEDC4
// (ARM) the block (x, z) of a field is one where shells are placed: its acre is of the kinds 11..13 (Func6060F8) or
// 36/40 (Func6060E8)
bool IsShellBlock(s32 blockX, s32 blockZ, FieldName field); // 0x002FF8AC
// (name is ours) places a random shell (the kinds of the season, see 0x00953C08) on the unit, over the network in
// multiplayer; the function of PlaceShells
void PlaceShell(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00104468 (Thumb)
// the units for PlaceShells
extern RandomPlacer g_ShellPlacer;
// places shells on empty units of the block (field, x, z) that are inside its area (FdInfo::HasFlag08) until there are
// minNum (at most maxNum new ones) and removes the shells outside the area that are not on attribute flag 02
void PlaceShells(FieldName field, s32 blockX, s32 blockZ, u32 maxNum, u32 minNum); // 0x002FF920

// (ARM; name is ours) 10 in a dream town (netgame::TYPE_DREAM), 11 without an own player, else the byte g_Unk954F88 (the
// special state of the town, see fgobj::IsTownState); PlaceShell picks its shell table with it
u8 GetTownStateOrDefault(); // 0x002FC1A4
// (ARM; name is ours) the cumulative chances in percent of the ten shells of PlaceShell (Func1AD37C with the group 24) for
// the town state 7 / other states / the town state 6
extern const u32* const g_ShellTables[3];
// (ARM; name is ours) the FgKind is one of the flowers that can breed (FG_KIND_TULIP .. FG_KIND_ROSE, FG_KIND_CARNATION,
// FG_KIND_LILY, FG_KIND_VIOLET; not the golden rose and Jacob's ladder); should be a static member of SvFgName
bool IsBreedingFlowerFgKind(u8 fgKind); // 0x002FCF34
