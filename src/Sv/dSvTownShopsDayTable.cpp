#include "Sv/dSvTownShopsDay.h"

// The constant tables of the daily functions of the shops (in their own file, else GCC folds them into the code) and
// the getters of the item numbers of Leif's shop (copies in the shared area). All names are ours.

namespace {
// the number of the places of the categories of Leif's shop by the unlock status 0..4 (the table 0x00890477 is in
// dHelpers30.cpp)
// 0x00890468
const u8 s_LeifItemNum890468[5] = {0, 0, 0, 1, 1};
// 0x0089046D
const u8 s_LeifItemNum89046D[5] = {0, 0, 1, 1, 2};
// 0x00890472
const u8 s_LeifItemNum890472[5] = {0, 0, 1, 1, 1};
// 0x0089047C
const u8 s_LeifItemNum89047C[5] = {0, 0, 0, 2, 2};
// 0x00890481
const u8 s_LeifItemNum890481[5] = {0, 0, 2, 2, 2};
// 0x00890486
const u8 s_LeifItemNum890486[5] = {0, 0, 0, 0, 1};
} // namespace

// 0x0071D1EC (name is ours)
u8 GetLeifItemNum890468(const SvLeifShop* shop)
{
    return s_LeifItemNum890468[shop->unlockStatus];
}

// 0x0071D2C4 (name is ours)
u8 GetLeifItemNum89046D(const SvLeifShop* shop)
{
    return s_LeifItemNum89046D[shop->unlockStatus];
}

// 0x0071D200 (name is ours)
u8 GetLeifItemNum890472(const SvLeifShop* shop)
{
    return s_LeifItemNum890472[shop->unlockStatus];
}

// 0x0071CFE8 (name is ours)
u8 GetLeifItemNum89047C(const SvLeifShop* shop)
{
    return s_LeifItemNum89047C[shop->unlockStatus];
}

// 0x0071CFFC (name is ours)
u8 GetLeifItemNum890481(const SvLeifShop* shop)
{
    return s_LeifItemNum890481[shop->unlockStatus];
}

// 0x0071D064 (name is ours)
u8 GetLeifItemNum890486(const SvLeifShop* shop)
{
    return s_LeifItemNum890486[shop->unlockStatus];
}

// the two hats of the New Year (Func2A80D4; the pair is picked per year)
// 0x00890458
extern const u16 s_NewYearsHats[4][2] = {
    {SvFgName::NAME_RED_NEW_YEARS_HAT, SvFgName::NAME_Y_NEW_YEARS_HAT},
    {SvFgName::NAME_RED_NEW_YEARS_HAT, SvFgName::NAME_BLUE_NEW_YEARS_HAT},
    {SvFgName::NAME_Y_NEW_YEARS_HAT, SvFgName::NAME_GREEN_NEW_YEARS_HAT},
    {SvFgName::NAME_Y_NEW_YEARS_HAT, SvFgName::NAME_BLUE_NEW_YEARS_HAT},
};

// the item kinds of the premium items of Re-Tail (Func24E690): furniture, walls, carpets / gyroids, ores, umbrellas,
// songs / clothes
// 0x0089048C
extern const u8 s_ReTailFurnitureKinds[3] = {item::KIND_DUMMY_FTR, item::KIND_DUMMY_WALL, item::KIND_CARPET};
// 0x0089048F
extern const u8 s_ReTailOtherKinds[4] = {item::KIND_HANIWA, item::KIND_ORE, item::KIND_UMBRELLA, item::KIND_MUSIC};
// 0x008904A2
extern const u8 s_ReTailClothesKinds[7] = {
    item::KIND_TOPS, item::KIND_ONE_PIECE_OUTFIT, item::KIND_BOTTOMS, item::KIND_SOCKS,
    item::KIND_SHOES, item::KIND_CAP, item::KIND_ACCE,
};

// the weights (in percent) of the categories of the premium items of Re-Tail per month: fruit, furniture, clothes,
// insects, fish, mushrooms, shells, other (Func24E690)
// 0x008904AC
extern const s32 s_ReTailCategoryWeights[8][12] = {
    {20, 20, 20, 20, 15, 10, 10, 10, 10, 20, 15, 15},
    {10, 10, 10, 10, 10, 10, 10, 10, 15, 10, 10, 10},
    {15, 15, 20, 20, 15, 15, 15, 15, 15, 20, 15, 20},
    {5, 5, 15, 15, 20, 25, 25, 25, 20, 15, 5, 5},
    {20, 20, 15, 15, 20, 25, 25, 25, 20, 15, 20, 20},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15, 0},
    {10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10},
    {20, 20, 10, 10, 10, 5, 5, 5, 10, 10, 10, 20},
};
