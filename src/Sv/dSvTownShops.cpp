#include "Sv/dSvTown.h"

#include "fgobj/fgobj_Api.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "ftr/dFtrApi.h"
#include "stage/stage_Api.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "time/time_Api.h"
#include "Item/item_Api.h"
#include "Npc/dNpcId.h"
#include "time/time_Extern.h"
#include "sead/seadFileDevice.h"
#include "Player/dPlayerWork.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvHouse.h"
#include "Ac/dAcFtrExtern.h"
#include "event/event_Extern.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvTownShopsDay.h"
#include "Other/dCatalogList.h"
#include "Bs/dBsMenuItemExtern.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvPersonalId.h"
#include <cstring>
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameSet.h"
#include "math/dRandom.h"
#include "decomp.h"
#include "event/event_Api.h"
#include "hha/dHha.h"
#include "script/dPhrase.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Ac/dAcNpcSpShop.h"
#include "Ac/dAcNpcSpShopExtern.h"
#include "event/dEventBase.h"
#include "netgame/netgame_Api.h"
#include "Sv/dSvPlayerFlags.h"
#include "Other/dRegion.h"

// 0x005CE224 (name is ours)
void SvTownShops::Clear()
{
    shopZakka.Clear();
    turnipPrices.Func314144();
    ableSisters.Func109FF4();
    labelle.Func2A809C();
    leif.Func10B38C();
    redd.Func10A7FC();
    kicks.Func108B54();
    unk_0x13428.Func20D8E4();
    reTail.Func10AB28();
    museumShop.Func10AF5C();
    nooksHomes.Func10B6CC();
    gracie.Func108A98();
    clubLol.Clear();
    Func108444(&dreamSuiteUnlockStatus);
    Func10A4A4(&fortuneTellerUnlockStatus);
    shampoodle.Func10B438();
    Func20D628(islandShopItems);
    Func10B1E0(&newYearHats);
    campground.Func106BAC();
    unk_0x17A4C = SvDate();
    unk_0x17A50 = 0;
    for (u32 i = 0; i < 16; i++) {
        unk_0x17A54[i] = 0;
    }
}

// 0x001CDEF0 (name is ours)
void SvUpdateShopsUnk17A50()
{
    if (g_pSvCurrentPlayer != NULL && g_pSvCurrentPlayer->playerFlags.finishedFirstDay) {
        const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
        if (static_cast<u32>(date->hour - 7) < 15) {
            GetGardenData()->townData.shops.unk_0x17A50 = 1;
            return;
        }
    }
    GetGardenData()->townData.shops.unk_0x17A50 = 0;
}

// 0x001E4AE0 (name is ours)
void SetDreamSuiteUnlockStatus(u8* status, u8 value)
{
    switch (value) {
    case 0:
        break;
    case 1:
        GetGardenData()->townData.townFlags.unk_0x3_5 = 1;
        GetGardenData()->townData.history.AddKindToday(SvTownHistory::KIND_DREAM_SUITE);
        break;
    }
    *status = value;
}

// 0x001E4B34 (name is ours)
void SvGracieShop::SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster)
{
    if (index >= 0x12) {
        return;
    }
    SvFgName item = isItemSold[index] ? SvFgName(static_cast<SvFgName::ID>(items[index].Func303BD4()
                                                                               ? SvFgName::NAME_GRACIE_SOLD_OUT_SIGN_WALL
                                                                               : SvFgName::NAME_GRACIE_SOLD_OUT_SIGN))
                                      : items[index];
    if (isItemSold[index] == 0) {
        isItemSold[index] = 1;
        if (stage::GetCurrent() == stage) {
            if (item.Func30B658()) {
                if (item.Func303BD4()) {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_GRACIE_WALL, isIgnoreMaster);
                } else {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_GRACIE, isIgnoreMaster);
                }
            } else {
                Field* field = FdInfo::GetCurrentField();
                if (field != NULL) {
                    field->PlaceItem(SvFgName(SvFgName::NAME_GRACIE_SOLD_OUT_SIGN), x, z, 0);
                    fgobj::RefreshUnit(x, z, true);
                }
            }
        }
    }
}

// 0x001E4CA4 (name is ours)
void SvKicksShop::SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster)
{
    if (index >= 6) {
        return;
    }
    SvFgName item = isItemSold[index] ? SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN) : items[index];
    if (isItemSold[index] == 0) {
        isItemSold[index] = 1;
        if (stage::GetCurrent() == stage) {
            if (item.Func30B658()) {
                if (item.Func303BD4()) {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_NOOKLINGS_WALL, isIgnoreMaster);
                } else {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_GENERAL, isIgnoreMaster);
                }
            } else {
                Field* field = FdInfo::GetCurrentField();
                if (field != NULL) {
                    field->PlaceItem(SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN), x, z, 0);
                    fgobj::RefreshUnit(x, z, true);
                }
            }
        }
    }
}

// (the number of places of a category of Leif's items by the level; one of the seven tables 0x00890468.. of five
// levels, the others are read by the copies 0x0071CFFC.. in the shared area)
// 0x00890477
const u8 s_LeifItemNum890477[5] = {0, 0, 0, 0, 1};

extern const u16 s_NewYearsHats[4][2];
extern const u16 s_NewYearsItems[4];

extern const u8 s_ReTailFurnitureKinds[3];

extern const u8 s_ReTailOtherKinds[4];

extern const u8 s_ReTailClothesKinds[7];

extern const s32 s_ReTailCategoryWeights[8][12];

// (the original has it in .bss: zero, not the empty item)
// 0x0095D3C8
SvFgName g_ReddLetterItem;

namespace {
// (inline) the kinds of premium items of Re-Tail that match by their kind (IsReTailPremiumItem)
DECOMP_ALWAYS_INLINE bool IsReTailKindMatched(u32 kind)
{
    switch (kind) {
    case item::KIND_DUMMY_WALL:
    case item::KIND_CARPET:
    case item::KIND_DUMMY_FTR:
    case item::KIND_TOPS:
    case item::KIND_ONE_PIECE_OUTFIT:
    case item::KIND_BOTTOMS:
    case item::KIND_SOCKS:
    case item::KIND_SHOES:
    case item::KIND_CAP:
    case item::KIND_ACCE:
    case item::KIND_UMBRELLA:
    case item::KIND_HANIWA:
    case item::KIND_MUSIC:
    case item::KIND_ORE:
        return true;
    default:
        return false;
    }
}

const u32 TURNIP_PRICE_NUM = 14;

// rounds a price up (a little below 1)
const f32 TURNIP_ROUND_UP = 0x1.fffeb0p-1f;

// (inline) a price of base * rate, rounded up
DECOMP_ALWAYS_INLINE u32 TurnipPrice(u32 base, f32 rate)
{
    return static_cast<u32>(TURNIP_ROUND_UP + static_cast<f32>(base) * rate);
}

// (inline) a falling price: the rate goes down by 0.03 + random 0..0.02 (decreasing / before the spikes)
DECOMP_ALWAYS_INLINE void SetFallingPrice(SvTurnipPrices* turnips, u32 index, u32 base, f32* rate)
{
    turnips->prices[index].Set(TurnipPrice(base, *rate));
    *rate -= 0.03f;
    *rate -= GetRandomF(0.02f);
}

// (inline) a high price of the random pattern: base * (0.9 .. 1.4)
DECOMP_ALWAYS_INLINE void SetRandomHighPrice(SvTurnipPrices* turnips, u32 index)
{
    const f32 base = static_cast<f32>(turnips->basePrice.Get());
    const f32 rate = GetRandomF(0.5f) + 0.9f;
    turnips->prices[index].Set(static_cast<u32>(TURNIP_ROUND_UP + base * rate));
}

// (inline) a low price of the random pattern: the rate goes down by 0.04 + random 0..0.06
DECOMP_ALWAYS_INLINE void SetRandomLowPrice(SvTurnipPrices* turnips, u32 index, u32 base, f32* rate)
{
    turnips->prices[index].Set(TurnipPrice(base, *rate));
    *rate -= 0.04f;
    *rate -= GetRandomF(0.06f);
}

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

// (inline) the player of this console has finished the first day (true without a player)
DECOMP_ALWAYS_INLINE bool HasOwnPlayerFinishedFirstDay()
{
    const SvPlayer* player = g_PlayerWork.own.pPlayer;
    return player == NULL || player->playerFlags.finishedFirstDay;
}
} // namespace

DECOMP_EMIT_COPY DECOMP_ALWAYS_INLINE u32 GetReTailPremiumItemNum();

// (ends in the veneer 0x0010A2F4 into SvClubLol::SetupNewTownGyroids)
// 0x0010A2C8 (name is ours)
void SvTownShops::SetupNewTown()
{
    ableSisters.ResetAbleSistersDisplays();
    reTail.SetupNewTownReTail();
    clubLol.SetupNewTownGyroids();
}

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
            set.SetupFgNameSet(item::GROUP_ISLAND_SHOP_RARE_FURNITURE);
            hasFirst = true;
            Func30031C(&islandShopItems[0], 1, &set);
        } else {
            set.SetupFgNameSet(item::GROUP_ISLAND_SHOP_RARE_ITEMS);
            Func30031C(&islandShopItems[1], 1, &set);
            num = 1;
        }
    }
    if (value != 0 && static_cast<s32>(GetRandom(100)) < 20) {
        SvFgNameSet set;
        if (!hasFirst && static_cast<s32>(GetRandom(100)) < 25) {
            set.SetupFgNameSet(item::GROUP_ISLAND_SHOP_EXTRA_FURNITURE);
            Func30031C(&islandShopItems[0], 1, &set);
            hasFirst = true;
        } else {
            set.SetupFgNameSet(item::GROUP_ISLAND_SHOP_EXTRA_ITEMS);
            Func30031C(&islandShopItems[1 + num], 1, &set);
            num++;
        }
    }
    if (!hasFirst) {
        SvFgNameSet set;
        set.SetupFgNameSet(item::GROUP_ISLAND_SHOP_FURNITURE);
        Func30031C(&islandShopItems[0], 1, &set);
    }
    SvFgNameSet set;
    set.SetupFgNameSet(item::GROUP_ISLAND_SHOP_ITEMS);
    Func30031C(&islandShopItems[1 + num], 3 - num, &set);
}

// 0x0020D628 (name is ours)
void Func20D628(SvFgName* items)
{
    std::memset(items, 0, 4 * sizeof(SvFgName));
}

// 0x0020D838 (name is ours)
void SvTownShopsUnk13428::Func20D838()
{
    for (s32 i = 0; i < 4; i++) {
        if (isActive[i] == 0) {
            continue;
        }
        // (the caller keeps the low word of the seconds)
        const s32 days = static_cast<s32>(times[i].Func75A580(1));
        if (days > 0) {
            counts[i] -= days;
        }
        if (counts[i] <= 0 && i < 4) {
            items[i] = SvFgName::s_Empty;
            isActive[i] = 0;
            time::SvTimeClear(&times[i]);
            counts[i] = 0;
        }
        times[i] = SvTime(time::GetNow());
    }
}

// 0x0020D8E4 (name is ours)
void SvTownShopsUnk13428::Func20D8E4()
{
    std::memset(this, 0, sizeof(*this));
    for (s32 i = 0; i < 4; i++) {
        items[i] = SvFgName::s_Empty;
        unk_0x10[i] = SvFgName::s_Empty;
        isActive[i] = 0;
        time::SvTimeClear(&times[i]);
        counts[i] = 0;
    }
}

// 0x0020D948 (name is ours)
void SvTownShopsUnk13428::SetCounterItem(u32 slot, const SvFgName* unk, const SvFgName* item)
{
    if (slot >= 4) {
        return;
    }
    isActive[slot] = 1;
    unk_0x10[slot] = *unk;
    items[slot] = *item;
    times[slot] = SvTime(time::GetNow());
    counts[slot] = 1500;
    s32 x;
    s32 z;
    if (!Func3007BC(&x, &z, AcNpcSpShop::UNIT_KIND_COUNTER, 0)) {
        return;
    }
    if (item->Func30B658()) {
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
        if (stage::GetCurrent() == stage && !item.Func30F704()) {
            if (item.Func30B658()) {
                if (item.Func303BD4()) {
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

// 0x0020DBBC (name is ours)
void SvAbleSistersShop::Func20DBBC()
{
    switch (GetRandom(3)) {
    case 0:
        SetItem(&items[0], SvFgName::NAME_FESTIVALE_TANK);
        break;
    case 1:
        SetItem(&items[0], SvFgName::NAME_FESTIVALE_TANK_DRESS);
        break;
    case 2:
        SetItem(&items[3], SvFgName::NAME_FESTIVALE_PANTS);
        break;
    }
}

// 0x0020DC64 (name is ours)
void SvAbleSistersShop::Func20DC64()
{
    switch (GetRandom(2)) {
    case 0:
        SetItem(&items[0], SvFgName::NAME_SANTA_COAT);
        break;
    case 1:
        SetItem(&items[3], SvFgName::NAME_SANTA_PANTS);
        break;
    }
}

// 0x0020DCD8 (name is ours)
void SvAbleSistersShop::SetAbleSistersItem(u8 stage, u32 index, SvFgName item, s32 x, s32 z, bool)
{
    if (index >= 13) {
        return;
    }
    items[index] = item;
    if (stage::GetCurrent() == stage) {
        RequestAbleSistersItem(index, item, x, z);
    }
}

// 0x0020DA58 (name is ours)
void SvAbleSistersShop::AddBellsSpent(u32 bells)
{
    unk_0x34.Add(bells, 0xFFFFFFFF);
}

// 0x002A7D7C (name is ours)
void SvLabelleShop::AddBellsSpent(u32 bells)
{
    unk_0x24.Add(bells, 0xFFFFFFFF);
}

// 0x002A8204 (name is ours)
void SvLeifShop::AddBellsSpent(u32 bells)
{
    unk_0x8.Add(bells, 0xFFFFFFFF);
    if (unk_0x8.Get() >= 5000) {
        unk_0x8.Set(5000);
    }
}

// 0x00614758 (name is ours; a nop entry into SvEncValue::Add)
void SvKicksShop::AddBellsSpent(u32 bells)
{
    unk_0x8.Add(bells, 0xFFFFFFFF);
}

// 0x0020DD38 (name is ours)
void SvAbleSistersShop::Func20DD38()
{
    SetItem(&items[0], SvFgName::NAME_FESTIVALE_TANK);
    SetItem(&items[1], SvFgName::NAME_FESTIVALE_TANK_DRESS);
    SetItem(&items[3], SvFgName::NAME_FESTIVALE_PANTS);
}

// 0x0020DDB0 (name is ours)
void SvAbleSistersShop::Func20DDB0()
{
    SetItem(&items[0], SvFgName::NAME_SANTA_COAT);
    SetItem(&items[3], SvFgName::NAME_SANTA_PANTS);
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

// 0x0024E63C (name is ours)
void SetReddLetterItemWord(script::Phrase* phrase)
{
    phrase->SetWord2C0(g_ReddLetterItem.GetName(NULL), 0);
}

// 0x0024E690 (name is ours)
void SvReTailShop::Func24E690()
{
    // a villager puts an item up for sale (the more free places, the likelier)
    if (!GetGardenPlus()->data.townData.townFlags.unk_0x0_0) {
        s32 used = 0;
        for (s32 i = 0; i < 8; i++) {
            if (this->items[i].GetKind() != item::KIND_SOLD_OUT_RECYCLE) {
                used++;
            }
        }
        if (static_cast<s32>(GetRandom(100)) < (8 - used) * 10) {
            SvFgName item;
            s32 villager;
            if (GetGardenData()->GetNpcData()->villagers.Func111114(&villager, &item)) {
                s32 slot = -1;
                for (s32 i = 0; i < 8; i++) {
                    if (this->items[i].GetKind() == item::KIND_SOLD_OUT_RECYCLE) {
                        slot = i;
                        break;
                    }
                }
                if (slot >= 0) {
                    const s32 price = item.GetItemPrice() * static_cast<s32>(GetRandom(5) + 5) / 10;
                    SetReTailVillagerItem(slot, &item, villager, price);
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
        SvFgName* place = &premiumItems[num];
        switch (category) {
        case RETAIL_CATEGORY_FRUIT: {
            u8 kind = item::KIND_FRUIT;
            if (static_cast<s32>(GetRandom(100)) < 30) {
                kind = item::KIND_GOOD_FRUIT;
            }
            SvFgNameSet set;
            set.Func302978(kind);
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
            set.Func302978(item::KIND_MUSHROOM);
            Func30031C(place, 1, &set);
            break;
        }
        case RETAIL_CATEGORY_SHELL: {
            SvFgNameSet set;
            set.Func302978(item::KIND_SHELL);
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
                if (Func2FE704(&premiumItems[num], &premiumItems[i])) {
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
    if (item.Func30B658()) {
        ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_RETAIL, isIgnoreMaster);
    } else {
        Field* field = FdInfo::GetCurrentField();
        if (field != NULL) {
            field->PlaceItem(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_RETAIL_SOLD_OUT_SIGN)), x, z, 0);
            fgobj::RefreshUnit(x, z, true);
        }
    }
}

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
        if (GetSellerVillager(i) != villager) {
            continue;
        }
        items[i] = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_RETAIL_SOLD_OUT_SIGN));
        sellers[i] = 0xFF;
        prices[i].Set(0);
        designs[i].Clear();
    }
}

// 0x002A7C8C (name is ours)
void SvLabelleShop::Func2A7C8C()
{
    for (s32 i = 0; i < 7; i++) {
        items[i] = SvFgName::s_Empty;
        isItemSold[i] = 0;
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_CAP, item::GROUP_UNKNOWN_45, false);
        Func30031C(&items[0], 3, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_ACCE, item::GROUP_UNKNOWN_45, false);
        Func30031C(&items[3], 3, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_UMBRELLA, item::GROUP_UNKNOWN_45, false);
        Func30031C(&items[6], 1, &set);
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
            if (item.Func30B658()) {
                if (item.Func303BD4()) {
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
void SvLabelleShop::Func2A7ECC()
{
    SetItem(&items[0], SvFgName::NAME_FESTIVALE_ACCESSORY);
}

// 0x002A7EFC (name is ours)
void SvLabelleShop::Func2A7EFC()
{
    if (GetRandom(2) != 0) {
        SetItem(&items[3], SvFgName::NAME_SANTA_BEARD);
        return;
    }
    SetItem(&items[0], SvFgName::NAME_SANTA_HAT);
}

// 0x002A7F68 (name is ours)
void SvLabelleShop::Func2A7F68()
{
    SvFgNameSet set;
    set.AddOfKind(item::KIND_CAP, item::GROUP_HALLOWEEN_MASKS, false);
    Func30031C(&items[0], 1, &set);
}

// 0x002A7FB0 (name is ours)
void SvLabelleShop::Func2A7FB0()
{
    SetItem(&items[0], SvFgName::NAME_FESTIVALE_ACCESSORY);
}

// 0x002A7FE0 (name is ours)
void SvLabelleShop::Func2A7FE0()
{
    if (GetRandom(2) != 0) {
        SetItem(&items[0], SvFgName::NAME_GIRLS_DAY_UPDO);
        return;
    }
    SetItem(&items[0], SvFgName::NAME_EMPERORS_CAP);
}

// 0x002A8048 (name is ours)
void SvLabelleShop::Func2A8048()
{
    SetItem(&items[0], SvFgName::NAME_SANTA_HAT);
    SetItem(&items[3], SvFgName::NAME_SANTA_BEARD);
}

// 0x002A809C (name is ours)
void SvLabelleShop::Func2A809C()
{
    std::memset(this, 0, sizeof(*this));
    unk_0x24.Set(0);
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

// 0x002FC8A4 (name is ours)
void SvNooksHomesShop::Func2FC8A4(const SvFgName* item)
{
    if (item->IsEmpty()) {
        return;
    }
    switch (item->GetKind()) {
    case item::KIND_HOUSE_POST:
        items[4] = *item;
        break;
    case item::KIND_HOUSE_CIRCLE_DOOR:
        items[6] = *item;
        break;
    case item::KIND_HOUSE_RECTANGLE_DOOR:
        items[5] = *item;
        break;
    case item::KIND_HOUSE_ROOF:
        items[1] = *item;
        break;
    case item::KIND_HOUSE_FENCE:
        items[3] = *item;
        break;
    case item::KIND_HOUSE_WALL:
        items[2] = *item;
        break;
    case item::KIND_HOUSE_MAT:
        items[0] = *item;
        break;
    case item::KIND_HOUSE_MODEL:
        items[7] = *item;
        break;
    default:
        break;
    }
}

// (from level 4 of the Nooklings' shop on unk_0x1 of Gracie's shop, else false)
// 0x00302940
bool SvGracieShop::Func302940() const
{
    const SvShopZakka& zakka = GetGardenPlus()->data.townData.shops.shopZakka;
    if (zakka.nooklingState < 4) {
        return false;
    }
    return unk_0x1 != 0;
}

// 0x00305AEC (name is ours)
void SvReTailShop::SetReTailVillagerItem(u32 slot, const SvFgName* item, u32 villager, u32 price)
{
    if (slot >= 8 || villager >= 10) {
        return;
    }
    items[slot] = *item;
    sellers[slot] = villager + 4;
    prices[slot].Set(price);
}

// 0x00306064 (name is ours)
u8 SvLeifShop::GetLeifItemNum890477() const
{
    return s_LeifItemNum890477[unlockStatus];
}

// 0x00313B28 (name is ours)
void SvKicksShop::Func313B28()
{
    SetItem(&items[0], SvFgName::NAME_SANTA_BOOTS);
}

// 0x00314144 (name is ours)
void SvTurnipPrices::Func314144()
{
    memset(this, 0, sizeof(SvTurnipPrices));
    pattern = GetRandom(4);
    Func31416C(this);
}

// 0x0070CCBC (name is ours)
u32 SvTurnipPrices::GetBundlesCost(u32 bundles) const
{
    return basePrice.Get() * bundles * 10;
}

// 0x0031416C (name is ours)
void Func31416C(SvTurnipPrices* t)
{
    t->basePrice.Set(GetRandom(21) + 90);

    // the pattern of the new week by the one of the last week
    const u32 chance = GetRandom(100);
    switch (t->pattern) {
    case 0:
        if (chance < 20) {
        } else if (chance < 50) {
            t->pattern = 1;
        } else if (chance < 65) {
            t->pattern = 2;
        } else {
            t->pattern = 3;
        }
        break;
    case 1:
        if (chance < 50) {
            t->pattern = 0;
        } else if (chance < 55) {
        } else if (chance < 75) {
            t->pattern = 2;
        } else {
            t->pattern = 3;
        }
        break;
    case 2:
        if (chance < 25) {
            t->pattern = 0;
        } else if (chance < 70) {
            t->pattern = 1;
        } else if (chance < 75) {
        } else {
            t->pattern = 3;
        }
        break;
    case 3:
        if (chance < 45) {
            t->pattern = 0;
        } else if (chance < 70) {
            t->pattern = 1;
        } else if (chance < 85) {
            t->pattern = 2;
        }
        break;
    default:
        t->pattern = 2;
        break;
    }

    for (s32 i = 0; i < static_cast<s32>(TURNIP_PRICE_NUM); i++) {
        t->prices[i].Set(0);
    }
    const u32 base = t->basePrice.Get();
    t->prices[0].Set(base);
    t->prices[1].Set(base);

    u32 index = 2;
    switch (t->pattern) {
    case 0: {
        // random: high, falling, high, falling, high phases
        u32 fall1;
        u32 fall2;
        if (GetRandom(2) == 0) {
            fall1 = 2;
            fall2 = 3;
        } else {
            fall1 = 3;
            fall2 = 2;
        }
        const u32 high1 = GetRandom(7);
        const u32 high3 = GetRandom(7 - high1);
        u32 high2 = 7 - high1 - high3;
        for (u32 n = high1; n != 0; n--) {
            SetRandomHighPrice(t, index++);
        }
        f32 rate = 0.8f - GetRandomF(0.2f);
        for (; fall1 != 0; fall1--) {
            SetRandomLowPrice(t, index++, base, &rate);
        }
        for (; high2 != 0; high2--) {
            SetRandomHighPrice(t, index++);
        }
        rate = 0.8f - GetRandomF(0.2f);
        for (; fall2 != 0; fall2--) {
            SetRandomLowPrice(t, index++, base, &rate);
        }
        for (u32 n = high3; n != 0; n--) {
            SetRandomHighPrice(t, index++);
        }
        break;
    }
    case 1: {
        // big spike: falling until the peak (Monday afternoon .. Thursday afternoon), then 0.9..1.4, 1.4..2, 2..6,
        // 1.4..2, 0.9..1.4 and 0.4..0.9 for the rest
        t->peakStart = GetRandom(7) + 3;
        f32 rate = 0.9f - GetRandomF(0.05f);
        for (; index < t->peakStart; index++) {
            SetFallingPrice(t, index, base, &rate);
        }
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 1.4f, 0.9f));
        index++;
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 2.0f, 1.4f));
        index++;
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 6.0f, 2.0f));
        index++;
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 2.0f, 1.4f));
        index++;
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 1.4f, 0.9f));
        for (index++; index < TURNIP_PRICE_NUM; index++) {
            const f32 b = static_cast<f32>(t->basePrice.Get());
            const f32 r = GetRandomF(0x1.fffffep-2f) + 0.4f;
            t->prices[index].Set(static_cast<u32>(TURNIP_ROUND_UP + b * r));
        }
        break;
    }
    case 2: {
        // decreasing
        f32 rate = 0.9f - GetRandomF(0.05f);
        for (index = 2; index < TURNIP_PRICE_NUM; index++) {
            SetFallingPrice(t, index, base, &rate);
        }
        break;
    }
    case 3: {
        // small spike: falling until the peak (Monday morning .. Thursday afternoon), then 0.9..1.4 twice, the top
        // 1.4..2 (the half days around it one less than a value 1.4..top) and falling again
        t->peakStart = GetRandom(8) + 2;
        f32 rate = 0.9f - GetRandomF(0.5f);
        for (; index < t->peakStart; index++) {
            SetFallingPrice(t, index, base, &rate);
        }
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 1.4f, 0.9f));
        index++;
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 1.4f, 0.9f));
        index += 2;
        const f32 top = GetRandomF(0.6f) + 1.4f;
        t->prices[index].Set(TurnipPrice(base, top));
        t->prices[index - 1].Set(
            static_cast<u32>(static_cast<f32>(GetRandomScaledValue(&t->basePrice, top, 1.4f)) - 1.0f));
        t->prices[index + 1].Set(
            static_cast<u32>(static_cast<f32>(GetRandomScaledValue(&t->basePrice, top, 1.4f)) - 1.0f));
        index += 2;
        rate = 0.9f - GetRandomF(0.5f);
        for (; index < TURNIP_PRICE_NUM; index++) {
            SetFallingPrice(t, index, base, &rate);
        }
        break;
    }
    }
}

// 0x0071178C (name is ours)
bool SvKicksShop::Func71178C() const
{
    return unlockStatus == 2 && unk_0x4 <= 0;
}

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
// owl ordinance or 9:00..19:59; at the levels 3 / 4 by the opening hours of the shop of the Nooklings (SvShopZakka::IsOpen)
bool SvLeifShop::IsLeifShopOpen() const
{
    const SvShopZakka* zakka = &GetGardenPlus()->data.townData.shops.shopZakka;
    if (zakka == NULL) {
        return false;
    }
    const s32 hour = time::GetCurrentDate()->hour;
    switch (unlockStatus) {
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
        return GetGardenPlus()->data.townData.shops.shopZakka.IsOpen();
    default:
        return false;
    }
}

// (the item is a premium item of Re-Tail: one of the first GetReTailPremiumItemNum premium items has the same kind (for
// clothes, furniture, gyroids, songs, umbrellas and ores) or the same name; an unrefined ore matches a premium ore)
// 0x00718644 (name is ours)
bool SvReTailShop::IsReTailPremiumItem(const SvFgName* item) const
{
    const s32 num = GetReTailPremiumItemNum();
    switch (item->GetKind()) {
    case item::KIND_RUDE_ORE:
        for (s32 i = 0; i < num; i++) {
            const SvFgName* premium = &premiumItems[i];
            if (!premium->IsEmpty() && premium->GetKind() == item::KIND_ORE) {
                return true;
            }
        }
        return false;
    default:
        break;
    }
    switch (item->GetKind()) {
    case item::KIND_DUMMY_WALL:
    case item::KIND_CARPET:
    case item::KIND_DUMMY_FTR:
    case item::KIND_TOPS:
    case item::KIND_ONE_PIECE_OUTFIT:
    case item::KIND_BOTTOMS:
    case item::KIND_SOCKS:
    case item::KIND_SHOES:
    case item::KIND_CAP:
    case item::KIND_ACCE:
    case item::KIND_UMBRELLA:
    case item::KIND_HANIWA:
    case item::KIND_MUSIC:
    case item::KIND_ORE:
        for (s32 i = 0; i < num; i++) {
            const SvFgName* premium = &premiumItems[i];
            if (!premium->IsEmpty() && premium->GetKind() == item->GetKind()) {
                return true;
            }
        }
        break;
    case item::KIND_INSECT:
    case item::KIND_FISH:
    case item::KIND_SHELL:
    case item::KIND_MUSHROOM:
    default:
        for (s32 i = 0; i < num; i++) {
            const SvFgName* premium = &premiumItems[i];
            if (premium->IsEmpty()) {
                continue;
            }
            u16 name = item->GetFgNameId();
            if (item->GetKind() == item::KIND_MT_FRUIT || item->GetKind() == item::KIND_GOOD_MT_FRUIT) {
                name = Func76A3EC(*item);
            }
            if (premium->IsName(name)) {
                return true;
            }
        }
        break;
    }
    return false;
}

// (only called by the CRO modules) the first slot of Re-Tail with the sold-out sign (-1: none)
// 0x0071888C (name is ours)
s32 SvReTailShop::FindReTailSoldOutSlot() const
{
    for (u32 i = 0; i < 8; i++) {
        if (items[i].GetKind() == item::KIND_SOLD_OUT_RECYCLE) {
            return i;
        }
    }
    return -1;
}

// (inline; the copy is only called by the CRO modules) the number of the premium items of Re-Tail that count: one per
// five of unk_0x1_7 of the town flags (five more with the Bell Boom ordinance) and one more, at most 5
// 0x007189CC (name is ours)
DECOMP_EMIT_COPY DECOMP_ALWAYS_INLINE u32 GetReTailPremiumItemNum()
{
    u32 value = GetGardenPlus()->data.townData.townFlags.unk_0x1_7;
    if (GetGardenPlus()->data.townData.townFlags.bellBoomOrdinance) {
        value += 5;
    }
    s32 num = value / 5 + 1;
    if (num >= 5) {
        num = 5;
    }
    return num;
}

// (only called by the CRO modules) the kind of a premium item of Re-Tail that matches by its kind (KIND_END: not
// counted, empty or matched by its name)
// 0x00718A30 (name is ours)
u32 SvReTailShop::GetReTailPremiumItemKind(s32 index) const
{
    if (static_cast<s32>(GetReTailPremiumItemNum()) > index) {
        const SvFgName* item = &premiumItems[index];
        if (!item->IsEmpty() && IsReTailKindMatched(item->GetKind())) {
            return item->GetKind();
        }
    }
    return item::KIND_END;
}

// (only called by the CRO modules) the slots of Re-Tail without the sold-out sign
// 0x00718B60 (name is ours)
s32 SvReTailShop::CountReTailItems() const
{
    s32 count = 0;
    for (u32 i = 0; i < 8; i++) {
        if (items[i].GetKind() != item::KIND_SOLD_OUT_RECYCLE) {
            count++;
        }
    }
    return count;
}

// (only called by the CRO modules) a premium item of Re-Tail that matches by its name (s_Empty: not counted or matched
// by its kind)
// 0x00718BA0 (name is ours)
SvFgName SvReTailShop::GetReTailPremiumNameItem(s32 index) const
{
    if (static_cast<s32>(GetReTailPremiumItemNum()) > index) {
        const SvFgName* item = &premiumItems[index];
        if (item->IsEmpty() || !IsReTailKindMatched(item->GetKind())) {
            return *item;
        }
    }
    return SvFgName::s_Empty;
}

// (only called by the CRO modules) the premium item of Re-Tail matches by its kind (the count is not checked)
// 0x00718CE4 (name is ours)
bool SvReTailShop::IsReTailPremiumKindItem(s32 index) const
{
    const SvFgName* item = &premiumItems[index];
    return !item->IsEmpty() && IsReTailKindMatched(item->GetKind());
}

// (only called by the CRO modules) the price of a slot of Re-Tail (0 for a slot from 8 on)
// 0x00718DA4 (name is ours)
u32 SvReTailShop::GetReTailItemPrice(u32 slot) const
{
    if (slot >= 8) {
        return 0;
    }
    return prices[slot].Get();
}

// 0x0071D078 (name is ours; no caller in code.bin, the meaning of the values is unknown)
// a value by the state of the shop of Leif: open (not after a date change, the player of this console has finished
// the first day) 35 before the first day, -1 without SvTownFlags::unk_0xA_6, else 134 / 135 (level 3: 136 / 137) on
// Weeding Day; closed 140 / 33 / 34 / 32 (level 3: 110 / 124 / 125 / 123) after a date change (still open), with the
// early bird ordinance, with the night owl ordinance, else
s32 SvLeifShop::Func71D078() const
{
    const SvShopZakka* zakka = &GetGardenPlus()->data.townData.shops.shopZakka;
    if (zakka != NULL && !time::IsDateChanged() && IsLeifShopOpen()) {
        if (!HasOwnPlayerFinishedFirstDay()) {
            return 35;
        }
        if (!GetGardenPlus()->data.townData.townFlags.unk_0xA_6) {
            return -1;
        }
        if (unlockStatus == 3) {
            return event::IsActive(event::EVENT_ID_WEEDING_DAY) ? 137 : 136;
        }
        return event::IsActive(event::EVENT_ID_WEEDING_DAY) ? 135 : 134;
    }
    if (unlockStatus == 3) {
        if (IsLeifShopOpen()) {
            return 110;
        }
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
            return 124;
        }
        return GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance() ? 125 : 123;
    }
    if (IsLeifShopOpen()) {
        return 140;
    }
    if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
        return 33;
    }
    return GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance() ? 34 : 32;
}

// 0x0071CFB0 (name is ours)
bool SvLeifShop::IsLeifShopOpenNow() const
{
    const SvShopZakka* zakka = &GetGardenPlus()->data.townData.shops.shopZakka;
    if (zakka == NULL || time::IsDateChanged()) {
        return false;
    }
    return IsLeifShopOpen();
}

// 0x0071D010 (name is ours)
bool SvLeifShop::IsUnderConstruction() const
{
    const SvShopZakka* zakka = &GetGardenPlus()->data.townData.shops.shopZakka;
    if (zakka == NULL) {
        return false;
    }
    if (GetGardenPlus()->data.townData.shops.shopZakka.nooklingState >= 2) {
        return GetGardenPlus()->data.townData.shops.shopZakka.IsRenovationDay();
    }
    return unlockStatus == 1;
}

// 0x0071D24C (name is ours)
bool SvLeifShop::CanHoldWeedingDay() const
{
    if (unlockStatus < 2) {
        return false;
    }
    return !GetGardenPlus()->data.townData.townFlags.unk_0x4_1;
}

// 0x0071D28C (name is ours)
s32 SvLeifShop::CountSoldItems() const
{
    s32 count = 0;
    for (u32 i = 0; i < 11; i++) {
        if (IsItemSold(i)) {
            count++;
        }
    }
    return count;
}

// 0x0071CE28 (name is ours)
SvFgName SvNewYearHats::GetHat(u32 index) const
{
    if (index >= 2) {
        return SvFgName::s_Empty;
    }
    return hats[index];
}

// 0x0071CE48 (name is ours)
SvFgName GetNewYearsItemOfTown()
{
    SvFgName item;
    u32 index = GetGardenPlus()->data.townData.region >> 4;
    if (index >= REGION_INDEX_OTHER) {
        index = REGION_INDEX_JAPAN;
    } else if (index == REGION_INDEX_AMERICAS) {
        if ((GetGardenPlus()->data.townData.region & 0xF) == event::REGION_AMERICA_SPANISH) {
            item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TWELVE_GRAPE_PLATE));
            return item;
        }
    } else if (index == REGION_INDEX_EUROPE) {
        const u32 region = GetGardenPlus()->data.townData.region & 0xF;
        if (region == event::REGION_EUROPE_SPANISH) {
            item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TWELVE_GRAPE_PLATE));
            return item;
        }
        if (region == event::REGION_EUROPE_GERMAN) {
            item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_BERLINER));
            return item;
        }
    }
    item = SvFgName(static_cast<SvFgName::ID>(s_NewYearsItems[index]));
    return item;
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
bool SvLeifShop::Func71D2D8() const
{
    const SvShopZakka* zakka = &GetGardenPlus()->data.townData.shops.shopZakka;
    if (zakka == NULL || time::IsDateChanged() || !IsLeifShopOpen() || !HasOwnPlayerFinishedFirstDay()) {
        return false;
    }
    return !GetGardenPlus()->data.townData.townFlags.unk_0xA_6;
}

// The items shown at the sales places of the shops (copies in the collection area, called by src/Other/dShopUnitMap.cpp
// when the items are put on the field; names are ours). A sold place shows a sold-out sign.

// 0x0070CC80
SvFgName SvCampground::GetDisplayItem(u32 index) const
{
    if (index >= 2) {
        return SvFgName::s_Empty;
    }
    if (isShopItemSold[index]) {
        return SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN);
    }
    return shopItems[index];
}

// 0x00711584
SvFgName SvGracieShop::GetDisplayItem(u32 index) const
{
    if (index >= 0x12) {
        return SvFgName::s_Empty;
    }
    if (isItemSold[index]) {
        if (items[index].Func303BD4()) {
            return SvFgName(SvFgName::NAME_GRACIE_SOLD_OUT_SIGN_WALL);
        }
        return SvFgName(SvFgName::NAME_GRACIE_SOLD_OUT_SIGN);
    }
    return items[index];
}

// 0x00711860
SvFgName SvKicksShop::GetDisplayItem(u32 index) const
{
    if (index >= 6) {
        return SvFgName::s_Empty;
    }
    if (isItemSold[index]) {
        return SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN);
    }
    return items[index];
}

// 0x0071240C
SvFgName SvShopZakka::GetDisplayItem(u32 index) const
{
    if (index >= 0x18) {
        return SvFgName::s_Empty;
    }
    if (unk_0x80[index]) {
        if (nooklingsItems[index].Func303BD4()) {
            return SvFgName(SvFgName::NAME_NOOKLINGS_SOLD_OUT_SIGN_WALL);
        }
        return SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN);
    }
    return nooklingsItems[index];
}

// 0x00713C00
SvFgName SvTownShopsUnk13428::GetDisplayItem(u32 index) const
{
    if (index >= 4) {
        return SvFgName::s_Empty;
    }
    if (isActive[index]) {
        return items[index];
    }
    return unk_0x10[index];
}

// 0x00713984 (name is ours)
bool SvTownShopsUnk13428::IsRemakeUnlocked() const
{
    if (netgame::IsMultiPlayer()) {
        return false;
    }
    const SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return false;
    }
    const SvPlayerFlags& flags = player->playerFlags;
    if (!flags.finishedFirstDay || !flags.unk_0xB_0 || !flags.cyrusIntroduced || flags.unk_0x17_7 < 7) {
        return false;
    }
    if (player->bellsFromReeseAmount.Get() < 100000) {
        return false;
    }
    if (player->unlockedItems.CountOfKind(item::KIND_TOPS, true) < 10) {
        return false;
    }
    return player->unlockedItems.CountOfKind(item::KIND_DUMMY_FTR, true) >= 50;
}

// 0x00713A64 (name is ours)
bool SvTownShopsUnk13428::IsSlotUsed(u32 slot) const
{
    if (slot >= 4 || isActive[slot] != 0) {
        return true;
    }
    return false;
}

// 0x00713A84 (name is ours)
bool SvTownShopsUnk13428::CanUnlockRemake() const
{
    if (netgame::IsMultiPlayer()) {
        return false;
    }
    const SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return false;
    }
    const SvPlayerFlags& flags = player->playerFlags;
    if (!flags.finishedFirstDay || !flags.unk_0xB_0 || flags.cyrusIntroduced || flags.unk_0x17_7 < 7) {
        return false;
    }
    if (player->bellsFromReeseAmount.Get() < 100000) {
        return false;
    }
    if (player->unlockedItems.CountOfKind(item::KIND_TOPS, true) < 10) {
        return false;
    }
    if (player->unlockedItems.CountOfKind(item::KIND_DUMMY_FTR, true) < 50) {
        return false;
    }
    if (stage::GetPrevious() == stage::NAME_SAVE) {
        return false;
    }
    const SvCampground* campground = &GetGardenPlus()->data.townData.shops.campground;
    if (campground == NULL) {
        return true;
    }
    return campground->campingCars[1] != NPC_ID_SP_FIRST + 3 && campground->campingCars[1] != NPC_ID_SP_FIRST + 2;
}

// 0x00713BA4 (name is ours)
SvFgName SvTownShopsUnk13428::GetUnk10Item(u32 index) const
{
    if (index >= 4) {
        return SvFgName::s_Empty;
    }
    return unk_0x10[index];
}

// 0x00713BC4
bool SvTownShopsUnk13428::Func713BC4(u32 slot) const
{
    if (slot < 4 && items[slot].IsEmpty() && !unk_0x10[slot].IsEmpty()) {
        return true;
    }
    return false;
}

// 0x00713EC0
SvFgName SvAbleSistersShop::GetDisplayItem(u32 index) const
{
    if (index >= 13) {
        return SvFgName::s_Empty;
    }
    if (isItemSold[index]) {
        return SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN);
    }
    return items[index];
}

// 0x007184B4
SvFgName SvReddShop::GetDisplayItem(u32 index) const
{
    if (index >= 4) {
        return SvFgName::s_Empty;
    }
    return items[index];
}

// 0x00718DC0
SvFgName SvReTailShop::GetDisplayItem(u32 index) const
{
    if (index >= 8) {
        return SvFgName::s_Empty;
    }
    if (items[index].GetKind() == item::KIND_SOLD_OUT_RECYCLE) {
        return SvFgName(SvFgName::NAME_RETAIL_SOLD_OUT_SIGN);
    }
    SvFgName item(items[index]);
    item.ClearOrientationIfFurniture();
    return item;
}

// 0x0071B4BC
SvFgName SvMuseumShop::GetDisplayItem(u32 index) const
{
    if (index >= 3) {
        return SvFgName::s_Empty;
    }
    if (isItemSold[index]) {
        return SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN);
    }
    return items[index];
}

// 0x0071CDEC
SvFgName SvLabelleShop::GetDisplayItem(u32 index) const
{
    if (index >= 7) {
        return SvFgName::s_Empty;
    }
    if (isItemSold[index]) {
        return SvFgName(SvFgName::NAME_GRACIE_SOLD_OUT_SIGN);
    }
    return items[index];
}

// 0x0071D364
SvFgName SvLeifShop::GetDisplayItem(u32 index) const
{
    if (index >= 11) {
        return SvFgName::s_Empty;
    }
    if (isItemSold[index]) {
        if (items[index].Func303BD4()) {
            return SvFgName(SvFgName::NAME_NOOKLINGS_SOLD_OUT_SIGN_WALL);
        }
        return SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN);
    }
    return items[index];
}

// 0x0071F664
SvFgName SvNooksHomesShop::GetDisplayItem(u32 index) const
{
    if (index >= 8) {
        return SvFgName::s_Empty;
    }
    if (isItemSold[index]) {
        return SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN);
    }
    return items[index];
}

// 0x00711414 (name is ours)
bool SvGracieShop::IsZakkaLevel3SpendingReached() const
{
    return GetGardenPlus()->data.townData.townFlags.unk_0x1_0 &&
           GetGardenPlus()->data.townData.shops.shopZakka.nooklingState == 3 &&
           !GetGardenPlus()->data.townData.shops.shopZakka.IsRenovationDay();
}

// 0x007184F0 (name is ours)
bool SvReTailShop::GetSlotPosition(nn::math::VEC3* position, u32 slot) const
{
    if (FdInfo::GetCurrentField() == NULL) {
        return false;
    }
    s32 x;
    s32 z;
    if (!Func3007BC(&x, &z, AcNpcSpShop::UNIT_KIND_RETAIL, slot)) {
        return false;
    }
    return Func53615C(position, x, z);
}

// 0x0071853C (name is ours)
s32 SvReTailShop::GetSellerVillager(u32 slot) const
{
    if (slot < 8) {
        const s8 seller = static_cast<s8>(sellers[slot]);
        if (seller >= 0 && seller >= 4) {
            return seller - 4;
        }
    }
    return -1;
}

// (the original also builds a local SvPlayerId that it clears with netgame::ClearPlayerId and never uses)
// 0x00718564 (name is ours)
const SvPlayerId* SvReTailShop::GetSellerId(u32 slot) const
{
    if (slot >= 8 || GetSellerKind(slot) != SELLER_PLAYER) {
        return &g_pSvCurrentPlayer->playerInfo.playerData;
    }
    const s8 seller = static_cast<s8>(sellers[slot]);
    const u8 player = (seller >= 0 && seller < 4) ? seller : -1;
    return &Func302030(&GetGardenPlus()->data.players, player)->playerInfo.playerData;
}

// 0x007185FC (name is ours)
SvReTailShop::SellerKind SvReTailShop::GetSellerKind(u32 slot) const
{
    if (slot < 8) {
        const s8 seller = static_cast<s8>(sellers[slot]);
        if (seller >= 0 && seller < 4) {
            return SELLER_PLAYER;
        }
        if (seller >= 0 && seller >= 4 && seller - 4 >= 0) {
            return SELLER_VILLAGER;
        }
    }
    return SELLER_NONE;
}

// 0x00718E40 (name is ours)
bool SvReTailShop::IsSoldOut(u32 slot) const
{
    if (slot >= 8) {
        return true;
    }
    return items[slot].GetKind() == item::KIND_SOLD_OUT_RECYCLE;
}
