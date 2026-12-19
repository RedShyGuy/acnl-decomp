// The map of the town (SvTownMap; names are ours).

#include "Other/dHelpers2F.h"
#include "Sv/dSvTown.h"

namespace {
// the acres of the item part of the town and the slots of an acre
const u32 ITEM_ACRE_COLUMN_NUM = 5;

const u32 ITEM_ACRE_ROW_NUM = 4;
} // namespace

// 0x002FAECC (name is ours)
SvFgBlock* SvTownMap::Func2FAECC(s32 x, s32 z)
{
    if (static_cast<u32>(x) < 5 && static_cast<u32>(z) < 4) {
        return &townItems[z * 5 + x];
    }
    return NULL;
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
