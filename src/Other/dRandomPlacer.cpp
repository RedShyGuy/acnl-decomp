#include "Other/dRandomPlacer.h"
#include "Player/dPlayerWork.h"

#include "Bs/dBsGrowUp.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dAcreInfo.h"
#include "field/dField.h"
#include "field/field_Extern.h"
#include "stage/stage_Api.h"
#include "netgame/netgame_Api.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvTown.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "field/dFieldGrowth.h"
#include "Item/item_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvGardenPlus.h"

// The ARM part of the growth helpers (names are ours unless noted).

// 0x00953BAC
u8 BsGrowUp::s_Unknown953BAC;
// 0x00953BAD
FieldName BsGrowUp::s_CurrentField;
// 0x00953BB0
s32 BsGrowUp::s_ShellBlockNum;
// 0x00953BB4
sead::Heap* BsGrowUp::s_pHeap;
// 0x00A15898
RandomPlacer g_ShellPlacer;

// 0x005CFE8C (name is ours)
AcreInfo::AcreInfo(s32 blockX, s32 blockZ, FieldName field)
{
    bg = NULL;
    acre = BG_NAME_NONE;
    kind = KIND_NONE;
    kind2 = KIND2_NONE;
    Field* f = stage::GetField(field);
    if (f == NULL) {
        return;
    }
    bg = f->GetBg(blockX, blockZ);
    if (bg == NULL) {
        return;
    }
    acre = bg->GetName();
    if (acre < BG_NAME_NUM) {
        kind = Func6060E8(acre);
        kind2 = Func6060F8(acre);
    }
}

// 0x002FF210 (name is ours)
SvFgBlock* SvTownDataUnk1CA92::GetItemBlock(s32 x, s32 z)
{
    if (x < 2 && z < 2) {
        return &islandItems[z * 2 + x];
    }
    return NULL;
}

// 0x002FF8AC (name is ours)
bool IsShellBlock(s32 blockX, s32 blockZ, FieldName field)
{
    // the kinds 2 of the beach acres (the fourth byte only fills the word)
    const u8 kinds2[4] = {11, 12, 13, 0xFF};
    const AcreInfo info(blockX, blockZ, field);
    bool result = false;
    if (kinds2[0] == info.kind2) {
        result = true;
    }
    if (kinds2[1] == info.kind2) {
        result = true;
    }
    if (kinds2[2] == info.kind2) {
        result = true;
    }
    if (info.kind == 40 || info.kind == 36) {
        result = true;
    }
    return result;
}

// 0x002FC1A4 (name is ours)
u8 GetTownStateOrDefault()
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return 10;
    }
    return PlayerGetOwnSvPlayer() != NULL ? g_Unk954F88 : 11;
}

namespace {
// 0x008668E0
const u32 s_ShellTable7[10] = {0, 0, 3, 8, 13, 16, 31, 56, 96, 100};
// 0x00866908
const u32 s_ShellTableDefault[10] = {2, 5, 10, 20, 30, 35, 45, 65, 95, 100};
// 0x00866930
const u32 s_ShellTable6[10] = {5, 15, 25, 35, 45, 55, 65, 75, 90, 100};
} // namespace

// 0x00953C08
const u32* const g_ShellTables[3] = {s_ShellTable7, s_ShellTableDefault, s_ShellTable6};

// 0x002FCF34 (name is ours)
bool IsBreedingFlowerFgKind(u8 fgKind)
{
    return fgKind == SvFgName::FG_KIND_TULIP || fgKind == SvFgName::FG_KIND_PANSY || fgKind == SvFgName::FG_KIND_COSMOS ||
           fgKind == SvFgName::FG_KIND_ROSE || fgKind == SvFgName::FG_KIND_LILY || fgKind == SvFgName::FG_KIND_VIOLET ||
           fgKind == SvFgName::FG_KIND_CARNATION;
}

// the Thumb part of the file
#pragma thumb

// RandomPlacer and the walks over the item blocks (Thumb; names after libgarden where noted in the header).

// 0x002FBAE4
u32 RandomPlacer::UpdateCount()
{
    count = 0;
    for (s32 i = 0; i < static_cast<s32>(WORD_NUM); i++) {
        if (bits[i] != 0) {
            count += s_NibbleBitCounts[bits[i] & 0xF];
            count += s_NibbleBitCounts[(bits[i] >> 4) & 0xF];
            count += s_NibbleBitCounts[(bits[i] >> 8) & 0xF];
            count += s_NibbleBitCounts[bits[i] >> 12];
        }
    }
    return count;
}

// 0x002FE160 (name after libgarden)
u32 RandomPlacer::UpdateCount(s32 blockX, s32 blockZ)
{
    const Word* row = &bits[blockZ * UNITS_PER_BLOCK * ROW_WORD_NUM + blockX];
    count = 0;
    for (s32 i = 0; i < static_cast<s32>(UNITS_PER_BLOCK); i++) {
        if (*row != 0) {
            count += s_NibbleBitCounts[*row & 0xF];
            count += s_NibbleBitCounts[(*row >> 4) & 0xF];
            count += s_NibbleBitCounts[(*row >> 8) & 0xF];
            count += s_NibbleBitCounts[*row >> 12];
        }
        row += ROW_WORD_NUM;
    }
    return count;
}

// 0x002FDDAC
bool RandomPlacer::Find(Info& out, s32 number) const
{
    s32 n = 0;
    out.x = UNIT_ORIGIN;
    out.z = UNIT_ORIGIN;
    for (out.index = 0; out.index < WORD_NUM; out.index++) {
        if (bits[out.index] != 0) {
            out.bit = 1;
            for (out.localIndex = 0; out.localIndex < UNITS_PER_BLOCK; out.localIndex++) {
                if (bits[out.index] & out.bit) {
                    if (number == n) {
                        return true;
                    }
                    n++;
                }
                out.bit <<= 1;
                out.x++;
            }
        } else {
            out.x += UNITS_PER_BLOCK;
        }
        if (out.x >= UNIT_X_END) {
            out.z++;
            out.x = UNIT_ORIGIN;
        }
    }
    return false;
}

// 0x002FBC74 (name after libgarden)
void RandomPlacer::DoRandom(Func func, RandomPlacerUsual* usual)
{
    UpdateCount();
    while (count > 0) {
        Info info;
        if (Find(info, Func2FC2EC(count))) {
            func(*usual, *this, info);
        }
    }
}

// 0x002FDBD8 | libgarden [tier A]
void RandomPlacer::DoRandom(Func func, RandomPlacerUsual* usual, u32 maxCount)
{
    UpdateCount();
    if (static_cast<u32>(count) < maxCount) {
        maxCount = count;
    }
    for (u32 i = 0; i < maxCount && count > 0; i++) {
        Info info;
        if (Find(info, Func2FC2EC(count))) {
            if (usual != NULL) {
                usual->currentIndex = i;
            }
            func(*usual, *this, info);
        }
    }
}

// 0x002FBB40 (name after libgarden)
void RandomPlacer::DoEach(Func func, RandomPlacerUsual* usual) const
{
    Info info;
    info.x = UNIT_ORIGIN;
    info.z = UNIT_ORIGIN;
    for (info.index = 0; info.index < WORD_NUM; info.index++) {
        if (bits[info.index] != 0) {
            info.bit = 1;
            for (info.localIndex = 0; info.localIndex < UNITS_PER_BLOCK; info.localIndex++) {
                if (bits[info.index] & info.bit) {
                    func(*usual, const_cast<RandomPlacer&>(*this), info);
                }
                info.bit <<= 1;
                info.x++;
            }
        } else {
            info.x += UNITS_PER_BLOCK;
        }
        if (info.x >= UNIT_X_END) {
            info.z++;
            info.x = UNIT_ORIGIN;
        }
    }
}

// 0x002FF138 (name is ours)
bool RandomPlacer::FindNeighbor(NeighborFunc func, void* arg, const Info& info)
{
    const u32 left = info.x - 1;
    const u32 right = info.x + 1;
    const u32 bottom = info.z + 1;
    for (u32 z = info.z - 1; z <= bottom; z++) {
        for (u32 x = left; x <= right; x++) {
            if (info.x == x && info.z == z) {
                continue;
            }
            Info neighbor;
            neighbor.index = GetIndex(x, z);
            neighbor.localIndex = x % UNITS_PER_BLOCK;
            neighbor.x = x;
            neighbor.z = z;
            neighbor.bit = 1 << neighbor.localIndex;
            if (func(arg, &neighbor)) {
                return true;
            }
        }
    }
    return false;
}

// 0x002FAF04 (name is ours)
// 0x002FD634 (copy)
void ForEachTownItem(FieldItemFunc func, void* arg)
{
    SvTownMap* map = &GetGardenData()->townData.townMap;
    for (s32 blockZ = 0; blockZ < static_cast<s32>(RandomPlacer::BLOCK_ROW_NUM); blockZ++) {
        for (s32 blockX = 0; blockX < static_cast<s32>(RandomPlacer::BLOCK_COLUMN_NUM); blockX++) {
            SvFgBlock* block = map->Func2FAECC(blockX, blockZ);
            if (block == NULL) {
                continue;
            }
            SvFgName* item = block->GetFg(0, 0);
            for (s32 z = 0; z < static_cast<s32>(RandomPlacer::UNITS_PER_BLOCK); z++) {
                for (s32 x = 0; x < static_cast<s32>(RandomPlacer::UNITS_PER_BLOCK); x++) {
                    func(item, arg, block, x, z, blockX, blockZ);
                    item++;
                }
            }
        }
    }
}

namespace {
// (the function type of ForEachIslandItem's call)
typedef void (*IslandFunc)(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z);
} // namespace

// 0x002FEDC4 (name is ours)
void ForEachIslandItem(FieldItemFunc func, void* arg)
{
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
                    reinterpret_cast<IslandFunc>(func)(item, arg, block, x, z);
                    item++;
                }
            }
        }
    }
}

// 0x002FC9D8 (name after libgarden)
Field* BsGrowUp::GetCurrentField()
{
    Field* field = stage::GetField(s_CurrentField);
    if (field == NULL) {
        // 0x00A15860 (guard 0x00953BB8)
        static Field s_DummyField;
        return &s_DummyField;
    }
    return field;
}

// 0x002FF920 (name is ours)
void PlaceShells(FieldName field, s32 blockX, s32 blockZ, u32 maxNum, u32 minNum)
{
    BsGrowUp::s_CurrentField = field;
    u32 num = 0;
    g_ShellPlacer.Clear();
    Field* current = BsGrowUp::GetCurrentField();
    for (s32 z = 0; z < static_cast<s32>(RandomPlacer::UNITS_PER_BLOCK); z++) {
        const s32 unitZ = blockZ * RandomPlacer::UNITS_PER_BLOCK + z;
        for (s32 x = 0; x < static_cast<s32>(RandomPlacer::UNITS_PER_BLOCK); x++) {
            const s32 unitX = blockX * RandomPlacer::UNITS_PER_BLOCK + x;
            const SvFgName* item = current->GetFg(unitX, unitZ, 0);
            if (item == NULL) {
                continue;
            }
            if (FdInfo::HasFlag08(blockX, blockZ, x, z, BsGrowUp::s_CurrentField)) {
                if (item->IsEmpty()) {
                    if (static_cast<u32>(unitX - RandomPlacer::UNIT_ORIGIN) <
                            RandomPlacer::BLOCK_COLUMN_NUM * RandomPlacer::UNITS_PER_BLOCK &&
                        static_cast<u32>(unitZ) >= RandomPlacer::UNIT_ORIGIN &&
                        static_cast<u32>(unitZ) < RandomPlacer::UNIT_ORIGIN + RandomPlacer::BLOCK_ROW_NUM * RandomPlacer::UNITS_PER_BLOCK) {
                        g_ShellPlacer.Set(unitX, unitZ);
                    }
                } else if (item->IsUsual() && item->GetKind() == item::KIND_SHELL && !item->IsBuried()) {
                    num++;
                }
            } else if (item->IsUsual() && item->GetKind() == item::KIND_SHELL &&
                       !HasAttributeFlag02At(unitX, unitZ, BsGrowUp::s_CurrentField)) {
                current->PlaceItem(SvFgName::s_Empty, unitX, unitZ, 0);
            }
        }
    }
    if (num < minNum) {
        u32 newNum = minNum - num;
        if (newNum > maxNum) {
            newNum = maxNum;
        }
        g_ShellPlacer.DoRandom(PlaceShell, NULL, newNum);
    }
}

// 0x002FD0D0 (name after libgarden)
RandomPlacerUsual::RandomPlacerUsual()
{
    for (s32 i = 0; i < COUNT_NUM; i++) {
        counts[i] = 0;
    }
    isRafflesiaKept = 0;
    // (only the last column is cleared; the object is cleared before)
    hasBeeTreeColumn[RandomPlacer::BLOCK_COLUMN_NUM - 1] = 0;
    for (u32 z = 0; z < RandomPlacer::BLOCK_ROW_NUM; z++) {
        for (u32 x = 0; x < RandomPlacer::BLOCK_COLUMN_NUM; x++) {
            isShellBlock[x][z] = IsShellBlock(x + 1, z + 1, FIELD_NAME_TOWN);
            hasMoneyTree[x][z] = 0;
        }
    }
    buriedItem = SvFgName::NAME_EMPTY;
    hasOreRock = 0;
    BsGrowUp::s_CurrentField = FIELD_NAME_TOWN;
}

// 0x002FD754 (name is ours)
void RandomPlacerUsual::GrowSaplings()
{
    if (static_cast<s32>(treeSapling.UpdateCount() + cedarSapling.UpdateCount() + palmSapling.UpdateCount() +
                         bushSapling.UpdateCount() + bambooSapling.UpdateCount()) > 0) {
        if (cedarSapling.count > 0) {
            cedarSapling.DoEach(CheckCedarSapling, this);
        }
        if (palmSapling.count > 0) {
            palmSapling.DoEach(CheckPalmSapling, this);
        }
        if (treeSapling.count > 0) {
            treeSapling.DoEach(Func116218, this);
        }
        if (bambooSapling.count > 0) {
            bambooSapling.DoEach(Func116218, this);
        }
        if (bushSapling.count > 0) {
            bushSapling.DoEach(Func116278, this);
        }
        GetWorkA().Clear();
        if (cedarSapling.count > 0) {
            cedarSapling.DoEach(Func115134, this);
        }
        if (treeSapling.count > 0) {
            treeSapling.DoEach(Func115134, this);
        }
        if (bambooSapling.count > 0) {
            bambooSapling.DoEach(Func115134, this);
        }
        if (bushSapling.count > 0) {
            bushSapling.DoEach(Func115134, this);
        }
        RandomPlacer& work = GetWorkB();
        if (cedarSapling.count != 0 || palmSapling.count != 0 || treeSapling.count != 0 || bambooSapling.count != 0) {
            CopyBits(work, allTreeSaplings);
            work.DoEach(Func1162D8, this);
            work.DoEach(WiltSaplingsAroundPattern2, this);
            work.DoEach(Func116318, this);
        }
        if (cedarSapling.count != 0 || palmSapling.count != 0 || treeSapling.count != 0 || bambooSapling.count != 0) {
            CopyBits(work, allTreeSaplings);
            work.DoEach(Func116338, this);
            work.DoRandom(WiltCrowdedSapling, this);
        }
        if (bushSapling.count != 0) {
            CopyBits(work, bushSapling);
            work.DoEach(FilterCrowdedBushSapling, this);
            work.DoRandom(WiltCrowdedBushSapling, this);
        }
        CopyBits(work, allTreeSaplings);
        OrBits(work, bushSapling);
        GetWorkA().Clear();
        work.DoEach(RemoveSmallSaplingGroup, this);
        work.DoRandom(WiltSaplingOfLargeGroup, this);
    }
    fruitTree.DoEach(GrowTreeFruit, this);
    OrBits(treeGrowUp, treeSapling);
    OrBits(treeGrowUp, cedarSapling);
    OrBits(treeGrowUp, palmSapling);
    OrBits(treeGrowUp, bambooSapling);
    OrBits(treeGrowUp, bushSapling);
    OrBits(treeGrowUp, bush);
    OrBits(treeGrowUp, allTree);
    OrBits(soilTree, treeSapling);
    OrBits(soilTree, cedarSapling);
    treeGrowUp.DoEach(GrowPlant, this);
    deadTree.DoEach(ReviveDeadTree, this);
    bamboo.DoEach(GrowBamboo, this);
}

#pragma arm
