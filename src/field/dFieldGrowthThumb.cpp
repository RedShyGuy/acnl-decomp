#include "field/dFieldGrowth.h"

#include <string.h>

#include "Bs/dBsGrowUp.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadNew.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvDayChangeB.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvTown.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/field_Extern.h"
#include "fgobj/dDirectPlacePacket.h"
#include "fgobj/fgobj_Api.h"
#include "fgobj/fgobj_Extern.h"
#include "fgobj/dPlace.h"
#include "Item/item_Api.h"
#include "netgame/netgame_Api.h"
#include "Other/dHelpers2F.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Api.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameSet.h"
#include "weather/weather_Api.h"

// The growth of the field items at the day change (Thumb; names are ours).

namespace {
// (inline) BsGrowUp::s_CurrentField; the original addresses it over the address of the byte in front of it
// (s_Unknown953BAC), as ARMCC does for the variables of one file
inline FieldName& CurrentFieldName()
{
    return *reinterpret_cast<FieldName*>(&BsGrowUp::s_Unknown953BAC + 1);
}
// the size of the heap of the growth objects
const u32 GROW_UP_HEAP_SIZE = 0x7800;
// the shells of a block (PlaceShells)
const u32 SHELL_NUM_MAX = 2;
const u32 SHELL_NUM_MIN = 2;
// the things of Bunny Day per placer
const u32 BUNNY_DAY_NUM_0 = 15;
const u32 BUNNY_DAY_NUM_1 = 10;
const u32 BUNNY_DAY_NUM_2 = 10;
// the salts of SeedDayRandom
const u32 SALT_BUNNY_DAY = 0x224B;
const u32 SALT_GROWTH = 0x224C;
// the flowers that are picked at random each day
const u32 RANDOM_FLOWER_NUM = 5;
// the units of a group of trees, bushes and stumps from which the saplings next to it wilt
const u32 LARGE_GROUP_UNIT_NUM = 12;
// the most growth stages of a plant in one day change (GrowPlant)
const u32 GROW_STAGE_MAX = 4;
// the fruits of a fruit tree / a palm tree that has grown its fruit
const s32 FRUIT_NUM = 3;
const s32 PALM_FRUIT_NUM = 2;
// the plants within three units from which a bush sapling wilts (WiltCrowdedBushSapling)
const u32 CROWDED_PLANT_NUM = 15;
// the chance in percent per day that dandelions become dandelion puffs
const s32 DANDELION_PUFF_CHANCE = 30;
// the chance in percent per day that dandelions appear (PlaceDandelions)
const s32 DANDELION_CHANCE = 20;
// the end of the words of the two northern block rows (cedar saplings)
const u32 CEDAR_WORD_END = RandomPlacer::ROW_WORD_NUM * RandomPlacer::UNITS_PER_BLOCK * 2;

// (inline) the heap of the growth objects
inline void CreateGrowUpHeap()
{
    BsGrowUp::s_pHeap = sead::ExpHeap::create(GROW_UP_HEAP_SIZE, sead::SafeStringBase<char>("GrowUpHeap"),
                                              HeapInit::s_pWorkHeap, sead::Heap::HEAP_DIRECTION_FORWARD, false);
}

inline void DestroyGrowUpHeap()
{
    if (BsGrowUp::s_pHeap != NULL) {
        BsGrowUp::s_pHeap->destroy();
        BsGrowUp::s_pHeap = NULL;
    }
}

// (inline) an object on the heap of the growth objects, cleared before its constructor
template <typename T>
inline T* NewCleared()
{
    void* buffer = ::operator new(sizeof(T), BsGrowUp::s_pHeap, 4);
    std::memset(buffer, 0, sizeof(T));
    return new (buffer) T();
}

// (inline) adds the bits of another placer
inline void OrBits(RandomPlacer& placer, const RandomPlacer& other)
{
    for (u32 i = 0; i < RandomPlacer::WORD_NUM; i++) {
        placer.bits[i] |= other.bits[i];
    }
}

// (inline) like RandomPlacer::DoRandom without a limit, but stops when the function returns true
inline void DoRandomUntil(RandomPlacer& placer, RandomPlacerBoolFunc func, RandomPlacerUsual* usual)
{
    placer.UpdateCount();
    while (placer.count > 0) {
        RandomPlacer::Info info;
        if (placer.Find(info, Func2FC2EC(placer.count)) && func(*usual, placer, info)) {
            break;
        }
    }
}

// (inline) the things of Bunny Day, once a year per player
inline void PlaceBunnyDayThings(const nn::fnd::DateTimeParameters* last)
{
    SeedDayRandom(last, SALT_BUNNY_DAY);
    CreateGrowUpHeap();
    BunnyDayPlacer* placer = NewCleared<BunnyDayPlacer>();
    RandomPlacerUsual* arg = reinterpret_cast<RandomPlacerUsual*>(placer);
    CurrentFieldName() = FIELD_NAME_TOWN;
    ForEachTownItem(Func105A60, placer);
    placer->placers[BunnyDayPlacer::PLACER_GROWN_TREE].DoEach(Func105D98, arg);
    placer->placers[BunnyDayPlacer::PLACER_ATTRIBUTE].DoEach(Func105D98, arg);
    if (static_cast<u32>(placer->counts[BunnyDayPlacer::COUNT_EARTH_EGG]) < BUNNY_DAY_NUM_0) {
        placer->placers[BunnyDayPlacer::PLACER_EMPTY].DoRandom(Func1060E8, NULL, BUNNY_DAY_NUM_0 - placer->counts[BunnyDayPlacer::COUNT_EARTH_EGG]);
    }
    if (static_cast<u32>(placer->counts[BunnyDayPlacer::COUNT_TREE_EGG]) < BUNNY_DAY_NUM_1) {
        placer->placers[BunnyDayPlacer::PLACER_TREE].DoRandom(Func105E90, NULL, BUNNY_DAY_NUM_1 - placer->counts[BunnyDayPlacer::COUNT_TREE_EGG]);
    }
    std::memcpy(placer->placers[BunnyDayPlacer::PLACER_ROCK].bits, placer->placers[BunnyDayPlacer::PLACER_EMPTY].bits,
                sizeof(placer->placers[BunnyDayPlacer::PLACER_ROCK].bits));
    placer->placers[BunnyDayPlacer::PLACER_ROCK].DoEach(Func105E34, arg);
    if (static_cast<u32>(placer->counts[BunnyDayPlacer::COUNT_EGG_ROCK]) < BUNNY_DAY_NUM_2) {
        placer->placers[BunnyDayPlacer::PLACER_ROCK].DoRandom(Func106090, NULL, BUNNY_DAY_NUM_2 - placer->counts[BunnyDayPlacer::COUNT_EGG_ROCK]);
    }
    DestroyGrowUpHeap();
}
} // namespace

// 0x001063FC (name is ours)
void UpdateFieldDay(bool isWhilePlaying, s32 days, const nn::fnd::DateTimeParameters* today,
                    const nn::fnd::DateTimeParameters* last, bool isFirst)
{
    if (days != 0) {
        SvTownDayInfo& dayInfo = GetGardenData()->townData.dayInfo;
        if (dayInfo.HasFlag(SvTownDayInfo::FLAG_RAINED_TODAY)) {
            dayInfo.SetFlag(SvTownDayInfo::FLAG_RAINED_YESTERDAY);
        } else {
            dayInfo.ClearFlag(SvTownDayInfo::FLAG_RAINED_YESTERDAY);
        }
        dayInfo.ClearFlag(SvTownDayInfo::FLAG_RAINED_TODAY);
        dayInfo.ClearFlag(SvTownDayInfo::FLAG_UNKNOWN_8);
        dayInfo.ClearFlag(SvTownDayInfo::FLAG_UNKNOWN_10);
        dayInfo.ClearFlag(SvTownDayInfo::FLAG_UNKNOWN_20);
        dayInfo.ClearFlag(SvTownDayInfo::FLAG_UNKNOWN_40);
    }
    if (isFirst) {
        days = 1;
    }
    if (days != 0) {
        ForEachTownItem(Func10596C, NULL);
        ForEachIslandItem(Func10596C, NULL);
    }
    if (isWhilePlaying || isFirst) {
        BsGrowUp::s_ShellBlockNum = 0;
        for (u32 z = 0; z < RandomPlacer::BLOCK_ROW_NUM; z++) {
            for (u32 x = 0; x < RandomPlacer::BLOCK_COLUMN_NUM; x++) {
                if (IsShellBlock(x + 1, z + 1, FIELD_NAME_TOWN)) {
                    PlaceShells(FIELD_NAME_TOWN, x + 1, z + 1, SHELL_NUM_MAX, SHELL_NUM_MIN);
                    BsGrowUp::s_ShellBlockNum++;
                }
            }
        }
        for (s32 z = 0; z < 2; z++) {
            for (s32 x = 0; x < 2; x++) {
                PlaceShells(FIELD_NAME_LOBBY_ISLAND, x + 1, z + 1, SHELL_NUM_MAX, SHELL_NUM_MIN);
            }
        }
    }
    // (not from December 15 to January 3)
    if (!((today->month >= 12 && today->day >= 15) || (today->month <= 1 && today->day <= 3))) {
        ForEachTownItem(Func106258, NULL);
    }
    const s32 year = today->year;
    if (!event::IsActive(event::EVENT_ID_BUNNY_DAY)) {
        ForEachTownItem(Func105C38, NULL);
    } else {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && player->bunnyDayYear != year) {
            player->bunnyDayYear = year;
            PlaceBunnyDayThings(last);
        }
    }
    if (days > 0) {
        GrowTownField(days, today, last, isFirst);
        CreateGrowUpHeap();
        RandomPlacerUsual* usual = NewCleared<RandomPlacerUsual>();
        CurrentFieldName() = FIELD_NAME_LOBBY_ISLAND;
        usual->passedDays = days;
        const weather::Weather weather = weather::GetIslandWeather(*last);
        usual->isRained = (weather == weather::WEATHER_RAIN || weather == weather::WEATHER_HEAVY_RAIN ||
                             weather == weather::WEATHER_SNOW || weather == weather::WEATHER_HEAVY_SNOW)
                                ? 1
                                : 0;
        SvTownDataUnk1CA92* island = &GetGardenData()->townData.unk_0x1CA92;
        for (s32 blockZ = 0; blockZ < 2; blockZ++) {
            for (s32 blockX = 0; blockX < 2; blockX++) {
                SvFgBlock* block = island->GetItemBlock(blockX, blockZ);
                if (block == NULL) {
                    continue;
                }
                SvFgName* item = block->GetFg(0, 0);
                for (s32 z = 0; z < static_cast<s32>(RandomPlacer::UNITS_PER_BLOCK); z++) {
                    for (s32 x = 0; x < static_cast<s32>(RandomPlacer::UNITS_PER_BLOCK); x++) {
                        Func10455C(item, usual, block, x, z, blockX, blockZ);
                        item++;
                    }
                }
            }
        }
        std::memcpy(usual->allTreeSaplings.bits, usual->treeSapling.bits, sizeof(usual->allTreeSaplings.bits));
        OrBits(usual->allTreeSaplings, usual->cedarSapling);
        OrBits(usual->allTreeSaplings, usual->palmSapling);
        OrBits(usual->allTreeSaplings, usual->bambooSapling);
        SeedDayRandom(last, SALT_GROWTH);
        usual->GrowSaplings();
        usual->usualFlower.DoRandom(BreedFlowerPair, usual, RANDOM_FLOWER_NUM);
        DoRandomUntil(usual->usualFlower, Func115AA4, usual);
        usual->manure.DoEach(Func114FA8, usual);
        DestroyGrowUpHeap();
    }
    if (days != 0) {
        ForEachTownItem(Func104B28, NULL);
        u16 num = 0;
        ForEachTownItem(Func105BF0, &num);
        GetGardenData()->townData.dayInfo.unk_0xE = num;
    }
    GetGardenData()->townData.dayInfo.UpdateBunnyDayFlag();
}

// 0x00104468 (name is ours)
void PlaceShell(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    SvFgName item;
    const u8 state = GetTownStateOrDefault();
    u32 table = 1;
    if (state == 6) {
        table = 2;
    } else if (state == 7) {
        table = 0;
    }
    const u32* chances = g_ShellTables[table];
    const s32 random = Func2FC2EC(100);
    u32 i;
    for (i = 0; i < 10; i++) {
        if (chances[i] > static_cast<u32>(random)) {
            break;
        }
    }
    {
        SvFgNameSet set;
        set.SetupFgNameSet(item::GROUP_SHELLS);
        item = Func1AD37C(i, &set);
    }
    if (netgame::IsMultiplePlayer()) {
        const u8 stage = Func6F9FE4(CurrentFieldName());
        fgobj::DirectPlacePacket packet;
        packet.Set(SvFgName(item), info.x, info.z, static_cast<stage::Name>(stage));
        packet.Send();
    }
    BsGrowUp::GetCurrentField()->PlaceItem(item, info.x, info.z, 0);
    fgobj::ResetFieldBit(info.x, info.z);
}

// 0x0010455C (name is ours)
void Func10455C(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z, s32 blockX, s32 blockZ)
{
    RandomPlacerUsual* usual = static_cast<RandomPlacerUsual*>(arg);
    const s32 unitX = blockX * RandomPlacer::UNITS_PER_BLOCK + RandomPlacer::UNIT_ORIGIN + x;
    const s32 unitZ = blockZ * RandomPlacer::UNITS_PER_BLOCK + RandomPlacer::UNIT_ORIGIN + z;
    if (FdInfo::IsAttribute02_03_04_A2_A5_F8(unitX, unitZ, CurrentFieldName())) {
        usual->placeable.SetInBlock(x, z, blockX, blockZ);
        return;
    }
    if (item->IsEmpty()) {
        usual->empty.SetInBlock(x, z, blockX, blockZ);
        return;
    }
    if (item->IsUsual()) {
        switch (item->GetKind()) {
        case item::KIND_BEFORE_FOSSIL:
            if (item->IsBuried()) {
                usual->counts[RandomPlacerUsual::COUNT_FOSSIL]++;
            }
            break;
        case item::KIND_MUSHROOM:
            usual->counts[RandomPlacerUsual::COUNT_MUSHROOM]++;
            break;
        case item::KIND_MUSH_FTR:
            usual->counts[RandomPlacerUsual::COUNT_MUSH_FTR]++;
            break;
        case item::KIND_PITFALL_SEED:
            if (item->IsBuried()) {
                usual->counts[RandomPlacerUsual::COUNT_PITFALL]++;
            }
            break;
        case item::KIND_MANURE:
            if (item->IsBuried()) {
                usual->manure.SetInBlock(x, z, blockX, blockZ);
                if (IsManureWithFlags(item)) {
                    usual->specialManure.SetInBlock(x, z, blockX, blockZ);
                }
            }
            break;
        default:
            if (item->IsName(SvFgName::NAME_BAMBOO_SHOOT) && item->IsBuried()) {
                SvFgName bamboo(static_cast<SvFgName::ID>(SvFgName::NAME_BAMBOO_GROWING_1));
                block->SetFg(bamboo, x, z);
                if (usual->passedDays > 1) {
                    usual->bambooSapling.SetInBlock(x, z, blockX, blockZ);
                    usual->bambooShoot.SetInBlock(x, z, blockX, blockZ);
                }
            }
            break;
        }
        return;
    }
    if (!item->IsFg()) {
        return;
    }
    const u8 fgKind = item->GetFgKind();
    if (item->IsName(SvFgName::NAME_RAFFLESIA)) {
        if (g_TownEvaluation.overallRank == 4) {
            usual->isRafflesiaKept = 1;
        } else {
            SvFgName wilted(static_cast<SvFgName::ID>(SvFgName::NAME_RAFFLESIA_WILTED));
            block->SetFg(wilted, x, z);
        }
        return;
    }
    if (item->IsName(SvFgName::NAME_RAFFLESIA_WILTED) || fgKind == SvFgName::FG_KIND_WILTED_PLANT) {
        SvFgName empty(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
        block->SetFg(empty, x, z);
        usual->empty.SetInBlock(x, z, blockX, blockZ);
        return;
    }
    switch (fgKind) {
    case SvFgName::FG_KIND_ROCK:
        usual->rock.SetInBlock(x, z, blockX, blockZ);
        usual->specialRock.SetInBlock(x, z, blockX, blockZ);
        return;
    case SvFgName::FG_KIND_TREE_SAPLING:
        usual->treeSapling.SetInBlock(x, z, blockX, blockZ);
        return;
    case SvFgName::FG_KIND_CEDAR_SAPLING:
        usual->cedarSapling.SetInBlock(x, z, blockX, blockZ);
        return;
    case SvFgName::FG_KIND_PALM_SAPLING:
        usual->palmSapling.SetInBlock(x, z, blockX, blockZ);
        return;
    case SvFgName::FG_KIND_BUSH_SAPLING:
        usual->bushSapling.SetInBlock(x, z, blockX, blockZ);
        return;
    case SvFgName::FG_KIND_BAMBOO_SHOOT:
        usual->bambooSapling.SetInBlock(x, z, blockX, blockZ);
        return;
    }
    if (SvFgName::IsGrownTreeFgKind(fgKind)) {
        // (no trees on the outermost units)
        if (unitX == RandomPlacer::UNIT_ORIGIN || unitX == 95 || unitZ == RandomPlacer::UNIT_ORIGIN || unitZ == 79) {
            block->SetFg(SvFgName::s_Empty, x, z);
            return;
        }
        usual->allTree.SetInBlock(x, z, blockX, blockZ);
        if (fgKind == SvFgName::FG_KIND_TREE || fgKind == SvFgName::FG_KIND_CEDAR_TREE) {
            usual->soilTree.SetInBlock(x, z, blockX, blockZ);
        }
        if (item->IsFruitTree()) {
            usual->fruitTree.SetInBlock(x, z, blockX, blockZ);
        } else if (item->IsName(SvFgName::NAME_TREE)) {
            usual->nonFruitTree.SetInBlock(x, z, blockX, blockZ);
        } else if (item->IsName(SvFgName::NAME_CEDAR)) {
            usual->nonFruitTree.SetInBlock(x, z, blockX, blockZ);
            usual->cedar.SetInBlock(x, z, blockX, blockZ);
        } else if (item->IsName(SvFgName::NAME_TREE_ITEM) || item->IsName(SvFgName::NAME_CEDAR_ITEM)) {
            usual->counts[RandomPlacerUsual::COUNT_ITEM_TREE]++;
        } else if (item->IsName(SvFgName::NAME_TREE_MONEY_1) || item->IsName(SvFgName::NAME_TREE_MONEY_2) ||
                   item->IsName(SvFgName::NAME_CEDAR_MONEY_1) || item->IsName(SvFgName::NAME_CEDAR_MONEY_2)) {
            usual->hasMoneyTree[blockX][blockZ] = 1;
        } else if (item->IsName(SvFgName::NAME_TREE_BEES) || item->IsName(SvFgName::NAME_CEDAR_BEES)) {
            usual->hasBeeTreeColumn[blockX] = 1;
        } else if (item->IsName(SvFgName::NAME_CEDAR_XMAS)) {
            usual->xmas.SetInBlock(x, z, blockX, blockZ);
        } else if (item->IsName(SvFgName::NAME_BAMBOO)) {
            usual->bamboo.SetInBlock(x, z, blockX, blockZ);
        } else if (item->IsName(SvFgName::NAME_DEAD_PERFECT_TREE)) {
            usual->deadTree.SetInBlock(x, z, blockX, blockZ);
        }
        return;
    }
    if (fgKind == SvFgName::FG_KIND_BUSH) {
        usual->bush.SetInBlock(x, z, blockX, blockZ);
    } else if (fgKind == SvFgName::FG_KIND_STUMP_OR_CUT_TREE) {
        usual->cutTree.SetInBlock(x, z, blockX, blockZ);
        if (item->IsPatternedStump()) {
            usual->specialStump.SetInBlock(x, z, blockX, blockZ);
        }
    } else if (fgKind == SvFgName::FG_KIND_DANDELION) {
        if (item->IsName(SvFgName::NAME_DANDELIONS_00CA)) {
            usual->dandelions.SetInBlock(x, z, blockX, blockZ);
        } else {
            usual->dandelionPuffs.SetInBlock(x, z, blockX, blockZ);
        }
    } else if (SvFgName::IsFlowerFgKind(fgKind)) {
        if (fgKind == SvFgName::FG_KIND_JACOBS_LADDER) {
            usual->counts[RandomPlacerUsual::COUNT_JACOBS_LADDER]++;
            usual->isShellBlock[blockX][blockZ] = 0;
        }
        if (usual->isRained || item->IsWatered()) {
            usual->flower.SetInBlock(x, z, blockX, blockZ);
            if (IsBreedingFlowerFgKind(fgKind)) {
                usual->usualFlower.SetInBlock(x, z, blockX, blockZ);
            }
        } else {
            usual->flowerForWilt.SetInBlock(x, z, blockX, blockZ);
        }
    } else if (fgKind == SvFgName::FG_KIND_WILTED_FLOWER) {
        if (usual->isRained || item->IsWatered()) {
            // (a watered wilted flower revives)
            usual->wiltedFlower.SetInBlock(x, z, blockX, blockZ);
            s32 name = item::GetParamFgEntry(*item)->nextFg;
            if (name >= 254) {
                name = 0;
            }
            SvFgName revived(*item);
            revived.SetName(name);
            block->SetFg(revived, x, z);
            if (name == SvFgName::NAME_GOLD_ROSES_00BA) {
                GetCensus()->AddGoldenRosesCreatedTotal(1);
            }
        } else {
            usual->randomFlowers.SetInBlock(x, z, blockX, blockZ);
        }
    }
}

// 0x00104B28 (name is ours)
void Func104B28(SvFgName* item, void*, SvFgBlock* block, s32 x, s32 z, s32, s32)
{
    SvFgName copy(*item);
    copy.Func6BC70C();
    block->SetFg(copy, x, z);
}

// 0x0010596C (name is ours)
void Func10596C(SvFgName* item, void*, SvFgBlock* block, s32 x, s32 z, s32, s32)
{
    if (item->IsName(SvFgName::NAME_HOLE)) {
        SvFgName empty(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
        if (item->IsWatered()) {
            empty.SetWatered();
        }
        block->SetFg(empty, x, z);
    }
}

// 0x00105A60 (name is ours)
void Func105A60(SvFgName* item, void* arg, SvFgBlock*, s32 x, s32 z, s32 blockX, s32 blockZ)
{
    BunnyDayPlacer* placer = static_cast<BunnyDayPlacer*>(arg);
    const s32 unitX = blockX * RandomPlacer::UNITS_PER_BLOCK + RandomPlacer::UNIT_ORIGIN + x;
    const s32 unitZ = blockZ * RandomPlacer::UNITS_PER_BLOCK + RandomPlacer::UNIT_ORIGIN + z;
    if (FdInfo::IsAttribute02_03_04_A2_A5_F8(unitX, unitZ, FIELD_NAME_TOWN)) {
        placer->placers[BunnyDayPlacer::PLACER_ATTRIBUTE].SetInBlock(x, z, blockX, blockZ);
        return;
    }
    if (item->IsEmpty()) {
        if (Func2FE848(unitX, unitZ, FIELD_NAME_TOWN)) {
            placer->placers[BunnyDayPlacer::PLACER_EMPTY].SetInBlock(x, z, blockX, blockZ);
        }
        return;
    }
    if (item->IsUsual()) {
        if (item->IsBuried() && item->IsName(SvFgName::NAME_EARTH_EGG)) {
            placer->counts[BunnyDayPlacer::COUNT_EARTH_EGG]++;
        }
        return;
    }
    if (!item->IsFg()) {
        return;
    }
    if (item->Func2FE8D8()) {
        placer->placers[BunnyDayPlacer::PLACER_2FE8D8].SetInBlock(x, z, blockX, blockZ);
    }
    if (item->IsEggRock()) {
        placer->counts[BunnyDayPlacer::COUNT_EGG_ROCK]++;
        return;
    }
    if (item->IsName(SvFgName::NAME_TREE_EGG_0075) || item->IsName(SvFgName::NAME_CEDAR_EGG)) {
        placer->counts[BunnyDayPlacer::COUNT_TREE_EGG]++;
    }
    if (item->IsName(SvFgName::NAME_TREE) || item->IsName(SvFgName::NAME_CEDAR) ||
        item->IsName(SvFgName::NAME_TREE_MONEY_1) || item->IsName(SvFgName::NAME_TREE_MONEY_2) ||
        item->IsName(SvFgName::NAME_CEDAR_MONEY_1) || item->IsName(SvFgName::NAME_CEDAR_MONEY_2)) {
        placer->placers[BunnyDayPlacer::PLACER_TREE].SetInBlock(x, z, blockX, blockZ);
    }
    if (item->IsGrownTree()) {
        placer->placers[BunnyDayPlacer::PLACER_GROWN_TREE].SetInBlock(x, z, blockX, blockZ);
    }
}

// 0x00105BCC (name is ours)
void Func105BCC(SvFgName* item, void*, SvFgBlock* block, s32 x, s32 z, s32, s32)
{
    if (item->GetFgKind() == SvFgName::FG_KIND_WEED) {
        block->SetFg(SvFgName::s_Empty, x, z);
    }
}

// 0x00105BF0 (name is ours)
void Func105BF0(SvFgName* item, void* arg, SvFgBlock*, s32, s32, s32, s32)
{
    if (item->GetFgKind() == SvFgName::FG_KIND_WEED) {
        (*static_cast<u16*>(arg))++;
    }
}

// 0x00105C38 (name is ours)
void Func105C38(SvFgName* item, void*, SvFgBlock* block, s32 x, s32 z, s32, s32)
{
    if (item->IsEggRock() || (item->IsName(SvFgName::NAME_EARTH_EGG) && item->IsBuried())) {
        block->SetFg(SvFgName::s_Empty, x, z);
    } else if (item->IsName(SvFgName::NAME_TREE_EGG_0075)) {
        SvFgName tree(static_cast<SvFgName::ID>(SvFgName::NAME_TREE));
        block->SetFg(tree, x, z);
    } else if (item->IsName(SvFgName::NAME_CEDAR_EGG)) {
        SvFgName cedar(static_cast<SvFgName::ID>(SvFgName::NAME_CEDAR));
        block->SetFg(cedar, x, z);
    }
}

// 0x00105D98 (name is ours)
void Func105D98(RandomPlacerUsual& usual, RandomPlacer&, const RandomPlacer::Info& info)
{
    RandomPlacer& placer = reinterpret_cast<BunnyDayPlacer&>(usual).placers[BunnyDayPlacer::PLACER_EMPTY];
    u32 z = info.z - 2;
    if (z >= RandomPlacer::UNIT_ORIGIN) {
        placer.Reset(info.x, z);
    }
    z++;
    if (z >= RandomPlacer::UNIT_ORIGIN) {
        placer.Reset(info.x, z);
    }
}

// 0x00105DE8 (name is ours)
bool Func105DE8(SvFgName* item, void*, SvFgBlock* block, s32 x, s32 z)
{
    if (!item->IsName(SvFgName::NAME_RAFFLESIA)) {
        return false;
    }
    block->SetFg(SvFgName::s_Empty, x, z);
    return true;
}

namespace {
// 0x001061E0 (name is ours) the neighbor is an attribute unit or one of Func2FE8D8 (FindNeighbor)
bool IsBunnyDayBlockedNeighbor(void* arg, const RandomPlacer::Info* info)
{
    BunnyDayPlacer* placer = static_cast<BunnyDayPlacer*>(arg);
    return (placer->placers[BunnyDayPlacer::PLACER_ATTRIBUTE].bits[info->index] & info->bit) != 0 ||
           (placer->placers[BunnyDayPlacer::PLACER_2FE8D8].bits[info->index] & info->bit) != 0;
}
} // namespace

// 0x00105E34 (name is ours)
void Func105E34(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    if (info.x == RandomPlacer::UNIT_ORIGIN || info.x == 95 || info.z == RandomPlacer::UNIT_ORIGIN || info.z == 79) {
        placer.bits[info.index] &= ~info.bit;
        return;
    }
    if (RandomPlacer::FindNeighbor(IsBunnyDayBlockedNeighbor, &usual, info) ||
        GetAttribute95EA3DAt(info.x, info.z, CurrentFieldName()) != 2) {
        placer.bits[info.index] &= ~info.bit;
    }
}

// 0x00105E90 (name is ours)
void Func105E90(RandomPlacerUsual&, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return;
    }
    if (field->GetFg(info.x, info.z, 0)->GetFgKind() == SvFgName::FG_KIND_TREE) {
        SvFgName egg(static_cast<SvFgName::ID>(SvFgName::NAME_TREE_EGG_0075));
        field->PlaceItem(egg, info.x, info.z, 0);
    } else {
        SvFgName egg(static_cast<SvFgName::ID>(SvFgName::NAME_CEDAR_EGG));
        field->PlaceItem(egg, info.x, info.z, 0);
    }
}

// 0x00106090 (name is ours)
void Func106090(RandomPlacerUsual&, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return;
    }
    SvFgName rock(static_cast<SvFgName::ID>(SvFgName::NAME_ROCK_A + Func2FC2EC(5)));
    rock.Func6BA8B4();
    field->PlaceItem(rock, info.x, info.z, 0);
}

// 0x001060E8 (name is ours)
void Func1060E8(RandomPlacerUsual&, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return;
    }
    SvFgName egg(static_cast<SvFgName::ID>(SvFgName::NAME_EARTH_EGG));
    egg.SetBuried();
    field->PlaceItem(egg, info.x, info.z, 0);
}

// 0x0010613C
void SpoilTownTurnip(SvFgName* item, void*, SvFgBlock* block, s32 x, s32 z, s32, s32)
{
    if (item->GetKind() == item::KIND_KABU) {
        SvFgName spoiled(*item);
        spoiled.SetName(SvFgName::NAME_SPOILED_TURNIPS);
        block->SetFg(spoiled, x, z);
    }
}

// 0x00106258 (name is ours)
void Func106258(SvFgName* item, void*, SvFgBlock* block, s32 x, s32 z, s32, s32)
{
    if (item->IsName(SvFgName::NAME_CEDAR_XMAS)) {
        SvFgName cedar(static_cast<SvFgName::ID>(SvFgName::NAME_CEDAR));
        block->SetFg(cedar, x, z);
    }
}

// 0x00114FA8 (name is ours)
void Func114FA8(RandomPlacerUsual&, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    BsGrowUp::GetCurrentField()->PlaceItem(SvFgName::s_Empty, info.x, info.z, 0);
    placer.bits[info.index] &= ~info.bit;
}

namespace {
// 0x00115144 (name is ours) the neighbor is a buried manure (RandomPlacerUsual::manure; FindNeighbor)
bool IsManureNeighbor(void* arg, const RandomPlacer::Info* info)
{
    return (static_cast<RandomPlacerUsual*>(arg)->manure.bits[info->index] & info->bit) != 0;
}
} // namespace

// 0x00115AA4 (name is ours)
bool Func115AA4(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    bool found = false;
    if (info.x != RandomPlacer::UNIT_ORIGIN && info.x != 95 && info.z != RandomPlacer::UNIT_ORIGIN) {
        if (info.z == 79) {
            placer.Remove(info);
            return false;
        }
        found = RandomPlacer::FindNeighbor(IsManureNeighbor, &usual, info);
    }
    if (found) {
        BreedFlowerPair(usual, placer, info);
        return true;
    }
    placer.Remove(info);
    return false;
}

// 0x003159AC (name is ours)
void WiltBushSapling(RandomPlacerUsual& usual, const RandomPlacer::Info& info)
{
    // 0x00953BE0 (guard 0x00953BDC)
    static SvFgName s_WiltedBushSapling(static_cast<SvFgName::ID>(SvFgName::NAME_WILTED_BUSH));
    usual.bushSapling.bits[info.index] &= ~info.bit;
    BsGrowUp::GetCurrentField()->PlaceItem(s_WiltedBushSapling, info.x, info.z, 0);
}

// 0x00315A18 (name is ours)
bool WiltSapling(RandomPlacerUsual& usual, const RandomPlacer::Info& info)
{
    if (usual.treeSapling.bits[info.index] & info.bit) {
        // 0x00953BC0 (guard 0x00953BBC)
        static SvFgName s_WiltedTreeSapling(static_cast<SvFgName::ID>(SvFgName::NAME_WILTED_TREE));
        usual.treeSapling.bits[info.index] &= ~info.bit;
        BsGrowUp::GetCurrentField()->PlaceItem(s_WiltedTreeSapling, info.x, info.z, 0);
        usual.allTreeSaplings.bits[info.index] &= ~info.bit;
    } else if (usual.cedarSapling.bits[info.index] & info.bit) {
        WiltCedarSapling(usual, info);
    } else if (usual.palmSapling.bits[info.index] & info.bit) {
        WiltPalmSapling(usual, info);
    } else if (usual.bambooSapling.bits[info.index] & info.bit) {
        // 0x00953BD8 (guard 0x00953BD4)
        static SvFgName s_WiltedBamboo(static_cast<SvFgName::ID>(SvFgName::NAME_WILTED_BAMBOO));
        usual.bambooSapling.bits[info.index] &= ~info.bit;
        BsGrowUp::GetCurrentField()->PlaceItem(s_WiltedBamboo, info.x, info.z, 0);
        usual.allTreeSaplings.bits[info.index] &= ~info.bit;
    } else {
        return false;
    }
    return true;
}

// 0x00316030 (name is ours)
void WiltCedarSapling(RandomPlacerUsual& usual, const RandomPlacer::Info& info)
{
    // 0x00953BC8 (guard 0x00953BC4)
    static SvFgName s_WiltedCedar(static_cast<SvFgName::ID>(SvFgName::NAME_WILTED_CEDAR_TREE));
    usual.cedarSapling.bits[info.index] &= ~info.bit;
    BsGrowUp::GetCurrentField()->PlaceItem(s_WiltedCedar, info.x, info.z, 0);
    usual.allTreeSaplings.bits[info.index] &= ~info.bit;
}

// 0x003160B0 (name is ours)
void WiltPalmSapling(RandomPlacerUsual& usual, const RandomPlacer::Info& info)
{
    // 0x00953BD0 (guard 0x00953BCC)
    static SvFgName s_WiltedPalm(static_cast<SvFgName::ID>(SvFgName::NAME_WILTED_PALM_TREE));
    usual.palmSapling.bits[info.index] &= ~info.bit;
    BsGrowUp::GetCurrentField()->PlaceItem(s_WiltedPalm, info.x, info.z, 0);
    usual.allTreeSaplings.bits[info.index] &= ~info.bit;
}

// 0x00315C38 (name is ours)
void CountPlantsAround(RandomPlacerUsual& usual, const RandomPlacer::Info& info, u32* counts)
{
    u32 xBegin = info.x - 3;
    u32 zBegin = info.z - 3;
    u32 zEnd = info.z + 3;
    u32 xEnd = info.x + 3;
    if (xBegin < RandomPlacer::UNIT_ORIGIN) {
        xBegin = RandomPlacer::UNIT_ORIGIN;
    }
    if (zBegin < RandomPlacer::UNIT_ORIGIN) {
        zBegin = RandomPlacer::UNIT_ORIGIN;
    }
    if (xEnd >= RandomPlacer::UNIT_X_END) {
        xEnd = RandomPlacer::UNIT_X_END - 1;
    }
    if (zEnd > 79) {
        zEnd = 79;
    }
    counts[0] = 0;
    counts[1] = 0;
    counts[2] = 0;
    counts[3] = 0;
    for (u32 z = zBegin; z <= zEnd; z++) {
        for (u32 x = xBegin; x <= xEnd; x++) {
            const u32 index = RandomPlacer::GetIndex(x, z);
            const RandomPlacer::Word bit = static_cast<RandomPlacer::Word>(1 << (x % RandomPlacer::UNITS_PER_BLOCK));
            if (usual.allTree.bits[index] & bit) {
                counts[0]++;
            } else if (usual.allTreeSaplings.bits[index] & bit) {
                counts[1]++;
            } else if (usual.bush.bits[index] & bit) {
                counts[2]++;
            } else if (usual.bushSapling.bits[index] & bit) {
                counts[3]++;
            }
        }
    }
}

namespace {
// 0x00116758 (name is ours) the neighbor is a placeable unit, a rock, a grown tree or a stump (FindNeighbor)
bool IsTreeBlockingNeighbor(void* arg, const RandomPlacer::Info* info)
{
    RandomPlacerUsual* usual = static_cast<RandomPlacerUsual*>(arg);
    return (usual->placeable.bits[info->index] & info->bit) != 0 || (usual->rock.bits[info->index] & info->bit) != 0 ||
           (usual->allTree.bits[info->index] & info->bit) != 0 || (usual->cutTree.bits[info->index] & info->bit) != 0;
}

// 0x001158B0 (name is ours) the neighbor is a placeable unit or a rock (FindNeighbor)
bool IsBushBlockingNeighbor(void* arg, const RandomPlacer::Info* info)
{
    RandomPlacerUsual* usual = static_cast<RandomPlacerUsual*>(arg);
    return (usual->placeable.bits[info->index] & info->bit) != 0 || (usual->rock.bits[info->index] & info->bit) != 0;
}

// 0x00116BFC (name is ours) the sapling of the neighbor wilts and leaves the work placer B (FindNeighbor; never stops)
bool WiltNeighborSapling(void* arg, const RandomPlacer::Info* info)
{
    RandomPlacerUsual* usual = static_cast<RandomPlacerUsual*>(arg);
    if (WiltSapling(*usual, *info)) {
        usual->GetWorkB().bits[info->index] &= ~info->bit;
    }
    return false;
}

// 0x008667A2 (name is ours) per unit (x % 4, z % 2): 4 the sapling stays, 1 the saplings around it wilt
const u8 s_SaplingPattern[8] = {1, 2, 3, 4, 3, 4, 1, 2};
} // namespace

// 0x00115134 (name is ours)
void Func115134(RandomPlacerUsual& usual, RandomPlacer&, const RandomPlacer::Info& info)
{
    RandomPlacer::FindNeighbor(WiltSaplingsNextToLargeGroup, &usual, info);
}

// 0x00116218 (name is ours)
void Func116218(RandomPlacerUsual& usual, RandomPlacer&, const RandomPlacer::Info& info)
{
    if (info.x == RandomPlacer::UNIT_ORIGIN || info.x == 95 || info.z == RandomPlacer::UNIT_ORIGIN || info.z == 79) {
        WiltSapling(usual, info);
        return;
    }
    if (GetAttribute95EA3DAt(info.x, info.z, CurrentFieldName()) == 2 &&
        GetGroundKind(info.x, info.z, CurrentFieldName()) != GROUND_KIND_SAND &&
        !RandomPlacer::FindNeighbor(IsTreeBlockingNeighbor, &usual, info)) {
        return;
    }
    WiltSapling(usual, info);
}

// 0x00116278 (name is ours)
void Func116278(RandomPlacerUsual& usual, RandomPlacer&, const RandomPlacer::Info& info)
{
    if (info.x == RandomPlacer::UNIT_ORIGIN || info.x == 95 || info.z == RandomPlacer::UNIT_ORIGIN || info.z == 79) {
        WiltBushSapling(usual, info);
        return;
    }
    if (GetAttribute95EA3DAt(info.x, info.z, CurrentFieldName()) == 2 &&
        GetGroundKind(info.x, info.z, CurrentFieldName()) != GROUND_KIND_SAND &&
        !RandomPlacer::FindNeighbor(IsBushBlockingNeighbor, &usual, info)) {
        return;
    }
    WiltBushSapling(usual, info);
}

// 0x001162D8 (name is ours)
void Func1162D8(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    const u8 pattern = s_SaplingPattern[(info.x & 3) + (info.z & 1) * 4];
    if (pattern == 4) {
        placer.bits[info.index] &= ~info.bit;
    } else if (pattern == 1) {
        RandomPlacer::FindNeighbor(WiltNeighborSapling, &usual, info);
        placer.bits[info.index] &= ~info.bit;
    }
}

// 0x00116318 (name is ours)
void Func116318(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    RandomPlacer::FindNeighbor(WiltNeighborSapling, &usual, info);
    placer.bits[info.index] &= ~info.bit;
}

// 0x00116338 (name is ours)
void Func116338(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    u32 counts[4];
    CountPlantsAround(usual, info, counts);
    if (counts[0] >= 9) {
        WiltSapling(usual, info);
    } else if (counts[0] + counts[1] >= 9) {
        return;
    }
    placer.bits[info.index] &= ~info.bit;
}

namespace {
// 0x00866894 (name is ours) the eight directions of RandomPlacerUsual::StepGroupSearch
const s32 s_GroupSearchDirX[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
// 0x008668B4 (name is ours)
const s32 s_GroupSearchDirZ[8] = {-1, -1, -1, 0, 0, 1, 1, 1};

// (inline; name is ours) the info of a unit
inline void MakeInfo(RandomPlacer::Info& info, u32 x, u32 z)
{
    const u32 localIndex = x & (RandomPlacer::UNITS_PER_BLOCK - 1);
    info.index = (x - RandomPlacer::UNIT_ORIGIN) / RandomPlacer::UNITS_PER_BLOCK + z * RandomPlacer::ROW_WORD_NUM -
                 RandomPlacer::UNIT_ORIGIN * RandomPlacer::ROW_WORD_NUM;
    info.localIndex = localIndex;
    info.x = x;
    info.z = z;
    info.bit = static_cast<RandomPlacer::Word>(1 << localIndex);
}

// 0x00115D54 (name is ours) the unit is a grown tree, a bush or a stump (the group of WiltSaplingsNextToLargeGroup)
bool IsGroupPlant(void* arg, const RandomPlacer::Info* info)
{
    RandomPlacerUsual* usual = static_cast<RandomPlacerUsual*>(arg);
    return (usual->allTree.bits[info->index] & info->bit) != 0 || (usual->bush.bits[info->index] & info->bit) != 0 ||
           (usual->cutTree.bits[info->index] & info->bit) != 0;
}

// 0x001161F4 (name is ours) the sapling of the neighbor wilts (FindNeighbor; never stops)
bool WiltNeighborAnySapling(void* arg, const RandomPlacer::Info* info)
{
    RandomPlacerUsual* usual = static_cast<RandomPlacerUsual*>(arg);
    if (usual->bushSapling.bits[info->index] & info->bit) {
        WiltBushSapling(*usual, *info);
    } else {
        WiltSapling(*usual, *info);
    }
    return false;
}
} // namespace

// 0x00315430 (name is ours)
bool RandomPlacerUsual::StepGroupSearch(GroupSearchFunc func)
{
    GroupSearch::Node& top = groupSearch.stack[groupSearch.depth];
    const u8 dir = top.dir;
    if (dir >= 8) {
        if (groupSearch.depth == 0) {
            return false;
        }
        groupSearch.depth--;
        return true;
    }
    const u32 x = top.x + s_GroupSearchDirX[dir];
    const u32 z = top.z + s_GroupSearchDirZ[dir];
    top.dir = dir + 1;
    for (u8 i = 0; i < groupSearch.unitNum; i++) {
        if (groupSearch.units[i][0] == x && groupSearch.units[i][1] == z) {
            return true;
        }
    }
    RandomPlacer::Info info;
    MakeInfo(info, x, z);
    if (!func(this, &info)) {
        return true;
    }
    GetWorkA().bits[info.index] |= info.bit;
    groupSearch.depth++;
    GroupSearch::Node& node = groupSearch.stack[groupSearch.depth];
    node.dir = 0;
    node.x = x;
    node.z = z;
    groupSearch.units[groupSearch.unitNum][0] = x;
    groupSearch.units[groupSearch.unitNum][1] = z;
    groupSearch.unitNum++;
    if (groupSearch.unitNum >= GroupSearch::UNIT_NUM) {
        return false;
    }
    return true;
}

// 0x001159D4 (name is ours)
bool WiltSaplingsNextToLargeGroup(void* arg, const RandomPlacer::Info* info)
{
    RandomPlacerUsual* usual = static_cast<RandomPlacerUsual*>(arg);
    if (!IsGroupPlant(usual, info) || (usual->GetWorkA().bits[info->index] & info->bit)) {
        return false;
    }
    usual->GetWorkA().bits[info->index] |= info->bit;
    RandomPlacerUsual::GroupSearch& search = usual->groupSearch;
    search.depth = 0;
    search.stack[0].dir = 0;
    search.stack[0].x = info->x;
    search.stack[0].z = info->z;
    search.units[0][0] = info->x;
    search.units[0][1] = info->z;
    search.unitNum = 1;
    while (usual->StepGroupSearch(IsGroupPlant)) {
    }
    if (search.unitNum < LARGE_GROUP_UNIT_NUM) {
        return false;
    }
    for (u32 i = 0; i < search.unitNum; i++) {
        RandomPlacer::Info unit;
        MakeInfo(unit, search.units[i][0], search.units[i][1]);
        RandomPlacer::FindNeighbor(WiltNeighborAnySapling, usual, unit);
    }
    return true;
}

// 0x001059B0 (name is ours)
void CountGrownFruit(const SvFgName* tree)
{
    SvFgName fruit;
    if (!tree->GetFruit(&fruit) || item::IsMoney(fruit)) {
        return;
    }
    SvFgName townFruit(*GetGardenPlus()->data.townData.dayInfo.GetTownFruit());
    if (Func2FE704(&townFruit, &fruit)) {
        s32 count = FRUIT_NUM;
        if (tree->GetFgKind() == SvFgName::FG_KIND_TREE) {
            const s32 perfect = tree->GetPerfectFruitCount();
            if (perfect > 0) {
                GetCensus()->AddPerfectFruitGrownTotal(perfect);
                count -= perfect;
                if (count <= 0) {
                    return;
                }
            }
        }
        GetCensus()->AddFruitGrownTotal(count);
    } else {
        s32 count = FRUIT_NUM;
        if (tree->IsName(SvFgName::NAME_BANANA_PALM_TREE) || tree->IsName(SvFgName::NAME_COCONUT_PALM_TREE)) {
            count = PALM_FRUIT_NUM;
        }
        GetCensus()->AddFruitsGrownOnTheBeachTotal(count);
    }
}

// 0x00115358 (name is ours)
void GrowPlant(RandomPlacerUsual& usual, RandomPlacer&, const RandomPlacer::Info& info)
{
    u32 stages = usual.passedDays;
    if (stages != 0) {
        // (a bamboo shoot grows one stage less)
        if ((usual.bambooShoot.bits[info.index] & info.bit) && --stages == 0) {
            return;
        }
        if (stages > GROW_STAGE_MAX) {
            stages = GROW_STAGE_MAX;
        }
    }
    Field* field = BsGrowUp::GetCurrentField();
    const SvFgName* fg = field->GetFg(info.x, info.z, 0);
    if (fg == NULL) {
        return;
    }
    SvFgName item(*fg);
    for (u32 i = 0; i < stages; i++) {
        const item::ParamFgEntry* entry = item::GetParamFgEntry(item);
        if (entry == NULL) {
            return;
        }
        s16 next = entry->unk_0x0;
        if (next >= 254) {
            next = 0;
        }
        const u16 nextName = static_cast<u16>(next);
        if (nextName == 0) {
            break;
        }
        if (nextName == SvFgName::NAME_BAMBOO) {
            usual.bamboo.bits[info.index] |= info.bit;
        }
        item.SetName(nextName);
        CountGrownFruit(&item);
    }
    field->PlaceItem(item, info.x, info.z, 0);
}

// 0x00115160 (name is ours) without the Beautiful Ordinance a flower wilts with its chance (ParamFgEntry::wiltChance) per day of
// the step (RandomPlacerUsual::flowerMax): it becomes its wilted item (ParamFgEntry::nextFg) and moves to randomFlowers
void WiltFlower(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    Field* field = BsGrowUp::GetCurrentField();
    const SvFgName* fg = field->GetFg(info.x, info.z, 0);
    if (fg == NULL) {
        return;
    }
    const item::ParamFgEntry* entry = item::GetParamFgEntry(*fg);
    const s32 chance = entry->wiltChance;
    if (chance <= 0) {
        return;
    }
    bool isHit = false;
    for (u32 i = 0; i < static_cast<u32>(usual.flowerMax) && !isHit; i++) {
        isHit |= Func2FC2EC(100) < chance;
    }
    if (!isHit) {
        return;
    }
    s16 next = entry->nextFg;
    if (next >= 254) {
        next = 0;
    }
    const u16 nextName = static_cast<u16>(next);
    SvFgName item(*fg);
    item.SetName(nextName);
    field->PlaceItem(item, info.x, info.z, 0);
    placer.bits[info.index] &= ~info.bit;
    usual.randomFlowers.bits[info.index] |= info.bit;
}

namespace {
// 0x00866804 (name is ours) the units around a bamboo: the ring two units away, without the unit (0, -2)
const s32 s_BambooAroundX[15] = {-2, -1, 1, 2, -2, 2, -2, 2, -2, 2, -2, -1, 0, 1, 2};
// 0x00866840 (name is ours)
const s32 s_BambooAroundZ[15] = {-2, -2, -2, -2, -1, -1, 0, 0, 1, 1, 2, 2, 2, 2, 2};

// 0x00116448 (name is ours) a buried bamboo shoot on the unit; clears the placer (one shoot only)
void PlaceBambooShoot(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    SvFgName shoot(static_cast<SvFgName::ID>(SvFgName::NAME_BAMBOO_SHOOT));
    shoot.SetBuried();
    BsGrowUp::GetCurrentField()->PlaceItem(shoot, info.x, info.z, 0);
    usual.empty.bits[info.index] &= ~info.bit;
    placer.Clear();
}

// A bamboo may spread: a buried bamboo shoot appears on one of the empty soil units of the outer ring around it (80 %
// without bamboo around, 40 % with 1..3, never with more); true if it did. The original calls it out of line.
// 0x00115220 (name is ours)
bool SpreadBamboo(RandomPlacerUsual& usual, const RandomPlacer::Info& info)
{
    RandomPlacer& candidates = usual.GetMisc();
    candidates.Clear();
    s32 emptyNum = 0;
    s32 bambooNum = 0;
    Field* field = BsGrowUp::GetCurrentField();
    for (u32 i = 0; i < 15; i++) {
        const u32 x = info.x + s_BambooAroundX[i];
        const u32 z = info.z + s_BambooAroundZ[i];
        const SvFgName* fg = field->GetFg(x, z, 0);
        if (fg == NULL) {
            continue;
        }
        if (fg->IsEmpty()) {
            const u32 index = RandomPlacer::GetIndex(x, z);
            const RandomPlacer::Word bit = static_cast<RandomPlacer::Word>(1 << (x & (RandomPlacer::UNITS_PER_BLOCK - 1)));
            if ((usual.empty.bits[index] & bit) && GetGroundKind(x, z, CurrentFieldName()) == GROUND_KIND_SOIL) {
                emptyNum++;
                candidates.bits[index] |= bit;
            }
        } else if ((fg->IsName(SvFgName::NAME_BAMBOO_SHOOT) && fg->IsBuried()) ||
                   (fg->IsFg() && (fg->GetFgKind() == SvFgName::FG_KIND_BAMBOO_SHOOT ||
                                   fg->GetFgKind() == SvFgName::FG_KIND_BAMBOO))) {
            bambooNum++;
        }
    }
    if (emptyNum == 0) {
        return false;
    }
    s32 chance;
    if (bambooNum == 0) {
        chance = 80;
    } else if (bambooNum <= 3) {
        chance = 40;
    } else {
        return false;
    }
    if (Func2FC2EC(100) < chance) {
        candidates.DoRandom(PlaceBambooShoot, &usual);
        return true;
    }
    return false;
}

// 0x008667AA (name is ours) the weeds of PlaceRandomWeed
const u16 s_Weeds[4] = {SvFgName::NAME_WEED_A, SvFgName::NAME_WEED_B, SvFgName::NAME_WEED_C, SvFgName::NAME_WEED_D};
} // namespace

// 0x00115B00 (name is ours)
void PlaceRandomWeed(RandomPlacerUsual&, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    SvFgName weed(static_cast<SvFgName::ID>(s_Weeds[Func2FC2EC(4)]));
    BsGrowUp::GetCurrentField()->PlaceItem(weed, info.x, info.z, 0);
}

// 0x00115B50 (name is ours)
void GrowBamboo(RandomPlacerUsual& usual, RandomPlacer&, const RandomPlacer::Info& info)
{
    Field* field = BsGrowUp::GetCurrentField();
    SvFgName item(*field->GetFg(info.x, info.z, 0));
    // (the counter of the bamboo stays until it could spread)
    if (!item.Func6BA788(usual.passedDays) || SpreadBamboo(usual, info)) {
        field->PlaceItem(item, info.x, info.z, 0);
    }
}

// 0x00115BAC (name is ours)
void ReviveDeadTree(RandomPlacerUsual& usual, RandomPlacer&, const RandomPlacer::Info& info)
{
    bool found = false;
    if (info.x != RandomPlacer::UNIT_ORIGIN && info.x != 95 && info.z != RandomPlacer::UNIT_ORIGIN) {
        if (info.z == 79) {
            return;
        }
        found = RandomPlacer::FindNeighbor(IsManureNeighbor, &usual, info);
    }
    if (found) {
        SvFgName tree(static_cast<SvFgName::ID>(GetGardenPlus()->data.townData.dayInfo.GetTownFruitTree()));
        tree.Func6BAC58();
        tree.ResetFruitAfterHarvest();
        BsGrowUp::GetCurrentField()->PlaceItem(tree, info.x, info.z, 0);
    }
}

// 0x00116374 (name is ours)
void FilterCrowdedBushSapling(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    u32 counts[4];
    CountPlantsAround(usual, info, counts);
    const u32 num = counts[0] + counts[1] + counts[2];
    if (num >= CROWDED_PLANT_NUM) {
        WiltBushSapling(usual, info);
    } else if (counts[3] + num >= CROWDED_PLANT_NUM) {
        return;
    }
    placer.bits[info.index] &= ~info.bit;
}

namespace {
// 0x00116BB4 (name is ours) the unit is a grown tree, a bush, a stump or a sapling (the group of the saplings)
bool IsGroupPlantOrSapling(void* arg, const RandomPlacer::Info* info)
{
    RandomPlacerUsual* usual = static_cast<RandomPlacerUsual*>(arg);
    return (usual->allTree.bits[info->index] & info->bit) != 0 || (usual->bush.bits[info->index] & info->bit) != 0 ||
           (usual->cutTree.bits[info->index] & info->bit) != 0 ||
           (usual->allTreeSaplings.bits[info->index] & info->bit) != 0 ||
           (usual->bushSapling.bits[info->index] & info->bit) != 0;
}

// (inline; name is ours) searches the group of saplings and plants of the unit
inline void SearchSaplingGroup(RandomPlacerUsual& usual, const RandomPlacer::Info& info)
{
    RandomPlacerUsual::GroupSearch& search = usual.groupSearch;
    search.depth = 0;
    search.stack[0].dir = 0;
    search.stack[0].x = info.x;
    search.stack[0].z = info.z;
    search.units[0][0] = info.x;
    search.units[0][1] = info.z;
    search.unitNum = 1;
    while (usual.StepGroupSearch(IsGroupPlantOrSapling)) {
    }
}
} // namespace

// 0x001163B8 (name is ours)
void RemoveSmallSaplingGroup(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    if (usual.GetWorkA().bits[info.index] & info.bit) {
        return;
    }
    usual.GetWorkA().bits[info.index] |= info.bit;
    SearchSaplingGroup(usual, info);
    const RandomPlacerUsual::GroupSearch& search = usual.groupSearch;
    if (search.unitNum >= RandomPlacerUsual::GroupSearch::UNIT_NUM) {
        return;
    }
    for (u32 i = 0; i < search.unitNum; i++) {
        placer.Reset(search.units[i][0], search.units[i][1]);
    }
}

// 0x00116690 (name is ours)
void WiltSaplingOfLargeGroup(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    SearchSaplingGroup(usual, info);
    const RandomPlacerUsual::GroupSearch& search = usual.groupSearch;
    if (search.unitNum < RandomPlacerUsual::GroupSearch::UNIT_NUM) {
        s32 removed = 0;
        for (u32 i = 0; i < search.unitNum; i++) {
            const u32 x = search.units[i][0];
            const u32 z = search.units[i][1];
            if (placer.IsSet(x, z)) {
                placer.Reset(x, z);
                removed++;
            }
        }
        placer.count -= removed;
        return;
    }
    if (usual.bushSapling.bits[info.index] & info.bit) {
        WiltBushSapling(usual, info);
    } else {
        WiltSapling(usual, info);
    }
    placer.Remove(info);
}

// 0x001164B8 (name is ours)
void TurnDandelionToPuff(RandomPlacerUsual& usual, RandomPlacer&, const RandomPlacer::Info& info)
{
    const u32 days = usual.flowerMax;
    for (u32 i = 0; i < days; i++) {
        if (Func2FC2EC(100) < DANDELION_PUFF_CHANCE) {
            SvFgName puff(static_cast<SvFgName::ID>(SvFgName::NAME_DANDELION_PUFFS_00CB));
            BsGrowUp::GetCurrentField()->PlaceItem(puff, info.x, info.z, 0);
            usual.dandelions.bits[info.index] &= ~info.bit;
            usual.dandelionPuffs.bits[info.index] |= info.bit;
            return;
        }
    }
}

// 0x00116530 (name is ours) the item of the unit disappears with 50 %
void RemoveItemByChance(RandomPlacerUsual&, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    if (static_cast<u32>(Func2FC2EC(100)) < 50) {
        BsGrowUp::GetCurrentField()->PlaceItem(SvFgName::s_Empty, info.x, info.z, 0);
        placer.bits[info.index] &= ~info.bit;
    }
}

// 0x00116564 (name is ours)
void CheckCedarSapling(RandomPlacerUsual& usual, RandomPlacer&, const RandomPlacer::Info& info)
{
    if (info.x == RandomPlacer::UNIT_ORIGIN || info.x == 95 || info.z == RandomPlacer::UNIT_ORIGIN || info.z == 79) {
        WiltCedarSapling(usual, info);
        return;
    }
    // (cedar saplings only grow in the two northern block rows)
    if (static_cast<s32>(info.index) < static_cast<s32>(CEDAR_WORD_END) &&
        GetAttribute95EA3DAt(info.x, info.z, CurrentFieldName()) == 2 &&
        GetGroundKind(info.x, info.z, CurrentFieldName()) != GROUND_KIND_SAND &&
        !RandomPlacer::FindNeighbor(IsTreeBlockingNeighbor, &usual, info)) {
        return;
    }
    WiltCedarSapling(usual, info);
}

// 0x001165CC (name is ours)
void WiltSaplingsAroundPattern2(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    if (s_SaplingPattern[(info.x & 3) + (info.z & 1) * 4] == 2) {
        RandomPlacer::FindNeighbor(WiltNeighborSapling, &usual, info);
        placer.bits[info.index] &= ~info.bit;
    }
}

// 0x00116608 (name is ours)
void WiltCrowdedSapling(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    u32 counts[4];
    CountPlantsAround(usual, info, counts);
    if (counts[0] + counts[1] >= 9) {
        WiltSapling(usual, info);
    }
    placer.Remove(info);
}

// 0x00116648 (name is ours)
void WiltCrowdedBushSapling(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    u32 counts[4];
    CountPlantsAround(usual, info, counts);
    if (counts[0] + counts[1] + counts[2] + counts[3] >= CROWDED_PLANT_NUM) {
        WiltBushSapling(usual, info);
    }
    placer.Remove(info);
}

// 0x00116790 (name is ours)
void PlaceDandelions(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    const u32 days = usual.flowerMax;
    u32 day = usual.currentIndex;
    for (; day < days; day++) {
        if (Func2FC2EC(100) < DANDELION_CHANCE) {
            SvFgName dandelions(static_cast<SvFgName::ID>(SvFgName::NAME_DANDELIONS_00CA));
            BsGrowUp::GetCurrentField()->PlaceItem(dandelions, info.x, info.z, 0);
            placer.Remove(info);
            usual.dandelions.bits[info.index] |= info.bit;
            break;
        }
    }
    // (the days after it: they may become dandelion puffs)
    for (day++; day < days; day++) {
        if (Func2FC2EC(100) < DANDELION_PUFF_CHANCE) {
            SvFgName puff(static_cast<SvFgName::ID>(SvFgName::NAME_DANDELION_PUFFS_00CB));
            BsGrowUp::GetCurrentField()->PlaceItem(puff, info.x, info.z, 0);
            usual.dandelions.bits[info.index] &= ~info.bit;
            usual.dandelionPuffs.bits[info.index] |= info.bit;
            return;
        }
    }
}

// 0x00116870 (name is ours)
void CheckPalmSapling(RandomPlacerUsual& usual, RandomPlacer&, const RandomPlacer::Info& info)
{
    if (info.x == RandomPlacer::UNIT_ORIGIN || info.x == 95 || info.z == RandomPlacer::UNIT_ORIGIN || info.z == 79) {
        WiltPalmSapling(usual, info);
        return;
    }
    // (palm saplings only grow on sand)
    if (GetAttribute95EA3DAt(info.x, info.z, CurrentFieldName()) == 2 &&
        GetGroundKind(info.x, info.z, CurrentFieldName()) == GROUND_KIND_SAND &&
        !RandomPlacer::FindNeighbor(IsTreeBlockingNeighbor, &usual, info)) {
        return;
    }
    WiltPalmSapling(usual, info);
}

// 0x001168D0 (name is ours)
void MarkSouthAndSideUnits(RandomPlacerUsual& usual, RandomPlacer&, const RandomPlacer::Info& info)
{
    RandomPlacer& misc = usual.GetMisc();
    misc.Set(info.x, info.z + 1);
    if (info.x > RandomPlacer::UNIT_ORIGIN) {
        misc.Set(info.x - 1, info.z + 1);
        misc.Set(info.x - 1, info.z);
    }
    if (info.x < 95) {
        misc.Set(info.x + 1, info.z + 1);
        misc.Set(info.x + 1, info.z);
    }
}

// 0x00116994 (name is ours) a rafflesia on the unit (attribute 2); clears the placer (one rafflesia only)
void PlaceRafflesia(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    if (GetAttribute95EA3DAt(info.x, info.z, CurrentFieldName()) == 2) {
        SvFgName rafflesia(static_cast<SvFgName::ID>(SvFgName::NAME_RAFFLESIA));
        BsGrowUp::GetCurrentField()->PlaceItem(rafflesia, info.x, info.z, 0);
        usual.empty.bits[info.index] &= ~info.bit;
        placer.Clear();
    }
}

namespace {
// 0x00115EB0 (name is ours) the neighbor blocks a new rock: no field item, Func2FE8D8, a snowman, a sapling or a placeable
// unit (FindNeighbor)
bool IsRockBlockingNeighbor(void* arg, const RandomPlacer::Info* info)
{
    RandomPlacerUsual* usual = static_cast<RandomPlacerUsual*>(arg);
    const SvFgName* fg = BsGrowUp::GetCurrentField()->GetFg(info->x, info->z, 0);
    if (fg == NULL || fg->Func2FE8D8() || fg->IsName(SvFgName::NAME_SNOWMAN_SLOT_0) ||
        fg->IsName(SvFgName::NAME_SNOWMAN_SLOT_1) || fg->IsName(SvFgName::NAME_SNOWMAN_SLOT_2) ||
        fg->IsName(SvFgName::NAME_SNOWMAN_SLOT_3)) {
        return true;
    }
    if (fg->IsFg()) {
        const u8 fgKind = fg->GetFgKind();
        if (fgKind == SvFgName::FG_KIND_TREE_SAPLING || fgKind == SvFgName::FG_KIND_PALM_SAPLING ||
            fgKind == SvFgName::FG_KIND_CEDAR_SAPLING || fgKind == SvFgName::FG_KIND_BUSH_SAPLING) {
            return true;
        }
    }
    return (usual->placeable.bits[info->index] & info->bit) != 0;
}

// 0x001161D8 (name is ours) the neighbor is a special manure (RandomPlacerUsual::specialManure; FindNeighbor)
bool IsSpecialManureNeighbor(void* arg, const RandomPlacer::Info* info)
{
    return (static_cast<RandomPlacerUsual*>(arg)->specialManure.bits[info->index] & info->bit) != 0;
}

// (inline; name is ours) the unit is not at the edge of the item part
inline bool IsInnerUnit(const RandomPlacer::Info& info)
{
    return info.x != RandomPlacer::UNIT_ORIGIN && info.x != 95 && info.z != RandomPlacer::UNIT_ORIGIN && info.z != 79;
}
} // namespace

// 0x00116A10 (name is ours) a random ore rock (NAME_ROCK_A..E with a random value of Func6BA880) on the unit (attribute 2, not at
// the edge, no blocking neighbor); clears the placer (one rock only)
void PlaceOreRock(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    if (GetAttribute95EA3DAt(info.x, info.z, CurrentFieldName()) != 2 || !IsInnerUnit(info) ||
        RandomPlacer::FindNeighbor(IsRockBlockingNeighbor, &usual, info)) {
        return;
    }
    SvFgName rock(static_cast<SvFgName::ID>(static_cast<u16>(SvFgName::NAME_ROCK_A + Func2FC2EC(5))));
    const s32 random = Func2FC2EC(100);
    u16 value;
    if (random < 10) {
        value = 0;
    } else if (random < 20) {
        value = 1;
    } else if (random < 40) {
        value = 2;
    } else if (random < 60) {
        value = 3;
    } else if (random < 80) {
        value = 4;
    } else {
        value = 5;
    }
    rock.Func6BA880(value);
    BsGrowUp::GetCurrentField()->PlaceItem(rock, info.x, info.z, 0);
    usual.empty.bits[info.index] &= ~info.bit;
    placer.Clear();
}

// 0x00116AF0 (name is ours)
void GrowTreeFruit(RandomPlacerUsual& usual, RandomPlacer&, const RandomPlacer::Info& info)
{
    Field* field = BsGrowUp::GetCurrentField();
    const SvFgName* fg = field->GetFg(info.x, info.z, 0);
    if (fg == NULL) {
        return;
    }
    const bool wasRipe = fg->IsFruitRipe();
    SvFgName tree(*fg);
    const bool hasManure = IsInnerUnit(info) && RandomPlacer::FindNeighbor(IsManureNeighbor, &usual, info);
    const bool hasSpecialManure = IsInnerUnit(info) && RandomPlacer::FindNeighbor(IsSpecialManureNeighbor, &usual, info);
    tree.GrowFruit(usual.passedDays, hasManure + hasSpecialManure);
    field->PlaceItem(tree, info.x, info.z, 0);
    if (!wasRipe && tree.IsFruitRipe() && !tree.IsMoneyTree()) {
        CountGrownFruit(&tree);
    }
}

namespace {
// 0x008667B4 (name is ours) the eight directions of the flower breeding (FlowerBreedingUnits)
const s32 s_BreedingDirX[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
// 0x008667D4 (name is ours)
const s32 s_BreedingDirZ[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
} // namespace

// 0x00106DA0 (name is ours)
void FlowerBreedingUnits::AddPartners(const RandomPlacer::Info& info, const RandomPlacer& placer, Field* field, u8 fgKind)
{
    for (u32 dir = 0; dir < 8; dir++) {
        const u32 x = info.x + s_BreedingDirX[dir];
        const u32 z = info.z + s_BreedingDirZ[dir];
        if (x - RandomPlacer::UNIT_ORIGIN >= RandomPlacer::UNIT_X_END - RandomPlacer::UNIT_ORIGIN || z < RandomPlacer::UNIT_ORIGIN ||
            z >= 80) {
            continue;
        }
        const u32 index = RandomPlacer::GetIndex(x, z);
        const u32 localIndex = x & (RandomPlacer::UNITS_PER_BLOCK - 1);
        const RandomPlacer::Word bit = static_cast<RandomPlacer::Word>(1 << localIndex);
        if (!(placer.bits[index] & bit)) {
            continue;
        }
        if (GetGroundKind(x, z, CurrentFieldName()) != GetGroundKind(info.x, info.z, CurrentFieldName())) {
            continue;
        }
        const SvFgName* fg = field->GetFg(x, z, 0);
        if (fg == NULL || fg->GetFgKind() != fgKind) {
            continue;
        }
        names[num] = *fg;
        RandomPlacer::Info& unit = infos[num];
        unit.x = x;
        unit.z = z;
        unit.localIndex = localIndex;
        unit.index = index;
        unit.bit = bit;
        num++;
    }
}

// 0x00315328 (name is ours)
void FlowerBreedingUnits::AddEmptyUnits(const RandomPlacer::Info& center, const RandomPlacer::Info& other, Field* field,
                                        bool isFirst)
{
    for (u32 dir = 0; dir < 8; dir++) {
        const u32 x = center.x + s_BreedingDirX[dir];
        const u32 z = center.z + s_BreedingDirZ[dir];
        if (other.x == x && other.z == z) {
            continue;
        }
        if (!isFirst) {
            bool isKnown = false;
            for (s32 i = 0; i < num; i++) {
                if (infos[i].x == x && infos[i].z == z) {
                    isKnown = true;
                    break;
                }
            }
            if (isKnown) {
                continue;
            }
        }
        const SvFgName* fg = field->GetFg(x, z, 0);
        if (fg == NULL || !fg->IsEmpty() || GetAttribute95EA3DAt(x, z, CurrentFieldName()) == 0 ||
            GetGroundKind(x, z, CurrentFieldName()) != GetGroundKind(center.x, center.z, CurrentFieldName())) {
            continue;
        }
        names[num] = *fg;
        RandomPlacer::Info& unit = infos[num];
        unit.localIndex = x & (RandomPlacer::UNITS_PER_BLOCK - 1);
        unit.x = x;
        unit.z = z;
        unit.index = RandomPlacer::GetIndex(x, z);
        unit.bit = static_cast<RandomPlacer::Word>(1 << unit.localIndex);
        num++;
    }
}

// 0x00115608 (name is ours)
void BreedFlowerPair(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    Field* field = BsGrowUp::GetCurrentField();
    const SvFgName* flower = field->GetFg(info.x, info.z, 0);
    const u8 fgKind = flower->GetFgKind();
    FlowerBreedingUnits units;
    units.num = 0;
    units.AddPartners(info, placer, field, fgKind);
    if (units.num == 0) {
        return;
    }
    SvFgName partner;
    const s32 partnerIndex = Func2FC2EC(units.num);
    partner = units.names[partnerIndex];
    const RandomPlacer::Info partnerInfo = units.infos[partnerIndex];
    units.num = 0;
    units.AddEmptyUnits(info, partnerInfo, field, true);
    units.AddEmptyUnits(partnerInfo, info, field, false);
    if (units.num == 0) {
        return;
    }
    const RandomPlacer::Info& target = units.infos[Func2FC2EC(units.num)];
    const u32 index = target.index;
    const u32 x = target.x;
    const u32 z = target.z;
    const RandomPlacer::Word bit = target.bit;
    SvFgName child;
    if (child.BreedFlower(*flower, partner)) {
        field->PlaceItem(child, x, z, 0);
        if (child.IsName(SvFgName::NAME_BLUE_ROSES_00B9)) {
            GetCensus()->AddBlueRosesCreatedTotal(1);
        }
        usual.empty.bits[index] &= ~bit;
        usual.flower.bits[index] |= bit;
        placer.Remove(partnerInfo);
    }
}

namespace {

// 0x001154CC (name is ours) an empty unit where nothing may be placed (Func2FE848) leaves the placer (only the bit)
void RemoveBlockedEmptyUnit(RandomPlacerUsual&, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    const s32 z = info.z;
    const s32 x = info.x;
    if (!Func2FE848(x, z, CurrentFieldName())) {
        placer.bits[info.index] &= ~info.bit;
    }
}

// 0x001154F4 (name is ours) a rock of yesterday: a rock with an ore stays (and marks that one exists), a rock with a stone
// egg too; another rock is removed when its unit has not the attribute 2, else it loses its unique bits (the money rock of
// yesterday becomes a plain rock); the rocks that stay leave specialRock
void ResetRock(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    Field* field = BsGrowUp::GetCurrentField();
    const SvFgName* fg = field->GetFg(info.x, info.z, 0);
    if (fg == NULL) {
        return;
    }
    RandomPlacer& specialRock = usual.specialRock;
    if (fg->IsOreRock()) {
        usual.hasOreRock = 1;
    } else if (!fg->IsEggRock()) {
        if (GetAttribute95EA3DAt(info.x, info.z, CurrentFieldName()) != 2) {
            field->PlaceItem(SvFgName::s_Empty, info.x, info.z, 0);
            placer.bits[info.index] &= ~info.bit;
            specialRock.bits[info.index] &= ~info.bit;
            return;
        }
        SvFgName rock(*fg);
        rock.ClearUnique();
        field->PlaceItem(rock, info.x, info.z, 0);
        return;
    }
    specialRock.bits[info.index] &= ~info.bit;
}

// 0x001155B4 (name is ours) the item of RandomPlacerUsual::buriedItem, buried on the unit
void BuryItem(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    SvFgName item(static_cast<SvFgName::ID>(usual.buriedItem));
    Field* field = BsGrowUp::GetCurrentField();
    item.SetBuried();
    field->PlaceItem(item, info.x, info.z, 0);
}

// 0x0011577C (name is ours) a Jacob's ladder on the unit (it counts as a flower)
void PlaceJacobsLadder(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    SvFgName ladder(SvFgName::NAME_JACOBS_LADDER_00C8);
    BsGrowUp::GetCurrentField()->PlaceItem(ladder, info.x, info.z, 0);
    usual.flower.bits[info.index] |= info.bit;
    usual.empty.bits[info.index] &= ~info.bit;
}

// 0x001157E8 (name is ours) a random mushroom furniture (item::KIND_MUSH_FTR) on the unit
void PlaceMushFtr(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    usual.empty.bits[info.index] &= ~info.bit;
    SvFgNameSet set;
    set.Func302978(item::KIND_MUSH_FTR);
    SvFgName ftr = set.PickFgName();
    BsGrowUp::GetCurrentField()->PlaceItem(ftr, info.x, info.z, 0);
}

// 0x00115858 (name is ours) the two units north of a tree are no empty units
void RemoveEmptyNorthUnits(RandomPlacerUsual& usual, RandomPlacer&, const RandomPlacer::Info& info)
{
    RandomPlacer& empty = usual.empty;
    u32 z = info.z - 2;
    if (z >= RandomPlacer::UNIT_ORIGIN) {
        empty.Reset(info.x, z);
    }
    z++;
    if (z >= RandomPlacer::UNIT_ORIGIN) {
        empty.Reset(info.x, z);
    }
}

// 0x001158D0 (name is ours) the tree / the cedar of the unit gets bees
void PlaceBeeTree(RandomPlacerUsual&, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    Field* field = BsGrowUp::GetCurrentField();
    const SvFgName* fg = field->GetFg(info.x, info.z, 0);
    if (fg->IsName(SvFgName::NAME_TREE)) {
        SvFgName tree(SvFgName::NAME_TREE_BEES);
        field->PlaceItem(tree, info.x, info.z, 0);
    } else if (fg->IsName(SvFgName::NAME_CEDAR)) {
        SvFgName tree(SvFgName::NAME_CEDAR_BEES);
        field->PlaceItem(tree, info.x, info.z, 0);
    }
}

// 0x00115958 (name is ours) the tree / the cedar of the unit gets an item
void PlaceItemTree(RandomPlacerUsual&, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    Field* field = BsGrowUp::GetCurrentField();
    if (field->GetFg(info.x, info.z, 0)->IsName(SvFgName::NAME_TREE)) {
        SvFgName tree(SvFgName::NAME_TREE_ITEM);
        field->PlaceItem(tree, info.x, info.z, 0);
    } else {
        SvFgName tree(SvFgName::NAME_CEDAR_ITEM);
        field->PlaceItem(tree, info.x, info.z, 0);
    }
}

// 0x00115C1C (name is ours) a unit of the shell block keeps its bit only with the attribute FIELD_ATTRIBUTE_UNKNOWN_31,
// a neighbor (west, east or south) with FIELD_ATTRIBUTE_UNKNOWN_80 and an empty item
void FilterJacobsLadderUnit(RandomPlacerUsual&, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    const FieldName fieldName = CurrentFieldName();
    if (FdInfo::GetAttribute(info.x, info.z, fieldName) != FIELD_ATTRIBUTE_UNKNOWN_31) {
        placer.bits[info.index] &= ~info.bit;
    }
    if (FdInfo::GetAttribute(info.x - 1, info.z, CurrentFieldName()) != FIELD_ATTRIBUTE_UNKNOWN_80 &&
        FdInfo::GetAttribute(info.x + 1, info.z, CurrentFieldName()) != FIELD_ATTRIBUTE_UNKNOWN_80 &&
        FdInfo::GetAttribute(info.x, info.z + 1, CurrentFieldName()) != FIELD_ATTRIBUTE_UNKNOWN_80) {
        placer.bits[info.index] &= ~info.bit;
    }
    Field* field = BsGrowUp::GetCurrentField();
    if (field != NULL) {
        const SvFgName* fg = field->GetFg(info.x, info.z, 0);
        if (fg == NULL || !fg->IsEmpty()) {
            placer.bits[info.index] &= ~info.bit;
        }
    }
}

// the index of the rare mushroom in the mushroom tables (it is buried)
const u32 RARE_MUSHROOM_INDEX = 4;
// 0x00866886 (name is ours) the mushrooms of the special stumps
const u16 s_StumpMushrooms[6] = {SvFgName::NAME_ELEGANT_MUSHROOM, SvFgName::NAME_ROUND_MUSHROOM, SvFgName::NAME_SKINNY_MUSHROOM,
                                 SvFgName::NAME_FLAT_MUSHROOM,    SvFgName::NAME_RARE_MUSHROOM,  SvFgName::NAME_FAMOUS_MUSHROOM};
// 0x00866796 (name is ours) the chances (sums in percent) of s_StumpMushrooms with a town rank, 0x0086679C without
const u8 s_StumpMushroomChances[6] = {10, 30, 55, 75, 75, 100};
const u8 s_StumpMushroomChancesRank0[6] = {10, 25, 45, 60, 70, 100};
// 0x0086687C (name is ours) the mushrooms of November
const u16 s_Mushrooms[5] = {SvFgName::NAME_ELEGANT_MUSHROOM, SvFgName::NAME_ROUND_MUSHROOM, SvFgName::NAME_SKINNY_MUSHROOM,
                            SvFgName::NAME_FLAT_MUSHROOM, SvFgName::NAME_RARE_MUSHROOM};
// 0x0086678C (name is ours) the chances (sums in percent) of s_Mushrooms with a town rank, 0x00866791 without
const u8 s_MushroomChances[5] = {10, 40, 70, 100, 100};
const u8 s_MushroomChancesRank0[5] = {10, 35, 65, 90, 100};

// 0x00866788 (name is ours) the clovers: four-leaf clovers with a chance of 1 percent
const u16 s_Clovers[2] = {SvFgName::NAME_CLOVERS_WEED, SvFgName::NAME_LUCKY_CLOVERS_00C9};
} // namespace

// 0x00953BE4 (name is ours) the chance table of PlaceMushroom (kept in a global by the original)
const u8* g_pMushroomChances;
// 0x00953BE8 (name is ours) the chance table of PlaceStumpMushroom
const u8* g_pStumpMushroomChances;

namespace {
// 0x00114FD4 (name is ours) a mushroom of November on the unit; the elegant mushroom only when a player has paid the first
// payment of the house (SvPlayerFlags::tomNookDownFirstPayment)
void PlaceMushroom(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    usual.empty.bits[info.index] &= ~info.bit;
    if (g_TownEvaluation.overallRank != 0) {
        g_pMushroomChances = s_MushroomChances;
    } else {
        g_pMushroomChances = s_MushroomChancesRank0;
    }
    u32 i = 0;
    const s32 random = Func2FC2EC(100);
    {
        SvPlayerData* players = &GetGardenPlus()->data.players;
        u32 player;
        for (player = 0; player < 4; player++) {
            SvPlayer* svPlayer = Func302030(players, static_cast<u8>(player));
            if (svPlayer != NULL && svPlayer->playerInfo.IsValid() && svPlayer->playerFlags.tomNookDownFirstPayment) {
                break;
            }
        }
        if (player == 4) {
            i = 1;
        }
    }
    for (; i < 5; i++) {
        if (g_pMushroomChances[i] > random) {
            break;
        }
    }
    if (i >= 5) {
        i = 1;
    }
    SvFgName mushroom(static_cast<SvFgName::ID>(s_Mushrooms[i]));
    if (i == RARE_MUSHROOM_INDEX) {
        mushroom.SetBuried();
    }
    BsGrowUp::GetCurrentField()->PlaceItem(mushroom, info.x, info.z, 0);
}

// 0x001150CC (name is ours) the rock of the unit becomes the money rock of the turn (RandomPlacerUsual::currentIndex: the
// player, SvFgName::GetCoinStonePlayer)
void MakeMoneyRock(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    const s32 index = usual.currentIndex;
    Field* field = BsGrowUp::GetCurrentField();
    const SvFgName* fg = field->GetFg(info.x, info.z, 0);
    if (fg == NULL) {
        return;
    }
    SvFgName rock(*fg);
    rock.Func6BA864(static_cast<u16>(index));
    field->PlaceItem(rock, info.x, info.z, 0);
    placer.Remove(info);
}

// 0x00115CAC (name is ours) a mushroom next to a special stump
void PlaceStumpMushroom(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    usual.empty.bits[info.index] &= ~info.bit;
    if (g_TownEvaluation.overallRank != 0) {
        g_pStumpMushroomChances = s_StumpMushroomChances;
    } else {
        g_pStumpMushroomChances = s_StumpMushroomChancesRank0;
    }
    const s32 random = Func2FC2EC(100);
    u32 i;
    for (i = 0; i < 6; i++) {
        if (g_pStumpMushroomChances[i] > random) {
            break;
        }
    }
    if (i >= 6) {
        i = 1;
    }
    SvFgName mushroom(static_cast<SvFgName::ID>(s_StumpMushrooms[i]));
    if (i == RARE_MUSHROOM_INDEX) {
        mushroom.SetBuried();
    }
    BsGrowUp::GetCurrentField()->PlaceItem(mushroom, info.x, info.z, 0);
}

// 0x00115D84 (name is ours) the tree / the cedar of the unit becomes a money tree (one of two kinds by chance)
// (NOINLINE: the original calls it through the function pointer of an inlined loop)
void PlaceMoneyTree(RandomPlacerUsual&, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    Field* field = BsGrowUp::GetCurrentField();
    if (field->GetFg(info.x, info.z, 0)->IsName(SvFgName::NAME_TREE)) {
        if (Func2FC2EC(100) < 50) {
            SvFgName tree(SvFgName::NAME_TREE_MONEY_1);
            field->PlaceItem(tree, info.x, info.z, 0);
        } else {
            SvFgName tree(SvFgName::NAME_TREE_MONEY_2);
            field->PlaceItem(tree, info.x, info.z, 0);
        }
    } else if (Func2FC2EC(100) < 50) {
        SvFgName tree(SvFgName::NAME_CEDAR_MONEY_1);
        field->PlaceItem(tree, info.x, info.z, 0);
    } else {
        SvFgName tree(SvFgName::NAME_CEDAR_MONEY_2);
        field->PlaceItem(tree, info.x, info.z, 0);
    }
}

// 0x00115E54 (name is ours) the cedar of the unit becomes a Christmas cedar
void PlaceXmasCedar(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    usual.nonFruitTree.bits[info.index] &= ~info.bit;
    Field* field = BsGrowUp::GetCurrentField();
    SvFgName cedar(SvFgName::NAME_CEDAR_XMAS);
    field->PlaceItem(cedar, info.x, info.z, 0);
}

// 0x00115F48 (name is ours) clovers on the unit (four-leaf clovers with a chance of 1 percent)
void PlaceClovers(RandomPlacerUsual&, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    const u32 i = Func2FC2EC(100) == 0 ? 1 : 0;
    SvFgName clovers(static_cast<SvFgName::ID>(s_Clovers[i]));
    BsGrowUp::GetCurrentField()->PlaceItem(clovers, info.x, info.z, 0);
}

// 0x00115FA4 (name is ours) dandelions around a unit of SvTownDayInfo::bytePairs; they may become dandelion puffs on one of
// the days of the step (then the next unit is tried), else the placer is cleared (one unit only)
void PlaceDandelionsAround(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    usual.empty.bits[info.index] &= ~info.bit;
    RandomPlacer& dandelions = usual.dandelions;
    dandelions.bits[info.index] |= info.bit;
    SvFgName item(SvFgName::NAME_DANDELIONS_00CA);
    BsGrowUp::GetCurrentField()->PlaceItem(item, info.x, info.z, 0);
    for (u32 day = 1; day < static_cast<u32>(usual.flowerMax); day++) {
        if (static_cast<u32>(Func2FC2EC(100)) < static_cast<u32>(DANDELION_PUFF_CHANCE)) {
            SvFgName puffs(SvFgName::NAME_DANDELION_PUFFS_00CB);
            BsGrowUp::GetCurrentField()->PlaceItem(puffs, info.x, info.z, 0);
            dandelions.bits[info.index] &= ~info.bit;
            usual.dandelionPuffs.bits[info.index] |= info.bit;
            return;
        }
    }
    placer.Clear();
}

// 0x0011607C (name is ours) a random flower of the 18 base colors on the unit; without the Beautiful Ordinance it may wilt on
// one of the remaining days of the step (then in randomFlowers), else it can wilt later (flowerForWilt)
void PlaceRandomFlower(RandomPlacerUsual& usual, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    const u16* flowers = GetBaseColorFlowers();
    SvFgName flower(static_cast<SvFgName::ID>(flowers[Func2FC2EC(SvFgName::BASE_COLOR_FLOWER_NUM)]));
    Field* field = BsGrowUp::GetCurrentField();
    field->PlaceItem(flower, info.x, info.z, 0);
    const item::ParamFgEntry* entry = item::GetParamFgEntry(flower);
    const s32 chance = entry->wiltChance;
    if (!GetGardenPlus()->data.townData.townFlags.beautifulOrdinance && chance > 0) {
        for (u32 day = usual.currentIndex + 1; day < static_cast<u32>(usual.flowerMax); day++) {
            if (Func2FC2EC(100) < chance) {
                s32 next = entry->nextFg;
                if (static_cast<u32>(next) >= 254) {
                    next = 0;
                }
                flower.SetName(static_cast<u16>(next));
                field->PlaceItem(flower, info.x, info.z, 0);
                usual.randomFlowers.bits[info.index] |= info.bit;
                return;
            }
        }
    }
    usual.flowerForWilt.bits[info.index] |= info.bit;
}

// 0x00116174 (name is ours) a random buried gyroid (item::GROUP_GYROIDS) on the unit
void BuryRandomGroupItem(RandomPlacerUsual&, RandomPlacer& placer, const RandomPlacer::Info& info)
{
    placer.Remove(info);
    SvFgNameSet set;
    set.SetupFgNameSet(item::GROUP_GYROIDS);
    SvFgName item = set.PickFgName();
    Field* field = BsGrowUp::GetCurrentField();
    item.SetBuried();
    field->PlaceItem(item, info.x, info.z, 0);
}
} // namespace

namespace {
// the salts of the steps of GrowTownField (SeedDayRandom; the flower steps add the first day of the step)
const u32 SALT_SAPLINGS = 0x223A;
const u32 SALT_WILT = 0x223B;
const u32 SALT_BREEDING = 0x223C;
const u32 SALT_NEW_FLOWERS = 0x223D;
const u32 SALT_WEEDS = 0x223E;
const u32 SALT_CLOVERS = 0x223F;
const u32 SALT_RAFFLESIA = 0x2240;
const u32 SALT_XMAS_CEDARS = 0x2241;
const u32 SALT_TREES = 0x2242;
const u32 SALT_ROCKS = 0x2243;
const u32 SALT_FOSSILS = 0x2244;
const u32 SALT_DANDELIONS = 0x2245;
const u32 SALT_PITFALL_SEEDS = 0x2246;
const u32 SALT_RAIN_ITEMS = 0x2247;
const u32 SALT_ORE_ROCK = 0x2248;
const u32 SALT_STUMP_MUSHROOMS = 0x2249;
const u32 SALT_JACOBS_LADDER = 0x224A;

// more passed days than this: the days in the season part are 100
const s32 LONG_ABSENCE_DAYS = 190;
const u32 LONG_ABSENCE_SEASON_DAYS = 100;
// the days of one step of the flowers / dandelions, the days that count at most
const u32 STEP_DAYS = 7;
const u32 MAX_DAYS = 30;
// the money rocks (one per player), fossils, mushrooms, mushroom furniture, item trees, Christmas cedars per block, rain items
const u32 MONEY_ROCK_NUM = 4;
const s32 FOSSIL_NUM = 4;
const s32 MUSHROOM_NUM = 5;
const s32 ITEM_TREE_NUM = 2;
const u32 XMAS_CEDAR_NUM = 3;
const u32 RAIN_ITEM_NUM = 3;
const s32 BREEDING_NUM = 5;

// (inline) like RandomPlacer::DoRandom for the set bits of one block (block column 0..4, block row 0..3)
inline void DoRandomInBlock(RandomPlacer& placer, RandomPlacer::Func func, RandomPlacerUsual* usual, u32 maxCount,
                                          s32 blockX, s32 blockZ)
{
    placer.UpdateCount(blockX, blockZ);
    if (static_cast<u32>(placer.count) < maxCount) {
        maxCount = placer.count;
    }
    for (u32 i = 0; i < maxCount && placer.count > 0; i++) {
        const s32 number = Func2FC2EC(placer.count);
        RandomPlacer::Info info;
        info.index = blockZ * RandomPlacer::UNITS_PER_BLOCK * RandomPlacer::ROW_WORD_NUM + blockX;
        info.z = blockZ * RandomPlacer::UNITS_PER_BLOCK + RandomPlacer::UNIT_ORIGIN;
        s32 found = 0;
        bool isDone = false;
        for (u32 z = 0; z < RandomPlacer::UNITS_PER_BLOCK && !isDone; z++) {
            const RandomPlacer::Word word = placer.bits[info.index];
            if (word != 0) {
                info.x = blockX * RandomPlacer::UNITS_PER_BLOCK + RandomPlacer::UNIT_ORIGIN;
                info.bit = 1;
                for (info.localIndex = 0; info.localIndex < RandomPlacer::UNITS_PER_BLOCK; info.localIndex++) {
                    if ((placer.bits[info.index] & info.bit) != 0) {
                        if (number == found) {
                            usual->currentIndex = i;
                            func(*usual, placer, info);
                            isDone = true;
                            break;
                        }
                        found++;
                    }
                    info.bit <<= 1;
                    info.x++;
                }
            }
            info.z++;
            info.index += RandomPlacer::ROW_WORD_NUM;
        }
    }
}

// (inline) the days of a count that the step functions use: the day of the absence itself does not count
inline u32 GetStepDays(u32 days, bool isWithoutToday)
{
    if (days != 0) {
        if (isWithoutToday) {
            days--;
        }
        if (days > MAX_DAYS) {
            days = MAX_DAYS;
        }
    }
    return days;
}
} // namespace

// 0x00104B54 (name is ours)
void GrowTownField(s32 days, const nn::fnd::DateTimeParameters* today, const nn::fnd::DateTimeParameters* last, bool isFirst)
{
    CreateGrowUpHeap();
    RandomPlacerUsual* usual = NewCleared<RandomPlacerUsual>();
    usual->passedDays = days;
    // the days of the absence in the current season part
    if (static_cast<u32>(usual->passedDays) > static_cast<u32>(LONG_ABSENCE_DAYS)) {
        usual->unk4 = LONG_ABSENCE_SEASON_DAYS;
    } else {
        nn::fnd::DateTimeParameters partEnd = *last;
        nn::fnd::DateTimeParameters partStart = *last;
        u8 part = time::Func56D008();
        time::ToPreviousSeasonPartEnd(&part, &partEnd);
        part = time::Func56CF08();
        time::ToSeasonPartStart(&part, &partStart);
        if (event::IsNotBefore(partStart, *last)) {
            usual->unk4 = 0;
        } else {
            usual->unk4 = event::IsNotBefore(partEnd, *last) ? time::Func2FD4D8(&partEnd, last, true) : 0;
        }
        if (static_cast<u32>(usual->passedDays) < static_cast<u32>(usual->unk4)) {
            usual->unk4 = usual->passedDays;
        } else {
            partStart = event::MakeDateTime(today->year, partStart.month, partStart.day, partStart.hour, 0, 0, 0);
            if (event::IsNotBefore(partStart, partEnd) && event::IsNotBefore(*today, partStart)) {
                usual->unk4 += time::Func2FD4D8(today, &partStart, true);
            }
        }
    }
    usual->isRained = GetGardenPlus()->data.townData.dayInfo.HasFlag(SvTownDayInfo::FLAG_RAINED_YESTERDAY);
    if (isFirst) {
        usual->isRained = 0;
    }
    ForEachTownItem(Func10455C, usual);
    std::memcpy(usual->allTreeSaplings.bits, usual->treeSapling.bits, sizeof(usual->allTreeSaplings.bits));
    OrBits(usual->allTreeSaplings, usual->cedarSapling);
    OrBits(usual->allTreeSaplings, usual->palmSapling);
    OrBits(usual->allTreeSaplings, usual->bambooSapling);
    usual->empty.DoEach(RemoveBlockedEmptyUnit, usual);
    usual->allTree.DoEach(RemoveEmptyNorthUnits, usual);
    usual->placeable.DoEach(RemoveEmptyNorthUnits, usual);

    if (!isFirst) {
        SeedDayRandom(last, SALT_SAPLINGS);
        usual->GrowSaplings();
        // a Jacob's ladder in a shell block (the more there are, the rarer)
        if (g_TownEvaluation.overallRank == 0) {
            SeedDayRandom(last, SALT_JACOBS_LADDER);
            const u32 chance = 50 / static_cast<u32>(usual->counts[RandomPlacerUsual::COUNT_JACOBS_LADDER] + 1);
            s32 blockX;
            s32 blockZ;
            if (static_cast<u32>(Func2FC2EC(100)) <= chance && PickRandomShellBlock(usual, &blockX, &blockZ)) {
                RandomPlacer& misc = usual->GetMisc();
                misc.Clear();
                for (s32 z = 0; z < static_cast<s32>(RandomPlacer::UNITS_PER_BLOCK); z++) {
                    for (s32 x = 0; x < static_cast<s32>(RandomPlacer::UNITS_PER_BLOCK); x++) {
                        misc.SetInBlock(x, z, blockX, blockZ);
                    }
                }
                misc.DoEach(FilterJacobsLadderUnit, usual);
                misc.DoRandom(PlaceJacobsLadder, usual, 1);
            }
        }

        // the flowers in steps of seven days: wilting, breeding, new flowers
        u32 flowerDays = usual->passedDays;
        if (flowerDays > MAX_DAYS) {
            flowerDays = MAX_DAYS;
        }
        if (usual->isRained) {
            usual->flowerForWilt.Clear();
        }
        for (u32 i = 0; i < flowerDays; i += STEP_DAYS) {
            u32 n = flowerDays - i;
            if (n > STEP_DAYS) {
                n = STEP_DAYS;
            }
            usual->randomFlowers.DoEach(Func114FA8, usual);
            SeedDayRandom(last, SALT_WILT + i);
            if (!GetGardenPlus()->data.townData.townFlags.beautifulOrdinance) {
                usual->flowerMax = n;
                usual->flowerForWilt.DoEach(WiltFlower, usual);
            }
            if (i == 0) {
                SeedDayRandom(last, SALT_BREEDING);
                usual->usualFlower.DoRandom(BreedFlowerPair, usual, BREEDING_NUM);
                DoRandomUntil(usual->usualFlower, Func115AA4, usual);
                usual->usualFlower.Clear();
                if (!GetGardenPlus()->data.townData.townFlags.beautifulOrdinance) {
                    usual->flowerMax = n - 1;
                    if (usual->flowerMax != 0) {
                        usual->flower.DoEach(WiltFlower, usual);
                    }
                }
                OrBits(usual->flowerForWilt, usual->flower);
                usual->flower.Clear();
            }
            SeedDayRandom(last, SALT_NEW_FLOWERS + i);
            usual->flowerMax = n;
            usual->empty.DoRandom(PlaceRandomFlower, usual, n);
            if (i == 0) {
                if (!GetGardenPlus()->data.townData.townFlags.beautifulOrdinance) {
                    n--;
                    usual->flowerMax = n;
                    if (n != 0) {
                        usual->wiltedFlower.DoEach(WiltFlower, usual);
                    }
                }
                OrBits(usual->flowerForWilt, usual->wiltedFlower);
                usual->wiltedFlower.Clear();
            }
        }

        if (GetGardenPlus()->data.townData.townFlags.unk_0xB_4) {
            ForEachTownItem(Func105BCC, NULL);
            GetGardenData()->townData.townFlags.SetUnk_0xB_4(0);
            for (u32 i = 0; i < 4; i++) {
                const u8 player = static_cast<u8>(i);
                // (the original calls it and drops the result)
                GetGardenData();
                if (!SvIsAnyPlayerSaveNo(static_cast<PlayerSaveNumber>(player))) {
                    continue;
                }
                SvPlayer* svPlayer = GetGardenData()->players.Get(player);
                if (svPlayer == NULL) {
                    continue;
                }
                svPlayer->playerFlags.unk_0x19_5 = 0;
                svPlayer->AddInitiativeProgress(SvInitiative::GardenGrooming,
                                                 SvGetInitiativeInfo(SvInitiative::GardenGrooming)->goal);
            }
        }

        // weeds (none on the day after Weeding Day) and clovers
        const bool isWithoutToday = true;
        if (days > 1 || !event::IsActive(event::EVENT_ID_WEEDING_DAY)) {
            SeedDayRandom(last, SALT_WEEDS);
            const u32 weedDays = GetStepDays(usual->passedDays, isWithoutToday);
            if (GetGardenPlus()->data.townData.townFlags.beautifulOrdinance) {
                for (u32 i = 0; i < weedDays; i++) {
                    if (Func2FC2EC(100) < 10) {
                        usual->empty.DoRandom(PlaceRandomWeed, usual, 1);
                    }
                }
            } else {
                for (u32 i = 0; i < weedDays; i++) {
                    usual->empty.DoRandom(PlaceRandomWeed, usual, 2);
                }
            }
            SeedDayRandom(last, SALT_CLOVERS);
            const u32 cloverDays = GetStepDays(usual->unk4, isWithoutToday);
            for (u32 i = 0; i < cloverDays; i++) {
                if (Func2FC2EC(100) < 50) {
                    usual->empty.DoRandom(PlaceClovers, usual, 1);
                }
            }
        }
    }

    // fossils, pitfall seeds and the buried items after rain
    SeedDayRandom(last, SALT_FOSSILS);
    if (static_cast<u32>(usual->counts[RandomPlacerUsual::COUNT_FOSSIL]) < static_cast<u32>(FOSSIL_NUM)) {
        usual->buriedItem = SvFgName::NAME_FOSSIL;
        usual->empty.DoRandom(BuryItem, usual, FOSSIL_NUM - usual->counts[RandomPlacerUsual::COUNT_FOSSIL]);
    }
    if (!isFirst) {
        SeedDayRandom(last, SALT_PITFALL_SEEDS);
        if (usual->counts[RandomPlacerUsual::COUNT_PITFALL] == 0) {
            usual->buriedItem = SvFgName::NAME_PITFALL_SEED;
            usual->empty.DoRandom(BuryItem, usual, 1);
        }
        if (usual->isRained) {
            SeedDayRandom(last, SALT_RAIN_ITEMS);
            usual->empty.DoRandom(BuryRandomGroupItem, usual, RAIN_ITEM_NUM);
        }
    }

    // the rocks: the money rocks of the players
    SeedDayRandom(last, SALT_ROCKS);
    usual->rock.DoEach(ResetRock, usual);
    usual->specialRock.DoRandom(MakeMoneyRock, usual, MONEY_ROCK_NUM);

    // Christmas cedars in the two northern block rows (December 15 to January 3)
    if ((today->month >= 12 && today->day >= 15) || (today->month <= 1 && today->day <= 3)) {
        SeedDayRandom(last, SALT_XMAS_CEDARS);
        for (s32 blockZ = 0; blockZ < 2; blockZ++) {
            for (s32 blockX = 0; blockX < static_cast<s32>(RandomPlacer::BLOCK_COLUMN_NUM); blockX++) {
                const u32 num = usual->xmas.UpdateCount(blockX, blockZ);
                if (num < XMAS_CEDAR_NUM) {
                    DoRandomInBlock(usual->cedar, PlaceXmasCedar, usual, XMAS_CEDAR_NUM - num, blockX, blockZ);
                }
            }
        }
    }

    // trees with bees (one per block column without one), item trees, money trees (one per block without one)
    SeedDayRandom(last, SALT_TREES);
    for (u32 blockX = 0; blockX < RandomPlacer::BLOCK_COLUMN_NUM; blockX++) {
        if (!usual->hasBeeTreeColumn[blockX]) {
            DoRandomInBlockColumn(&usual->nonFruitTree, PlaceBeeTree, usual, 1, blockX);
        }
    }
    if (static_cast<u32>(usual->counts[RandomPlacerUsual::COUNT_ITEM_TREE]) < static_cast<u32>(ITEM_TREE_NUM)) {
        usual->nonFruitTree.DoRandom(PlaceItemTree, usual, ITEM_TREE_NUM - usual->counts[RandomPlacerUsual::COUNT_ITEM_TREE]);
    }
    for (s32 blockZ = 0; blockZ < static_cast<s32>(RandomPlacer::BLOCK_ROW_NUM); blockZ++) {
        for (s32 blockX = 0; blockX < static_cast<s32>(RandomPlacer::BLOCK_COLUMN_NUM); blockX++) {
            if (!usual->hasMoneyTree[blockX][blockZ]) {
                DoRandomInBlock(usual->nonFruitTree, PlaceMoneyTree, usual, 1, blockX, blockZ);
            }
        }
    }

    // a rafflesia (the town rank 4, none kept)
    if (!isFirst) {
        SeedDayRandom(last, SALT_RAFFLESIA);
        if (g_TownEvaluation.overallRank == 4 && !usual->isRafflesiaKept) {
            RandomPlacer& misc = usual->GetMisc();
            misc.Clear();
            RandomPlacerUsual::CopyBits(misc, usual->empty);
            misc.DoRandom(PlaceRafflesia, usual);
        }
    }

    // a mushroom next to a special stump (20 percent)
    SeedDayRandom(last, SALT_STUMP_MUSHROOMS);
    if (Func2FC2EC(100) <= 20) {
        RandomPlacer& misc = usual->GetMisc();
        misc.Clear();
        usual->specialStump.DoEach(MarkSouthAndSideUnits, usual);
        RandomPlacerUsual::AndBits(misc, usual->empty);
        misc.DoRandom(PlaceStumpMushroom, usual, 1);
    }

    // the mushrooms of November next to trees and stumps
    if (today->month == 11 &&
        static_cast<u32>(usual->counts[RandomPlacerUsual::COUNT_MUSHROOM] + usual->counts[RandomPlacerUsual::COUNT_MUSH_FTR]) <
            static_cast<u32>(MUSHROOM_NUM)) {
        RandomPlacer& misc = usual->GetMisc();
        misc.Clear();
        usual->soilTree.DoEach(MarkSouthAndSideUnits, usual);
        usual->cutTree.DoEach(MarkSouthAndSideUnits, usual);
        RandomPlacerUsual::AndBits(misc, usual->empty);
        if (usual->counts[RandomPlacerUsual::COUNT_MUSH_FTR] == 0) {
            misc.DoRandom(PlaceMushFtr, usual, 1);
        }
        const s32 mushrooms = usual->counts[RandomPlacerUsual::COUNT_MUSHROOM];
        if (static_cast<u32>(mushrooms + 1) < static_cast<u32>(MUSHROOM_NUM)) {
            misc.DoRandom(PlaceMushroom, usual, MUSHROOM_NUM - 1 - mushrooms);
        }
    }

    // dandelions in steps of seven days; in the first step also around the units of the byte pairs of the day
    if (!isFirst) {
        SeedDayRandom(last, SALT_DANDELIONS);
        u32 dandelionDays = usual->unk4;
        if (dandelionDays > MAX_DAYS) {
            dandelionDays = MAX_DAYS;
        }
        for (u32 i = 0; i < dandelionDays; i += STEP_DAYS) {
            u32 n = dandelionDays - i;
            if (n > STEP_DAYS) {
                n = STEP_DAYS;
            }
            usual->dandelionPuffs.DoEach(RemoveItemByChance, usual);
            usual->flowerMax = n;
            usual->dandelions.DoEach(TurnDandelionToPuff, usual);
            usual->flowerMax = n;
            usual->empty.DoRandom(PlaceDandelions, usual, n);
            if (i == 0) {
                const u32 pairNum = GetGardenPlus()->data.townData.dayInfo.bytePairNum;
                for (u32 j = 0; j < pairNum; j++) {
                    const u8* unit = GetGardenPlus()->data.townData.dayInfo.GetBytePair(j);
                    if (unit == NULL) {
                        continue;
                    }
                    RandomPlacer& misc = usual->GetMisc();
                    misc.Clear();
                    for (s32 dz = -1; dz <= 1; dz++) {
                        for (s32 dx = -1; dx <= 1; dx++) {
                            const u32 x = unit[0] + dx;
                            const u32 z = unit[1] + dz;
                            if (x - RandomPlacer::UNIT_ORIGIN < RandomPlacer::BLOCK_COLUMN_NUM * RandomPlacer::UNITS_PER_BLOCK &&
                                z >= RandomPlacer::UNIT_ORIGIN &&
                                z < RandomPlacer::UNIT_ORIGIN + RandomPlacer::BLOCK_ROW_NUM * RandomPlacer::UNITS_PER_BLOCK) {
                                misc.Set(x, z);
                            }
                        }
                    }
                    RandomPlacerUsual::AndBits(misc, usual->empty);
                    misc.DoRandom(PlaceDandelionsAround, usual, n);
                }
                GetGardenData()->townData.dayInfo.ClearBytePairs();
            }
        }
    }

    // a rock that breaks into an ore (when there is none)
    if (!usual->hasOreRock) {
        SeedDayRandom(last, SALT_ORE_ROCK);
        RandomPlacer& misc = usual->GetMisc();
        misc.Clear();
        RandomPlacerUsual::CopyBits(misc, usual->empty);
        misc.DoRandom(PlaceOreRock, usual);
    }
    usual->manure.DoEach(Func114FA8, usual);
    DestroyGrowUpHeap();
    fgobj::ClearTreeCutCounters();
}
