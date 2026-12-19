// (this file has the Thumb copy of the inline SvPlayerOutfit::operator= 0x0010AC4D)
#include "decomp.h"
#define SV_PLAYER_OUTFIT_EMIT_COPY DECOMP_EMIT_COPY
#include "Sv/dSvTownShopsDay.h"

// The Thumb part of the daily functions of the shops of the town: the restocking of the shops (SvTownShops::UpdateStock),
// their updates after days (SvTownShops::UpdateDay) and the clear functions of the shop parts. All names are ours.

#include <cstddef>
#include <cstring>

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Item/item_Api.h"
#include "Other/dHelpers2F.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvMuseum.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvTownFlags.h"
#include "event/event_Api.h"
#include "field/field_Extern.h"
#include "ftr/ftr_Extern.h"
#include "hha/dHha.h"
#include "script/dScriptExtern.h"
#include "time/time_Api.h"

namespace {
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
    Func302F80(set, &item);
}

// (inline) the pictures and sculptures between first and last are removed from the set when one of the num fakes
// (items) shows the same piece (byte 0x13 of the item parameters)
DECOMP_ALWAYS_INLINE void RemoveFakedArt(SvFgNameSet* set, const SvFgName* items, s32 num, u32 first, u32 last)
{
    for (u32 id = first; id <= last; id++) {
        SvFgName art(static_cast<SvFgName::ID>(id));
        for (s32 i = 0; i < num; i++) {
            if (GetByte13OfFunc749394Item(&art) == GetByte13OfFunc749394Item(&items[i])) {
                RemoveFgName(set, &art);
            }
        }
    }
}
} // namespace

// 0x00106BAC (Thumb) (name is ours)
void Func106BAC(SvCampground* campground)
{
    std::memset(campground, 0, sizeof(*campground));
    for (s32 i = 0; i < 2; i++) {
        campground->shopItems[i] = SvFgName::s_Empty;
        campground->isShopItemSold[i] = 0;
    }
    campground->unk_0x14[0] = 0;
    campground->unk_0x14[1] = 0;
    campground->date = SvDate();
}

// 0x00108444 (Thumb) (name is ours)
void Func108444(u8* data)
{
    *data = 0;
    SetDreamSuiteUnlockStatus(data, 0);
}

// 0x00108A98 (Thumb) (name is ours)
void Func108A98(SvGracieShop* shop)
{
    std::memset(shop, 0, sizeof(*shop));
    shop->unlockStatus = 0;
    shop->unk_0x1 = 0;
    for (s32 i = 0; i < 18; i++) {
        shop->items[i] = SvFgName::s_Empty;
        shop->isItemSold[i] = 0;
    }
    for (s32 i = 0; i < 2; i++) {
        shop->mannequins[i].Clear();
    }
}

// 0x00108B54 (Thumb) (name is ours)
void Func108B54(SvKicksShop* shop)
{
    std::memset(shop, 0, sizeof(*shop));
    shop->SetUnlockStatus(0);
    shop->unk_0x8.Set(0);
}

// 0x00109DA4 (Thumb) (name is ours)
void Func109DA4(SvAbleSistersShop* shop)
{
    for (s32 i = 0; i < 5; i++) {
        shop->items[i] = SvFgName::s_Empty;
        shop->isItemSold[i] = 0;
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
        Func302978(&set, item::KIND_TOPS);
        Func302978(&set, item::KIND_ONE_PIECE_OUTFIT);
        Func302A90(&set, item::GROUP_CLOTHES);
        KeepByte15High(&set, season, true);
        Func30031C(&shop->items[0], 3, &set);
    }
    {
        SvFgNameSet set;
        Func302978(&set, item::KIND_BOTTOMS);
        Func302A90(&set, item::GROUP_CLOTHES);
        KeepByte15High(&set, season, true);
        Func30031C(&shop->items[3], 2, &set);
    }
}

// 0x00109E60 (Thumb) (name is ours)
void ResetAbleSistersDisplays(SvAbleSistersShop* shop)
{
    shop->displays.ResetToTemplate();
    for (s32 i = 0; i < 8; i++) {
        SvFgName item;
        if (shop->displays.GetDesign(i)->IsWearable()) {
            switch (shop->displays.GetDesign(i)->patternType) {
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
        Func304EA0(&item, 2, 0, i);
        shop->items[ABLE_SISTERS_CLOTHES_NUM + i] = item;
    }
}

namespace {
// (inline) from index on, the first villager (index < 10) that Func305AC0 gives
DECOMP_ALWAYS_INLINE bool FindNextVillager(s32* index)
{
    for (;;) {
        const bool isFound = Func305AC0(GetGardenData()->GetNpcData()->npcs, *index) != NULL;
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

// 0x0010A9B8 (Thumb) (name is ours)
void SetupNewTownReTail(SvReTailShop* shop)
{
    for (s32 i = 0; i < 8; i++) {
        shop->designs[i].ResetToTemplate(22);
    }
    s32 villager = 0;
    if (FindNextVillager(&villager)) {
        const SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_COMMON_BED));
        SetReTailVillagerItem(shop, 4, &item, villager, 120);
        villager++;
    }
    if (FindNextVillager(&villager)) {
        // (0x00890494 / 0x0089062C: local arrays)
        const u16 items[3] = {SvFgName::NAME_STORAGE_CASE, SvFgName::NAME_CLOTHES_CLOSET, SvFgName::NAME_OFFICE_LOCKER};
        const u32 prices[3] = {500, 800, 800};
        const u32 pick = GetRandom(3);
        const SvFgName item(static_cast<SvFgName::ID>(items[pick]));
        SetReTailVillagerItem(shop, 5, &item, villager, prices[pick]);
        villager++;
    }
    if (FindNextVillager(&villager)) {
        const SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_COMMON_CHAIR));
        SetReTailVillagerItem(shop, 6, &item, villager, 500);
        villager++;
    }
    if (FindNextVillager(&villager)) {
        // (0x0089049C: a local array)
        const u16 items[3] = {SvFgName::NAME_COCONUT_PALM, SvFgName::NAME_PACHIRA, SvFgName::NAME_ALOE};
        const SvFgName item(static_cast<SvFgName::ID>(items[GetRandom(3)]));
        SetReTailVillagerItem(shop, 7, &item, villager, 800);
    }
}

// 0x00109FF4 (Thumb) (name is ours)
void Func109FF4(SvAbleSistersShop* shop)
{
    std::memset(shop, 0, sizeof(*shop));
    shop->displays.Clear();
    shop->unk_0x34.Set(0);
}

// (reached from SvTownShops::SetupNewTown through the veneer 0x0010A2F4)
// 0x0010A2FC (Thumb) (name is ours)
void SvClubLol::SetupNewTownGyroids()
{
    // 0x0095D398 (guard 0x0095D394)
    static const SvFgName s_ClubLolBuzzoid(static_cast<SvFgName::ID>(SvFgName::NAME_BUZZOID));
    // 0x0095D39C (guard 0x0095D390)
    static const SvFgName s_ClubLolMegaPlinkoid(static_cast<SvFgName::ID>(SvFgName::NAME_MEGA_PLINKOID));
    // 0x0095D3A0 (guard 0x0095D38C)
    static const SvFgName s_ClubLolMiniDekkoid(static_cast<SvFgName::ID>(SvFgName::NAME_MINI_DEKKOID));
    // 0x0095D3A4 (guard 0x0095D388)
    static const SvFgName s_ClubLolTallStrumboid(static_cast<SvFgName::ID>(SvFgName::NAME_TALL_STRUMBOID));
    gyroids[0] = s_ClubLolBuzzoid;
    gyroids[1] = s_ClubLolMegaPlinkoid;
    gyroids[2] = s_ClubLolMiniDekkoid;
    gyroids[3] = s_ClubLolTallStrumboid;
}

// 0x0010A3FC (Thumb)
void SvClubLol::Clear()
{
    std::memset(this, 0, sizeof(*this));
    SetUnlockState(0);
    Func24E3A8();
    isPetitionHandedIn = 0;
    for (s32 i = 0; i < 4; i++) {
        gyroids[i] = SvFgName::s_Empty;
    }
}

// 0x0010A448 (Thumb) (name is ours)
void Func10A448(SvClubLol* clubLol, s32 days)
{
    if (days == 0) {
        return;
    }
    switch (clubLol->unlockState) {
    case 0:
        if (clubLol->isPetitionHandedIn) {
            clubLol->SetUnlockState(1);
        }
        break;
    case 1:
        // (unk_0x1 is read as a signed byte)
        if (days > 0 && static_cast<s8>(clubLol->unk_0x1) > 0) {
            const s8 left = static_cast<s8>(clubLol->unk_0x1 - days);
            clubLol->unk_0x1 = left;
            if (left <= 0) {
                clubLol->unk_0x1 = 0;
                if (event::IsEventDay(*time::GetCurrentDate(), true)) {
                    clubLol->unk_0x1 = 1;
                } else {
                    clubLol->SetUnlockState(2);
                }
            }
        }
        break;
    }
}

// 0x0010A4A4 (Thumb) (name is ours)
void Func10A4A4(u8* data)
{
    // (the unlock status and the 11 bytes behind it)
    std::memset(data, 0, 12);
    SetFortuneTellerUnlockStatus(data, 0);
}

// 0x0010A4B4 (Thumb) (name is ours)
void Func10A4B4(SvReddShop* shop)
{
    std::memset(shop, 0, sizeof(*shop));
    for (s32 i = 0; i < 4; i++) {
        shop->items[i] = SvFgName::s_Empty;
        ClearPersonalId(&shop->buyers[i]);
        shop->prices[i].Set(0);
        shop->isItemSold[i] = 0;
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
        SetupFgNameSet(&set, item::GROUP_FAKE_ART);
        Func30031C(&shop->items[0], fakeNum, &set);
    }
    {
        SvFgNameSet set;
        SetupFgNameSet(&set, item::GROUP_ART);
        RemoveFakedArt(&set, shop->items, fakeNum, SvFgName::NAME_DYNAMIC_PAINTING, SvFgName::NAME_GRACEFUL_PAINTING);
        RemoveFakedArt(&set, shop->items, fakeNum, SvFgName::NAME_BEAUTIFUL_STATUE, SvFgName::NAME_MOTHERLY_STATUE);
        Func30031C(&shop->items[fakeNum], realNum, &set);
    }

    for (u32 i = 0; i < 4; i++) {
        for (u32 j = i + 1; j < 4; j++) {
            if (static_cast<s32>(GetRandom(100)) < 50) {
                SwapItems(&shop->items[i], &shop->items[j]);
            }
        }
    }
    for (u32 i = 0; i < 4; i++) {
        if (Func3054B8(&shop->items[i]) == 1) {
            SwapItems(&shop->items[i], &shop->items[3]);
        }
    }
    for (u32 i = 0; i < 4; i++) {
        if (Func3054B8(&shop->items[i]) == 2) {
            if (static_cast<s32>(GetRandom(100)) < 50) {
                SwapItems(&shop->items[i], &shop->items[0]);
            } else {
                SwapItems(&shop->items[i], &shop->items[2]);
            }
        }
    }
    ftr::SetFtrOrientation(&shop->items[0], 1);
    ftr::SetFtrOrientation(&shop->items[1], 0);
    ftr::SetFtrOrientation(&shop->items[2], 1);
    ftr::SetFtrOrientation(&shop->items[3], 3);

    for (u32 i = 0; i < 4; i++) {
        const hha::FengShuiCounts* sum = hha::GetFengShuiSum();
        const s32 discount = static_cast<s32>((GetRandom(5) + 8) * sum->counts[0]) / 10;
        s32 price = ((GetItemPrice(&shop->items[i]) - discount - 1) / 10) * 10 + 10;
        if (price < 1500) {
            price = 1500;
        }
        shop->prices[i].Set(price);
    }
}

// 0x0010A7FC (Thumb) (name is ours)
void Func10A7FC(SvReddShop* shop)
{
    std::memset(shop, 0, sizeof(*shop));
    for (s32 i = 0; i < 4; i++) {
        shop->items[i] = SvFgName::s_Empty;
        ClearPersonalId(&shop->buyers[i]);
        shop->prices[i].Set(0);
        shop->isItemSold[i] = 0;
    }
}

// 0x0010A83C (Thumb) (name is ours)
void Func10A83C(SvReddShop* shop, s32 days)
{
    (void)shop;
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

// 0x0010AB28 (Thumb) (name is ours)
void Func10AB28(SvReTailShop* shop)
{
    std::memset(shop, 0, sizeof(*shop));
    for (s32 i = 0; i < 8; i++) {
        SetItem(&shop->items[i], SvFgName::NAME_RETAIL_SOLD_OUT_SIGN);
        shop->sellers[i] = 0xFF;
        shop->prices[i].Set(0);
        shop->designs[i].Clear();
    }
    for (s32 i = 0; i < 5; i++) {
        shop->premiumItems[i] = SvFgName::s_Empty;
    }
    for (s32 i = 0; i < 4; i++) {
        shop->payouts[i].Set(0);
    }
}

// 0x0010ABC4 (Thumb) (name is ours)
void Func10ABC4(SvReTailShop* shop, s32 days)
{
    if (days == 0) {
        return;
    }
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(i));
        if (player == NULL || !player->playerInfo.IsValid()) {
            continue;
        }
        const u32 bells = shop->payouts[i].Get();
        if (bells != 0) {
            player->AddSavings(bells);
            player->playerFlags.unk_0x15_7 = 1;
            GetCensus()->UpdateAbdBalanceForSlot(i, player->bankAmount.Get());
        }
        shop->payouts[i].Set(0);
    }
}

// 0x0010ACB4 (Thumb) (name is ours)
void Func10ACB4(SvMuseumShop* shop)
{
    for (s32 i = 0; i < 3; i++) {
        shop->items[i] = SvFgName::s_Empty;
        shop->isItemSold[i] = 0;
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_MUSEUM_SHOP, false);
        Func30031C(&shop->items[0], 1, &set);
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
    Func30031C(&shop->items[1], 2, &set);
}

// 0x0010AF0C (Thumb)
void SetMuseumShopUnlockState(SvMuseumShop* shop, u8 value)
{
    if (value == 0) {
        shop->days = 0;
    } else if (value == 1) {
        GetGardenData()->townData.museum.ClearExhibits();
        GetGardenData()->townData.townFlags.SetUnk_0x4_2(1);
        GetGardenData()->townData.history.AddKindToday(SvTownHistory::KIND_MUSEUM_2F);
        shop->days = 7;
    }
    shop->unlockState = value;
}

// 0x0010AF5C (Thumb) (name is ours)
void Func10AF5C(SvMuseumShop* shop)
{
    std::memset(shop, 0, sizeof(*shop));
    shop->days = 0;
    shop->unlockState = 0;
}

// 0x0010AF6E (Thumb) (name is ours)
void Func10AF6E(SvMuseumShop* shop, s32 days)
{
    if (shop->unlockState == 1 && days > 0 && shop->days != 0) {
        if (shop->days > days) {
            shop->days -= days;
        } else {
            shop->days = 0;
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
void Func10B20C(SvLeifShop* shop)
{
    for (s32 i = 0; i < 11; i++) {
        shop->items[i] = SvFgName::s_Empty;
        shop->isItemSold[i] = 0;
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_UNKNOWN_28, false);
        Func30031C(&shop->items[0], GetLeifItemNum890468(shop), &set);
    }
    {
        SvFgNameSet set;
        SetupFgNameSet(&set, item::GROUP_AXE_AND_WATERING_CAN);
        Func30031C(&shop->items[1], GetLeifItemNum89046D(shop), &set);
    }
    {
        SvFgNameSet set;
        Func302978(&set, item::KIND_SEEDLING);
        Func30031C(&shop->items[3], GetLeifItemNum890472(shop), &set);
    }
    for (u32 i = 0; i < GetLeifItemNum890477(shop); i++) {
        if (GetRandom(2) != 0) {
            SetItem(&shop->items[5 + i], SvFgName::NAME_BAMBOO_SHOOT);
        } else {
            SetItem(&shop->items[5 + i], SvFgName::NAME_PERSIMMON);
        }
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_SEEDLING_BUSH, item::GROUP_BUSH_SHOOTS, false);
        Func30031C(&shop->items[6], GetLeifItemNum89047C(shop), &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_SEED, item::GROUP_FLOWER_BAGS, false);
        Func30031C(&shop->items[8], GetLeifItemNum890481(shop), &set);
    }
    if (GetLeifItemNum890486(shop) != 0) {
        SetItem(&shop->items[10], SvFgName::NAME_FERTILIZER);
    }
}

// 0x0010B38C (Thumb) (name is ours)
void Func10B38C(SvLeifShop* shop)
{
    std::memset(shop, 0, sizeof(*shop));
    shop->unk_0x8.Set(0);
    Func30607C(shop, 0);
}

// 0x0010B3AC (Thumb) (name is ours)
void Func10B3AC(SvLeifShop* shop, s32 days)
{
    if (days == 0) {
        return;
    }
    switch (shop->unlockStatus) {
    case 0:
        if (days > 0 && shop->unk_0x0 > 0) {
            shop->unk_0x0 -= days;
            if (shop->unk_0x0 <= 0) {
                shop->unk_0x0 = 0;
            }
        }
        if (shop->unk_0x0 <= 0 && shop->unk_0x4 <= 0 &&
            !GetGardenData()->townData.shops.shopZakka.IsRenovationDay()) {
            Func30607C(shop, 1);
        }
        break;
    case 1:
        if (days > 0 && shop->unk_0x0 > 0) {
            // (one day, not days)
            shop->unk_0x0 -= 1;
            if (shop->unk_0x0 <= 0) {
                Func30607C(shop, 2);
            }
        }
        break;
    case 2:
        if (days > 0) {
            shop->unk_0x0 += days;
            if (shop->unk_0x0 > 10) {
                shop->unk_0x0 = 10;
            }
        }
        break;
    }
}

// 0x0010B438 (Thumb) (name is ours)
void Func10B438(SvShampoodleShop* shop)
{
    std::memset(shop, 0, sizeof(*shop));
    shop->unlockStatus = 0;
}

// 0x0010B444 (Thumb) (name is ours)
void Func10B444(SvShampoodleShop* shampoodle, s32 days)
{
    if (days == 0) {
        return;
    }
    switch (shampoodle->unlockStatus) {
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
        if (total >= 10000 && Func71178C(kicks)) {
            shampoodle->days = 3;
            shampoodle->unlockStatus = 1;
        }
        break;
    }
    case 1:
        if (days > 0 && shampoodle->days > 0) {
            shampoodle->days -= days;
            if (shampoodle->days <= 0) {
                shampoodle->days = 0;
                GetGardenData()->townData.history.AddKindToday(SvTownHistory::KIND_SHAMPOODLE);
                GetGardenData()->townData.townFlags.SetUnk_0x3_1(1);
                shampoodle->unlockStatus = 2;
            }
        }
        break;
    }
}

// 0x0010B540 (Thumb) (name is ours)
void Func10B540(SvNooksHomesShop* shop)
{
    for (s32 i = 0; i < 8; i++) {
        shop->items[i] = SvFgName::s_Empty;
        shop->isItemSold[i] = 0;
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_MAT, item::GROUP_NOOKS_HOMES_MATS, false);
        Func30031C(&shop->items[0], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_POST, item::GROUP_NOOKS_HOMES_POSTS, false);
        Func30031C(&shop->items[4], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_RECTANGLE_DOOR, item::GROUP_NOOKS_HOMES_RECTANGLE_DOORS, false);
        Func30031C(&shop->items[5], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_CIRCLE_DOOR, item::GROUP_NOOKS_HOMES_CIRCLE_DOORS, false);
        Func30031C(&shop->items[6], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_WALL, item::GROUP_NOOKS_HOMES_WALLS, false);
        Func30031C(&shop->items[2], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_FENCE, item::GROUP_NOOKS_HOMES_FENCES, false);
        Func30031C(&shop->items[3], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_ROOF, item::GROUP_NOOKS_HOMES_ROOFS, false);
        Func30031C(&shop->items[1], 1, &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_HOUSE_MODEL, item::GROUP_NOOKS_HOMES_MODELS, false);
        Func30031C(&shop->items[7], 1, &set);
    }
    // the parts that the players ordered stay in the shop
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = GetGardenData()->players.Get(i);
        if (player != NULL && player->playerInfo.IsValid() && !player->unk_0x8F0A.IsEmpty()) {
            Func2FC8A4(shop, &player->unk_0x8F0A);
        }
    }
}

// 0x0010B6CC (Thumb) (name is ours)
void Func10B6CC(SvNooksHomesShop* shop)
{
    std::memset(shop, 0, sizeof(*shop));
}

// 0x0010B6D8 (Thumb) (name is ours)
void Func10B6D8(SvNooksHomesShop* shop, s32 days)
{
    if (days != 0) {
        for (u32 i = 0; i < 4; i++) {
            SvPlayer* player = GetGardenData()->players.Get(i);
            if (player != NULL && player->playerInfo.IsValid()) {
                player->unk_0x8F0A = SvFgName::s_Empty;
            }
        }
    }
    SendHappyHomeAcademyLetters(shop, days);
}

// 0x0010B72C (Thumb)
void SendHappyHomeAcademyLetters(SvNooksHomesShop* shop, s32 days)
{
    (void)shop;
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
