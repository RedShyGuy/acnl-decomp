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
#include <string.h>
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
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsGrowUp.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Other/dHelpers2F.h"
#include "Other/dHelpers30.h"
#include "Other/dRandomPlacer.h"
#include "Player/dPlayerApi.h"
#include "Sv/dSvBbsNotice.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvMuseum.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvPlayerInventory.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvTownFlags.h"
#include "script/dScriptExtern.h"
#include <stddef.h>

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
    {
        SvDate* date = &unk_0x17A4C;
        date->year = 0;
        date->month = 0;
        date->day = 0;
    }
    unk_0x17A50 = 0;
    for (u32 i = 0; i < 16; i++) {
        unk_0x17A54[i] = 0;
    }
}

// 0x001CDEF0 (name is ours)
void SvUpdateShopsUnk17A50()
{
    if (PlayerGetOwnSvPlayer() != NULL && PlayerGetOwnSvPlayer()->playerFlags.finishedFirstDay) {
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
inline bool IsReTailKindMatched(u32 kind)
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
inline u32 TurnipPrice(u32 base, f32 rate)
{
    return static_cast<u32>(TURNIP_ROUND_UP + static_cast<f32>(base) * rate);
}

// (inline) a falling price: the rate goes down by 0.03 + random 0..0.02 (decreasing / before the spikes)
inline void SetFallingPrice(SvTurnipPrices* turnips, u32 index, u32 base, f32* rate)
{
    turnips->prices[index].Set(TurnipPrice(base, *rate));
    *rate -= 0.03f;
    *rate -= GetRandomF(0.02f);
}

// (inline) a high price of the random pattern: base * (0.9 .. 1.4)
inline void SetRandomHighPrice(SvTurnipPrices* turnips, u32 index)
{
    const f32 base = static_cast<f32>(turnips->basePrice.Get());
    const f32 rate = GetRandomF(0.5f) + 0.9f;
    turnips->prices[index].Set(static_cast<u32>(TURNIP_ROUND_UP + base * rate));
}

// (inline) a low price of the random pattern: the rate goes down by 0.04 + random 0..0.06
inline void SetRandomLowPrice(SvTurnipPrices* turnips, u32 index, u32 base, f32* rate)
{
    turnips->prices[index].Set(TurnipPrice(base, *rate));
    *rate -= 0.04f;
    *rate -= GetRandomF(0.06f);
}

// (inline) the player (0..3) who put the item index up for sale, -1 for none or a villager
inline s32 GetSellerPlayer(const SvReTailShop* shop, u32 index)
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
inline void SetItem(SvFgName* place, u32 name)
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
inline bool HasOwnPlayerFinishedFirstDay()
{
    const SvPlayer* player = PlayerGetOwnSvPlayer();
    return player == NULL || player->playerFlags.finishedFirstDay;
}
} // namespace

inline u32 GetReTailPremiumItemNum();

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
__declspec(noinline) void Func20D628(SvFgName* items)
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
__declspec(noinline) void SvTownShopsUnk13428::Func20D8E4()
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
            *place = SvFgName(s_ReTailFurnitureKinds[GetRandom(3)], 0);
            break;
        case RETAIL_CATEGORY_CLOTHES:
            *place = SvFgName(s_ReTailClothesKinds[GetRandom(7)], 0);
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
            *place = SvFgName(s_ReTailOtherKinds[GetRandom(4)], 0);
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
    for (s32 i = 0; i < 8; i++) {
        if (GetSellerVillager(i) != villager) {
            continue;
        }
        items[i] = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_RETAIL_SOLD_OUT_SIGN));
        reinterpret_cast<s8*>(sellers)[i] = -1;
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
__declspec(noinline) void SvLabelleShop::Func2A809C()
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
__declspec(noinline) void SvTurnipPrices::Func314144()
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
inline u32 GetReTailPremiumItemNum()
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
    if (zakka == NULL) {
        return false;
    }
    if (time::IsDateChanged()) {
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
    if (!flags.finishedFirstDay || !flags.unk_0xB_0 || !flags.cyrusIntroduced || flags.GetUnk_0x17_7() < 7) {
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
    if (!flags.finishedFirstDay || !flags.unk_0xB_0 || flags.cyrusIntroduced || flags.GetUnk_0x17_7() < 7) {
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
    const s32 none = -1;
    return none;
}

// (the original also builds a local SvPlayerId that it clears with netgame::ClearPlayerId and never uses)
// 0x00718564 (name is ours)
const SvPlayerId* SvReTailShop::GetSellerId(u32 slot) const
{
    if (slot >= 8 || GetSellerKind(slot) != SELLER_PLAYER) {
        return &PlayerGetOwnSvPlayer()->playerInfo.playerData;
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

// The shops of the town (SvTownShops and its shops; names are ours). The Thumb part: the restocking
// (SvTownShops::UpdateStock) and the updates after days.
#pragma thumb

namespace {
// (inline) the two items are swapped when the first one has the smaller furniture shape
inline void SortByShape(SvFgName* a, SvFgName* b)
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
inline SvTownShops* GetTownShops()
{
    return &GetGardenData()->townData.shops;
}

// (inline) a place gets an item
inline void SetItem(SvFgName* place, SvFgName::Name name)
{
    *place = SvFgName(static_cast<SvFgName::ID>(name));
}

// (inline) two places are swapped
inline void SwapItems(SvFgName* a, SvFgName* b)
{
    const SvFgName item(*a);
    *a = *b;
    *b = item;
}

// (inline) an item is added to a set
inline void AddItem(SvFgNameSet* set, SvFgName::Name name)
{
    const SvFgName item(static_cast<SvFgName::ID>(name));
    set->Func302F80(&item);
}

// (inline) the pictures and sculptures between first and last are removed from the set when one of the num fakes
// (items) shows the same piece (byte 0x13 of the item parameters)
inline void RemoveFakedArt(SvFgNameSet* set, const SvFgName* items, s32 num, u32 first, u32 last)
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
inline bool FindNextVillager(s32* index)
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
__declspec(noinline) void Func108444(u8* data)
{
    *data = 0;
    SetDreamSuiteUnlockStatus(data, 0);
}

// 0x00108450 (name is ours)
void UpdateGracieStock(SvGracieShop* gracie, u32 isForced)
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
__declspec(noinline) void SvGracieShop::Func108A98()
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
void SvKicksShop::UpdateKicksStock()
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
__declspec(noinline) void SvKicksShop::Func108B54()
{
    std::memset(this, 0, sizeof(*this));
    SetUnlockStatus(0);
    unk_0x8.Set(0);
}

// 0x00108B84 (name is ours)
void UpdateKicksUnlock(SvKicksShop* kicks, s32 days)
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
void SvAbleSistersShop::Func109DA4()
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
__declspec(noinline) void SvAbleSistersShop::Func109FF4()
{
    std::memset(this, 0, sizeof(*this));
    displays.Clear();
    unk_0x34.Set(0);
}

// 0x0010A4A4 (Thumb) (name is ours)
__declspec(noinline) void Func10A4A4(u8* data)
{
    // (the unlock status and the 11 bytes behind it)
    std::memset(data, 0, 12);
    SetFortuneTellerUnlockStatus(data, 0);
}

// 0x0010A4B4 (Thumb) (name is ours)
void SvReddShop::Func10A4B4()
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
__declspec(noinline) void SvReddShop::Func10A7FC()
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
void SvReddShop::Func10A83C(s32 days)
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
__declspec(noinline) void SvReTailShop::Func10AB28()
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
void SvReTailShop::Func10ABC4(s32 days)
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
void SvMuseumShop::Func10ACB4()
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
__declspec(noinline) void SvMuseumShop::Func10AF5C()
{
    std::memset(this, 0, sizeof(*this));
    days = 0;
    unlockState = 0;
}

// 0x0010AF6E (Thumb) (name is ours)
void SvMuseumShop::Func10AF6E(s32 days)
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
__declspec(noinline) void Func10B1E0(SvNewYearHats* hats)
{
    std::memset(hats, 0, sizeof(*hats));
    hats->unk_0x0 = SvFgName::s_Empty;
    for (s32 i = 0; i < 2; i++) {
        hats->hats[i] = SvFgName::s_Empty;
    }
}

// 0x0010B20C (Thumb) (name is ours)
void SvLeifShop::Func10B20C()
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
__declspec(noinline) void SvLeifShop::Func10B38C()
{
    std::memset(this, 0, sizeof(*this));
    unk_0x8.Set(0);
    Func30607C(0);
}

// 0x0010B3AC (Thumb) (name is ours)
void SvLeifShop::Func10B3AC(s32 days)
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
__declspec(noinline) void SvShampoodleShop::Func10B438()
{
    std::memset(this, 0, sizeof(*this));
    unlockStatus = 0;
}

// 0x0010B444 (Thumb) (name is ours)
void SvShampoodleShop::Func10B444(s32 days)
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
void SvNooksHomesShop::Func10B540()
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
__declspec(noinline) void SvNooksHomesShop::Func10B6CC()
{
    std::memset(this, 0, sizeof(*this));
}

// 0x0010B6D8 (Thumb) (name is ours)
void SvNooksHomesShop::Func10B6D8(s32 days)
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
void SvGracieShop::FillGracieShopItems(s32 start, s32 num, u8 kind, u32 group)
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
void SvKicksShop::SetUnlockStatus(u8 status)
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
void SvLeifShop::Func30607C(u32 level)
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

#pragma arm
