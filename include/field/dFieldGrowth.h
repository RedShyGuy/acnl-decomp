#pragma once

#include "decomp.h"
#include "Other/dRandomPlacer.h"
#include "Sv/dSvFgName.h"

struct SvFgBlock;
class Field;
struct SvTownDayInfo;

// The growth of the field items at the day change (Thumb, 0x104468..0x106994 and 0x114E28..0x1162xx; all names are ours).

// the units for the things of Bunny Day (event::EVENT_ID_BUNNY_DAY), once a year per player (UpdateFieldDay)
struct BunnyDayPlacer {
    // the placers (names are ours)
    enum Placer {
        PLACER_EMPTY,      // empty units where Func2FE848 allows a buried earth egg
        PLACER_TREE,       // trees and cedars without anything and with money (for the eggs in trees)
        PLACER_ROCK,       // (a copy of PLACER_EMPTY without units at the edge or next to PLACER_ATTRIBUTE /
                           // PLACER_2FE8D8, for the egg rocks)
        PLACER_ATTRIBUTE,  // units of FdInfo::IsAttribute02_03_04_A2_A5_F8
        PLACER_2FE8D8,     // field objects of SvFgName::Func2FE8D8
        PLACER_GROWN_TREE, // grown trees (the two units in front of them are removed from PLACER_EMPTY)
        PLACER_NUM
    };
    // the things that are already there
    enum Count {
        COUNT_EARTH_EGG, // buried NAME_EARTH_EGG
        COUNT_TREE_EGG,  // NAME_TREE_EGG_0075, NAME_CEDAR_EGG
        COUNT_EGG_ROCK,  // SvFgName::IsEggRock
        COUNT_NUM
    };

    // (inline in UpdateFieldDay)
    BunnyDayPlacer()
    {
        for (u32 i = 0; i < COUNT_NUM; i++) {
            counts[i] = 0;
        }
    }

    /* 0x000 */ RandomPlacer placers[PLACER_NUM];
    /* 0xF18 */ s32 counts[COUNT_NUM];
};
ASSERT_SIZE(BunnyDayPlacer, 0xF24);

// (inline in UpdateFieldDay) like RandomPlacer::DoRandom, but stops when the function returns true
typedef bool (*RandomPlacerBoolFunc)(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info);

// the item functions (FieldItemFunc) and the placer functions of UpdateFieldDay (Thumb; meanings still to be named)
void Func10596C(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z, s32 blockX, s32 blockZ); // 0x0010596C
void Func106258(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z, s32 blockX, s32 blockZ); // 0x00106258
void Func105A60(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z, s32 blockX, s32 blockZ); // 0x00105A60
void Func105C38(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z, s32 blockX, s32 blockZ); // 0x00105C38
void Func10455C(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z, s32 blockX, s32 blockZ); // 0x0010455C
void Func104B28(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z, s32 blockX, s32 blockZ); // 0x00104B28
void Func105BF0(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z, s32 blockX, s32 blockZ); // 0x00105BF0
void Func105D98(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00105D98
void Func1060E8(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x001060E8
void Func105E90(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00105E90
void Func105E34(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00105E34
void Func106090(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00106090
bool Func115AA4(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00115AA4
void Func114FA8(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00114FA8

// (ARM, in another part; should be a member of SvFgName) the item is a manure (item::KIND_MANURE) with one of the flag bits
// 0..13 set
bool IsManureWithFlags(const SvFgName* item); // 0x00769604

// the placer functions of RandomPlacerUsual::GrowSaplings (Thumb, names are ours)
// the plant grows up to min(passed days, 4) stages (a bamboo shoot one less) by ParamFgEntry::unk_0x0, the grown fruit
// counts in the census
void GrowPlant(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00115358
// a bamboo whose counter (Func6BA788) has run out may spread (SpreadBamboo); the counter stays until it could
void GrowBamboo(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00115B50
// a dead tree next to a buried manure becomes a tree of the town fruit
void ReviveDeadTree(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00115BAC
// (DoEach) a bush sapling wilts with 15 or more grown trees, saplings and bushes within three units; it stays in the work
// placer if they are 15 or more together with the bush saplings
void FilterCrowdedBushSapling(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116374
// (DoRandom) the bush sapling wilts if the plants within three units (all four counts) are 15 or more
void WiltCrowdedBushSapling(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116648
// (DoEach) the units of groups (trees, bushes, stumps and saplings) of fewer than 13 units leave the placer
void RemoveSmallSaplingGroup(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x001163B8
// (DoRandom) a sapling of a group of 13 or more units wilts; else the group leaves the placer
void WiltSaplingOfLargeGroup(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116690
// the cedar sapling wilts at the edge, in the two southern block rows, without attribute 2, on sand or next to a placeable
// unit, rock, tree or stump
void CheckCedarSapling(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116564
// the palm sapling wilts at the edge, without attribute 2, off the sand or next to a placeable unit, rock, tree or stump
void CheckPalmSapling(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116870
// (the pattern s_SaplingPattern: 2) the saplings around the unit wilt
void WiltSaplingsAroundPattern2(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x001165CC
// (DoRandom) the sapling wilts with 9 or more grown trees and saplings within three units
void WiltCrowdedSapling(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116608
// the fruit of a fruit tree grows (faster next to a manure / special manure); fruit that became ripe counts in the census
void GrowTreeFruit(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116AF0
// the census of the fruit grown on a tree (the town fruit: AddFruitGrownTotal and AddPerfectFruitGrownTotal, three fruits
// of which the perfect ones; other fruit: AddFruitsGrownOnTheBeachTotal, three or two for palm trees)
void CountGrownFruit(const SvFgName* tree); // 0x001059B0

// the growth of the saplings (Thumb, names are ours)
void Func115134(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00115134
void Func116218(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116218
void Func116278(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116278
void Func1162D8(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x001162D8
void Func116318(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116318
void Func116338(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116338
// the bush sapling of the unit wilts (RandomPlacerUsual::bushSapling)
void WiltBushSapling(RandomPlacerUsual& usual, const RandomPlacer::Info& info); // 0x003159AC
// a tree, cedar, palm or bamboo sapling of the unit wilts; false if there is none
bool WiltSapling(RandomPlacerUsual& usual, const RandomPlacer::Info& info); // 0x00315A18
void WiltCedarSapling(RandomPlacerUsual& usual, const RandomPlacer::Info& info); // 0x00316030
void WiltPalmSapling(RandomPlacerUsual& usual, const RandomPlacer::Info& info); // 0x003160B0
// counts the units within three units around the one of the info (in the item part) with a grown tree, a sapling, a bush
// and a bush sapling (each unit counts once, in this order)
void CountPlantsAround(RandomPlacerUsual& usual, const RandomPlacer::Info& info, u32* counts); // 0x00315C38
// (FindNeighbor of Func115134) the unit is a grown tree, a bush or a stump that is not in the work placer A yet: searches
// its group (RandomPlacerUsual::StepGroupSearch, at most 13 units); with 12 or more units the saplings next to every unit
// of the group wilt (true)
bool WiltSaplingsNextToLargeGroup(void* arg, const RandomPlacer::Info* info); // 0x001159D4

// (names are ours) the flower breeding: a random flower of the placer (it leaves the placer) breeds with a random neighbor of
// the same FgKind on the same ground that is still in the placer; the child (SvFgName::BreedFlower) appears on a random
// empty unit (attribute not 0, same ground) around one of the two, the partner leaves the placer
void BreedFlowerPair(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00115608
// (inline in BreedFlowerPair) the candidate units and their field items
struct FlowerBreedingUnits {
    static const u32 UNIT_NUM = 16;

    // adds the neighbors of the unit (eight directions, inside the item part) that are in the placer, on the same ground and
    // of the FgKind
    void AddPartners(const RandomPlacer::Info& info, const RandomPlacer& placer, Field* field, u8 fgKind); // 0x00106DA0
    // adds the empty units around the center (attribute not 0, same ground as the center) except the other unit; without
    // isFirst no unit twice
    void AddEmptyUnits(const RandomPlacer::Info& center, const RandomPlacer::Info& other, Field* field, bool isFirst); // 0x00315328

    /* 0x000 */ RandomPlacer::Info infos[UNIT_NUM];
    /* 0x140 */ SvFgName names[UNIT_NUM];
    /* 0x180 */ s32 num;
};
ASSERT_SIZE(FlowerBreedingUnits, 0x184);

// the placer functions of GrowTownField that are not in an unnamed namespace (Thumb, names are ours)
// a flower wilts with its chance per day of the step (it moves to randomFlowers)
void WiltFlower(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00115160
// a random weed on the unit
void PlaceRandomWeed(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00115B00
// dandelions become dandelion puffs with DANDELION_PUFF_CHANCE per day of the step
void TurnDandelionToPuff(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x001164B8
// the item of the unit disappears with a chance of 50 percent
void RemoveItemByChance(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116530
// dandelions appear with DANDELION_CHANCE per day of the step
void PlaceDandelions(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116790
// marks the unit south of the one of the info and the units west and east of both in the misc placer
void MarkSouthAndSideUnits(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x001168D0
// a rafflesia next to a special manure
void PlaceRafflesia(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116994
// a rock that breaks into an ore (one only)
void PlaceOreRock(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info); // 0x00116A10

// (ARM, in src/Other/dHelpers31.cpp; name is ours) SvFgName::s_BaseColorFlowers
const u16* GetBaseColorFlowers(); // 0x00314AF4
