#include "Sv/dSvDayChangeB.h"

#include <cstring>

#include "field/dField.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadNew.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvTown.h"
#include "time/time_Api.h"
#include "weather/weather_Api.h"

namespace {
// the acres of the item part of the town and the slots of an acre
const u32 ITEM_ACRE_COLUMN_NUM = 5;
const u32 ITEM_ACRE_ROW_NUM = 4;
const u32 ACRE_UNIT_NUM = 16;
// the counts 0..255 (one more for the counting sort) and all slots of the 20 acres
const u32 GRASS_COUNT_NUM = 257;
const u32 GRASS_SLOT_NUM = ITEM_ACRE_COLUMN_NUM * ITEM_ACRE_ROW_NUM * ACRE_UNIT_NUM * ACRE_UNIT_NUM;
const u32 PLAYER_HOUSE_NUM = 4;
} // namespace

// 0x004DCF30 (name is ours)
u32 GetMedianGrassWear()
{
    sead::Heap* heap = HeapInit::s_pWorkHeap;
    if (heap == NULL) {
        return 0;
    }
    u16* counts = new (heap, 4) u16[GRASS_COUNT_NUM];
    std::memset(counts, 0, GRASS_COUNT_NUM * sizeof(u16));
    u8* sorted = new (heap, 4) u8[GRASS_SLOT_NUM];
    for (u32 z = 0; z < ITEM_ACRE_ROW_NUM; z++) {
        for (u32 x = 0; x < ITEM_ACRE_COLUMN_NUM; x++) {
            const SvAcreGrass* grass = GetGardenPlus()->data.townData.townMap.GetGrassToday(x, z);
            for (u32 unitZ = 0; unitZ < ACRE_UNIT_NUM; unitZ++) {
                for (u32 unitX = 0; unitX < ACRE_UNIT_NUM; unitX++) {
                    counts[grass->GetSlot(unitX, unitZ) + 1]++;
                }
            }
        }
    }
    for (u32 i = 1; i < GRASS_COUNT_NUM - 1; i++) {
        counts[i] += counts[i - 1];
    }
    for (u32 z = 0; z < ITEM_ACRE_ROW_NUM; z++) {
        for (u32 x = 0; x < ITEM_ACRE_COLUMN_NUM; x++) {
            const SvAcreGrass* grass = GetGardenPlus()->data.townData.townMap.GetGrassToday(x, z);
            for (u32 unitZ = 0; unitZ < ACRE_UNIT_NUM; unitZ++) {
                for (u32 unitX = 0; unitX < ACRE_UNIT_NUM; unitX++) {
                    u16* count = &counts[grass->GetSlot(unitX, unitZ)];
                    sorted[*count] = grass->GetSlot(unitX, unitZ);
                    (*count)++;
                }
            }
        }
    }
    const u32 median = (sorted[GRASS_SLOT_NUM / 2 - 1] + sorted[GRASS_SLOT_NUM / 2 + 1]) >> 1;
    delete[] counts;
    delete[] sorted;
    return median;
}

// 0x0016924C (name is ours)
bool HasSnowedYesterday(const nn::fnd::DateTimeParameters* date)
{
    bool result = false;
    if (GetGardenPlus()->data.townData.dayInfo.HasFlag(SvTownDayInfo::FLAG_RAINED_YESTERDAY)) {
        result = weather::IsSnowCoverSeasonPart(time::GetSeasonPart(*date));
    }
    return result;
}

// 0x00614180 (name is ours)
// 0x0075EB88 (copy)
SvAcreGrass* SvTownMap::GetGrassToday(u32 x, u32 z)
{
    if (x >= ITEM_ACRE_COLUMN_NUM || z >= ITEM_ACRE_ROW_NUM) {
        return &mapGrassToday[0];
    }
    return &mapGrassToday[z * ITEM_ACRE_COLUMN_NUM + x];
}

// 0x007101C8 (name is ours)
u8 SvAcreGrass::GetSlot(u32 x, u32 z) const
{
    return slots[z * ACRE_UNIT_NUM + x];
}

// 0x00614384 (name is ours)
u8* GetFieldGrassData(FieldGrass* grass)
{
    return grass->data;
}

// 0x002EC39C (name is ours)
void UpdatePlayerHousesDay(SvPlayerHouseList* houses, s32 days)
{
    for (u32 i = 0; i < PLAYER_HOUSE_NUM; i++) {
        Func10A1A0(&houses->houses[i], i, days);
    }
}

