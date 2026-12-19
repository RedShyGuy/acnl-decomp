#include "Other/dDayHelpers2.h"

#include "Item/item_Api.h"
#include "netgame/netgame_Api.h"
#include "Npc/dNpcId.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvTown.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Other/dHeapInit.h"
#include "sead/seadFileDevice.h"
#include "sead/seadMainFileDevice.h"
#include "sead/seadNew.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"
#include "Player/dPlayerWork.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "field/field_Extern.h"
#include "stage/stage_Extern.h"
#include "weather/weather_Api.h"
#include "Other/dAddressBook.h"
#include "Other/dFriendList.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvPlayerInventory.h"
#include "fgobj/fgobj_Extern.h"
#include "script/dIWord.h"
#include "Bank/bank_Extern.h"
#include "nn/friends/CTR/detail/detail_Api.h"
#include "Ac/dAcFtr.h"
#include "Ac/dAcFtrExtern.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "event/event_Extern.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcRequests.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Other/dHelpers30.h"
#include "Sv/dSvTownShopsDay.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Other/dCatalogList.h"
#include "Bs/dBsMenuItemExtern.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvFgNameExtern.h"
#include "ftr/dRemakeTexLoader.h"
#include "env/dEnvironment.h"
#include "Sv/dSvMuseum.h"
#include "stage/stage_Api.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvPersonalId.h"
#include "netgame/dPacketId.h"
#include <cstring>

// Game helpers reached from the day change of the town (list E3; names are ours unless noted).

// ---------------------------------------------------------------------------------------------------------------------
// The parameter files (0x0061602C..0x00616408)

// 0x009535EC
ParameterFiles g_ParameterFiles;
// 0x00953C88
sead::Heap* g_pParameterFileHeap;

namespace {
// (inline) a file is loaded when it has neither data nor a device
DECOMP_ALWAYS_INLINE void LoadParameterFile(ParameterFiles::Index index, const char* path, s32 alignment)
{
    if (g_ParameterFiles.devices[index] != NULL || g_ParameterFiles.data[index] != NULL) {
        return;
    }
    g_ParameterFiles.devices[index] = new (g_pParameterFileHeap, 32) sead::MainFileDevice(g_pParameterFileHeap);
    if (g_ParameterFiles.devices[index] == NULL) {
        return;
    }
    sead::FileDevice::LoadArg arg;
    arg.heap = g_pParameterFileHeap;
    arg.bufferSizeAlignment = alignment;
    arg.path = path;
    g_ParameterFiles.data[index] = g_ParameterFiles.devices[index]->tryLoad(arg);
}
} // namespace

// 0x0061602C (name is ours)
void LoadParameterFiles()
{
    LoadParameterFile(ParameterFiles::FILE_ENVIRONMENT, "Environment/EnvironmentParameter.bin", 128);
    LoadParameterFile(ParameterFiles::FILE_LAMP_COLOR, "Environment/LampColor.bin", 4);
    LoadParameterFile(ParameterFiles::FILE_FIREWORKS_COLOR, "Environment/FireworksColor.bin", 4);
    LoadParameterFile(ParameterFiles::FILE_BADGE, "Badge/BadgeParameter.bin", 4);
    LoadParameterFile(ParameterFiles::FILE_TOUR_MEDAL, "Tour/TourMedalTbl.bin", 4);
    LoadParameterFile(ParameterFiles::FILE_TOUR_DETAIL, "Tour/TourDetailTbl.bin", 4);
    LoadParameterFile(ParameterFiles::FILE_SPOT_LIGHT_COLOR, "Club444/SpotLightColorTbl.bin", 4);
    LoadParameterFile(ParameterFiles::FILE_SPOT_LIGHT_PATTERN, "Club444/SpotLightColorPaternTbl.bin", 4);
}

// 0x0061638C (name is ours)
const void* GetTourMedalFile()
{
    return g_ParameterFiles.data[ParameterFiles::FILE_TOUR_MEDAL];
}

// 0x0061639C (name is ours)
const void* GetTourDetailFile()
{
    return g_ParameterFiles.data[ParameterFiles::FILE_TOUR_DETAIL];
}

// 0x006163AC (name is ours)
const BadgeParameterFile* GetBadgeParameterFile()
{
    return reinterpret_cast<const BadgeParameterFile*>(g_ParameterFiles.data[ParameterFiles::FILE_BADGE]);
}

// 0x006163BC (name is ours)
const void* GetSpotLightColorFile()
{
    return g_ParameterFiles.data[ParameterFiles::FILE_SPOT_LIGHT_COLOR];
}

// 0x006163CC (name is ours)
const env::LampColorFile* GetLampColorFile()
{
    return reinterpret_cast<const env::LampColorFile*>(g_ParameterFiles.data[ParameterFiles::FILE_LAMP_COLOR]);
}

// 0x006163DC (name is ours)
const env::ParameterFile* GetParameterFile()
{
    return reinterpret_cast<const env::ParameterFile*>(g_ParameterFiles.data[ParameterFiles::FILE_ENVIRONMENT]);
}

// 0x006163EC (name is ours)
const void* GetSpotLightPatternFile()
{
    return g_ParameterFiles.data[ParameterFiles::FILE_SPOT_LIGHT_PATTERN];
}

// 0x006163FC (name is ours)
const env::FlashColorFile* GetFlashColorFile()
{
    return reinterpret_cast<const env::FlashColorFile*>(g_ParameterFiles.data[ParameterFiles::FILE_FIREWORKS_COLOR]);
}

// ---------------------------------------------------------------------------------------------------------------------
// The badges

// 0x007168FC (name is ours)
bool IsBadgeLevelReached(const SvPlayerBadges* badges, u8 index)
{
    if (badges->badges[index] >= 3) {
        return false;
    }
    const u32 level = badges->badges[index];
    const SvPlayer* player = g_pSvCurrentPlayer;
    if (player == NULL) {
        return false;
    }
    const u32 threshold = GetBadgeParameterFile()->entries[index].thresholds[level];
    switch (index) {
    case 0:
    case 1:
    case 2:
    case 6:
    case 7:
    case 8:
    case 9:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 19:
    case 22:
    case 23:
        return threshold != 0 && threshold <= badges->badgeValues[index].Get();
    case 3:
        // the share of the fish in the encyclopedia
        return GetUnlockedPercentOfKind(&player->unlockedItems, item::KIND_FISH) >= threshold;
    case 4:
        return GetUnlockedPercentOfKind(&player->unlockedItems, item::KIND_INSECT) >= threshold;
    case 5:
        return GetUnlockedPercentOfKind(&player->unlockedItems, item::KIND_DIVE_FISH) >= threshold;
    case 10:
        return g_pSvCurrentPlayer->bankAmount.Get() >= threshold;
    case 11:
        return threshold != 0 && threshold <= badges->unk_0xE0.Get();
    case 18:
        return GetUnlockedMarkedPercent(&player->unlockedItems, NULL, NULL) >= threshold;
    case 20: {
        // the awards of the Happy Home Academy (the level is not compared with the threshold)
        const u8 awards = player->hhaHouse.hhaAwardsUnlocked;
        if (level == 2) {
            return awards >= 8;
        }
        if (level == 1) {
            return awards >= 7;
        }
        if (level == 0) {
            return awards >= 4;
        }
        return false;
    }
    case 21:
        // the play time in hours
        return player->playtime / 3600 >= static_cast<s64>(threshold);
    }
    return false;
}

// ---------------------------------------------------------------------------------------------------------------------
// Club LOL (SvClubLol; the struct itself is not read by these functions)

namespace {
// the character in the right camping car for which the club functions are all false (not named here)
const u16 CLUB_LOL_CLOSED_CAMPING_CAR = NPC_ID_SP_FIRST + 7;

// (inline) the character of the right camping car (the original tests the address of the campground for NULL)
DECOMP_ALWAYS_INLINE bool IsClubLolClosedCampingCar()
{
    const SvCampground* campground = &GetGardenData()->townData.shops.campground;
    return campground != NULL && campground->campingCars[1] == CLUB_LOL_CLOSED_CAMPING_CAR;
}

// (inline) the shops of the town
DECOMP_ALWAYS_INLINE const SvTownShops* GetTownShops()
{
    return &GetGardenPlus()->data.townData.shops;
}

// (inline, the code of SvClubLol::Func7176C4) not on a Saturday (by Func3004A8), at the hours 20..1 (with the night owl
// ordinance 20..4)
DECOMP_ALWAYS_INLINE bool IsClubLolNightHour()
{
    if (IsClubLolClosedCampingCar() || time::IsDateChanged()) {
        return false;
    }
    nn::fnd::DateTimeParameters date;
    time::Func3004A8(&date);
    const s8 hour = time::GetCurrentDate()->hour;
    if (date.dayOfWeek == nn::fnd::DAY_OF_WEEK_SATURDAY) {
        return false;
    }
    if (GetTownShops()->shopZakka.IsEarlyBirdOrdinance()) {
        return !(static_cast<u32>(hour - 2) < 18);
    }
    if (GetTownShops()->shopZakka.IsNightOwlOrdinance()) {
        return !(static_cast<u32>(hour - 5) < 15);
    }
    return !(static_cast<u32>(hour - 2) < 18);
}

// (inline, the code of SvClubLol::Func717934) a Saturday (by Func3004A8) from 20:00 on
DECOMP_ALWAYS_INLINE bool IsClubLolSaturdayNight()
{
    if (IsClubLolClosedCampingCar() || time::IsDateChanged()) {
        return false;
    }
    nn::fnd::DateTimeParameters date;
    time::Func3004A8(&date);
    const s8 hour = time::GetCurrentDate()->hour;
    return date.dayOfWeek == nn::fnd::DAY_OF_WEEK_SATURDAY && hour >= 20;
}
} // namespace

// 0x007176C4
bool SvClubLol::Func7176C4()
{
    return IsClubLolNightHour();
}

// 0x00717934
bool SvClubLol::Func717934()
{
    return IsClubLolSaturdayNight();
}

// (name is ours) the opening hours of the club: on Saturdays (Func308EF0 of the current date) 12..23 (with the early
// bird ordinance 10..23), on the other days 12..1 (early bird 10..1, night owl 12..4)
// 0x007177B0
bool SvClubLol::IsOpenHour() const
{
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    const s8 hour = date.hour;
    time::Func308EF0(&date);
    if (date.dayOfWeek == nn::fnd::DAY_OF_WEEK_SATURDAY) {
        if (GetTownShops()->shopZakka.IsEarlyBirdOrdinance()) {
            return static_cast<u32>(hour - 10) < 14;
        }
        return static_cast<u32>(hour - 12) < 12;
    }
    if (GetTownShops()->shopZakka.IsEarlyBirdOrdinance()) {
        return !(static_cast<u32>(hour - 2) < 8);
    }
    if (GetTownShops()->shopZakka.IsNightOwlOrdinance()) {
        return !(static_cast<u32>(hour - 5) < 7);
    }
    return !(static_cast<u32>(hour - 2) < 10);
}

// 0x00717BD4
bool SvClubLol::Func717BD4()
{
    if (time::IsDateChanged() || !IsOpenHour()) {
        return false;
    }
    const SvPlayer* player = g_pSvCurrentPlayer;
    if (player != NULL && !player->playerFlags.finishedFirstDay) {
        return false;
    }
    if (IsClubLolClosedCampingCar()) {
        return false;
    }
    if (!netgame::IsMultiPlayer()) {
        return true;
    }
    return IsClubLolSaturdayNight() || IsClubLolNightHour();
}

// ---------------------------------------------------------------------------------------------------------------------
// The tables of the structures (0x005CAD04..0x005CAFC0; STRUCTURE_NUM entries each)

namespace {
const u32 STRUCTURE_NUM = STRUCTURE_EMPTY_SPACE;
} // namespace

// the units of each structure relative to its position: {min x, min z, max x, max z}
// 0x0088C950
const s8 g_StructureFootprints[STRUCTURE_NUM][4] = {
    {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0},
    {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-2, -2, 2, 3},
    {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3},
    {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3},
    {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3},
    {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3},
    {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3},
    {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-3, -2, 3, 3},
    {-3, -2, 3, 3}, {-3, -2, 3, 3}, {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-2, -2, 2, 3},
    {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-2, -2, 2, 3}, {-2, -3, 2, 2}, {-2, -3, 2, 2}, {-3, -3, 3, 2}, {-1, -1, 1, 1},
    {-3, -2, 3, 2}, {-3, -2, 3, 2}, {-3, -2, 3, 2}, {-3, -2, 3, 2}, {-3, -2, 3, 0}, {-3, -2, 3, 0}, {-3, -2, 3, 0}, {-3, -2, 3, 0},
    {-2, -3, 4, 1}, {0, 0, 0, 0}, {8, 8, -7, -7}, {-2, -1, 0, 1}, {-2, -1, 3, 7}, {-1, -3, 2, 1}, {-1, -1, 1, 0}, {-2, -3, 2, 2},
    {-1, -1, 1, 0}, {-1, -2, 1, 0}, {-1, -2, 1, 0}, {-1, -1, 1, 0}, {-1, -1, 1, 0}, {-1, -1, 1, 0}, {-1, -2, 1, 0}, {-1, -1, 1, 1},
    {-2, -1, 3, 7}, {-3, -4, 3, 0}, {0, 0, 0, 0}, {-1, 0, 2, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0},
    {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {-1, 0, 1, 0},
    {0, 0, 1, 0}, {-1, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {-1, 0, 2, 0}, {-1, 0, 1, 0}, {-1, 0, 2, 0}, {-2, -1, 1, 1},
    {-2, -1, 1, 1}, {-3, 0, 0, 3}, {-1, -3, 1, 2}, {8, 8, -7, -7}, {-4, -3, 4, 2}, {-3, -2, 1, 0}, {-1, -2, 1, 1}, {-1, -2, 1, 0},
    {0, 0, 0, 3}, {-2, -4, 1, 0}, {-1, -3, 1, 0}, {-1, -5, 1, 0}, {-2, -3, 1, 0}, {-1, 0, 1, 0}, {0, 0, 0, 0}, {0, -1, 0, 0},
    {-1, -3, 2, 2}, {-3, -3, 3, 3}, {-3, -3, 3, 3}, {-2, -2, 3, 1}, {-1, -3, 2, 2}, {-3, -3, 3, 3}, {-3, -3, 3, 3}, {-2, -2, 3, 1},
    {-1, -3, 2, 2}, {-3, -3, 3, 3}, {-3, -3, 3, 3}, {-2, -2, 3, 1}, {-1, -3, 2, 2}, {-3, -3, 3, 3}, {-3, -3, 3, 3}, {-2, -2, 3, 1},
    {-1, -3, 2, 2}, {-3, -3, 3, 3}, {-3, -3, 3, 3}, {-2, -2, 3, 1}, {-1, -3, 2, 2}, {-3, -3, 3, 3}, {-3, -3, 3, 3}, {-2, -2, 3, 1},
    {-1, -1, 2, 1}, {-1, -1, 2, 1}, {-1, -1, 2, 1}, {-1, -1, 2, 1}, {-1, -1, 2, 1}, {-1, -1, 2, 1}, {-1, -1, 2, 1}, {-1, -1, 2, 1},
    {-1, -2, 2, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1}, {-1, -2, 2, 1}, {-1, -1, 1, 1}, {-1, -2, 2, 1}, {-1, -2, 2, 1}, {-2, -3, 2, 1},
    {-1, -1, 2, 1}, {-1, -2, 2, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1},
    {-1, -1, 1, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1}, {-2, -1, 2, 1}, {-2, -1, 2, 1}, {-2, -3, 2, 2}, {-1, -3, 2, 1},
    {-1, -1, 2, 1}, {-1, -2, 2, 1}, {-1, -2, 1, 1}, {-1, -2, 1, 1}, {-1, -1, 1, 1}, {-2, -3, 2, 1}, {-2, -2, 2, 1}, {-1, -2, 2, 1},
    {-1, -2, 2, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1}, {-2, -3, 2, 1}, {-1, -1, 2, 1}, {-1, -2, 2, 1}, {-1, -1, 2, 1}, {-1, -1, 2, 1},
    {-3, -4, 3, 1}, {-2, -2, 3, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1},
    {-1, -1, 1, 1}, {-1, -2, 2, 1}, {-2, -3, 2, 1}, {-1, -2, 2, 1}, {-1, -1, 2, 1}, {-2, -1, 2, 1}, {-2, -3, 2, 1}, {-1, -1, 1, 1},
    {-1, -1, 2, 1}, {-1, -1, 2, 1}, {-2, -2, 2, 1}, {-1, -2, 2, 1}, {-2, -2, 2, 1}, {-1, -1, 1, 1}, {-1, -2, 2, 1}, {-1, -2, 2, 1},
    {-1, -2, 2, 1}, {-2, -3, 2, 1}, {-1, -1, 1, 1}, {-1, -2, 2, 1}, {-2, -3, 2, 1}, {-2, -2, 2, 1}, {-1, -2, 2, 1}, {-1, -1, 1, 1},
    {-1, -1, 2, 1}, {-2, -3, 2, 1}, {-1, -1, 1, 1}, {-1, -1, 1, 1},
};
// the category of each structure (15: the bridges, IsBridgeStructure; the others are unknown)
// 0x0088CD40
const u8 g_StructureCategories[STRUCTURE_NUM] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14, 14, 0, 0,
    16, 16, 16, 16, 17, 17, 17, 17, 0, 0, 0, 0, 0, 0, 20, 20,
    20, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15, 3, 3, 3, 3, 3, 3, 3, 3,
    0, 2, 0, 0, 11, 3, 0, 1, 3, 2, 5, 18, 18, 18, 6, 6,
    6, 6, 6, 6, 0, 0, 0, 4, 9, 1, 8, 8, 1, 0, 1, 13,
    1, 0, 2, 0, 2, 2, 0, 0, 0, 6, 0, 1, 12, 12, 0, 0,
    0, 0, 0, 3, 6, 6, 19, 6, 6, 1, 1, 0, 0, 1, 1, 6,
    6, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0,
};
// (meaning unknown; Func5CAD1C)
// 0x0088D236
const u8 g_StructureValuesD236[STRUCTURE_NUM] = {
    22, 22, 22, 22, 27, 27, 27, 27, 22, 22, 22, 22, 22, 22, 22, 22,
    22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22,
    22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22,
    22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22,
    22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 27, 27, 27, 27,
    27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27,
    27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 27,
    27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1,
    1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0,
    0, 0, 0, 0, 1, 1, 27, 27, 0, 0, 1, 1, 0, 1, 0, 0,
    0, 1, 0, 1, 0, 1, 0, 0, 27, 1, 0, 0, 0, 1, 0, 0,
    0, 1, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 1, 1, 1, 1,
    1, 0, 0, 0, 1, 1, 0, 1, 1, 0, 0, 0,
};
// (meaning unknown; Func5CAD34)
// 0x0088D334
const s8 g_StructureValuesD334[STRUCTURE_NUM] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1,
    1, 1, 1, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 1, 0, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1,
    1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1,
    1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1, 1,
    1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
};
// the model group of each structure (the folder of its data: "dobj", "fobj", "fobjSp", "hobj" or "sobj")
// 0x0095CB00
const char* g_StructureModelGroups[STRUCTURE_NUM] = {
    "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj",
    "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj",
    "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj",
    "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj",
    "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj",
    "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj", "hobj",
    "hobj", "hobj", "hobj", "hobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj",
    "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj",
    "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj",
    "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj",
    "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "sobj", "dobj", "dobj", "dobj",
    "dobj", "dobj", "dobj", "dobj", "dobj", "dobj", "dobj", "dobj", "dobj", "dobj", "dobj", "dobj",
    "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj",
    "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj",
    "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj",
    "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj",
    "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj",
    "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj",
    "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj",
    "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj",
    "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobj", "fobjSp", "fobjSp",
};

// (the entry of STRUCTURE_FOOTPRINT_DEFAULT for 252 or more)
// 0x005CAD04
const s8* GetStructureFootprint(u32 structure)
{
    if (structure < STRUCTURE_NUM) {
        return g_StructureFootprints[structure];
    }
    return g_StructureFootprints[18];
}

// (name after the address; 27 for 252 or more)
// 0x005CAD1C
u8 Func5CAD1C(u32 structure)
{
    return structure < STRUCTURE_NUM ? g_StructureValuesD236[structure] : 27;
}

// (name after the address; 1 for 252 or more)
// 0x005CAD34
s8 Func5CAD34(u32 structure)
{
    return structure < STRUCTURE_NUM ? g_StructureValuesD334[structure] : 1;
}

// (the category of a structure; 0 for 252 or more)
// 0x005CAD4C
u32 Func5CAD4C(u8 kind)
{
    return kind < STRUCTURE_NUM ? g_StructureCategories[kind] : 0;
}

// (the model group of the structure is "fobj")
// 0x005CAF84
bool Func5CAF84(u8 id)
{
    if (id >= STRUCTURE_NUM) {
        return false;
    }
    return std::strcmp(g_StructureModelGroups[id], "fobj") == 0;
}

// 0x006CD484 (name is ours)
bool IsBridgeStructure(u32 structure)
{
    if (structure >= STRUCTURE_NUM) {
        return false;
    }
    return Func5CAD4C(structure) == 15;
}

// 0x006CD4A8
bool IsTownHallStructure(u8 structure)
{
    return structure == STRUCTURE_TOWN_HALL_CLASSIC || structure == STRUCTURE_TOWN_HALL_ZEN ||
           structure == STRUCTURE_TOWN_HALL_FAIRY_TALE || structure == STRUCTURE_TOWN_HALL_MODERN;
}

// 0x006CD4CC
bool IsStationStructure(u8 structure)
{
    return structure == STRUCTURE_STATION_CLASSIC || structure == STRUCTURE_STATION_ZEN ||
           structure == STRUCTURE_STATION_FAIRY_TALE || structure == STRUCTURE_STATION_MODERN;
}

// 0x006CD4F0 (name is ours; no reference in code.bin, maybe a stub of a removed function)
void Func6CD4F0()
{
    // empty (in the original too)
}

// the variants of the train station and of the town hall
// 0x0088F4E0
const u8 g_StationStructures[4] = {
    STRUCTURE_STATION_CLASSIC, STRUCTURE_STATION_ZEN, STRUCTURE_STATION_FAIRY_TALE, STRUCTURE_STATION_MODERN,
};
// 0x0088F4E4
const u8 g_TownHallStructures[4] = {
    STRUCTURE_TOWN_HALL_CLASSIC, STRUCTURE_TOWN_HALL_ZEN, STRUCTURE_TOWN_HALL_FAIRY_TALE, STRUCTURE_TOWN_HALL_MODERN,
};

namespace {
// (inline) the first of the structures that the village book has (STRUCTURE_EMPTY_SPACE: none)
DECOMP_ALWAYS_INLINE u8 FindVillageStructure(const u8* structures)
{
    AddressBook* book = GetAddressBook(ADDRESS_BOOK_VILLAGE);
    for (u32 i = 0; i < 4; i++) {
        const u8 structure = structures[i];
        const AddressBook::Iterator end = GetAddressBookEnd(book);
        for (AddressBook::Iterator it(book); it != end; ++it) {
            if (it->structure == structure) {
                return structures[i];
            }
        }
    }
    return STRUCTURE_EMPTY_SPACE;
}
} // namespace

// 0x006CC580
u8 GetTownHallStructure()
{
    return FindVillageStructure(g_TownHallStructures);
}

// 0x006CC734
u8 GetStationStructure()
{
    return FindVillageStructure(g_StationStructures);
}

// (!weather::IsSnowCoverSeason())
// 0x006CC54C
bool Func6CC54C()
{
    return !weather::IsSnowCoverSeason();
}

// ---------------------------------------------------------------------------------------------------------------------
// Small helpers

// the kind of an acre (Func6060E8; meaning unknown) and a kind of the ground of a block (Func6060F8; meaning unknown),
// indexed by the acre id / the bg name (361 entries each)
// 0x0094FA78
u8 g_AcreKinds[361] = {
    0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3,
    4, 4, 4, 8, 8, 8, 9, 9, 9, 10, 10, 10, 11, 12, 12, 12,
    13, 13, 13, 14, 14, 14, 15, 15, 15, 16, 16, 16, 17, 17, 17, 18,
    18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 24, 24, 25, 25, 26,
    26, 27, 27, 28, 28, 29, 29, 30, 30, 31, 32, 32, 32, 33, 33, 33,
    34, 34, 34, 34, 35, 35, 35, 36, 36, 36, 37, 37, 38, 38, 38, 39,
    39, 39, 40, 40, 40, 41, 41, 42, 42, 42, 43, 43, 43, 44, 44, 44,
    45, 45, 45, 46, 46, 46, 47, 47, 47, 48, 48, 48, 49, 49, 49, 50,
    50, 50, 51, 51, 51, 52, 52, 52, 53, 53, 53, 54, 54, 54, 55, 55,
    55, 56, 56, 56, 57, 57, 57, 58, 58, 58, 59, 60, 61, 62, 63, 64,
    65, 66, 67, 68, 69, 70, 71, 72, 78, 79, 80, 81, 82, 83, 84, 85,
    86, 73, 74, 75, 76, 77, 88, 88, 88, 89, 89, 89, 90, 90, 90, 91,
    91, 91, 92, 92, 92, 93, 93, 93, 94, 94, 94, 95, 95, 95, 96, 96,
    96, 96, 96, 96, 97, 97, 97, 5, 5, 5, 5, 6, 6, 6, 6, 6,
    6, 6, 6, 7, 87, 98, 98, 99, 99, 100, 100, 101, 101, 102, 102, 103,
    103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 117,
    117, 117, 117, 117, 117, 117, 117, 118, 118, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119,
};
// 0x0094FBE1
u8 g_BgGroundKinds[361] = {
    0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3,
    4, 4, 4, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
    9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 10, 10, 10, 10, 10, 10,
    11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    12, 12, 12, 12, 12, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,
    13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 14, 15, 14, 14, 14, 14,
    14, 14, 14, 14, 14, 15, 14, 14, 14, 16, 16, 16, 16, 16, 16, 16,
    16, 14, 14, 14, 14, 14, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17,
    17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17,
    17, 17, 17, 17, 17, 17, 17, 5, 5, 5, 5, 6, 6, 6, 6, 6,
    6, 6, 6, 7, 16, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18,
    18, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
    19, 19, 19, 19, 19, 19, 19, 15, 15, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20,
};

// 0x006060E8
u8 Func6060E8(u16 acre)
{
    return g_AcreKinds[acre];
}

// 0x006060F8
u8 Func6060F8(u16 bgName)
{
    return g_BgGroundKinds[bgName];
}

namespace {
const u32 ENC_VALUE_KEY = 0x8F187432;

// (inline) the check byte of an obfuscated word
DECOMP_ALWAYS_INLINE u8 GetEncCheck(u32 word)
{
    return word + (word >> 24) + ((word >> 16) + (word >> 8)) + 186;
}

// (inline) SvEncValue::Get (ARMCC inlines it here)
DECOMP_ALWAYS_INLINE u32 GetEncValue(const SvEncValue* value)
{
    if (value->check != GetEncCheck(value->word)) {
        return 0;
    }
    const u64 rotated = static_cast<u64>(value->word) << (28 - value->shift);
    return static_cast<u32>(rotated) + static_cast<u32>(rotated >> 32) - (value->key + ENC_VALUE_KEY);
}
} // namespace

// 0x00614764
void SvEncValue::Add(u32 value, u32 max)
{
    const u32 current = GetEncValue(this);
    if (static_cast<u64>(current) + value > max) {
        Set(max);
    } else {
        Set(current + value);
    }
}

// 0x00614810
void SvEncValue::Sub(u32 value)
{
    const u32 current = GetEncValue(this);
    if (value > current) {
        Set(0);
    } else {
        Set(current - value);
    }
}

// (a person of a letter is copied)
// 0x006148BC
void Func6148BC(SvNpcRef* dst, const SvNpcRef* src)
{
    std::memcpy(dst, src, 48);
}

// 0x006148C4 (name is ours)
// bit 0 of SvPlayer::hasTpcPic is set: the picture behind it is valid (photo::Mgr::CaptureTpcPicture 0x5B3594 ends
// with this as a tail call on its argument)
void SetTpcPictureValid(u32* hasTpcPic)
{
    *hasTpcPic |= 1;
}

namespace {
// (inline) a character is a digit or a latin letter
DECOMP_ALWAYS_INLINE bool IsAlphanumericChar(s8 c)
{
    return static_cast<u32>(c - '0') <= 9 || static_cast<u32>(c - 'a') <= 25 || static_cast<u32>(c - 'A') <= 25;
}
} // namespace

// 0x00615F88 (name is ours)
void SvStorageDataUnk153FC968::CopyAlphanumeric16(const char* src)
{
    u8* dst = unk_0x0;
    for (u32 i = 0; i < 16; i++) {
        const s8 c = src[i];
        if (!IsAlphanumericChar(c)) {
            for (; i < 16; i++) {
                dst[i] = 0;
            }
            return;
        }
        dst[i] = c;
    }
}

// 0x0075EC5C (name is ours)
bool IsAlphanumeric16(const char* text)
{
    for (u32 i = 0; i < 16; i++) {
        if (!IsAlphanumericChar(text[i])) {
            return false;
        }
    }
    return true;
}

// 0x00615FE0
void SvStorageDataUnk153FC968::Clear()
{
    std::memset(unk_0x0, 0, sizeof(unk_0x0));
}

// 0x00615FF8 (name is ours)
SvStorageDataUnk153FC968::SvStorageDataUnk153FC968()
{
    Clear();
}

// 0x0061600C (name is ours)
void SvStorageDataUnk153FCCB8::Clear()
{
    for (u32 i = 0; i < 5; i++) {
        unk_0x0[i] = 0;
    }
    unk_0x14 = 0;
}

// 0x006CD864
SvFgName Func6CD864(SvFgName* dressers, u32 holder, u32 page, u32 slot, const SvFgName* item)
{
    SvFgName* entry = &dressers[(holder * 6 + page) * 10 + slot];
    SvFgName old(*entry);
    *entry = *item;
    return old;
}

// 0x006CDAC0
SvFgName Func6CDAC0(SvSecretStorage* storage, u32 holder, u32 page, u32 slot, const SvFgName* item)
{
    SvFgName* entry = &storage->storageItems[(holder * 9 + page) * 10 + slot];
    SvFgName old(*entry);
    *entry = *item;
    return old;
}

// 0x0070B660 (name is ours)
u32 FriendList::GetMyPrincipalId() const
{
    if (unk_0x664 == 0) {
        return 0;
    }
    return nn::friends::CTR::detail::GetMyPrincipalId();
}

// (a design of an array of designs; the array itself for 10 or more)
// 0x007133B4
const SvMyDesign* Func7133B4(const SvMyDesign* designs, u32 index)
{
    if (index < 10) {
        return designs + index;
    }
    return designs;
}

// (the first of the 10 letters for which Func759120 holds; -1: none)
// 0x0071E954
s32 Func71E954(const SvMail* letters)
{
    for (u32 i = 0; i < 10; i++) {
        if (letters[i].Func759120()) {
            return i;
        }
    }
    return -1;
}

// (an item of the 40 items of the island box; s_Empty for 40 or more and for the other items)
// 0x00720E88
const SvFgName* Func720E88(const SvFgName* islandBox, u32 index)
{
    if (index < 40) {
        const SvFgName* item = &islandBox[index];
        if (item->IsEmpty() || item->IsUsual() || Func769190(item)) {
            return item;
        }
    }
    return &SvFgName::s_Empty;
}

// (the item at a unit of a room: layer 0 the 10 x 10 units on the floor, layer 1 the 8 x 8 units on the furniture; the
// first item of the floor otherwise)
// 0x00721010
const SvFgName* Func721010(const SvRoom* room, s32 x, s32 z, u32 layer)
{
    switch (layer) {
    case 0:
        if (static_cast<u32>(x) < 10 && static_cast<u32>(z) < 10) {
            return &room->roomItems[z * 10 + x];
        }
        break;
    case 1:
        if (static_cast<u32>(x) < 8 && static_cast<u32>(z) < 8) {
            return &room->roomItemsPlacedOnOtherRoomItems[z * 8 + x];
        }
        break;
    }
    return &room->roomItems[0];
}

// (the number of the free slots of the inventory: empty, or with an item that cannot be in the inventory)
// 0x0072519C
u32 Func72519C(const SvPlayerInventory* inventory)
{
    u32 count = 0;
    for (u32 i = 0; i < 16; i++) {
        const SvFgName* item = &inventory->items[i];
        if (!item->IsEmpty() && !item->CanBeInInventory()) {
            item = &SvFgName::s_Empty;
        }
        if (item->IsEmpty()) {
            count++;
        }
    }
    return count;
}

// ---------------------------------------------------------------------------------------------------------------------
// Copies of inline functions of the item parameters (ParamItemEntry) in the shared area

// 0x00749194
bool IsSeatFurniture(const item::ParamItemEntry* entry)
{
    const u8 kind = entry->ftr;
    if (kind >= AcFtr::FTR_KIND_NUM) {
        return false;
    }
    return kind == AcFtr::FTR_KIND_CHAIR_11 || kind == AcFtr::FTR_KIND_CHAIR_12 || kind == AcFtr::FTR_KIND_CHAIR_13 ||
           kind == AcFtr::FTR_KIND_CHAIR_14 || kind == AcFtr::FTR_KIND_CHAIR_15 || kind == AcFtr::FTR_KIND_CHAIR_16 ||
           kind == AcFtr::FTR_KIND_CHAIR_17 || kind == AcFtr::FTR_KIND_CHAIR_19 || kind == AcFtr::FTR_KIND_CHAIR_20 ||
           kind == AcFtr::FTR_KIND_CHAIR_21;
}

// (bit 0 of the byte 0x1D of the parameters)
// 0x00749260
bool Func749260(const item::ParamItemEntry* entry)
{
    return entry->unk_0x1B[2] & 1;
}

// (Func749394 and the type of Func7493C4 is at most 2)
// 0x00749310
bool Func749310(const item::ParamItemEntry* entry)
{
    return Func749394(entry) && Func7493C4(entry) <= 2;
}

// (Func749394 and the type of Func7493C4 is 2 or 3: it can carry items on top)
// 0x00749354
bool Func749354(const item::ParamItemEntry* entry)
{
    if (!Func749394(entry)) {
        return false;
    }
    const u8 type = Func7493C4(entry);
    return type == 2 || type == 3;
}

// (the furniture kind of the item is not FTR_KIND_DEFAULT)
// 0x00749394
bool Func749394(const item::ParamItemEntry* entry)
{
    const u8 kind = entry->ftr;
    if (kind >= AcFtr::FTR_KIND_NUM) {
        return false;
    }
    return kind != AcFtr::FTR_KIND_DEFAULT;
}

// (AcFtr::FtrType: the high four bits of ParamItemEntry::type, 0 for 6 or more)
// 0x007493C4
u8 Func7493C4(const item::ParamItemEntry* entry)
{
    const u32 type = entry->type >> 4;
    return type < 6 ? type : 0;
}

// (bits 2..3 of ParamItemEntry::inventoryActionFlags, 0 for 3 or without parameters: 0 the item cannot be eaten, 1 it is
// eaten (MENU_EAT_1), 2 it is eaten as a delicious item (MENU_EAT_2, PlayerActionEatItem::KIND_EAT_2))
// 0x00768FF8 (name is ours)
u32 GetItemEatKind(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL) {
        return 0;
    }
    const u32 kind = (entry->inventoryActionFlags >> 2) & 3;
    return kind < 3 ? kind : 0;
}

// ---------------------------------------------------------------------------------------------------------------------
// Dates

namespace {
// (inline) two dates are on the same day
DECOMP_ALWAYS_INLINE bool IsSameDay(const nn::fnd::DateTimeParameters& a, const nn::fnd::DateTimeParameters& b)
{
    return a.year == b.year && a.month == b.month && a.day == b.day;
}
} // namespace

// (the date (normalized) is not today)
// 0x00750EFC
bool event::Func750EFC(const nn::fnd::DateTimeParameters* date)
{
    SvTime time;
    time::SvTimeSet(&time, *date);
    time::SvTimeNormalize(&time);
    nn::fnd::DateTimeParameters today;
    time::Func3004A8(&today);
    const nn::fnd::DateTimeParameters other = time::SvTimeToParameters(&time);
    return !IsSameDay(today, other);
}

// (Func2FD4D8 of today and the date is 0; with value, both go through Func308EF0 first)
// 0x00751014
bool Func751014(const nn::fnd::DateTimeParameters* date, u32 value)
{
    if (value != 0) {
        nn::fnd::DateTimeParameters today = time::s_CurrentDate;
        nn::fnd::DateTimeParameters other = *date;
        time::Func308EF0(&today);
        time::Func308EF0(&other);
        return time::Func2FD4D8(&today, &other, true) == 0;
    }
    return time::Func2FD4D8(&time::s_CurrentDate, date, true) == 0;
}

// (the date is at least value minutes after the time of the data at the hour unk_0x22 and minute unk_0x23; with bit 0 of
// unk_0x24 a day later if that hour is before the time)
// 0x0075863C
bool Func75863C(SvNpcDataUnk173A4* data, const nn::fnd::DateTimeParameters* date, u32 value)
{
    const nn::fnd::DateTimeParameters base = time::SvTimeToParameters(&data->unk_0x16.time);
    nn::fnd::DateTimeParameters start =
        time::MakeDate(base.year, base.month, base.day, data->unk_0x22, data->unk_0x23, base.second);
    if ((data->unk_0x24 & 1) && !Func2FB6DC(start, base)) {
        event::AddDays(&start, 1);
    }
    nn::fnd::DateTimeParameters end = start;
    time::AddMinutes(&end, value);
    return Func2FB6DC(*date, end);
}

namespace {
// (inline) the group of a request topic (index of the first limit above it; 12: none)
DECOMP_ALWAYS_INLINE u8 GetRequestTopicGroup(u32 topic)
{
    if (topic < 33) {
        for (s32 i = 0; i < REQUEST_TOPIC_GROUP_NUM; i++) {
            if (static_cast<s32>(topic) < s_RequestTopicLimits[i]) {
                return i;
            }
        }
    }
    return REQUEST_TOPIC_GROUP_NUM;
}
} // namespace

// (true unless the topic is of group 5 with an item unk_0x6C and the time is still before 18:00 of the day of unk_0x0
// (with unk_0xA 4 a day later))
// 0x00758858
bool Func758858(SvPlayerUnk8D84* data, const SvTime* time)
{
    if (GetRequestTopicGroup(data->unk_0x8) != 5 || data->unk_0x6C.IsEmpty()) {
        return true;
    }
    SvTime limit = data->time;
    time::SvTimeNormalize(&limit);
    time::SvTimeAdd(&limit, 0, 18, 0, 0);
    if (data->unk_0xA == 4) {
        time::SvTimeAdd(&limit, 1, 0, 0, 0);
    }
    const nn::fnd::DateTimeParameters limitDate = time::SvTimeToParameters(&limit);
    const nn::fnd::DateTimeParameters date = time::SvTimeToParameters(time);
    return Func2FB6DC(date, limitDate);
}

// 0x00758A74
SvNpcRef* SvPlayerUnk8D84::GetMini(u32 index)
{
    return &mini1 + index;
}

// 0x00759120
bool SvMail::Func759120() const
{
    return (letterFlag & 7) == 0;
}

// 0x00759E00
bool SvShopZakka::IsEarlyBirdOrdinance() const
{
    return GetGardenPlus()->data.townData.townFlags.earlyBirdOrdinance;
}

// 0x00759E24 (name is ours)
bool SvShopZakka::IsNightOwlOrdinance() const
{
    return GetGardenPlus()->data.townData.townFlags.nightOwlOrdinance;
}

// (the attached item and its appearance (bits 3..4 of letterFlag) are set; the original falls through into Func769190
// with the item: true when the item is wrapped)
// 0x00769154
bool SvMail::Func769154(const SvFgName& item, u32 value)
{
    attachedItem = item;
    letterFlag = (letterFlag & ~0x18) | ((value << 3) & 0x18);
    return Func769190(&item);
}

// (the item is wrapped: bits 13..14 of the name are 2)
// 0x00769190
bool Func769190(const SvFgName* item)
{
    return (item->id & 0x6000) == 0x4000;
}

// (copy in the shared area) the value of the time; none or 0 give the first time
// 0x0075A680
s64 time::SvTimeGetValue(const SvTime* time)
{
    const s64 value = time->value;
    if (value == SvTime::NONE || value == 0) {
        return GetFirstTime();
    }
    return value;
}

// (the comparison of Func2FD4D8 of another time with the time; with a, both are normalized by Func308EF0 first)
// 0x0075A408
s32 Func75A408(const SvTime* time, s64 other, s32 a, s32 b)
{
    if (a != 0) {
        SvTime timeA(time::SvTimeGetValue(time));
        SvTime timeB(other);
        nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&timeA);
        time::Func308EF0(&date);
        timeA = SvTime(time::ToTime(date));
        date = time::SvTimeToParameters(&timeB);
        time::Func308EF0(&date);
        timeB = SvTime(time::ToTime(date));
        const nn::fnd::DateTimeParameters dateA = time::SvTimeToParameters(&timeA);
        const nn::fnd::DateTimeParameters dateB = time::SvTimeToParameters(&timeB);
        return time::Func2FD4D8(&dateB, &dateA, b);
    }
    const nn::fnd::DateTimeParameters dateB = time::ToParameters(other);
    const nn::fnd::DateTimeParameters dateA = time::SvTimeToParameters(time);
    return time::Func2FD4D8(&dateB, &dateA, b);
}

// (the seconds from the time to now)
// 0x0075A580
s64 Func75A580(const SvTime* time, u32 a)
{
    const nn::fnd::DateTimeParameters now = time::ToParameters(time::GetNow());
    const nn::fnd::DateTimeParameters date = time::SvTimeToParameters(time);
    return time::GetDifferenceInSeconds(now, date, a);
}

// (Func751014 with the date of the time)
// 0x0075A6C8
bool Func75A6C8(const SvTime* time, s32 a)
{
    const nn::fnd::DateTimeParameters date = time::SvTimeToParameters(time);
    return Func751014(&date, a);
}

// ---------------------------------------------------------------------------------------------------------------------
// Items

namespace {
// (inline) the kind of the parameters of the item is kind (false without parameters or for a kind of KIND_END or more)
DECOMP_ALWAYS_INLINE bool IsParamKind(const SvFgName* item, u8 kind)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    return entry != NULL && entry->kind < item::KIND_END && entry->kind == kind;
}

// (inline) the group of the parameters of the item is group (false without parameters)
DECOMP_ALWAYS_INLINE bool IsParamGroup(const SvFgName* item, u8 group)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    return entry != NULL && entry->group < item::GROUP_NUM && entry->group == group;
}

// (inline) item::GetIndex
DECOMP_ALWAYS_INLINE s32 GetIndexInline(const SvFgName& item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(item);
    if (entry == NULL) {
        return -1;
    }
    const u8 kind = entry->kind < item::KIND_END ? entry->kind : static_cast<u8>(item::KIND_DEFAULT);
    return (item.id & ~0x8000) - Func5360A8(kind)->first;
}

} // namespace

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

// (the parameters of the item have a furniture kind and a remake entry 1..607)
// 0x007694C0
bool SvFgName::Func7694C0() const
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*this);
    if (entry == NULL || !Func749394(entry)) {
        return false;
    }
    const u16 remakeIndex = item::GetParamItemEntry(*this)->remakeIndex;
    return remakeIndex < 608 && remakeIndex != 0;
}

// (the single fruit of a basket of fruit: the same index in the kind KIND_FRUIT / KIND_GOOD_FRUIT; NAME_EMPTY for other
// items)
// 0x0076A3EC
u16 Func76A3EC(SvFgName item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(item);
    if (entry != NULL && entry->kind < item::KIND_END) {
        u8 fruitKind;
        switch (entry->kind) {
        case item::KIND_MT_FRUIT:
            fruitKind = item::KIND_FRUIT;
            break;
        case item::KIND_GOOD_MT_FRUIT:
            fruitKind = item::KIND_GOOD_FRUIT;
            break;
        default:
            return SvFgName::NAME_EMPTY;
        }
        const s32 index = GetIndexInline(item);
        const ItemNameRange* range = Func5360A8(fruitKind);
        if (static_cast<u32>(index) < range->count) {
            return range->first + index;
        }
    }
    return SvFgName::NAME_EMPTY;
}

// (the price Re-Tail pays for the item: a quarter of the price (-100 for fakes), with value twice that for a premium item,
// with the Bell Boom ordinance 6/5 of it except for turnips and the group 115)
// 0x0076A6D0
s32 Func76A6D0(const SvFgName* item, u32 value)
{
    s32 price = GetItemPrice(item);
    if (IsParamKind(item, item::KIND_FAKE_PICTURE) || IsParamKind(item, item::KIND_FAKE_SCULPTURE)) {
        price = -100;
    } else if (price > 0) {
        price /= 4;
    }
    if (value != 0 && IsReTailPremiumItem(&GetGardenPlus()->data.townData.shops.reTail, item)) {
        return price * 2;
    }
    if (IsParamKind(item, item::KIND_KABU) || IsParamGroup(item, item::GROUP_HALLOWEEN_MASKS)) {
        return price;
    }
    if (GetGardenPlus()->data.townData.townFlags.bellBoomOrdinance) {
        price = price * 6 / 5;
    }
    return price;
}

// 0x0076A85C (name is ours)
bool SvFgName::CanBeInInventory() const
{
    if ((id & 0x6000) == 0x4000) {
        return true;
    }
    const item::KindParamEntry* entry = item::GetKindParamEntry(*this);
    return entry != NULL && (entry->flags1 & 0x10);
}

// (the parameters of the item have a furniture kind and Func749310 holds)
// 0x0076BFD8
bool Func76BFD8(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL || !Func749394(entry)) {
        return false;
    }
    return Func749310(item::GetParamItemEntry(*item));
}

// (the item is a premium item of Re-Tail: one of the first GetReTailPremiumItemNum premium items has the same kind (for
// clothes, furniture, gyroids, songs, umbrellas and ores) or the same name; an unrefined ore matches a premium ore)
// 0x00718644 (name is ours)
bool IsReTailPremiumItem(const SvReTailShop* shop, const SvFgName* item)
{
    const s32 num = GetReTailPremiumItemNum();
    switch (item->GetKind()) {
    case item::KIND_RUDE_ORE:
        for (s32 i = 0; i < num; i++) {
            const SvFgName* premium = &shop->premiumItems[i];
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
            const SvFgName* premium = &shop->premiumItems[i];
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
            const SvFgName* premium = &shop->premiumItems[i];
            if (premium->IsEmpty()) {
                continue;
            }
            u16 name = GetFgNameId(item);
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
} // namespace

// (only called by the CRO modules) the first slot of Re-Tail with the sold-out sign (-1: none)
// 0x0071888C (name is ours)
s32 FindReTailSoldOutSlot(const SvReTailShop* shop)
{
    for (u32 i = 0; i < 8; i++) {
        if (shop->items[i].GetKind() == item::KIND_SOLD_OUT_RECYCLE) {
            return i;
        }
    }
    return -1;
}

// (only called by the CRO modules; meaning of the values unknown) 97 in the dream town; in the hours 6..22 (early bird
// ordinance), 2..8 and 9..23 (night owl ordinance) or 9..22: 20 when the own player has not finished the first day,
// else -1; outside of them 15 (early bird), 16 (night owl) or 14
// 0x007188D4
s32 Func7188D4()
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return 97;
    }
    const s8 hour = time::GetCurrentDate()->hour;
    if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
        if (static_cast<u32>(hour - 6) < 17) {
            goto open;
        }
    } else if (GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance()) {
        if (static_cast<u32>(hour - 2) >= 7) {
            goto open;
        }
    } else if (static_cast<u32>(hour - 9) < 14) {
        goto open;
    }
    if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
        return 15;
    }
    return GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance() ? 16 : 14;
open:
    if (g_PlayerWork.own.pPlayer != NULL && !g_PlayerWork.own.pPlayer->playerFlags.finishedFirstDay) {
        return 20;
    }
    return -1;
}

// (only called by the CRO modules) the kind of a premium item of Re-Tail that matches by its kind (KIND_END: not
// counted, empty or matched by its name)
// 0x00718A30 (name is ours)
u32 GetReTailPremiumItemKind(const SvReTailShop* shop, s32 index)
{
    if (static_cast<s32>(GetReTailPremiumItemNum()) > index) {
        const SvFgName* item = &shop->premiumItems[index];
        if (!item->IsEmpty() && IsReTailKindMatched(item->GetKind())) {
            return item->GetKind();
        }
    }
    return item::KIND_END;
}

// (only called by the CRO modules) the slots of Re-Tail without the sold-out sign
// 0x00718B60 (name is ours)
s32 CountReTailItems(const SvReTailShop* shop)
{
    s32 count = 0;
    for (u32 i = 0; i < 8; i++) {
        if (shop->items[i].GetKind() != item::KIND_SOLD_OUT_RECYCLE) {
            count++;
        }
    }
    return count;
}

// (only called by the CRO modules) a premium item of Re-Tail that matches by its name (s_Empty: not counted or matched
// by its kind)
// 0x00718BA0 (name is ours)
SvFgName GetReTailPremiumNameItem(const SvReTailShop* shop, s32 index)
{
    if (static_cast<s32>(GetReTailPremiumItemNum()) > index) {
        const SvFgName* item = &shop->premiumItems[index];
        if (item->IsEmpty() || !IsReTailKindMatched(item->GetKind())) {
            return *item;
        }
    }
    return SvFgName::s_Empty;
}

// (only called by the CRO modules) the premium item of Re-Tail matches by its kind (the count is not checked)
// 0x00718CE4 (name is ours)
bool IsReTailPremiumKindItem(const SvReTailShop* shop, s32 index)
{
    const SvFgName* item = &shop->premiumItems[index];
    return !item->IsEmpty() && IsReTailKindMatched(item->GetKind());
}

// (only called by the CRO modules) the price of a slot of Re-Tail (0 for a slot from 8 on)
// 0x00718DA4 (name is ours)
u32 GetReTailItemPrice(const SvReTailShop* shop, u32 slot)
{
    if (slot >= 8) {
        return 0;
    }
    return shop->prices[slot].Get();
}

namespace {
// (inline) the fabric value of the item: the low ten bits of the flags (0 without a remake entry)
DECOMP_ALWAYS_INLINE u32 GetFabricValue(const SvFgName* item)
{
    if (!item->Func7694C0()) {
        return 0;
    }
    const u32 value = item->flags & 0x3FF;
    return value < 1024 ? value : 0;
}
} // namespace

// 0x0076CB50
u32 SvFgName::Func76CB50() const
{
    if (!Func7694C0()) {
        return ftr::FABRIC_KIND_NONE;
    }
    const u32 value = flags & 0x3FF;
    if (value >= 1024 || value == 0) {
        return ftr::FABRIC_KIND_NONE;
    }
    if (value <= 7) {
        return ftr::FABRIC_KIND_UNKNOWN_1;
    }
    if (value <= 700) {
        return ftr::FABRIC_KIND_TOPS;
    }
    return value < 976 ? ftr::FABRIC_KIND_DRESS : ftr::FABRIC_KIND_DESIGN;
}

// 0x0076D1C0 (name is ours)
u32 SvFgName::GetFabricIndex() const
{
    const u32 value = GetFabricValue(this);
    switch (Func76CB50()) {
    case ftr::FABRIC_KIND_UNKNOWN_1:
        return value;
    case ftr::FABRIC_KIND_TOPS:
        return value - 8;
    case ftr::FABRIC_KIND_DRESS:
        return value - 701;
    case ftr::FABRIC_KIND_DESIGN:
        return value - 976;
    default:
        return 0;
    }
}

// the museum room of the item (by the high two bits of the byte 0x1B of its parameters: the fish and sea creatures, the
// insects and the fossils in the three rooms of their gallery, the pictures and sculptures in the two of the art
// gallery); NAME_NONE for other items
// 0x0076CCA0 (name is ours)
stage::Name GetMuseumRoomOfItem(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry != NULL) {
        const u32 room = entry->unk_0x1B[0] >> 6;
        const u8 kind = entry->kind < item::KIND_END ? entry->kind : static_cast<u8>(item::KIND_DEFAULT);
        switch (kind) {
        case item::KIND_FISH:
        case item::KIND_DIVE_FISH:
            if (room < 3) {
                return static_cast<stage::Name>(stage::NAME_MUSEUM_FISH_0 + room);
            }
            break;
        case item::KIND_INSECT:
            if (room < 3) {
                return static_cast<stage::Name>(stage::NAME_MUSEUM_INSECT_0 + room);
            }
            break;
        case item::KIND_FOSSIL:
            if (room < 3) {
                return static_cast<stage::Name>(stage::NAME_MUSEUM_FOSSIL_0 + room);
            }
            break;
        case item::KIND_PICTURE:
        case item::KIND_SCULPTURE:
            if (room < 2) {
                return static_cast<stage::Name>(stage::NAME_MUSEUM_PICTURE_0 + room);
            }
            break;
        }
    }
    return stage::NAME_NONE;
}

namespace {
// (inline) an item of the kind (index 0..num-1) that is shown in the room has a donation
DECOMP_ALWAYS_INLINE bool HasDonationOfKindInRoom(const SvMuseum* museum, u8 kind, u32 num, u8 room)
{
    for (u32 i = 0; i < num; i++) {
        const SvFgName item = SvFgName::MakeOfKind(kind, i);
        if (GetMuseumRoomOfItem(&item) == room && museum->GetDonor(item) != 0) {
            return true;
        }
    }
    return false;
}
} // namespace

// 0x0076DEE0
bool SvMuseum::HasDonationInRoom(u8 room)
{
    if (room >= stage::NAME_MUSEUM_INSECT_0 && room < stage::NAME_MUSEUM_INSECT_0 + 3) {
        return HasDonationOfKindInRoom(this, item::KIND_INSECT, 72, room);
    }
    if (room >= stage::NAME_MUSEUM_FISH_0 && room < stage::NAME_MUSEUM_FISH_0 + 3) {
        return HasDonationOfKindInRoom(this, item::KIND_FISH, 72, room) ||
               HasDonationOfKindInRoom(this, item::KIND_DIVE_FISH, 30, room);
    }
    if (room >= stage::NAME_MUSEUM_FOSSIL_0 && room < stage::NAME_MUSEUM_FOSSIL_0 + 3) {
        return HasDonationOfKindInRoom(this, item::KIND_FOSSIL, 67, room);
    }
    if (room >= stage::NAME_MUSEUM_PICTURE_0 && room < stage::NAME_MUSEUM_PICTURE_0 + 2) {
        return HasDonationOfKindInRoom(this, item::KIND_PICTURE, 25, room) ||
               HasDonationOfKindInRoom(this, item::KIND_SCULPTURE, 8, room);
    }
    return false;
}

namespace {
// (inline; IsSameTownId 0x002FF684) the same town
DECOMP_ALWAYS_INLINE bool IsSameTownIdInline(const SvTownId* town, const SvTownId* other)
{
    return town->tid == other->tid && town->region == other->region &&
           std::memcmp(town->dataTownName, other->dataTownName, sizeof(town->dataTownName)) == 0;
}

// (inline) the same villager of the same towns
DECOMP_ALWAYS_INLINE bool IsSameNpcRef(const SvNpcRef* npc, const SvNpcRef* other)
{
    return npc->villagerId == other->villagerId && IsSameTownIdInline(&npc->townData1, &other->townData1) &&
           IsSameTownIdInline(&npc->townData2, &other->townData2);
}
} // namespace

// (the villager is mini1 (index 0), mini2 (1) or one of both (2) of unk_0x8D84 of the player; false if Func302050 or
// Func309DC8 does not hold)
// 0x0076EE94
bool Func76EE94(SvPlayer* player, const SvNpcRef* npc, s32 index)
{
    if (!Func302050(npc)) {
        return false;
    }
    SvPlayerUnk8D84* data = &player->unk_0x8D84;
    if (!Func309DC8(data)) {
        return false;
    }
    for (s32 i = 0; i < 2; i++) {
        if (index == 2 || index == i) {
            if (IsSameNpcRef(data->GetMini(static_cast<u8>(i)), npc)) {
                return true;
            }
        }
    }
    return false;
}

// (the item of a slot of a page of a holder of the dressers: three holders of six pages of ten items)
// 0x0076FEE0
const SvFgName* Func76FEE0(const SvFgName* dressers, u32 a, u32 b, u32 c)
{
    return &dressers[(a * 6 + b) * 10 + c];
}

// 0x0076FEF8 (name is ours; a copy of a header inline function in the original, no caller in code.bin)
// the number of empty slots of the dressers (180 items)
u32 CountEmptyDresserSlots(const SvFgName* dressers)
{
    u32 count = 0;
    for (u32 i = 0; i < 180; i++) {
        if (dressers[i].IsEmpty()) {
            count++;
        }
    }
    return count;
}

// 0x007D20C8
void Func7D20C8(u8 target, const ItemResultPayload* data)
{
    if (!netgame::IsMultiPlayer()) {
        return;
    }
#pragma pack(push, 1)
    struct Packet {
        u8 kind;
        ItemResultPayload payload;
    };
#pragma pack(pop)
    Packet packet;
    // (NpcPacketKind 18, not named yet)
    packet.kind = 18;
    packet.payload = *data;
    netgame::EnqueuePacket(netgame::PACKET_UNKNOWN_65, static_cast<netgame::PlayerNo>(target), &packet, sizeof(packet));
}
