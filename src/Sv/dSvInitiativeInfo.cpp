#include "Sv/dSvInitiative.h"
#include "Sv/dSvShared.h"

#include "Bs/dBsFishFieldMgr.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Item/item_FishId.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Extern.h"
#include "weather/weather_Api.h"

// The info table of the initiatives and the tests whether an initiative may be offered on a day (names of the tests are
// ours, after the initiatives; the code of the tests lies spread over the program). townSlot is the place of the player
// in its town (SvPlayer::townSlot). The tests return a number, not a bool: the flags are returned as the bits read.

namespace {
// (inline) the player of a town slot of the town
inline SvPlayer* GetTownPlayer(u32 townSlot)
{
    SvGardenData* data = &GetGardenPlus()->data;
    return Func302030(&data->players, townSlot);
}

// (inline) the player of the town slot has met Kapp'n (unlockedKappn)
inline u32 HasUnlockedKappn(u32 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->playerFlags.unlockedKappn;
}

// (inline) the house of the player of the town slot has reached the level 2 (SvPlayerHouse::GetLevel)
inline u32 HasBiggerHouse(u32 townSlot)
{
    return GetGardenPlus()->data.GetPlayerHouse(townSlot)->GetLevel() >= 2;
}

// (inline) not Weeding Day and Leif's shop is open (SvLeifShop::unlockStatus >= 2)
inline bool IsLeifShopTest(const nn::fnd::DateTimeParameters* date)
{
    if (IsEventOnDate(event::EVENT_ID_WEEDING_DAY, *date, true)) {
        return false;
    }
    SvTownShops* shops = &GetGardenPlus()->data.townData.shops;
    const SvLeifShop* leif = &shops->leif;
    return leif->unlockStatus >= 2;
}
} // namespace

// 0x00171178
u32 IsFashionForwardAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    return HasBiggerHouse(townSlot);
}

// 0x00179584
u32 IsCouponKickoffAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x0017C120
// (at least 50 in the town and not offered to a player of an earlier town slot)
u32 IsGardenGroomingAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    SvGardenData* data = &GetGardenPlus()->data;
    if (data->townData.dayInfo.unk_0xE < 50) {
        return false;
    }
    SvPlayerData* players = &GetGardenPlus()->data.players;
    for (u32 i = 1; i < townSlot; i++) {
        SvPlayer* player = Func302030(players, static_cast<u8>(i));
        if (player != NULL && player->playerInfo.IsValid() && player->initiative.IsOffered(SvInitiative::GardenGrooming)) {
            return false;
        }
    }
    return true;
}

// 0x0017948C
u32 IsClearWaterAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x001663E0
// (the next public works project needs at least 10000 bells)
u32 IsPublicWorksAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return static_cast<u32>(NextPwpAccessor::Get()->GetRemainingBells()) >= 10000;
}

// 0x0016F0AC
u32 IsRainmakerAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x001750BC
u32 IsTPCRefreshAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x001710AC
u32 IsLookFabulousAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    const SvShampoodleShop* shop = &GetGardenPlus()->data.townData.shops.shampoodle;
    return shop->unlockStatus >= 2;
}

// 0x0016F008
u32 IsIslandTimeAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x00179FA4
u32 IsFossilRecordAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x00170FB4
u32 IsRetailTherapyAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    const SvShopZakka* shop = &GetGardenPlus()->data.townData.shops.shopZakka;
    return shop->nooklingState >= 4;
}

// 0x001710E0
u32 IsProDesignAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x00168F34
u32 IsGameOnAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->playerFlags.unk_0x32_0;
}

// 0x0016CC2C
u32 IsReelEmAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x00169E50
// (March to November, else after meeting Kapp'n)
u32 IsBugBossAvailable(const nn::fnd::DateTimeParameters* date, u32 townSlot)
{
    if (static_cast<u32>(date->month - 3) <= 8) {
        return true;
    }
    return HasUnlockedKappn(townSlot);
}

// 0x00169DE8
u32 IsDiveDeepAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x00168F68
u32 IsRideTheRailsAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->playerFlags.unk_0xC_6;
}

// 0x00169E98
u32 IsHostTheMostAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->playerFlags.unk_0xC_7;
}

// 0x00168F10
// (October 1 to 25)
u32 IsStockpileSweetsAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return static_cast<u8>(date->month) == 10 && date->day <= 25;
}

// 0x00169ECC
// (on a Monday: one of the seven days of the week has the value 5 of Func75EAF4)
u32 IsInteriorDesignAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    nn::fnd::DateTimeParameters day = *date;
    if (static_cast<u8>(day.dayOfWeek) == nn::fnd::DAY_OF_WEEK_MONDAY) {
        for (s32 i = 0; i < 7; i++) {
            if (event::Func75EAF4(&GetGardenPlus()->data.townData.unk_0x1AE50, day) == 5) {
                return true;
            }
            event::AddDays(&day, 1);
        }
    }
    return false;
}

// 0x00166404
u32 IsEquityBuildingAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->GetDebt() != 0;
}

// 0x00165EDC
u32 IsArtAppreciationAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    SvGardenData* data = &GetGardenPlus()->data;
    return data->townData.museum.GetArtPercent() < 80;
}

// 0x0017654C
u32 IsTreeHuggerAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return IsLeifShopTest(date);
}

// 0x0016EF50
// (July to August 25)
u32 IsCicadaResearchAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    if (date->month == 7) {
        return true;
    }
    if (date->month == 8 && date->day <= 25) {
        return true;
    }
    return false;
}

// 0x00169F48
// (September 16 to 22)
u32 IsSalmonAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return static_cast<u8>(date->month) == 9 && static_cast<u32>(date->day - 16) <= 6;
}

// 0x00171144
// (June to August 9)
u32 IsGiantSnakeheadAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    const s32 month = date->month;
    if (static_cast<u32>(month - 6) < 2) {
        return true;
    }
    if (month == 8 && date->day <= 9) {
        return true;
    }
    return false;
}

// 0x00169E1C
// (May to September 24)
u32 IsNibbleFishAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    const s32 month = date->month;
    if (static_cast<u32>(month - 5) < 4) {
        return true;
    }
    if (month == 9 && date->day <= 24) {
        return true;
    }
    return false;
}

// 0x00179FAC
u32 IsOutsideOptionsAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->playerFlags.unk_0xC_6;
}

// 0x0017C100
u32 IsShipItAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    const SvShopZakka* shop = &GetGardenPlus()->data.townData.shops.shopZakka;
    return shop->nooklingState != 0;
}

// 0x001764D4
// (not in August, October and December)
u32 IsFortuneSeekerAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    const s32 month = date->month;
    if (month == 8 || month == 10 || month == 12) {
        return false;
    }
    return true;
}

// 0x0016EE20
u32 IsStrikeItRichAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x001710D0
u32 IsLuckyItemAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x001728F4
u32 IsInvestInYourselfAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x00175050
u32 IsBandedDragonflyAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_BANDED_DRAGONFLY, BsInsectFieldMgr::APPEAR_MODE_DRY, date);
}

// 0x0016EF0C
u32 IsPetaltailDragonflyAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_PETALTAIL_DRAGONFLY, BsInsectFieldMgr::APPEAR_MODE_DRY, date);
}

// 0x00179574
u32 IsTarantulaAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_TARANTULA, BsInsectFieldMgr::APPEAR_MODE_DRY, date);
}

// 0x002ACE14
u32 IsTigerBeetleAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsInsectFieldMgr::CanTigerBeetleAppear(date);
}

// 0x002ACE28
u32 IsOrchidMantisAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsInsectFieldMgr::CanOrchidMantisAppear(date);
}

// 0x0017107C
u32 IsScorpionAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_SCORPION, BsInsectFieldMgr::APPEAR_MODE_DRY, date);
}

// 0x0017102C
u32 IsWalkingLeafAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_WALKING_LEAF, BsInsectFieldMgr::APPEAR_MODE_ANY, date);
}

// 0x00179494
u32 IsBirdwingButterflyAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_BIRDWING_BUTTERFLY, BsInsectFieldMgr::APPEAR_MODE_DRY, date);
}

// 0x00172890
u32 IsDivingBeetleAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_DIVING_BEETLE, BsInsectFieldMgr::APPEAR_MODE_ANY, date);
}

// 0x0016CC34
u32 IsStringfishAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_STRINGFISH, true, true, false, date);
}

// 0x00179520
u32 IsKoiAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_KOI, true, true, false, date);
}

// 0x0017108C
u32 IsSoftShelledTurtleAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_SOFT_SHELLED_TURTLE, true, true, false, date);
}

// 0x00179500
u32 IsKingSalmonAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_KING_SALMON, true, true, false, date);
}

// 0x001728A0
u32 IsMittenCrabAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_MITTEN_CRAB, true, true, false, date);
}

// 0x0016CC54
u32 IsPikeAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_PIKE, true, true, false, date);
}

// 0x0016EE98
u32 IsDoradoAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_DORADO, true, true, false, date);
}

// 0x0016EE28
u32 IsSaddledBichirAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_SADDLED_BICHIR, true, true, false, date);
}

// 0x0017652C
u32 IsCoelacanthAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_COELACANTH, true, false, true, date);
}

// 0x0017103C
u32 IsTunaAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_TUNA, true, false, false, date);
}

// 0x00175030
u32 IsNapoleonfishAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_NAPOLEONFISH, true, false, false, date);
}

// 0x0017100C
u32 IsBlueMarlinAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_BLUE_MARLIN, true, false, false, date);
}

// 0x0017105C
u32 IsOceanSunfishAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_OCEAN_SUNFISH, true, false, false, date);
}

// 0x0016EEB8
u32 IsOarfishAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_OARFISH, true, false, false, date);
}

// 0x0016EF1C
u32 IsMorayEelAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_MORAY_EEL, true, false, false, date);
}

// 0x00175060
u32 IsSpiderCrabAvailable(const nn::fnd::DateTimeParameters* date, u32 townSlot)
{
    if (!HasUnlockedKappn(townSlot)) {
        return false;
    }
    return BsFishFieldMgr::CanAppear(item::FISH_ID_SPIDER_CRAB, false, false, false, date);
}

// 0x001794A4
u32 IsHorseshoeCrabAvailable(const nn::fnd::DateTimeParameters* date, u32 townSlot)
{
    if (!HasUnlockedKappn(townSlot)) {
        return false;
    }
    return BsFishFieldMgr::CanAppear(item::FISH_ID_HORSESHOE_CRAB, false, false, false, date);
}

// 0x00179540
u32 IsHQHornedBeetleAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x0017C1C4
u32 IsHQStagBeetleAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x0016EED8
u32 IsSharkAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x00170FD8
u32 IsGiantIsopodAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x00172840
// (the value 2 of Func75EAF4 on the day and unk_0x0_5 of the town flags below 4)
u32 IsInGoodGracieAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    if (event::Func75EAF4(&GetGardenPlus()->data.townData.unk_0x1AE50, *date) != 2) {
        return false;
    }
    SvGardenData* data = &GetGardenPlus()->data;
    return data->townData.townFlags.unk_0x0_5 < 4;
}

// 0x00174FD8
u32 IsCurbAppealAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    return HasBiggerHouse(townSlot);
}

// 0x001764F8
u32 IsSouvenirSalesAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x00175160
u32 IsPayItForwardAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x0017113C
u32 IsShellingOutAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x0016EF80
// (the café is built and the low four bits of SvPlayerSpecialMail::unk_0x56 are at least 7)
u32 IsBaristaBoosterAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL || !IsStructurePlaced(STRUCTURE_CAFE)) {
        return false;
    }
    return (player->specialMail.unk_0x56 & 0xF) >= 7;
}

// 0x00170F8C
u32 IsKeeeHaMoataAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    const SvTownShops* shops = &GetGardenPlus()->data.townData.shops;
    return shops->fortuneTellerUnlockStatus != 0;
}

// 0x00175008
u32 IsDreamSharingAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    const SvTownShops* shops = &GetGardenPlus()->data.townData.shops;
    return shops->dreamSuiteUnlockStatus != 0;
}

// 0x001710E8
u32 IsPaybackTimeAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->GetDebt() >= 50000;
}

// 0x0016CC18
// (on a Sunday)
u32 IsTurnipProfitAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return static_cast<u8>(date->dayOfWeek) == nn::fnd::DAY_OF_WEEK_SUNDAY;
}

// 0x0016CC74
u32 IsCashForClutterAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x00171124
u32 IsLocalFruitAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return Func114BE8() >= 5;
}

// 0x001764A8
u32 IsBugBoostAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    SvGardenData* data = &GetGardenPlus()->data;
    return data->townData.museum.GetInsectPercent() < 80;
}

// 0x001727B4
u32 IsFishItForwardAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    SvGardenData* data = &GetGardenPlus()->data;
    return data->townData.museum.GetFishPercent() < 80;
}

// 0x0017647C
u32 IsFossilBossAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    SvGardenData* data = &GetGardenPlus()->data;
    return data->townData.museum.GetFossilPercent() < 80;
}

// 0x0016EE48
u32 IsJokesOnYouAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    if (!player->playerFlags.unk_0x15_1) {
        return false;
    }
    return !player->emotes.HasAllReactions();
}

// 0x0016EFD4
u32 IsTropicalShopAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x00172824
// (a Sunday in August)
u32 IsPyrotechnicProAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return static_cast<u8>(date->month) == 8 && static_cast<u8>(date->dayOfWeek) == nn::fnd::DAY_OF_WEEK_SUNDAY;
}

// 0x00174FD0
u32 IsGoodFitAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x0016F06C
// (Club LOL is open, on a Saturday)
u32 IsLocalMusicAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    const SvTownShops* shops = &GetGardenPlus()->data.townData.shops;
    return shops->clubLol.unlockState >= 2 && static_cast<u8>(date->dayOfWeek) == nn::fnd::DAY_OF_WEEK_SATURDAY;
}

// 0x0016CC7C
u32 IsSmallTalkAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return static_cast<s32>(player->initiative.CountCompletedTutorials()) >= 2;
}

// 0x001728C0
u32 IsIslandImportAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x001710D8
u32 IsRockOnAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return true;
}

// 0x001750C4
// (the Reset Center is built, the player has met Resetti (unk_0x6_0), Func751014 holds, it rained yesterday, no meteor shower and
// a fine day)
u32 IsResettiOutreachAvailable(const nn::fnd::DateTimeParameters* date, u32 townSlot)
{
    if (!Func751014(date, 1)) {
        return false;
    }
    if (!IsStructurePlaced(STRUCTURE_RESET_CENTER)) {
        return false;
    }
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    if (!player->playerFlags.unk_0x6_0) {
        return false;
    }
    SvGardenData* data = &GetGardenPlus()->data;
    if (!data->townData.dayInfo.HasFlag(SvTownDayInfo::FLAG_RAINED_YESTERDAY)) {
        return false;
    }
    if (weather::IsMeteorShowerDay()) {
        return false;
    }
    return weather::GetTodayForecast() == weather::FORECAST_FINE;
}

// 0x0016EF3C
// (in November)
u32 IsMushroomAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return static_cast<u8>(date->month) == 11;
}

// 0x00175168
u32 IsSnagASnowflakeAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_SNOWFLAKE, BsInsectFieldMgr::APPEAR_MODE_SNOW, date);
}

// 0x0017958C
u32 IsTropicalGardenAvailable(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    if (!HasUnlockedKappn(townSlot)) {
        return false;
    }
    return Func114C04();
}

// 0x00114CE4
// (the ARM entry of the Thumb test)
u32 IsGreenThumbAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return Func114CF0();
}

// 0x00179FE4
u32 IsFlowerPowerAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return IsLeifShopTest(date);
}

// 0x005D09BC
u32 IsHappiestHomesAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    return IsSharedPlayerIdSet();
}

// 0x00172794
u32 IsSlingshotSniperAvailable(const nn::fnd::DateTimeParameters*, u32)
{
    const SvShopZakka* shop = &GetGardenPlus()->data.townData.shops.shopZakka;
    return shop->nooklingState != 0;
}

// 0x00169D9C
u32 IsAxeCollectorAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    return IsLeifShopTest(date);
}

// 0x001727E0
// (not Weeding Day and Nookling store state at least 4)
u32 IsFertileLandAvailable(const nn::fnd::DateTimeParameters* date, u32)
{
    if (IsEventOnDate(event::EVENT_ID_WEEDING_DAY, *date, true)) {
        return false;
    }
    const SvShopZakka* shop = &GetGardenPlus()->data.townData.shops.shopZakka;
    return shop->nooklingState >= 4;
}

// 0x001728FC
u32 IsFashionForward2Available(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return static_cast<s32>(player->initiative.CountCompletedTutorials()) >= 2;
}

// 0x0016F03C
u32 IsSmallTalk2Available(const nn::fnd::DateTimeParameters*, u32 townSlot)
{
    return !HasBiggerHouse(townSlot);
}

// 0x0087A674
extern const SvInitiativeInfo s_InitiativeInfos[SvInitiative::NUM] = {
    {NULL, SvInitiativeInfo::KIND_NONE, SvInitiativeInfo::COUNT_NONE, 0},
    {IsFashionForwardAvailable, SvInitiativeInfo::KIND_TUTORIAL, SvInitiativeInfo::COUNT_NONE, 1},
    {IsCouponKickoffAvailable, SvInitiativeInfo::KIND_TUTORIAL, SvInitiativeInfo::COUNT_NONE, 1},
    {IsGardenGroomingAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 20},
    {IsClearWaterAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 1},
    {IsPublicWorksAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_BELLS, 10000},
    {IsRainmakerAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 20},
    {IsTPCRefreshAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 1},
    {IsLookFabulousAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 1},
    {IsIslandTimeAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 1},
    {IsFossilRecordAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 5},
    {IsRetailTherapyAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 50000},
    {IsProDesignAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 1},
    {IsGameOnAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 3},
    {IsReelEmAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 20},
    {IsBugBossAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 20},
    {IsDiveDeepAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 10},
    {IsRideTheRailsAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 1},
    {IsHostTheMostAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 1},
    {IsStockpileSweetsAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 3},
    {IsInteriorDesignAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 1},
    {IsEquityBuildingAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 1},
    {IsArtAppreciationAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 1},
    {IsTreeHuggerAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 3},
    {IsCicadaResearchAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 3},
    {IsSalmonAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 10},
    {IsGiantSnakeheadAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 1},
    {IsNibbleFishAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 1},
    {IsOutsideOptionsAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NONE, 1},
    {IsShipItAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 3},
    {IsFortuneSeekerAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 3},
    {IsStrikeItRichAvailable, SvInitiativeInfo::KIND_WEEKLY, SvInitiativeInfo::COUNT_NUMBER, 8},
    {IsLuckyItemAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {BsInsectFieldMgr::Func2ACB48, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsInvestInYourselfAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 5000},
    {weather::IsSnowCoverDateEntry, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {BsInsectFieldMgr::CanMoleCricketAppear, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsBandedDragonflyAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsPetaltailDragonflyAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsTarantulaAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsScorpionAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsWalkingLeafAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsTigerBeetleAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsOrchidMantisAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsBirdwingButterflyAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsDivingBeetleAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsStringfishAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsKoiAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsSoftShelledTurtleAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsKingSalmonAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsMittenCrabAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsPikeAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsDoradoAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsSaddledBichirAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsCoelacanthAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsTunaAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsNapoleonfishAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsBlueMarlinAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsOceanSunfishAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsOarfishAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsMorayEelAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsSpiderCrabAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsHorseshoeCrabAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsHQHornedBeetleAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsHQStagBeetleAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsSharkAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsGiantIsopodAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsInGoodGracieAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsCurbAppealAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsSouvenirSalesAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsPayItForwardAvailable, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {IsShellingOutAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NUMBER, 5},
    {IsBaristaBoosterAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsKeeeHaMoataAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsDreamSharingAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsPaybackTimeAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_BELLS, 5000},
    {IsTurnipProfitAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NUMBER, 100},
    {IsCashForClutterAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsLocalFruitAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NUMBER, 5},
    {IsBugBoostAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsFishItForwardAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsFossilBossAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsJokesOnYouAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsTropicalShopAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_BELLS, 150},
    {IsPyrotechnicProAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsGoodFitAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_BELLS, 500},
    {IsLocalMusicAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsSmallTalkAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NUMBER, 5},
    {IsIslandImportAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NUMBER, 10},
    {IsRockOnAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsResettiOutreachAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsMushroomAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsSnagASnowflakeAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsTropicalGardenAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsGreenThumbAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsFlowerPowerAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsHappiestHomesAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NUMBER, 3},
    {IsSlingshotSniperAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsAxeCollectorAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsFertileLandAvailable, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsFashionForward2Available, SvInitiativeInfo::KIND_DAILY_1, SvInitiativeInfo::COUNT_NONE, 1},
    {IsSmallTalk2Available, SvInitiativeInfo::KIND_TUTORIAL, SvInitiativeInfo::COUNT_NUMBER, 5},
};

// 0x0029BE48
const SvInitiativeInfo* SvGetInitiativeInfo(u32 id)
{
    return &s_InitiativeInfos[id];
}
