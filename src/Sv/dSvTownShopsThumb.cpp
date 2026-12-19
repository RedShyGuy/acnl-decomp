// The shops of the town (SvTownShops and its shops; names are ours). The Thumb part (built with -mthumb
// -mfloat-abi=softfp, see CMakeLists.txt): the restocking (SvTownShops::UpdateStock) and the updates after days.

// (this file has the Thumb copy of the inline SvPlayerOutfit::operator= 0x0010AC4D)
#define SV_PLAYER_OUTFIT_EMIT_COPY DECOMP_EMIT_COPY
#include "decomp.h"
asm(".eabi_attribute Tag_ABI_VFP_args, 3");

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsGrowUp.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Item/item_Api.h"
#include "Other/dHelpers2F.h"
#include "Other/dHelpers30.h"
#include "Other/dHelpers31.h"
#include "Other/dRandomPlacer.h"
#include "Other/dRegion.h"
#include "Player/dPlayerApi.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvBbsNotice.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvMuseum.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerInventory.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvTown.h"
#include "Sv/dSvTownFlags.h"
#include "Sv/dSvTownShopsDay.h"
#include "decomp.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "field/dField.h"
#include "hha/dHha.h"
#include "netgame/netgame_Api.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Api.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include <cstddef>

namespace {
// (inline) the two items are swapped when the first one has the smaller furniture shape
DECOMP_ALWAYS_INLINE void SortByShape(SvFgName* a, SvFgName* b)
{
    if (!a->IsEmpty() && !b->IsEmpty() && a->GetFtrShape() < b->GetFtrShape()) {
        SvFgName tmp(*a);
        *a = *b;
        *b = tmp;
    }
}

// the clothes places of the Able Sisters; the custom design places follow them
const u32 ABLE_SISTERS_CLOTHES_NUM = 5;

// (inline) the shops of the town
DECOMP_ALWAYS_INLINE SvTownShops* GetTownShops()
{
    return &GetGardenData()->townData.shops;
}

// (inline) a place gets an item
DECOMP_ALWAYS_INLINE void SetItem(SvFgName* place, SvFgName::Name name)
{
    *place = SvFgName(static_cast<SvFgName::ID>(name));
}

// (inline) two places are swapped
DECOMP_ALWAYS_INLINE void SwapItems(SvFgName* a, SvFgName* b)
{
    const SvFgName item(*a);
    *a = *b;
    *b = item;
}

// (inline) an item is added to a set
DECOMP_ALWAYS_INLINE void AddItem(SvFgNameSet* set, SvFgName::Name name)
{
    const SvFgName item(static_cast<SvFgName::ID>(name));
    set->Func302F80(&item);
}

// (inline) the pictures and sculptures between first and last are removed from the set when one of the num fakes
// (items) shows the same piece (byte 0x13 of the item parameters)
DECOMP_ALWAYS_INLINE void RemoveFakedArt(SvFgNameSet* set, const SvFgName* items, s32 num, u32 first, u32 last)
{
    for (u32 id = first; id <= last; id++) {
        SvFgName art(static_cast<SvFgName::ID>(id));
        for (s32 i = 0; i < num; i++) {
            if (art.GetByte13OfFunc749394Item() == items[i].GetByte13OfFunc749394Item()) {
                set->RemoveFgName(&art);
            }
        }
    }
}

// (inline) from index on, the first villager (index < 10) that Func305AC0 gives
DECOMP_ALWAYS_INLINE bool FindNextVillager(s32* index)
{
    for (;;) {
        const bool isFound = GetGardenData()->GetNpcData()->villagers.Func305AC0(*index) != NULL;
        if (*index >= 10) {
            return false;
        }
        if (isFound) {
            return true;
        }
        (*index)++;
    }
}
} // namespace

// 0x00108444 (Thumb) (name is ours)
void Func108444(u8* data)
{
    *data = 0;
    SetDreamSuiteUnlockStatus(data, 0);
}

// 0x00108450 (name is ours)
DECOMP_NOINLINE void UpdateGracieStock(SvGracieShop* gracie, u32 isForced)
{
    if (GetGardenPlus()->data.townData.shops.shopZakka.nooklingState < 4) {
        return;
    }
    if (isForced) {
        gracie->unlockStatus = 1;
    }
    if (Func711270()) {
        if (gracie->unlockStatus) {
            gracie->unk_0x1 = 1;
        }
    } else {
        gracie->unlockStatus = 1;
        gracie->unk_0x1 = 0;
    }

    // the group of the season (item::GROUP_GRACIE_SPRING..WINTER; the group + 5 is its extra furniture item)
    u32 season = 0;
    nn::fnd::DateTimeParameters today;
    time::Func3004A8(&today);
    switch (today.month) {
    case 3:
    case 4:
    case 5:
        season = item::GROUP_GRACIE_SPRING;
        break;
    case 6:
    case 7:
    case 8:
        season = item::GROUP_GRACIE_SUMMER;
        break;
    case 9:
    case 10:
    case 11:
        season = item::GROUP_GRACIE_AUTUMN;
        break;
    case 1:
    case 2:
    case 12:
        season = item::GROUP_GRACIE_WINTER;
        break;
    }

    for (s32 i = 0; i < 18; i++) {
        gracie->items[i] = SvFgName::s_Empty;
        gracie->isItemSold[i] = 0;
    }
    if (gracie->Func302940()) {
        // with the bargain room
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_FTR, season, false);
            Func30031C(&gracie->items[0], 2, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_FTR, static_cast<u8>(season + 5), false);
            Func30031C(&gracie->items[2], 1, &set);
        }
        {
            SvFgNameSet set;
            set.Func302978(item::KIND_DUMMY_WALL);
            set.Func302978(item::KIND_CARPET);
            set.Func302A90(season);
            Func30031C(&gracie->items[3], 1, &set);
        }
        gracie->FillGracieShopItems(4, 2, item::KIND_ACCE, season);
        gracie->FillGracieShopItems(6, 2, item::KIND_SHOES, season);
        {
            SvFgNameSet set;
            set.Func302978(item::KIND_TOPS);
            set.Func302978(item::KIND_ONE_PIECE_OUTFIT);
            set.Func302A90(season);
            Func30031C(&gracie->items[8], 2, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_BOTTOMS, season, false);
            Func30031C(&gracie->items[10], 1, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_CARD_SERIES, false);
            Func30031C(&gracie->items[11], 2, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_CARD_WALL_CLOCK, false);
            Func30031C(&gracie->items[13], 1, &set);
        }
        {
            SvFgNameSet set;
            set.Func302978(item::KIND_DUMMY_WALL);
            set.Func302978(item::KIND_CARPET);
            set.Func302978(item::KIND_UMBRELLA);
            set.Func302A90(item::GROUP_CARD_SERIES);
            Func30031C(&gracie->items[14], 1, &set);
        }
        {
            SvFgNameSet set;
            set.Func302978(item::KIND_TOPS);
            set.Func302978(item::KIND_ONE_PIECE_OUTFIT);
            set.Func302A90(item::GROUP_CARD_SERIES);
            Func30031C(&gracie->items[15], 2, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_BOTTOMS, item::GROUP_CARD_SERIES, false);
            Func30031C(&gracie->items[17], 1, &set);
        }
        // the bargains: during the sale the first 11 items are marked by the discount, with time::IsFlagBit2 all
        if (time::IsFlagBit2()) {
            std::memset(gracie->isItemSold, 1, 11);
        } else {
            for (s32 i = 0; i < 11; i++) {
                if (static_cast<s32>(GetRandom(100)) < static_cast<s32>(Func7111F8())) {
                    gracie->isItemSold[i] = 1;
                }
            }
        }
    } else {
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_FTR, season, false);
            Func30031C(&gracie->items[0], 4, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_FTR, static_cast<u8>(season + 5), false);
            Func30031C(&gracie->items[4], 1, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_WALL, season, false);
            Func30031C(&gracie->items[5], 1, &set);
        }
        {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_CARPET, season, false);
            Func30031C(&gracie->items[6], 1, &set);
        }
        gracie->FillGracieShopItems(7, 2, item::KIND_ACCE, season);
        gracie->FillGracieShopItems(9, 2, item::KIND_SHOES, season);
        gracie->FillGracieShopItems(11, 4, item::KIND_TOPS, season);
        gracie->FillGracieShopItems(15, 2, item::KIND_BOTTOMS, season);
    }

    // the furniture with the larger shape first
    if (gracie->Func302940()) {
        SortByShape(&gracie->items[0], &gracie->items[1]);
        SortByShape(&gracie->items[11], &gracie->items[12]);
    } else {
        for (s32 i = 0; i < 3; i++) {
            if (gracie->items[i].IsEmpty()) {
                continue;
            }
            for (s32 j = i + 1; j < 4; j++) {
                if (!gracie->items[j].IsEmpty() && gracie->items[i].GetFtrShape() < gracie->items[j].GetFtrShape()) {
                    SvFgName tmp(gracie->items[i]);
                    gracie->items[i] = gracie->items[j];
                    gracie->items[j] = tmp;
                }
            }
        }
    }

    // the two mannequins wear unsold clothes of the shop (0: GetClothesSex 1 or 2, 1: 0 or 2)
    for (s32 k = 0; k < 2; k++) {
        SvMannequin* mannequin = &gracie->mannequins[k];
        mannequin->Clear();
        SvFgNameSet set;
        for (s32 j = 0; j < 18; j++) {
            SvFgName item = Func711584(gracie, j);
            if (!item.IsEmpty() && !Func711604(gracie, j)) {
                bool isFit;
                if (k != 0) {
                    isFit = item.GetClothesSex() == 0 || item.GetClothesSex() == 2;
                } else {
                    isFit = item.GetClothesSex() == 1 || item.GetClothesSex() == 2;
                }
                if (isFit) {
                    set.Func302F80(&item);
                }
            }
        }
        while (set.Func302FC0() > 1) {
            SvFgName item = set.PickFgName();
            set.RemoveFgName(&item);
            switch (item.GetKind()) {
            case item::KIND_TOPS:
            case item::KIND_ONE_PIECE_OUTFIT:
                if (mannequin->GetTops()->IsEmpty() &&
                    (mannequin->GetBottom()->IsEmpty() || item.IsNotDressOrBottoms())) {
                    mannequin->topWear = item;
                }
                break;
            case item::KIND_BOTTOMS:
                if (mannequin->GetBottom()->IsEmpty() &&
                    (mannequin->GetTops()->IsEmpty() || mannequin->GetTops()->IsNotDressOrBottoms())) {
                    mannequin->bottomWear = item;
                }
                break;
            case item::KIND_ACCE:
                if (mannequin->GetAccessory()->IsEmpty() &&
                    (mannequin->GetHat()->IsEmpty() || mannequin->GetHat()->Func303238())) {
                    mannequin->accessory = item;
                }
                break;
            case item::KIND_CAP:
                if (mannequin->GetHat()->IsEmpty() &&
                    (mannequin->GetAccessory()->IsEmpty() || item.Func303238())) {
                    mannequin->hat = item;
                }
                break;
            case item::KIND_SHOES:
                if (mannequin->GetShoes()->IsEmpty()) {
                    mannequin->shoes = item;
                }
                break;
            case item::KIND_SOCKS:
                if (mannequin->GetSocks()->IsEmpty()) {
                    mannequin->socks = item;
                }
                break;
            default:
                break;
            }
        }
    }
}

// 0x00108A98 (Thumb) (name is ours)
void SvGracieShop::Func108A98()
{
    std::memset(this, 0, sizeof(*this));
    unlockStatus = 0;
    unk_0x1 = 0;
    for (s32 i = 0; i < 18; i++) {
        items[i] = SvFgName::s_Empty;
        isItemSold[i] = 0;
    }
    for (s32 i = 0; i < 2; i++) {
        mannequins[i].Clear();
    }
}

// 0x00108ADC (name is ours)
DECOMP_NOINLINE void SvKicksShop::UpdateKicksStock()
{
    for (s32 i = 0; i < 6; i++) {
        items[i] = SvFgName::s_Empty;
        isItemSold[i] = 0;
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_SHOES, item::GROUP_KICKS, false);
        Func30031C(&items[0], 4, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_SOCKS, item::GROUP_KICKS, false);
        Func30031C(&items[4], 2, &set);
    }
}

// 0x00108B54 (Thumb) (name is ours)
void SvKicksShop::Func108B54()
{
    std::memset(this, 0, sizeof(*this));
    SetUnlockStatus(0);
    unk_0x8.Set(0);
}

// 0x00108B84 (name is ours)
DECOMP_NOINLINE void UpdateKicksUnlock(SvKicksShop* kicks, s32 days)
{
    if (kicks == NULL) {
        return;
    }
    switch (kicks->unlockStatus) {
    case 0: {
        // locked: the days count down; built once the Able Sisters and Labelle took 8000 Bells
        if (days > 0 && kicks->unk_0x0 > 0) {
            kicks->unk_0x0 -= days;
            if (kicks->unk_0x0 <= 0) {
                kicks->unk_0x0 = 0;
            }
        }
        u64 total = 0;
        const SvTownShops* shops = &GetGardenData()->townData.shops;
        if (shops != NULL) {
            total = static_cast<s32>(shops->ableSisters.unk_0x34.Get());
        }
        if (shops != NULL) {
            total += shops->labelle.unk_0x24.Get();
        }
        if (total >= 8000 && kicks->unk_0x0 <= 0) {
            kicks->SetUnlockStatus(1);
        }
        break;
    }
    case 1:
        // being built: done when the days have passed
        if (days > 0 && kicks->unk_0x0 > 0) {
            kicks->unk_0x0 -= days;
            if (kicks->unk_0x0 <= 0) {
                kicks->unk_0x0 = 0;
                kicks->SetUnlockStatus(2);
            }
        }
        break;
    case 2:
        if (days > 0 && kicks->unk_0x4 > 0) {
            kicks->unk_0x4 -= days;
            if (kicks->unk_0x4 <= 0) {
                kicks->unk_0x4 = 0;
            }
        }
        break;
    }
}

// 0x00109DA4 (Thumb) (name is ours)
DECOMP_NOINLINE void SvAbleSistersShop::Func109DA4()
{
    for (s32 i = 0; i < 5; i++) {
        items[i] = SvFgName::s_Empty;
        isItemSold[i] = 0;
    }
    u32 season = 4;
    switch (time::GetCurrentSeason()) {
    case time::SEASON_SPRING:
        season = 0;
        break;
    case time::SEASON_SUMMER:
        season = 1;
        break;
    case time::SEASON_AUTUMN:
        season = 2;
        break;
    case time::SEASON_WINTER:
        season = 3;
        break;
    }
    {
        SvFgNameSet set;
        set.Func302978(item::KIND_TOPS);
        set.Func302978(item::KIND_ONE_PIECE_OUTFIT);
        set.Func302A90(item::GROUP_CLOTHES);
        set.KeepByte15High(season, true);
        Func30031C(&items[0], 3, &set);
    }
    {
        SvFgNameSet set;
        set.Func302978(item::KIND_BOTTOMS);
        set.Func302A90(item::GROUP_CLOTHES);
        set.KeepByte15High(season, true);
        Func30031C(&items[3], 2, &set);
    }
}

// 0x00109E60 (Thumb) (name is ours)
void SvAbleSistersShop::ResetAbleSistersDisplays()
{
    displays.ResetToTemplate();
    for (s32 i = 0; i < 8; i++) {
        SvFgName item;
        if (displays.GetDesign(i)->IsWearable()) {
            switch (displays.GetDesign(i)->patternType) {
            case SvMyDesign::PATTERN_TYPE_LONG_SLEEVE_DRESS:
                item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_DESIGN_LONG_SLEEVE_DRESS));
                break;
            case SvMyDesign::PATTERN_TYPE_SHORT_SLEEVE_DRESS:
                item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_DESIGN_SLEEVE_DRESS));
                break;
            case SvMyDesign::PATTERN_TYPE_SLEEVELESS_DRESS:
                item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_DESIGN_TANK_DRESS));
                break;
            case SvMyDesign::PATTERN_TYPE_LONG_SLEEVE_SHIRT:
                item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_DESIGN_LONG_SLEEVE_SHIRT));
                break;
            case SvMyDesign::PATTERN_TYPE_SLEEVELESS_SHIRT:
                item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_DESIGN_TANK_SHIRT));
                break;
            case SvMyDesign::PATTERN_TYPE_HORNED_HAT:
                item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_DESIGN_HORNED_HAT));
                break;
            case SvMyDesign::PATTERN_TYPE_KNIT_HAT:
                item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_DESIGN_KNIT_HAT));
                break;
            case 11:
                item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_DESIGN_FEMALE_HAT));
                break;
            default:
                item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_DESIGN_T_SHIRT_DISTORTED_SLEEVES));
                break;
            }
        } else if (i < 4) {
            item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_DESIGN_UMBRELLA));
        } else {
            item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_DESIGN_T_SHIRT_DISTORTED_SLEEVES));
        }
        item.Func304EA0(2, 0, i);
        items[ABLE_SISTERS_CLOTHES_NUM + i] = item;
    }
}

// 0x00109FF4 (Thumb) (name is ours)
void SvAbleSistersShop::Func109FF4()
{
    std::memset(this, 0, sizeof(*this));
    displays.Clear();
    unk_0x34.Set(0);
}

// 0x0010A4A4 (Thumb) (name is ours)
void Func10A4A4(u8* data)
{
    // (the unlock status and the 11 bytes behind it)
    std::memset(data, 0, 12);
    SetFortuneTellerUnlockStatus(data, 0);
}

// 0x0010A4B4 (Thumb) (name is ours)
DECOMP_NOINLINE void SvReddShop::Func10A4B4()
{
    std::memset(this, 0, sizeof(*this));
    for (s32 i = 0; i < 4; i++) {
        items[i] = SvFgName::s_Empty;
        ClearPersonalId(&buyers[i]);
        prices[i].Set(0);
        isItemSold[i] = 0;
    }

    // four rolls: real art or a fake; the chances grow with the feng shui of the houses
    s32 fakeNum = 0;
    s32 realNum = 0;
    // 0x0095D3B0 (guard 0x0095D3AC)
    static s32 s_ReddChanceMax = hha::GetFengShuiMax()->counts[1];
    if (static_cast<s32>(GetRandom(100)) < s_ReddChanceMax) {
        realNum = 1;
    } else {
        fakeNum++;
    }
    // 0x0095D3B8 (guard 0x0095D3B4)
    static s32 s_ReddChanceAverage = GetFengShuiAverage()->counts[1];
    if (static_cast<s32>(GetRandom(100)) < s_ReddChanceAverage) {
        realNum++;
    } else {
        fakeNum++;
    }
    // 0x0095D3C0 (guard 0x0095D3BC)
    static s32 s_ReddChanceAverage10 = GetFengShuiAverage()->counts[1] / 10 + 25;
    if (static_cast<s32>(GetRandom(100)) < s_ReddChanceAverage10) {
        realNum++;
    } else {
        fakeNum++;
    }
    if (static_cast<s32>(GetRandom(100)) < 50) {
        realNum++;
    } else {
        fakeNum++;
    }
    if (realNum <= 0) {
        realNum++;
        fakeNum--;
    }

    {
        SvFgNameSet set;
        set.SetupFgNameSet(item::GROUP_FAKE_ART);
        Func30031C(&items[0], fakeNum, &set);
    }
    {
        SvFgNameSet set;
        set.SetupFgNameSet(item::GROUP_ART);
        RemoveFakedArt(&set, items, fakeNum, SvFgName::NAME_DYNAMIC_PAINTING, SvFgName::NAME_GRACEFUL_PAINTING);
        RemoveFakedArt(&set, items, fakeNum, SvFgName::NAME_BEAUTIFUL_STATUE, SvFgName::NAME_MOTHERLY_STATUE);
        Func30031C(&items[fakeNum], realNum, &set);
    }

    for (u32 i = 0; i < 4; i++) {
        for (u32 j = i + 1; j < 4; j++) {
            if (static_cast<s32>(GetRandom(100)) < 50) {
                SwapItems(&items[i], &items[j]);
            }
        }
    }
    for (u32 i = 0; i < 4; i++) {
        if (items[i].Func3054B8() == 1) {
            SwapItems(&items[i], &items[3]);
        }
    }
    for (u32 i = 0; i < 4; i++) {
        if (items[i].Func3054B8() == 2) {
            if (static_cast<s32>(GetRandom(100)) < 50) {
                SwapItems(&items[i], &items[0]);
            } else {
                SwapItems(&items[i], &items[2]);
            }
        }
    }
    items[0].SetFtrOrientation(1);
    items[1].SetFtrOrientation(0);
    items[2].SetFtrOrientation(1);
    items[3].SetFtrOrientation(3);

    for (u32 i = 0; i < 4; i++) {
        const hha::FengShuiCounts* sum = hha::GetFengShuiSum();
        const s32 discount = static_cast<s32>((GetRandom(5) + 8) * sum->counts[0]) / 10;
        s32 price = ((items[i].GetItemPrice() - discount - 1) / 10) * 10 + 10;
        if (price < 1500) {
            price = 1500;
        }
        prices[i].Set(price);
    }
}

// 0x0010A7FC (Thumb) (name is ours)
void SvReddShop::Func10A7FC()
{
    std::memset(this, 0, sizeof(*this));
    for (s32 i = 0; i < 4; i++) {
        items[i] = SvFgName::s_Empty;
        ClearPersonalId(&buyers[i]);
        prices[i].Set(0);
        isItemSold[i] = 0;
    }
}

// 0x0010A83C (Thumb) (name is ours)
DECOMP_NOINLINE void SvReddShop::Func10A83C(s32 days)
{
    (void)this;
    if (days != 0) {
        for (s32 i = 0; i < 4; i++) {
            SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(i));
            if (player != NULL && player->playerInfo.IsValid() && !player->unk_0x8F0E.IsEmpty()) {
                player->playerFlags.unk_0x20_5 = 1;
            }
        }
    }
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(i));
        if (player == NULL || !player->playerInfo.IsValid()) {
            continue;
        }
        SvFgName* item = &player->unk_0x8F0E;
        if (item->IsEmpty() || !player->playerFlags.unk_0x20_5) {
            continue;
        }
        SvMail mail;
        g_ReddLetterItem = *item;
        {
            const SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_GALLERY_PAPER));
            mail.LoadPlayer("Mail_SP_Tsunekichi", GetRandom(3) + 1, &player->playerInfo, &paper, 13,
                            SetReddLetterItemWord);
        }
        mail.Func769154(*item, 0);
        if (mail.Func2FF418(3, 0, NULL)) {
            if (item->GetKind() == item::KIND_FAKE_PICTURE || item->GetKind() == item::KIND_FAKE_SCULPTURE) {
                player->playerFlags.unk_0x1_0 = 1;
            }
            ClearTownId(&player->unk_0x8F12);
            *item = SvFgName::s_Empty;
            player->playerFlags.unk_0x20_5 = 0;
        }
    }
}

// 0x0010A9B8 (Thumb) (name is ours)
void SvReTailShop::SetupNewTownReTail()
{
    for (s32 i = 0; i < 8; i++) {
        designs[i].ResetToTemplate(22);
    }
    s32 villager = 0;
    if (FindNextVillager(&villager)) {
        const SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_COMMON_BED));
        SetReTailVillagerItem(4, &item, villager, 120);
        villager++;
    }
    if (FindNextVillager(&villager)) {
        // (0x00890494 / 0x0089062C: local arrays)
        const u16 items[3] = {SvFgName::NAME_STORAGE_CASE, SvFgName::NAME_CLOTHES_CLOSET, SvFgName::NAME_OFFICE_LOCKER};
        const u32 prices[3] = {500, 800, 800};
        const u32 pick = GetRandom(3);
        const SvFgName item(static_cast<SvFgName::ID>(items[pick]));
        SetReTailVillagerItem(5, &item, villager, prices[pick]);
        villager++;
    }
    if (FindNextVillager(&villager)) {
        const SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_COMMON_CHAIR));
        SetReTailVillagerItem(6, &item, villager, 500);
        villager++;
    }
    if (FindNextVillager(&villager)) {
        // (0x0089049C: a local array)
        const u16 items[3] = {SvFgName::NAME_COCONUT_PALM, SvFgName::NAME_PACHIRA, SvFgName::NAME_ALOE};
        const SvFgName item(static_cast<SvFgName::ID>(items[GetRandom(3)]));
        SetReTailVillagerItem(7, &item, villager, 800);
    }
}

// 0x0010AB28 (Thumb) (name is ours)
void SvReTailShop::Func10AB28()
{
    std::memset(this, 0, sizeof(*this));
    for (s32 i = 0; i < 8; i++) {
        SetItem(&items[i], SvFgName::NAME_RETAIL_SOLD_OUT_SIGN);
        sellers[i] = 0xFF;
        prices[i].Set(0);
        designs[i].Clear();
    }
    for (s32 i = 0; i < 5; i++) {
        premiumItems[i] = SvFgName::s_Empty;
    }
    for (s32 i = 0; i < 4; i++) {
        payouts[i].Set(0);
    }
}

// 0x0010ABC4 (Thumb) (name is ours)
DECOMP_NOINLINE void SvReTailShop::Func10ABC4(s32 days)
{
    if (days == 0) {
        return;
    }
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(i));
        if (player == NULL || !player->playerInfo.IsValid()) {
            continue;
        }
        const u32 bells = payouts[i].Get();
        if (bells != 0) {
            player->AddSavings(bells);
            player->playerFlags.unk_0x15_7 = 1;
            GetCensus()->UpdateAbdBalanceForSlot(i, player->bankAmount.Get());
        }
        payouts[i].Set(0);
    }
}

// 0x0010ACB4 (Thumb) (name is ours)
DECOMP_NOINLINE void SvMuseumShop::Func10ACB4()
{
    for (s32 i = 0; i < 3; i++) {
        items[i] = SvFgName::s_Empty;
        isItemSold[i] = 0;
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_MUSEUM_SHOP, false);
        Func30031C(&items[0], 1, &set);
    }
    SvFgNameSet set;
    const SvMuseum* museum = &GetGardenPlus()->data.townData.museum;
    AddItem(&set, SvFgName::NAME_MUSEUM_WALL);
    if (museum->IsInsectComplete()) {
        AddItem(&set, SvFgName::NAME_JUNGLE_WALL);
    }
    if (museum->IsFishComplete()) {
        AddItem(&set, SvFgName::NAME_UNDERWATER_WALL);
    }
    if (museum->IsFossilComplete()) {
        AddItem(&set, SvFgName::NAME_DIG_SITE_WALL);
    }
    if (museum->IsArtComplete()) {
        AddItem(&set, SvFgName::NAME_PAINTBALL_WALL);
    }
    AddItem(&set, SvFgName::NAME_MUSEUM_FLOOR);
    if (museum->CountDonatedInsects() >= 50) {
        AddItem(&set, SvFgName::NAME_JUNGLE_FLOOR);
    }
    if (museum->CountDonatedFish() >= 50) {
        AddItem(&set, SvFgName::NAME_UNDERWATER_FLOOR);
    }
    if (museum->CountDonatedFossils() >= 30) {
        AddItem(&set, SvFgName::NAME_DIG_SITE_FLOOR);
    }
    if (CountDonatedArt(museum) >= 20) {
        AddItem(&set, SvFgName::NAME_PAINTBALL_FLOOR);
    }
    if (museum->CountDonatedInsects() >= 30) {
        AddItem(&set, SvFgName::NAME_SILVER_NET);
    }
    if (museum->CountDonatedFish() >= 30) {
        AddItem(&set, SvFgName::NAME_SILVER_ROD);
    }
    if (museum->CountDonatedFossils() >= 15) {
        AddItem(&set, SvFgName::NAME_SILVER_SHOVEL);
    }
    if (IsMuseumComplete(museum)) {
        AddItem(&set, SvFgName::NAME_MUSEUM_MODEL);
    }
    Func30031C(&items[1], 2, &set);
}

// 0x0010AF0C (Thumb)
void SvMuseumShop::SetMuseumShopUnlockState(u8 value)
{
    if (value == 0) {
        days = 0;
    } else if (value == 1) {
        GetGardenData()->townData.museum.ClearExhibits();
        GetGardenData()->townData.townFlags.SetUnk_0x4_2(1);
        GetGardenData()->townData.history.AddKindToday(SvTownHistory::KIND_MUSEUM_2F);
        days = 7;
    }
    unlockState = value;
}

// 0x0010AF5C (Thumb) (name is ours)
void SvMuseumShop::Func10AF5C()
{
    std::memset(this, 0, sizeof(*this));
    days = 0;
    unlockState = 0;
}

// 0x0010AF6E (Thumb) (name is ours)
DECOMP_NOINLINE void SvMuseumShop::Func10AF6E(s32 days)
{
    if (unlockState == 1 && days > 0 && this->days != 0) {
        if (this->days > days) {
            this->days -= days;
        } else {
            this->days = 0;
        }
    }
}

// 0x0010B1E0 (Thumb) (name is ours)
void Func10B1E0(SvNewYearHats* hats)
{
    std::memset(hats, 0, sizeof(*hats));
    hats->unk_0x0 = SvFgName::s_Empty;
    for (s32 i = 0; i < 2; i++) {
        hats->hats[i] = SvFgName::s_Empty;
    }
}

// 0x0010B20C (Thumb) (name is ours)
DECOMP_NOINLINE void SvLeifShop::Func10B20C()
{
    for (s32 i = 0; i < 11; i++) {
        items[i] = SvFgName::s_Empty;
        isItemSold[i] = 0;
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_UNKNOWN_28, false);
        Func30031C(&items[0], GetLeifItemNum890468(), &set);
    }
    {
        SvFgNameSet set;
        set.SetupFgNameSet(item::GROUP_AXE_AND_WATERING_CAN);
        Func30031C(&items[1], GetLeifItemNum89046D(), &set);
    }
    {
        SvFgNameSet set;
        set.Func302978(item::KIND_SEEDLING);
        Func30031C(&items[3], GetLeifItemNum890472(), &set);
    }
    for (u32 i = 0; i < GetLeifItemNum890477(); i++) {
        if (GetRandom(2) != 0) {
            SetItem(&items[5 + i], SvFgName::NAME_BAMBOO_SHOOT);
        } else {
            SetItem(&items[5 + i], SvFgName::NAME_PERSIMMON);
        }
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_SEEDLING_BUSH, item::GROUP_BUSH_SHOOTS, false);
        Func30031C(&items[6], GetLeifItemNum89047C(), &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_SEED, item::GROUP_FLOWER_BAGS, false);
        Func30031C(&items[8], GetLeifItemNum890481(), &set);
    }
    if (GetLeifItemNum890486() != 0) {
        SetItem(&items[10], SvFgName::NAME_FERTILIZER);
    }
}

// 0x0010B38C (Thumb) (name is ours)
void SvLeifShop::Func10B38C()
{
    std::memset(this, 0, sizeof(*this));
    unk_0x8.Set(0);
    Func30607C(0);
}

// 0x0010B3AC (Thumb) (name is ours)
DECOMP_NOINLINE void SvLeifShop::Func10B3AC(s32 days)
{
    if (days == 0) {
        return;
    }
    switch (unlockStatus) {
    case 0:
        if (days > 0 && unk_0x0 > 0) {
            unk_0x0 -= days;
            if (unk_0x0 <= 0) {
                unk_0x0 = 0;
            }
        }
        if (unk_0x0 <= 0 && unk_0x4 <= 0 &&
            !GetGardenData()->townData.shops.shopZakka.IsRenovationDay()) {
            Func30607C(1);
        }
        break;
    case 1:
        if (days > 0 && unk_0x0 > 0) {
            // (one day, not days)
            unk_0x0 -= 1;
            if (unk_0x0 <= 0) {
                Func30607C(2);
            }
        }
        break;
    case 2:
        if (days > 0) {
            unk_0x0 += days;
            if (unk_0x0 > 10) {
                unk_0x0 = 10;
            }
        }
        break;
    }
}

// 0x0010B438 (Thumb) (name is ours)
void SvShampoodleShop::Func10B438()
{
    std::memset(this, 0, sizeof(*this));
    unlockStatus = 0;
}

// 0x0010B444 (Thumb) (name is ours)
DECOMP_NOINLINE void SvShampoodleShop::Func10B444(s32 days)
{
    if (days == 0) {
        return;
    }
    switch (unlockStatus) {
    case 0: {
        // the money spent at Kicks and the Able Sisters
        u64 total = 0;
        SvKicksShop* kicks = &GetTownShops()->kicks;
        if (kicks != NULL) {
            total = kicks->unk_0x8.Get();
        }
        SvAbleSistersShop* able = &GetTownShops()->ableSisters;
        if (able != NULL) {
            total += static_cast<s32>(able->unk_0x34.Get());
        }
        SvLabelleShop* labelle = &GetTownShops()->labelle;
        if (labelle != NULL) {
            total += labelle->unk_0x24.Get();
        }
        if (total >= 10000 && kicks->Func71178C()) {
            this->days = 3;
            unlockStatus = 1;
        }
        break;
    }
    case 1:
        if (days > 0 && this->days > 0) {
            this->days -= days;
            if (this->days <= 0) {
                this->days = 0;
                GetGardenData()->townData.history.AddKindToday(SvTownHistory::KIND_SHAMPOODLE);
                GetGardenData()->townData.townFlags.SetUnk_0x3_1(1);
                unlockStatus = 2;
            }
        }
        break;
    }
}

// 0x0010B540 (Thumb) (name is ours)
DECOMP_NOINLINE void SvNooksHomesShop::Func10B540()
{
    for (s32 i = 0; i < 8; i++) {
        items[i] = SvFgName::s_Empty;
        isItemSold[i] = 0;
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_MAT, item::GROUP_NOOKS_HOMES_MATS, false);
        Func30031C(&items[0], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_POST, item::GROUP_NOOKS_HOMES_POSTS, false);
        Func30031C(&items[4], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_RECTANGLE_DOOR, item::GROUP_NOOKS_HOMES_RECTANGLE_DOORS, false);
        Func30031C(&items[5], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_CIRCLE_DOOR, item::GROUP_NOOKS_HOMES_CIRCLE_DOORS, false);
        Func30031C(&items[6], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_WALL, item::GROUP_NOOKS_HOMES_WALLS, false);
        Func30031C(&items[2], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_FENCE, item::GROUP_NOOKS_HOMES_FENCES, false);
        Func30031C(&items[3], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_ROOF, item::GROUP_NOOKS_HOMES_ROOFS, false);
        Func30031C(&items[1], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_MODEL, item::GROUP_NOOKS_HOMES_MODELS, false);
        Func30031C(&items[7], 1, &set);
    }
    // the parts that the players ordered stay in the this
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = GetGardenData()->players.Get(i);
        if (player != NULL && player->playerInfo.IsValid() && !player->unk_0x8F0A.IsEmpty()) {
            Func2FC8A4(&player->unk_0x8F0A);
        }
    }
}

// 0x0010B6CC (Thumb) (name is ours)
void SvNooksHomesShop::Func10B6CC()
{
    std::memset(this, 0, sizeof(*this));
}

// 0x0010B6D8 (Thumb) (name is ours)
DECOMP_NOINLINE void SvNooksHomesShop::Func10B6D8(s32 days)
{
    if (days != 0) {
        for (u32 i = 0; i < 4; i++) {
            SvPlayer* player = GetGardenData()->players.Get(i);
            if (player != NULL && player->playerInfo.IsValid()) {
                player->unk_0x8F0A = SvFgName::s_Empty;
            }
        }
    }
    SendHappyHomeAcademyLetters(days);
}

// 0x0010B72C (Thumb)
void SvNooksHomesShop::SendHappyHomeAcademyLetters(s32 days)
{
    (void)this;
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = GetGardenData()->players.Get(i);
        if (player == NULL) {
            continue;
        }
        const SvPersonalId* id = &player->playerInfo;
        if (!id->IsValid()) {
            continue;
        }
        if (days != 0) {
            SvPlayerFlags* flags = &player->playerFlags;
            if (flags->unk_0x12_4 && !flags->unk_0x12_5) {
                SvMail mail;
                SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_ACADEMY_PAPER));
                if (mail.Func306374("Mail_SP_Exhibition", 1, id, &paper, 6, NULL) && mail.Func2FF418(8, 1, NULL)) {
                    flags->unk_0x12_5 = 1;
                    flags->unk_0x12_4 = 0;
                    GetGardenData()->townData.townFlags.hhsStandUnlocked = 1;
                }
            }
        }
        if (IsDayChangeWhilePlaying() && player->playerFlags.unk_0x13_1) {
            SvMail mail;
            SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_ACADEMY_PAPER));
            if (mail.Func306374("Mail_SP_Exhibition", 2, id, &paper, 6, NULL) && mail.Func2FF418(3, 1, NULL)) {
                player->playerFlags.unk_0x13_1 = 0;
            }
        }
    }
}

// 0x001144A0 (name is ours)
void SvTownShops::UpdateStock(u32 isForced)
{
    SvDate* date = &unk_0x17A4C;
    const bool isNewDay = !date->IsValid() || !date->IsSvDateToday(1);
    const u32 isUpdated = isForced | isNewDay;
    if (isUpdated != 0) {
        event::GetTodaySvDate(date, true);
        shopZakka.Restock();
        ableSisters.Func109DA4();
        labelle.Func2A7C8C();
        leif.Func10B20C();
        redd.Func10A4B4();
        kicks.UpdateKicksStock();
        reTail.Func24E690();
        museumShop.Func10ACB4();
        nooksHomes.Func10B540();
        UpdateGracieStock(&gracie, isForced);
        Func20D450(islandShopItems, 0);
        Func2A80D4(&newYearHats);
    }
    campground.UpdateCampgroundDay();
    if (isUpdated == 0) {
        return;
    }
    // the stock of the seasons
    nn::fnd::DateTimeParameters now;
    time::Func3004A8(&now);
    if (now.month == 3 && now.day >= 1 && now.day <= 3 && GetRegionIndex() == REGION_INDEX_JAPAN) {
        labelle.Func2A7FE0();
        return;
    }
    if (now.month == 10) {
        shopZakka.SetSpookyItems();
        labelle.Func2A7F68();
        return;
    }
    if (now.month == 11 && IsEventInDays(event::EVENT_ID_HARVEST_FESTIVAL, now, 0, 30, 1)) {
        shopZakka.SetHarvestItems();
        return;
    }
    if (IsEventInDays(event::EVENT_ID_FESTIVALE, now, 1, 7, 1)) {
        if (GetRandom(4) != 0) {
            ableSisters.Func20DBBC();
        } else {
            labelle.Func2A7ECC();
        }
        return;
    }
    if (IsEventInDays(event::EVENT_ID_FESTIVALE, now, 0, 0, 1)) {
        labelle.Func2A7FB0();
        ableSisters.Func20DD38();
        return;
    }
    if (now.month != 12) {
        return;
    }
    if (now.day <= 23) {
        shopZakka.SetJingleItems();
        if (GetRandom(2) == 0) {
            kicks.Func313B28();
        }
        if (GetRandom(4) < 2) {
            labelle.Func2A7EFC();
        } else {
            ableSisters.Func20DC64();
        }
    } else if (now.day == 24) {
        kicks.Func313B28();
        ableSisters.Func20DDB0();
        labelle.Func2A8048();
    }
}

// 0x001146AC (name is ours)
void SvTownShops::UpdateTurnipWeek(const nn::fnd::DateTimeParameters* today, const nn::fnd::DateTimeParameters* last)
{
    nn::fnd::DateTimeParameters todayWeek = *today;
    nn::fnd::DateTimeParameters lastWeek = *last;
    time::Func3140E4(&todayWeek);
    time::Func3140E4(&lastWeek);
    if (!event::Func314104(todayWeek, lastWeek)) {
        Func31416C(&turnipPrices);
    }
    if (!Func2FB6DC(*today, *last)) {
        Func31416C(&turnipPrices);
    }
}

// 0x00114714 (name is ours)
void SvTownShops::UpdateDay(s32 days)
{
    shopZakka.UpdateDay(days);
    leif.Func10B3AC(days);
    redd.Func10A83C(days);
    UpdateKicksUnlock(&kicks, days);
    museumShop.Func10AF6E(days);
    if (!netgame::IsMultiPlayer()) {
        unk_0x13428.Func20D838();
    }
    reTail.Func10ABC4(days);
    nooksHomes.Func10B6D8(days);
    clubLol.Func10A448(days);
    // (two calls with dreamSuiteUnlockStatus and fortuneTellerUnlockStatus were removed by armlink)
    shampoodle.Func10B444(days);
}

// 0x002FB714 (Thumb) (name is ours)
void SpoilAllTurnips()
{
    ForEachTownItem(SpoilTownTurnip, NULL);
    ForEachIslandItem(SpoilTownTurnip, NULL);
    const SvFgName spoiled(SvFgName::NAME_SPOILED_TURNIPS);
    SvPlayerData* players = &GetGardenData()->players;
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (!player->playerInfo.IsValid()) {
            continue;
        }
        for (u32 slot = 0; slot < 16; slot++) {
            if (player->inventory.GetItem(slot)->GetKind() == item::KIND_KABU) {
                Func2BFF98(&player->inventory, slot, &spoiled, 0, 1);
            }
        }
        for (u32 index = 0; index < 40; index++) {
            if (Func720E88(player->islandBox, index)->GetKind() == item::KIND_KABU) {
                Func2D4FA4(player->islandBox, index, spoiled);
            }
        }
        for (u32 holder = 0; holder < 3; holder++) {
            for (u32 page = 0; page < 6; page++) {
                for (u32 slot = 0; slot < 10; slot++) {
                    if (Func76FEE0(player->dressers, holder, page, slot)->GetKind() == item::KIND_KABU) {
                        Func6CD864(player->dressers, holder, page, slot, &spoiled);
                    }
                }
            }
        }
        SvSecretStorage* storage = GetSecretStorage(GetSharedData(), static_cast<u8>(i));
        for (u32 holder = 0; holder < 4; holder++) {
            for (u32 page = 0; page < 9; page++) {
                for (u32 slot = 0; slot < 10; slot++) {
                    if (GetSecretStorageItem(storage, holder, page, slot)->GetKind() == item::KIND_KABU) {
                        storage->Func6CDAC0(holder, page, slot, &spoiled);
                    }
                }
            }
        }
    }
    // the houses of the players and the rooms of the museum
    for (s32 name = FIELD_NAME_PLAYER_HOUSE_0_1F; name < FIELD_NAME_MUSEUM_SHOWROOM_1; name++) {
        Field* field = stage::GetField(static_cast<FieldName>(static_cast<u8>(name)));
        if (field == NULL) {
            continue;
        }
        for (s32 z = 0; z < 16; z++) {
            for (s32 x = 0; x < 16; x++) {
                const SvFgName* item = field->GetFg(x, z, 0);
                if (item != NULL && item->GetKind() == item::KIND_KABU) {
                    field->PlaceItem(spoiled, x, z, 0);
                }
                item = field->GetFg(x, z, 1);
                if (item != NULL && item->GetKind() == item::KIND_KABU) {
                    field->PlaceItem(spoiled, x, z, 1);
                }
            }
        }
    }
    for (s32 name = FIELD_NAME_MUSEUM_SHOWROOM_1; name <= FIELD_NAME_MUSEUM_SHOWROOM_4; name++) {
        Field* field = stage::GetField(static_cast<FieldName>(static_cast<u8>(name)));
        if (field == NULL) {
            continue;
        }
        for (s32 z = 0; z < 16; z++) {
            for (s32 x = 0; x < 16; x++) {
                const SvFgName* item = field->GetFg(x, z, 0);
                if (item != NULL && item->GetKind() == item::KIND_KABU) {
                    field->PlaceItem(spoiled, x, z, 0);
                }
                item = field->GetFg(x, z, 1);
                if (item != NULL && item->GetKind() == item::KIND_KABU) {
                    field->PlaceItem(spoiled, x, z, 1);
                }
            }
        }
    }
    // the lost and found
    SvLostAndFound* lostAndFound = &GetGardenData()->townData.lostAndFound;
    for (u32 index = 0; index < 16; index++) {
        if (GetLostAndFoundItem(lostAndFound, index)->GetKind() == item::KIND_KABU) {
            lostAndFound->SetAtKeepValue(index, spoiled);
        }
    }
}

// 0x00302CAC (name is ours)
DECOMP_NOINLINE void SvGracieShop::FillGracieShopItems(s32 start, s32 num, u8 kind, u32 group)
{
    for (s32 i = 0; i < num; i++) {
        this->items[start + i] = SvFgName::s_Empty;
    }
    s32 tries = 0;
    s32 placed = 0;
    if (num <= 0) {
        return;
    }
    const s32 half = num / 2;
    do {
        SvFgNameSet set;
        set.Func302978(kind);
        if (kind == 6) {
            set.Func302978(7);
        } else if (kind == 13) {
            set.Func302978(12);
            set.Func302978(25);
        }
        set.Func302A90(group);
        SvFgName item;
        Func30031C(&item, 1, &set);
        bool isInShop = false;
        for (s32 i = 0; i < num; i++) {
            if (Func2FE704(&this->items[start + i], &item)) {
                isInShop = true;
            }
        }
        if (!isInShop) {
            // the items of GetClothesSex 1 (and half of 2) go into the first half of the places, the others into the second
            const u32 value = item.GetClothesSex();
            if (value == 1 || (item.GetClothesSex() == 2 && GetRandom(2) == 0)) {
                for (s32 i = 0; i < half; i++) {
                    if (this->items[start + i].IsEmpty()) {
                        this->items[start + i] = item;
                        placed++;
                        break;
                    }
                }
            } else {
                for (s32 i = half; i < num; i++) {
                    if (this->items[start + i].IsEmpty()) {
                        this->items[start + i] = item;
                        placed++;
                        break;
                    }
                }
            }
        }
        tries++;
        if (tries >= 1000) {
            return;
        }
    } while (placed < num);
}

// 0x00303758 (name is ours)
DECOMP_NOINLINE void SvKicksShop::SetUnlockStatus(u8 status)
{
    switch (status) {
    case 0:
        unk_0x0 = 10;
        unk_0x4 = 7;
        unk_0x8.Set(0);
        break;
    case 1:
        unk_0x0 = 3;
        unk_0x4 = 7;
        break;
    case 2:
        unk_0x0 = 0;
        unk_0x4 = 7;
        GetGardenData()->townData.townFlags.SetUnk_0x3_2(1);
        GetGardenData()->townData.history.AddKindToday(SvTownHistory::KIND_KICKS);
        break;
    }
    unlockStatus = status;
}

// (the unlock status of Leif's shop (the garden shop) is set, the twin of SvKicksShop::SetUnlockStatus: 0 locked,
// 1 being built, 2 built (town flag and history), 3 / 4 the levels, which renew the shop of the Nooklings to the same
// level when it has another one)
// 0x0030607C
DECOMP_NOINLINE void SvLeifShop::Func30607C(u32 level)
{
    switch (level) {
    case 0:
        unk_0x4 = 30;
        unk_0x0 = 5;
        unk_0x8.Set(0);
        break;
    case 1:
        unk_0x0 = 1;
        unk_0x8.Set(0);
        break;
    case 2:
        unk_0x0 = 0;
        unk_0x8.Set(0);
        GetGardenData()->townData.townFlags.SetUnk_0x4_1(1);
        GetGardenData()->townData.history.AddKindToday(SvTownHistory::KIND_GARDEN_SHOP);
        break;
    case 3:
        if (GetGardenPlus()->data.townData.shops.shopZakka.nooklingState != 3) {
            GetGardenData()->townData.shops.shopZakka.Upgrade(3);
        }
        break;
    case 4:
        if (GetGardenPlus()->data.townData.shops.shopZakka.nooklingState != 4) {
            GetGardenData()->townData.shops.shopZakka.Upgrade(4);
        }
        break;
    }
    unlockStatus = level;
}
