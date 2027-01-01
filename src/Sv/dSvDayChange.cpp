#include "Sv/dSvDayChange.h"

#include "Other/dHelpers2F.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvTown.h"
#include "Npc/dNpcVillager.h"
#include "event/event_Extern.h"
#include <string.h>
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsGrowUp.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Sv/dSvFgNameExtern.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsSnowBallMgr.h"
#include "Bs/dBsSvMgr.h"
#include "Bs/dBsTimeBelWindow.h"
#include "event/event_Api.h"
#include "field/dFieldGrowth.h"
#include "field/dStrcMap.h"
#include "field/field_Extern.h"
#include "hha/dHha.h"
#include "Other/dRandomPlacer.h"
#include "Other/dTownMailSend.h"
#include "Player/dPlayerApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "netgame/netgame_Api.h"
#include "Other/dRegion.h"
#include "Sc/dScStageExtern.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvStrc.h"
#include "Sv/dSvTownFlags.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "weather/weather_Api.h"

// The ARM part of the day change (names are ours).

// 0x00954AAC
s8 g_IsDayChangeWhilePlaying;
// 0x0095D230
s32 g_BulletinBoardPostCount = -1;
// (its own static initializer 0x00785418 sets the seed 100 with Random::Init; GCC builds it at compile time)
// 0x00785418 (static initializer)
// 0x00953BEC
DayRandomProxy g_DayRandom(100);

// 0x002FD6C8 (name is ours)
void SeedDayRandom(const nn::fnd::DateTimeParameters* date, u32 salt)
{
    // (a rough day number: the months and days are added, not counted in days)
    const s32 day = date->day + date->month + (date->year * 365 + 31);
    SeedDayRandomRaw(GetGardenPlus()->data.townData.checksum + day + salt +
                     GetGardenPlus()->data.townData.townData1.tid);
    const s32 skips = (salt & 7) + 3;
    for (s32 i = 0; i < skips; i++) {
        g_DayRandom.GetF32();
    }
}

// 0x0062DABC (name is ours)
void EndDayChangeWhilePlaying()
{
    g_IsDayChangeWhilePlaying = 0;
}

// 0x0062DAD0 (name is ours)
void BeginDayChangeWhilePlaying()
{
    g_IsDayChangeWhilePlaying = 1;
}

// (meaning unknown; cleared by the day change when it runs after loading)
// 0x0094EDD3
u8 g_Unknown94EDD3;
// (the day change evaluates the town into it, Func2FAF88)
// 0x00A15B1C
TownEvaluation g_TownEvaluation;

// the Thumb part of the file
#pragma thumb

// The Thumb part of the day change (names are ours).

// 0x00114D18 (name is ours)
void UpdateDayChange(bool isWhilePlaying)
{
    time::SetFlagBit3();
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    SvTime now = Func31285C(&date);
    time::SvTimeNormalize(&now);
    const nn::fnd::DateTimeParameters today = time::SvTimeToParameters(&now);
    BsNpcMgr::Func69993C();
    SvTime saved = GetGardenPlus()->data.townData.dayInfo.savedTime;
    bool isFirst = false;
    nn::fnd::DateTimeParameters last;
    if (time::SvTimeIsValid(&saved)) {
        last = time::SvTimeToParameters(&saved);
    } else {
        // (the first day change of the town: no days passed)
        last = today;
        isFirst = true;
    }
    const s32 days = time::Func2FD4D8(&today, &last, true);
    SeedDayRandom(&last, 0x2239);
    if (isWhilePlaying) {
        BeginDayChangeWhilePlaying();
    }
    BeginBulletinBoardPostCount();
    Func103E34(isWhilePlaying, days, &today, &last, isFirst);
    UpdateFieldDay(isWhilePlaying, days, &today, &last, isFirst);
    Func103A18(isWhilePlaying, days, &today, &last);
    SortPostedBulletinBoardMessages();
    if (isWhilePlaying) {
        EndDayChangeWhilePlaying();
    }
    GetGardenData()->townData.dayInfo.savedTime = Func31285C(&today);
    GetGardenData()->townData.clock.ClearBeforeFirstDay();
    time::ClearFlagBit2();
    time::ClearFlagBit3();
}

// 0x00114E18 (name is ours)
void SeedDayRandomRaw(u32 seed)
{
    g_DayRandom.Init(seed);
}

// (the shells of the beach: one random of the shell blocks of the town (BsGrowUp::s_ShellBlockNum of them) gets one to
// three shells, then one of the 2 x 2 blocks of the lobby island)
// 0x00114E28 (name is ours)
void Func114E28()
{
    const s32 pick = Func2FC2EC(BsGrowUp::s_ShellBlockNum);
    s32 index = 0;
    for (s32 z = 0; z < 4; z++) {
        for (s32 x = 0; x < 5; x++) {
            if (!IsShellBlock(x + 1, z + 1, FIELD_NAME_TOWN)) {
                continue;
            }
            if (index == pick) {
                PlaceShells(FIELD_NAME_TOWN, x + 1, z + 1, 1, 3);
                PlaceShells(FIELD_NAME_LOBBY_ISLAND, Func2FC2EC(2) + 1, Func2FC2EC(2) + 1, 1, 3);
                return;
            }
            index++;
        }
    }
}

namespace {
// (inline) the town flags that the day change clears on a new day
inline bool IsDailyTownFlag(u32 id)
{
    switch (id) {
    case TOWN_FLAG_UNK_0x0_0:
    case TOWN_FLAG_UNK_0x1_3:
    case TOWN_FLAG_UNK_0x1_5:
    case TOWN_FLAG_UNK_0x1_6:
    case TOWN_FLAG_UNK_0x1_7:
    case TOWN_FLAG_UNK_0x2_5:
    case TOWN_FLAG_UNK_0x2_6:
    case TOWN_FLAG_UNK_0x2_7:
    case TOWN_FLAG_UNK_0x3_0:
    case TOWN_FLAG_UNK_0x3_1:
    case TOWN_FLAG_UNK_0x3_2:
    case TOWN_FLAG_UNK_0x3_3:
    case TOWN_FLAG_UNK_0x3_4:
    case TOWN_FLAG_UNK_0x3_5:
    case TOWN_FLAG_UNK_0x3_6:
    case TOWN_FLAG_UNK_0x3_7:
    case TOWN_FLAG_UNK_0x4_0:
    case TOWN_FLAG_UNK_0x4_1:
    case TOWN_FLAG_UNK_0x4_2:
    case TOWN_FLAG_UNK_0x4_3:
    case TOWN_FLAG_UNK_0x6_3:
    case TOWN_FLAG_UNK_0x7_2:
    case TOWN_FLAG_UNK_0xA_6:
    case TOWN_FLAG_OPEN_PUBLIC_WORK_PROJECT:
    case TOWN_FLAG_UNK_0xB_6:
    case TOWN_FLAG_UNK_0xB_7:
    case TOWN_FLAG_UNK_0xC_7:
    case TOWN_FLAG_UNK_0xD_1:
    case TOWN_FLAG_UNK_0xD_6:
    case TOWN_FLAG_UNK_0xE_0:
    case TOWN_FLAG_UNK_0xE_1:
    case TOWN_FLAG_UNK_0xE_4:
    case TOWN_FLAG_UNK_0xF_1:
    case TOWN_FLAG_UNK_0xF_6:
        return true;
    default:
        return false;
    }
}
} // namespace

// 0x00103E34 (name is ours)
void Func103E34(bool isWhilePlaying, s32 days, const nn::fnd::DateTimeParameters* today,
                const nn::fnd::DateTimeParameters* last, bool isFirst)
{
    GetGardenData()->townData.lostAndFound.ClearCommonAll();
    if (days > 0) {
        GetGardenData()->townData.dayInfo.AddDayPlayed();
    }
    weather::UpdateTownWeather();
    BsTimeBelWindow::ResetUnlessSaving();
    if (days > 0) {
        SvPlayerData* players = &GetGardenData()->players;
        for (u32 i = 0; i < 4; i++) {
            SvPlayer* player = players->Get(static_cast<u8>(i));
            if (player != NULL && player->playerInfo.IsValid()) {
                player->SendCampgroundOrders();
            }
        }
        if (days > 0) {
            DeliverLetterPool(*today);
        }
    }
    Func5D43A4();
    PostTownNotices(days, today);
    if (days != 0) {
        SvTownFlags& flags = GetGardenData()->townData.townFlags;
        for (u32 id = 0; id < TOWN_FLAG_NUM; id++) {
            if (IsDailyTownFlag(id)) {
                flags.SetValue(id, 0);
            }
        }
        flags.SetUnk_0x1_2(0);
        flags.SetUnk_0xE_0(static_cast<s8>(BsSvMgr::s_Unknown9516D4));
        if (!isWhilePlaying) {
            g_Unknown94EDD3 = 0;
        }
    }
    Func6BD164(&GetGardenData()->townData.museum, days);
    event::g_Unknown94EDF8 = 0;
    const nn::fnd::DateTimeParameters saved = time::GetSavedTime();
    event::Func58F2B4(today, &saved);
    event::Update(today, isWhilePlaying || days != 0, days != 0);
    event::Func58FA24(isWhilePlaying, today);
    Func27B07C(&GetGardenData()->players, days, today);
    Func24C7A4(days);
    Func5833B4();
    GetGardenData()->GetNpcData()->villagers.Func10F0AC(days, isWhilePlaying);
    Func2FC0DC(Func2FC0D0());
    GetGardenData()->strcData.UpdateTownTreeSize();
    UpdatePublicWorks(days);
    GetGardenData()->townData.shops.UpdateDay(days);
    PostClubLolOpenedNotice(days, today);
    Func2FAF88(&g_TownEvaluation);
    if (!isFirst) {
        Func2A77F8();
    }
}

namespace {
// (inlined in Func103A18) whether the item function is true for any unit of the town
inline bool IsAnyTownItem(bool (*func)(SvFgName*, void*, SvFgBlock*, s32, s32))
{
    SvTownMap* map = &GetGardenData()->townData.townMap;
    for (s32 blockZ = 0; blockZ < 4; blockZ++) {
        for (s32 blockX = 0; blockX < 5; blockX++) {
            SvFgBlock* block = map->Func2FAECC(blockX, blockZ);
            if (block == NULL) {
                continue;
            }
            SvFgName* item = block->GetFg(0, 0);
            for (s32 z = 0; z < 16; z++) {
                for (s32 x = 0; x < 16; x++, item++) {
                    if (func(item, NULL, block, x, z)) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
} // namespace

// 0x00103A18 (name is ours)
void Func103A18(bool isWhilePlaying, s32 days, const nn::fnd::DateTimeParameters* today,
                const nn::fnd::DateTimeParameters* last)
{
    if (BsGrowUp::s_Unknown953BAC != 0) {
        const bool isFound = IsAnyTownItem(Func105DE8);
        u16 count = 0;
        ForEachTownItem(Func105BF0, &count);
        if (count != 0) {
            GetGardenData()->townData.townFlags.SetUnk_0xF_7(1);
            ForEachTownItem(Func105BCC, NULL);
        }
        if ((count != 0 || isFound) && days == 0) {
            Func2FAF88(&g_TownEvaluation);
        }
        GetGardenData()->townData.dayInfo.unk_0xE = 0;
    }
    GetGardenData()->townData.shops.UpdateStock(0);
    if (days != 0) {
        Func2FAF88(&g_TownEvaluation);
    }
    UpdateGrassAndHouseRoomsDay(days, today, last, 0);
    hha::RecountFengShui(days);
    Func2A7220(&GetGardenData()->townData.weedingFlags, days, isWhilePlaying);
    Func27AAB0(&GetGardenData()->players, days, today);
    GetGardenData()->GetNpcData()->villagers.Func10EA0C(days, isWhilePlaying);
    BsNpcMgr::BuildWalkMap();
    GetGardenData()->townData.shops.UpdateTurnipWeek(today, last);
    GetGardenData()->townData.unk_0x1C7A8.Func32CE3C();
    GetGardenData()->townData.unk_0x1C7A8.fishingConvention.UpdateResults(days);
    GetGardenData()->townData.insectConvention.UpdateResults(days);
    PostEventNotices(days, today);
    GetGardenData()->townData.unk_0x1C7A8.fishingConvention.UpdateDaily();
    GetGardenData()->townData.insectConvention.UpdateDaily();
    BsSnowBallMgr::ClearSnowBallPlaces();
    BsSnowBallMgr::UpdateSnowmen(days);
    Func6144D4(&GetGardenData()->townData.unk_0x1DABE, days);
    Func5D4578(today, days);
    time::ClearBeforeFirstDayFlag();
    BsInsectFieldMgr::RequestAnts();
    BsInsectFieldMgr::RequestRafflesiaSearch();
    Func2D4CBC(&GetGardenData()->townData.unk_0x1DABC, days);
    SvTownFlags::UnlockQrMachine();
    // the turnips spoil when the day of the last turnip purchase has passed
    if (time::SvTimeIsValid(&GetGardenPlus()->data.townData.unk_0x1AE6E)) {
        const nn::fnd::DateTimeParameters now = *time::GetCurrentDate();
        if (!Func2FB6DC(now, time::SvTimeToParameters(&GetGardenPlus()->data.townData.unk_0x1AE6E))) {
            SpoilAllTurnips();
        }
    }
    if (days > 0) {
        SvTownFlags* flags = &GetGardenData()->townData.townFlags;
        if (g_TownEvaluation.overallRank != 0) {
            flags->SetUnk_0x4_7(0);
        } else {
            flags->AddUnk_0x4_7(days);
        }
        flags->AddUnk_0xB_1(-days);
        switch (flags->nextOrdinance) {
        case SvTownFlags::ORDINANCE_EARLY_BIRD:
            flags->SetEarlyBirdOrdinance(1);
            flags->SetNightOwlOrdinance(0);
            flags->SetBellBoomOrdinance(0);
            flags->SetBeautifulOrdinance(0);
            break;
        case SvTownFlags::ORDINANCE_NIGHT_OWL:
            flags->SetEarlyBirdOrdinance(0);
            flags->SetNightOwlOrdinance(1);
            flags->SetBellBoomOrdinance(0);
            flags->SetBeautifulOrdinance(0);
            break;
        case SvTownFlags::ORDINANCE_BELL_BOOM:
            flags->SetEarlyBirdOrdinance(0);
            flags->SetNightOwlOrdinance(0);
            flags->SetBellBoomOrdinance(1);
            flags->SetBeautifulOrdinance(0);
            break;
        case SvTownFlags::ORDINANCE_BEAUTIFUL:
            flags->SetEarlyBirdOrdinance(0);
            flags->SetNightOwlOrdinance(0);
            flags->SetBellBoomOrdinance(0);
            flags->SetBeautifulOrdinance(1);
            break;
        case SvTownFlags::ORDINANCE_NONE:
            flags->SetEarlyBirdOrdinance(0);
            flags->SetNightOwlOrdinance(0);
            flags->SetBellBoomOrdinance(0);
            flags->SetBeautifulOrdinance(0);
            break;
        }
        flags->SetUnk_0x2_4(0);
        SvPlayer* mayor = GetGardenData()->players.Get(0);
        if (mayor != NULL && mayor->playerFlags.mayorJobIntroduction) {
            flags->AddUnk_0x9_0(-days);
        }
    }
    // the turnips also spoil when a new week has begun
    if (days >= 7 || today->dayOfWeek < last->dayOfWeek) {
        SpoilAllTurnips();
    }
    GetGardenData()->townData.lostAndFound.AddRandomItems(days);
    Func27A698(GetGardenData()->strcData.GetDesignStands(), days);
    GetGardenData()->players.UpdateInitiatives(today);
    GetSharedData()->playerStats.UpdateEventValues(today);
    if (IsDayChangeWhilePlaying()) {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && player->playerFlags.unk_0x5_3 && !player->playerFlags.unk_0x31_5 &&
            PlayerSendInstructionManualMail(player)) {
            player->playerFlags.SetUnk_0x31_5(1);
        }
    }
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(i));
        if (player != NULL && player->playerFlags.unk_0x2B_4) {
            player->playerFlags.unk_0x31_7 = 1;
        }
    }
}

#pragma arm
