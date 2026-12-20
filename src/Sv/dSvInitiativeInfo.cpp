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
// in its town (SvPlayer::townSlot).

namespace {
// (inline) the player of a town slot of the town
DECOMP_ALWAYS_INLINE SvPlayer* GetTownPlayer(u8 townSlot)
{
    return Func302030(&GetGardenPlus()->data.players, townSlot);
}

// (inline) the player of the town slot has met Kapp'n (unlockedKappn)
DECOMP_ALWAYS_INLINE bool HasUnlockedKappn(u8 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->playerFlags.unlockedKappn;
}

// (inline) the house of the player of the town slot has reached the level 2 (SvPlayerHouse::GetLevel)
DECOMP_ALWAYS_INLINE bool HasBiggerHouse(u8 townSlot)
{
    return GetGardenPlus()->data.townData.playerHouses.Get(townSlot)->GetLevel() >= 2;
}

// (inline) not Weeding Day and Leif's shop is open (SvLeifShop::unlockStatus >= 2)
DECOMP_ALWAYS_INLINE bool IsLeifShopTest(const nn::fnd::DateTimeParameters* date)
{
    return !IsEventOnDate(event::EVENT_ID_WEEDING_DAY, *date, true) &&
           GetGardenPlus()->data.townData.shops.leif.unlockStatus >= 2;
}
} // namespace

// 0x00171178
bool IsFashionForwardAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    return HasBiggerHouse(townSlot);
}

// 0x00179584
bool IsCouponKickoffAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x0017C120
// (at least 50 in the town and not offered to a player of an earlier town slot)
bool IsGardenGroomingAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    if (GetGardenPlus()->data.townData.dayInfo.unk_0xE < 50) {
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
bool IsClearWaterAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x001663E0
// (the next public works project needs at least 10000 bells)
bool IsPublicWorksAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return static_cast<u32>(NextPwpAccessor::Get()->GetRemainingBells()) >= 10000;
}

// 0x0016F0AC
bool IsRainmakerAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x001750BC
bool IsTPCRefreshAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x001710AC
bool IsLookFabulousAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return GetGardenPlus()->data.townData.shops.shampoodle.unlockStatus >= 2;
}

// 0x0016F008
bool IsIslandTimeAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x00179FA4
bool IsFossilRecordAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x00170FB4
bool IsRetailTherapyAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return GetGardenPlus()->data.townData.shops.shopZakka.nooklingState >= 4;
}

// 0x001710E0
bool IsProDesignAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x00168F34
bool IsGameOnAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->playerFlags.unk_0x32_0;
}

// 0x0016CC2C
bool IsReelEmAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x00169E50
// (March to November, else after meeting Kapp'n)
bool IsBugBossAvailable(const nn::fnd::DateTimeParameters* date, u8 townSlot)
{
    if (static_cast<u32>(date->month - 3) <= 8) {
        return true;
    }
    return HasUnlockedKappn(townSlot);
}

// 0x00169DE8
bool IsDiveDeepAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x00168F68
bool IsRideTheRailsAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->playerFlags.unk_0xC_6;
}

// 0x00169E98
bool IsHostTheMostAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->playerFlags.unk_0xC_7;
}

// 0x00168F10
// (October 1 to 25)
bool IsStockpileSweetsAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return static_cast<u8>(date->month) == 10 && date->day <= 25;
}

// 0x00169ECC
// (on a Monday: one of the seven days of the week has the value 5 of Func75EAF4)
bool IsInteriorDesignAvailable(const nn::fnd::DateTimeParameters* date, u8)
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
bool IsEquityBuildingAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->GetDebt() != 0;
}

// 0x00165EDC
bool IsArtAppreciationAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return GetGardenPlus()->data.townData.museum.GetArtPercent() < 80;
}

// 0x0017654C
bool IsTreeHuggerAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return IsLeifShopTest(date);
}

// 0x0016EF50
// (July to August 25)
bool IsCicadaResearchAvailable(const nn::fnd::DateTimeParameters* date, u8)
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
bool IsSalmonAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return static_cast<u8>(date->month) == 9 && static_cast<u32>(date->day - 16) <= 6;
}

// 0x00171144
// (June to August 9)
bool IsGiantSnakeheadAvailable(const nn::fnd::DateTimeParameters* date, u8)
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
bool IsNibbleFishAvailable(const nn::fnd::DateTimeParameters* date, u8)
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
bool IsOutsideOptionsAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->playerFlags.unk_0xC_6;
}

// 0x0017C100
bool IsShipItAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return GetGardenPlus()->data.townData.shops.shopZakka.nooklingState != 0;
}

// 0x001764D4
// (not in August, October and December)
bool IsFortuneSeekerAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    const s32 month = date->month;
    if (month == 8 || month == 10 || month == 12) {
        return false;
    }
    return true;
}

// 0x0016EE20
bool IsStrikeItRichAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x001710D0
bool IsLuckyItemAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x001728F4
bool IsInvestInYourselfAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x00175050
bool IsBandedDragonflyAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_BANDED_DRAGONFLY, BsInsectFieldMgr::APPEAR_MODE_DRY, date);
}

// 0x0016EF0C
bool IsPetaltailDragonflyAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_PETALTAIL_DRAGONFLY, BsInsectFieldMgr::APPEAR_MODE_DRY, date);
}

// 0x00179574
bool IsTarantulaAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_TARANTULA, BsInsectFieldMgr::APPEAR_MODE_DRY, date);
}

// 0x0017107C
bool IsScorpionAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_SCORPION, BsInsectFieldMgr::APPEAR_MODE_DRY, date);
}

// 0x0017102C
bool IsWalkingLeafAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_WALKING_LEAF, BsInsectFieldMgr::APPEAR_MODE_ANY, date);
}

// 0x00179494
bool IsBirdwingButterflyAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_BIRDWING_BUTTERFLY, BsInsectFieldMgr::APPEAR_MODE_DRY, date);
}

// 0x00172890
bool IsDivingBeetleAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_DIVING_BEETLE, BsInsectFieldMgr::APPEAR_MODE_ANY, date);
}

// 0x0016CC34
bool IsStringfishAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_STRINGFISH, true, true, false, date);
}

// 0x00179520
bool IsKoiAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_KOI, true, true, false, date);
}

// 0x0017108C
bool IsSoftShelledTurtleAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_SOFT_SHELLED_TURTLE, true, true, false, date);
}

// 0x00179500
bool IsKingSalmonAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_KING_SALMON, true, true, false, date);
}

// 0x001728A0
bool IsMittenCrabAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_MITTEN_CRAB, true, true, false, date);
}

// 0x0016CC54
bool IsPikeAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_PIKE, true, true, false, date);
}

// 0x0016EE98
bool IsDoradoAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_DORADO, true, true, false, date);
}

// 0x0016EE28
bool IsSaddledBichirAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_SADDLED_BICHIR, true, true, false, date);
}

// 0x0017652C
bool IsCoelacanthAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_COELACANTH, true, false, true, date);
}

// 0x0017103C
bool IsTunaAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_TUNA, true, false, false, date);
}

// 0x00175030
bool IsNapoleonfishAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_NAPOLEONFISH, true, false, false, date);
}

// 0x0017100C
bool IsBlueMarlinAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_BLUE_MARLIN, true, false, false, date);
}

// 0x0017105C
bool IsOceanSunfishAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_OCEAN_SUNFISH, true, false, false, date);
}

// 0x0016EEB8
bool IsOarfishAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_OARFISH, true, false, false, date);
}

// 0x0016EF1C
bool IsMorayEelAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsFishFieldMgr::CanAppear(item::FISH_ID_MORAY_EEL, true, false, false, date);
}

// 0x00175060
bool IsSpiderCrabAvailable(const nn::fnd::DateTimeParameters* date, u8 townSlot)
{
    return HasUnlockedKappn(townSlot) && BsFishFieldMgr::CanAppear(item::FISH_ID_SPIDER_CRAB, false, false, false, date);
}

// 0x001794A4
bool IsHorseshoeCrabAvailable(const nn::fnd::DateTimeParameters* date, u8 townSlot)
{
    return HasUnlockedKappn(townSlot) &&
           BsFishFieldMgr::CanAppear(item::FISH_ID_HORSESHOE_CRAB, false, false, false, date);
}

// 0x00179540
bool IsHQHornedBeetleAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x0017C1C4
bool IsHQStagBeetleAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x0016EED8
bool IsSharkAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x00170FD8
bool IsGiantIsopodAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x00172840
// (the value 2 of Func75EAF4 on the day and unk_0x0_5 of the town flags below 4)
bool IsInGoodGracieAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return event::Func75EAF4(&GetGardenPlus()->data.townData.unk_0x1AE50, *date) == 2 &&
           GetGardenPlus()->data.townData.townFlags.unk_0x0_5 < 4;
}

// 0x00174FD8
bool IsCurbAppealAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    return HasBiggerHouse(townSlot);
}

// 0x001764F8
bool IsSouvenirSalesAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x00175160
bool IsPayItForwardAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x0017113C
bool IsShellingOutAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x0016EF80
// (the café is built and the low four bits of SvPlayerSpecialMail::unk_0x56 are at least 7)
bool IsBaristaBoosterAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    if (!IsStructurePlaced(STRUCTURE_CAFE)) {
        return false;
    }
    return (player->specialMail.unk_0x56 & 0xF) >= 7;
}

// 0x00170F8C
bool IsKeeeHaMoataAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return GetGardenPlus()->data.townData.shops.fortuneTellerUnlockStatus != 0;
}

// 0x00175008
bool IsDreamSharingAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return GetGardenPlus()->data.townData.shops.dreamSuiteUnlockStatus != 0;
}

// 0x001710E8
bool IsPaybackTimeAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return player->GetDebt() >= 50000;
}

// 0x0016CC18
// (on a Sunday)
bool IsTurnipProfitAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return static_cast<u8>(date->dayOfWeek) == nn::fnd::DAY_OF_WEEK_SUNDAY;
}

// 0x0016CC74
bool IsCashForClutterAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x00171124
bool IsLocalFruitAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return Func114BE8() >= 5;
}

// 0x001764A8
bool IsBugBoostAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return GetGardenPlus()->data.townData.museum.GetInsectPercent() < 80;
}

// 0x001727B4
bool IsFishItForwardAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return GetGardenPlus()->data.townData.museum.GetFishPercent() < 80;
}

// 0x0017647C
bool IsFossilBossAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return GetGardenPlus()->data.townData.museum.GetFossilPercent() < 80;
}

// 0x0016EE48
bool IsJokesOnYouAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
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
bool IsTropicalShopAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x00172824
// (a Sunday in August)
bool IsPyrotechnicProAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return static_cast<u8>(date->month) == 8 && static_cast<u8>(date->dayOfWeek) == nn::fnd::DAY_OF_WEEK_SUNDAY;
}

// 0x00174FD0
bool IsGoodFitAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x0016F06C
// (Club LOL is open, on a Saturday)
bool IsLocalMusicAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return GetGardenPlus()->data.townData.shops.clubLol.unlockState >= 2 &&
           static_cast<u8>(date->dayOfWeek) == nn::fnd::DAY_OF_WEEK_SATURDAY;
}

// 0x0016CC7C
bool IsSmallTalkAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return static_cast<s32>(player->initiative.CountCompletedTutorials()) >= 2;
}

// 0x001728C0
bool IsIslandImportAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    return HasUnlockedKappn(townSlot);
}

// 0x001710D8
bool IsRockOnAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return true;
}

// 0x001750C4
// (the Reset Center is built, the player has met Resetti (unk_0x6_0), Func751014 holds, it rained yesterday, no meteor shower and
// a fine day)
bool IsResettiOutreachAvailable(const nn::fnd::DateTimeParameters* date, u8 townSlot)
{
    if (!Func751014(date, 1)) {
        return false;
    }
    if (!IsStructurePlaced(STRUCTURE_RESET_CENTER)) {
        return false;
    }
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL || !player->playerFlags.unk_0x6_0) {
        return false;
    }
    if (!GetGardenPlus()->data.townData.dayInfo.HasFlag(SvTownDayInfo::FLAG_RAINED_YESTERDAY)) {
        return false;
    }
    if (weather::IsMeteorShowerDay()) {
        return false;
    }
    return weather::GetTodayForecast() == weather::FORECAST_FINE;
}

// 0x0016EF3C
// (in November)
bool IsMushroomAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return static_cast<u8>(date->month) == 11;
}

// 0x00175168
bool IsSnagASnowflakeAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return BsInsectFieldMgr::CanAppear(item::INSECT_ID_SNOWFLAKE, BsInsectFieldMgr::APPEAR_MODE_SNOW, date);
}

// 0x0017958C
bool IsTropicalGardenAvailable(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    return HasUnlockedKappn(townSlot) && Func114C04();
}

// 0x00114CE4
// (the ARM entry of the Thumb test)
bool IsGreenThumbAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return Func114CF0();
}

// 0x00179FE4
bool IsFlowerPowerAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return IsLeifShopTest(date);
}

// 0x005D09BC
bool IsHappiestHomesAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return IsSharedPlayerIdSet();
}

// 0x00172794
bool IsSlingshotSniperAvailable(const nn::fnd::DateTimeParameters*, u8)
{
    return GetGardenPlus()->data.townData.shops.shopZakka.nooklingState != 0;
}

// 0x00169D9C
bool IsAxeCollectorAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return IsLeifShopTest(date);
}

// 0x001727E0
// (not Weeding Day and Nookling store state at least 4)
bool IsFertileLandAvailable(const nn::fnd::DateTimeParameters* date, u8)
{
    return !IsEventOnDate(event::EVENT_ID_WEEDING_DAY, *date, true) &&
           GetGardenPlus()->data.townData.shops.shopZakka.nooklingState >= 4;
}

// 0x001728FC
bool IsFashionForward2Available(const nn::fnd::DateTimeParameters*, u8 townSlot)
{
    SvPlayer* player = GetTownPlayer(townSlot);
    if (player == NULL) {
        return false;
    }
    return static_cast<s32>(player->initiative.CountCompletedTutorials()) >= 2;
}

// 0x0016F03C
bool IsSmallTalk2Available(const nn::fnd::DateTimeParameters*, u8 townSlot)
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
    {BsInsectFieldMgr::CanTigerBeetleAppear, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
    {BsInsectFieldMgr::CanOrchidMantisAppear, SvInitiativeInfo::KIND_DAILY_0, SvInitiativeInfo::COUNT_NONE, 1},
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
