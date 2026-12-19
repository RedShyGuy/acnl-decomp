#include "Sv/dSvTownShopsDay.h"

// The ARM part of the daily functions of the shops of the town: the seasonal items of the Able Sisters and Labelle,
// the New Year hats, the island shop, Re-Tail and a few clear functions. All names are ours.

#include <cstring>

#include "Ac/dAcNpcSpShop.h"
#include "Ac/dAcNpcSpShopExtern.h"
#include "Ac/dAcFtrExtern.h"
#include "fgobj/fgobj_Api.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "ftr/dFtrApi.h"
#include "stage/stage_Api.h"
#include "Item/item_Api.h"
#include "Sc/dScStageExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvPlayer.h"
#include "Player/dPlayerWork.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvTownFlags.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "field/field_Extern.h"
#include "math/dRandom.h"
#include "script/dPhrase.h"
#include "script/dScriptExtern.h"
#include "script/dWordFix.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

extern const u16 s_NewYearsHats[4][2];
extern const u8 s_ReTailFurnitureKinds[3];
extern const u8 s_ReTailOtherKinds[4];
extern const u8 s_ReTailClothesKinds[7];
extern const s32 s_ReTailCategoryWeights[8][12];

namespace {
// (inline) the player (0..3) who put the item index up for sale, -1 for none or a villager
DECOMP_ALWAYS_INLINE s32 GetSellerPlayer(const SvReTailShop* shop, u32 index)
{
    if (index < 8) {
        const s8 seller = static_cast<s8>(shop->sellers[index]);
        if (seller >= 0 && seller < 4) {
            return seller;
        }
    }
    return -1;
}

// (inline) a place gets an item
DECOMP_ALWAYS_INLINE void SetItem(SvFgName* place, u32 name)
{
    *place = SvFgName(static_cast<SvFgName::ID>(name));
}

// the categories of the premium items of Re-Tail (s_ReTailCategoryWeights; names are ours)
enum ReTailCategory {
    RETAIL_CATEGORY_FRUIT = 0,
    RETAIL_CATEGORY_FURNITURE = 1,
    RETAIL_CATEGORY_CLOTHES = 2,
    RETAIL_CATEGORY_INSECT = 3,
    RETAIL_CATEGORY_FISH = 4,
    RETAIL_CATEGORY_MUSHROOM = 5,
    RETAIL_CATEGORY_SHELL = 6,
    RETAIL_CATEGORY_OTHER = 7,
    RETAIL_CATEGORY_NUM = 8,
};
} // namespace

// (the original has it in .bss: zero, not the empty item)
// 0x0095D3C8
SvFgName g_ReddLetterItem;

// 0x0020D450 (name is ours)
void Func20D450(SvFgName* islandShopItems, u32 value)
{
    for (s32 i = 0; i < 4; i++) {
        islandShopItems[i] = SvFgName::s_Empty;
    }
    s32 num = 0;
    bool hasFirst = false;
    if (static_cast<s32>(GetRandom(100)) < 10) {
        SvFgNameSet set;
        if (static_cast<s32>(GetRandom(100)) < 25) {
            SetupFgNameSet(&set, item::GROUP_ISLAND_SHOP_RARE_FURNITURE);
            hasFirst = true;
            Func30031C(&islandShopItems[0], 1, &set);
        } else {
            SetupFgNameSet(&set, item::GROUP_ISLAND_SHOP_RARE_ITEMS);
            Func30031C(&islandShopItems[1], 1, &set);
            num = 1;
        }
    }
    if (value != 0 && static_cast<s32>(GetRandom(100)) < 20) {
        SvFgNameSet set;
        if (!hasFirst && static_cast<s32>(GetRandom(100)) < 25) {
            SetupFgNameSet(&set, item::GROUP_ISLAND_SHOP_EXTRA_FURNITURE);
            Func30031C(&islandShopItems[0], 1, &set);
            hasFirst = true;
        } else {
            SetupFgNameSet(&set, item::GROUP_ISLAND_SHOP_EXTRA_ITEMS);
            Func30031C(&islandShopItems[1 + num], 1, &set);
            num++;
        }
    }
    if (!hasFirst) {
        SvFgNameSet set;
        SetupFgNameSet(&set, item::GROUP_ISLAND_SHOP_FURNITURE);
        Func30031C(&islandShopItems[0], 1, &set);
    }
    SvFgNameSet set;
    SetupFgNameSet(&set, item::GROUP_ISLAND_SHOP_ITEMS);
    Func30031C(&islandShopItems[1 + num], 3 - num, &set);
}

// 0x0020D628 (name is ours)
void Func20D628(SvFgName* items)
{
    std::memset(items, 0, 4 * sizeof(SvFgName));
}

// 0x0020D838 (name is ours)
void Func20D838(SvTownShopsUnk13428* shop)
{
    for (s32 i = 0; i < 4; i++) {
        if (shop->isActive[i] == 0) {
            continue;
        }
        // (the caller keeps the low word of the seconds)
        const s32 days = static_cast<s32>(Func75A580(&shop->times[i], 1));
        if (days > 0) {
            shop->counts[i] -= days;
        }
        if (shop->counts[i] <= 0 && i < 4) {
            shop->items[i] = SvFgName::s_Empty;
            shop->isActive[i] = 0;
            time::SvTimeClear(&shop->times[i]);
            shop->counts[i] = 0;
        }
        shop->times[i] = SvTime(time::GetNow());
    }
}

// 0x0020D8E4 (name is ours)
void Func20D8E4(SvTownShopsUnk13428* shop)
{
    std::memset(shop, 0, sizeof(*shop));
    for (s32 i = 0; i < 4; i++) {
        shop->items[i] = SvFgName::s_Empty;
        shop->unk_0x10[i] = SvFgName::s_Empty;
        shop->isActive[i] = 0;
        time::SvTimeClear(&shop->times[i]);
        shop->counts[i] = 0;
    }
}

// 0x0020D948 (name is ours)
void SetCounterItem(SvTownShopsUnk13428* shop, u32 slot, const SvFgName* unk, const SvFgName* item)
{
    if (slot >= 4) {
        return;
    }
    shop->isActive[slot] = 1;
    shop->unk_0x10[slot] = *unk;
    shop->items[slot] = *item;
    shop->times[slot] = SvTime(time::GetNow());
    shop->counts[slot] = 1500;
    s32 x;
    s32 z;
    if (!Func3007BC(&x, &z, AcNpcSpShop::UNIT_KIND_COUNTER, 0)) {
        return;
    }
    if (Func30B658(item)) {
        if (Func76D5CC(item)) {
            z--;
        }
        ftr::CreateRetailFtr(item, x, z, true);
    } else {
        Field* field = FdInfo::GetCurrentField();
        if (field != NULL) {
            field->PlaceItem(*item, x, z, 0);
            fgobj::RefreshUnit(x, z, true);
        }
    }
}

// 0x0020DBBC (name is ours)
void Func20DBBC(SvAbleSistersShop* shop)
{
    switch (GetRandom(3)) {
    case 0:
        SetItem(&shop->items[0], SvFgName::NAME_FESTIVALE_TANK);
        break;
    case 1:
        SetItem(&shop->items[0], SvFgName::NAME_FESTIVALE_TANK_DRESS);
        break;
    case 2:
        SetItem(&shop->items[3], SvFgName::NAME_FESTIVALE_PANTS);
        break;
    }
}

// 0x0020DC64 (name is ours)
void Func20DC64(SvAbleSistersShop* shop)
{
    switch (GetRandom(2)) {
    case 0:
        SetItem(&shop->items[0], SvFgName::NAME_SANTA_COAT);
        break;
    case 1:
        SetItem(&shop->items[3], SvFgName::NAME_SANTA_PANTS);
        break;
    }
}

// 0x0020DCD8 (name is ours)
void SetAbleSistersItem(SvAbleSistersShop* shop, u8 stage, u32 index, const SvFgName* item, s32 x, s32 z)
{
    if (index >= 13) {
        return;
    }
    shop->items[index] = *item;
    if (stage::GetCurrent() == stage) {
        RequestAbleSistersItem(index, *item, x, z);
    }
}

// 0x0020DD38 (name is ours)
void Func20DD38(SvAbleSistersShop* shop)
{
    SetItem(&shop->items[0], SvFgName::NAME_FESTIVALE_TANK);
    SetItem(&shop->items[1], SvFgName::NAME_FESTIVALE_TANK_DRESS);
    SetItem(&shop->items[3], SvFgName::NAME_FESTIVALE_PANTS);
}

// 0x0020DDB0 (name is ours)
void Func20DDB0(SvAbleSistersShop* shop)
{
    SetItem(&shop->items[0], SvFgName::NAME_SANTA_COAT);
    SetItem(&shop->items[3], SvFgName::NAME_SANTA_PANTS);
}

// 0x0024E464
void SetFortuneTellerUnlockStatus(u8* status, u8 value)
{
    if (value == 1) {
        GetGardenData()->townData.history.AddKindToday(SvTownHistory::KIND_FORTUNE_TELLER);
        GetGardenData()->townData.townFlags.unk_0x3_4 = 1;
    }
    *status = value;
}

// 0x0024EABC (name is ours)
void SvReTailShop::RemovePlayerItems(s32 player)
{
    for (u32 i = 0; i < 8; i++) {
        if (GetSellerPlayer(this, i) != player) {
            continue;
        }
        items[i] = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_RETAIL_SOLD_OUT_SIGN));
        sellers[i] = 0xFF;
        prices[i].Set(0);
        designs[i].Clear();
    }
    payouts[player].Set(0);
}

namespace {
// (inline) the villager that put the item index up for sale (the sellers from 4 on; -1: none)
DECOMP_ALWAYS_INLINE s32 GetSellerVillager(const SvReTailShop* shop, u32 index)
{
    if (index < 8) {
        const s8 seller = static_cast<s8>(shop->sellers[index]);
        if (seller >= 4) {
            return seller - 4;
        }
    }
    return -1;
}
} // namespace

// (a nop entry into SvReTailShop::RemoveVillagerItems)
// 0x0024EE88 (name is ours)
void SvTownShops::RemoveReTailVillagerItems(s32 villager)
{
    reTail.RemoveVillagerItems(villager);
}

// 0x0024EE94 (name is ours)
void SvReTailShop::RemoveVillagerItems(s32 villager)
{
    for (u32 i = 0; i < 8; i++) {
        if (GetSellerVillager(this, i) != villager) {
            continue;
        }
        items[i] = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_RETAIL_SOLD_OUT_SIGN));
        sellers[i] = 0xFF;
        prices[i].Set(0);
        designs[i].Clear();
    }
}

// (ends in the veneer 0x0010A2F4 into SvClubLol::SetupNewTownGyroids)
// 0x0010A2C8 (name is ours)
void SvTownShops::SetupNewTown()
{
    ResetAbleSistersDisplays(&ableSisters);
    SetupNewTownReTail(&reTail);
    clubLol.SetupNewTownGyroids();
}

// 0x0020DA64 (name is ours)
void SvAbleSistersShop::SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster)
{
    if (index >= 13) {
        return;
    }
    SvFgName item = isItemSold[index] ? SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN))
                                      : items[index];
    if (isItemSold[index] == 0) {
        isItemSold[index] = 1;
        if (stage::GetCurrent() == stage && !Func30F704(&item)) {
            if (Func30B658(&item)) {
                if (Func303BD4(&item)) {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_NOOKLINGS_WALL, isIgnoreMaster);
                } else {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_GENERAL, isIgnoreMaster);
                }
            } else {
                Field* field = FdInfo::GetCurrentField();
                if (field != NULL) {
                    field->PlaceItem(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN)), x, z, 0);
                    fgobj::RefreshUnit(x, z, true);
                }
            }
        }
    }
}

// 0x0024EB80 (name is ours)
void SvReTailShop::SellItem(u8 stage, u32 index, s32 x, s32 z, u32 payout, bool isIgnoreMaster)
{
    if (index >= 8) {
        return;
    }
    SvFgName item;
    if (items[index].GetKind() != item::KIND_SOLD_OUT_RECYCLE) {
        SvFgName copy = items[index];
        copy.ClearOrientationIfFurniture();
        item = copy;
    } else {
        item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_RETAIL_SOLD_OUT_SIGN));
    }
    if (items[index].GetKind() == item::KIND_SOLD_OUT_RECYCLE) {
        return;
    }
    const s8 seller = static_cast<s8>(sellers[index]);
    if (seller >= 0 && seller < 4 && payout != 0) {
        payouts[sellers[index]].Add(payout, 0xFFFFFFFF);
    }
    items[index] = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_RETAIL_SOLD_OUT_SIGN));
    sellers[index] = 0xFF;
    prices[index].Set(0);
    if (stage::GetCurrent() != stage) {
        return;
    }
    if (Func30B658(&item)) {
        ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_RETAIL, isIgnoreMaster);
    } else {
        Field* field = FdInfo::GetCurrentField();
        if (field != NULL) {
            field->PlaceItem(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_RETAIL_SOLD_OUT_SIGN)), x, z, 0);
            fgobj::RefreshUnit(x, z, true);
        }
    }
}

// 0x0024E63C (name is ours)
void SetReddLetterItemWord(script::Phrase* phrase)
{
    phrase->SetWord2C0(g_ReddLetterItem.GetName(NULL), 0);
}

// 0x0024E690 (name is ours)
void Func24E690(SvReTailShop* shop)
{
    // a villager puts an item up for sale (the more free places, the likelier)
    if (!GetGardenPlus()->data.townData.townFlags.unk_0x0_0) {
        s32 used = 0;
        for (s32 i = 0; i < 8; i++) {
            if (shop->items[i].GetKind() != item::KIND_SOLD_OUT_RECYCLE) {
                used++;
            }
        }
        if (static_cast<s32>(GetRandom(100)) < (8 - used) * 10) {
            SvFgName item;
            s32 villager;
            if (Func111114(GetGardenData()->GetNpcData()->npcs, &villager, &item)) {
                s32 slot = -1;
                for (s32 i = 0; i < 8; i++) {
                    if (shop->items[i].GetKind() == item::KIND_SOLD_OUT_RECYCLE) {
                        slot = i;
                        break;
                    }
                }
                if (slot >= 0) {
                    const s32 price = GetItemPrice(&item) * static_cast<s32>(GetRandom(5) + 5) / 10;
                    SetReTailVillagerItem(shop, slot, &item, villager, price);
                }
            }
        }
    }

    // the five premium items, by the weights of the month (no item twice)
    const s32 month = time::GetCurrentDate()->month;
    for (s32 num = 0; num < 5;) {
        s32 category = RETAIL_CATEGORY_FRUIT;
        s32 roll = GetRandom(100);
        while ((roll -= s_ReTailCategoryWeights[category][month - 1]) >= 0) {
            category++;
            if (category >= RETAIL_CATEGORY_NUM) {
                category = RETAIL_CATEGORY_FRUIT;
            }
        }
        SvFgName* place = &shop->premiumItems[num];
        switch (category) {
        case RETAIL_CATEGORY_FRUIT: {
            u8 kind = item::KIND_FRUIT;
            if (static_cast<s32>(GetRandom(100)) < 30) {
                kind = item::KIND_GOOD_FRUIT;
            }
            SvFgNameSet set;
            Func302978(&set, kind);
            Func30031C(place, 1, &set);
            break;
        }
        case RETAIL_CATEGORY_FURNITURE:
            *place = SvFgName::MakeOfKind(s_ReTailFurnitureKinds[GetRandom(3)], 0);
            break;
        case RETAIL_CATEGORY_CLOTHES:
            *place = SvFgName::MakeOfKind(s_ReTailClothesKinds[GetRandom(7)], 0);
            break;
        case RETAIL_CATEGORY_INSECT: {
            SvFgNameSet set;
            set.AddInsectsOfToday(6);
            Func30031C(place, 1, &set);
            break;
        }
        case RETAIL_CATEGORY_FISH: {
            SvFgNameSet set;
            set.AddFishOfToday(3);
            Func30031C(place, 1, &set);
            break;
        }
        case RETAIL_CATEGORY_MUSHROOM: {
            SvFgNameSet set;
            Func302978(&set, item::KIND_MUSHROOM);
            Func30031C(place, 1, &set);
            break;
        }
        case RETAIL_CATEGORY_SHELL: {
            SvFgNameSet set;
            Func302978(&set, item::KIND_SHELL);
            Func30031C(place, 1, &set);
            break;
        }
        case RETAIL_CATEGORY_OTHER:
            *place = SvFgName::MakeOfKind(s_ReTailOtherKinds[GetRandom(4)], 0);
            break;
        }
        if (num > 0) {
            bool isDuplicate = false;
            for (s32 i = 0; i < num; i++) {
                if (Func2FE704(&shop->premiumItems[num], &shop->premiumItems[i])) {
                    isDuplicate = true;
                }
            }
            if (isDuplicate) {
                continue;
            }
        }
        num++;
    }
}

// 0x002A7C8C (name is ours)
void Func2A7C8C(SvLabelleShop* shop)
{
    for (s32 i = 0; i < 7; i++) {
        shop->items[i] = SvFgName::s_Empty;
        shop->isItemSold[i] = 0;
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_CAP, item::GROUP_UNKNOWN_45, false);
        Func30031C(&shop->items[0], 3, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_ACCE, item::GROUP_UNKNOWN_45, false);
        Func30031C(&shop->items[3], 3, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_UMBRELLA, item::GROUP_UNKNOWN_45, false);
        Func30031C(&shop->items[6], 1, &set);
    }
}

// 0x002A7D88 (name is ours)
void SvLabelleShop::SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster)
{
    if (index >= 7) {
        return;
    }
    SvFgName item = isItemSold[index] ? SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_GRACIE_SOLD_OUT_SIGN))
                                      : items[index];
    if (isItemSold[index] == 0) {
        isItemSold[index] = 1;
        if (stage::GetCurrent() == stage) {
            if (Func30B658(&item)) {
                if (Func303BD4(&item)) {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_GRACIE_WALL, isIgnoreMaster);
                } else {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_GRACIE, isIgnoreMaster);
                }
            } else {
                Field* field = FdInfo::GetCurrentField();
                if (field != NULL) {
                    field->PlaceItem(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_GRACIE_SOLD_OUT_SIGN)), x, z, 0);
                    fgobj::RefreshUnit(x, z, true);
                }
            }
        }
    }
}

// 0x002A7ECC (name is ours)
void Func2A7ECC(SvLabelleShop* shop)
{
    SetItem(&shop->items[0], SvFgName::NAME_FESTIVALE_ACCESSORY);
}

// 0x002A7EFC (name is ours)
void Func2A7EFC(SvLabelleShop* shop)
{
    if (GetRandom(2) != 0) {
        SetItem(&shop->items[3], SvFgName::NAME_SANTA_BEARD);
        return;
    }
    SetItem(&shop->items[0], SvFgName::NAME_SANTA_HAT);
}

// 0x002A7F68 (name is ours)
void Func2A7F68(SvLabelleShop* shop)
{
    SvFgNameSet set;
    set.AddOfKind(item::KIND_CAP, item::GROUP_HALLOWEEN_MASKS, false);
    Func30031C(&shop->items[0], 1, &set);
}

// 0x002A7FB0 (name is ours)
void Func2A7FB0(SvLabelleShop* shop)
{
    SetItem(&shop->items[0], SvFgName::NAME_FESTIVALE_ACCESSORY);
}

// 0x002A7FE0 (name is ours)
void Func2A7FE0(SvLabelleShop* shop)
{
    if (GetRandom(2) != 0) {
        SetItem(&shop->items[0], SvFgName::NAME_GIRLS_DAY_UPDO);
        return;
    }
    SetItem(&shop->items[0], SvFgName::NAME_EMPERORS_CAP);
}

// 0x002A8048 (name is ours)
void Func2A8048(SvLabelleShop* shop)
{
    SetItem(&shop->items[0], SvFgName::NAME_SANTA_HAT);
    SetItem(&shop->items[3], SvFgName::NAME_SANTA_BEARD);
}

// 0x002A809C (name is ours)
void Func2A809C(SvLabelleShop* shop)
{
    std::memset(shop, 0, sizeof(*shop));
    shop->unk_0x24.Set(0);
}

// 0x002A80D4 (name is ours)
void Func2A80D4(SvNewYearHats* hats)
{
    Func10B1E0(hats);
    math::Random random(GetGardenPlus()->data.townData.townData1.tid + 2012000);
    random.GetU32();
    random.GetU32();
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    time::Func308EF0(&date);
    event::AddDays(&date, 1);
    // the pair of the first year (2012), then a new one every year (another than the year before)
    u32 index = static_cast<s32>(random.GetF32() * 4.0f);
    for (s32 year = 2012; year < date.year; year++) {
        const u32 next = static_cast<s32>(random.GetF32() * 3.0f);
        if (next >= index) {
            index = next + 1;
        } else {
            index = next;
        }
    }
    for (s32 i = 0; i < 2; i++) {
        SetItem(&hats->hats[i], s_NewYearsHats[index][i]);
    }
}

// 0x00313B28 (name is ours)
void Func313B28(SvKicksShop* kicks)
{
    SetItem(&kicks->items[0], SvFgName::NAME_SANTA_BOOTS);
}

// 0x0071178C (name is ours)
bool Func71178C(const SvKicksShop* kicks)
{
    return kicks->unlockStatus == 2 && kicks->unk_0x4 <= 0;
}

namespace {
// (inline) the player of this console has finished the first day (true without a player)
DECOMP_ALWAYS_INLINE bool HasOwnPlayerFinishedFirstDay()
{
    const SvPlayer* player = g_PlayerWork.own.pPlayer;
    return player == NULL || player->playerFlags.finishedFirstDay;
}
} // namespace

// 0x007117B0 (name is ours; no caller in code.bin)
// the shop of Kicks is open: not after a date change, 7:00..19:59 with the early bird ordinance, else 10:00..22:59
// with the night owl ordinance or 10:00..19:59; and the player of this console has finished the first day
bool IsKicksShopOpen()
{
    if (time::IsDateChanged()) {
        return false;
    }
    const s32 hour = time::GetCurrentDate()->hour;
    const SvShopZakka* zakka = &GetGardenPlus()->data.townData.shops.shopZakka;
    if (zakka->IsEarlyBirdOrdinance()) {
        if (static_cast<u32>(hour - 7) >= 13) {
            return false;
        }
    } else if (zakka->IsNightOwlOrdinance()) {
        if (static_cast<u32>(hour - 10) >= 13) {
            return false;
        }
    } else if (static_cast<u32>(hour - 10) >= 10) {
        return false;
    }
    return HasOwnPlayerFinishedFirstDay();
}

// 0x00711B1C (name is ours)
// the shop of Leif is open: built (status 2) 7:00..19:59 with the early bird ordinance, else 9:00..22:59 with the night
// owl ordinance or 9:00..19:59; at the levels 3 / 4 by the opening hours of the shop of the Nooklings (Func711BEC)
bool IsLeifShopOpen(const SvLeifShop* shop)
{
    const SvShopZakka* zakka = &GetGardenPlus()->data.townData.shops.shopZakka;
    if (zakka == NULL) {
        return false;
    }
    const s32 hour = time::GetCurrentDate()->hour;
    switch (shop->unlockStatus) {
    case 2:
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
            return static_cast<u32>(hour - 7) < 13;
        }
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance()) {
            return static_cast<u32>(hour - 9) < 14;
        }
        return static_cast<u32>(hour - 9) < 11;
    case 3:
    case 4:
        return Func711BEC(&GetGardenPlus()->data.townData.shops.shopZakka);
    default:
        return false;
    }
}

// 0x0071D078 (name is ours; no caller in code.bin, the meaning of the values is unknown)
// a value by the state of the shop of Leif: open (not after a date change, the player of this console has finished
// the first day) 35 before the first day, -1 without SvTownFlags::unk_0xA_6, else 134 / 135 (level 3: 136 / 137) on
// Weeding Day; closed 140 / 33 / 34 / 32 (level 3: 110 / 124 / 125 / 123) after a date change (still open), with the
// early bird ordinance, with the night owl ordinance, else
s32 Func71D078(const SvLeifShop* shop)
{
    const SvShopZakka* zakka = &GetGardenPlus()->data.townData.shops.shopZakka;
    if (zakka != NULL && !time::IsDateChanged() && IsLeifShopOpen(shop)) {
        if (!HasOwnPlayerFinishedFirstDay()) {
            return 35;
        }
        if (!GetGardenPlus()->data.townData.townFlags.unk_0xA_6) {
            return -1;
        }
        if (shop->unlockStatus == 3) {
            return event::IsActive(event::EVENT_ID_WEEDING_DAY) ? 137 : 136;
        }
        return event::IsActive(event::EVENT_ID_WEEDING_DAY) ? 135 : 134;
    }
    if (shop->unlockStatus == 3) {
        if (IsLeifShopOpen(shop)) {
            return 110;
        }
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
            return 124;
        }
        return GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance() ? 125 : 123;
    }
    if (IsLeifShopOpen(shop)) {
        return 140;
    }
    if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
        return 33;
    }
    return GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance() ? 34 : 32;
}

// 0x0071D214 (name is ours; a copy of a header inline function in the original, no caller in code.bin)
// the number of the items of the shop of Leif
s32 CountLeifShopItems(const SvLeifShop* shop)
{
    s32 count = 0;
    for (s32 i = 0; i < 11; i++) {
        if (!shop->items[i].IsEmpty()) {
            count++;
        }
    }
    return count;
}

// 0x0071D2D8 (name is ours)
// the shop of Leif is open (not after a date change, the player of this console has finished the first day) and
// SvTownFlags::unk_0xA_6 is not set
bool Func71D2D8(const SvLeifShop* shop)
{
    const SvShopZakka* zakka = &GetGardenPlus()->data.townData.shops.shopZakka;
    if (zakka == NULL || time::IsDateChanged() || !IsLeifShopOpen(shop) || !HasOwnPlayerFinishedFirstDay()) {
        return false;
    }
    return !GetGardenPlus()->data.townData.townFlags.unk_0xA_6;
}
