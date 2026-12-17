#pragma once

#include "decomp.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Item/item_InsectId.h"
#include "Other/dMuseumRoomList.h"

// The tables of the insects (src/Insect/dInsectData.cpp, generated from the original; names are ours). The parameters
// of the insects (g_InsectParams) are declared in Bs/dBsInsectFieldMgrExtern.h.

// the periods of the day of the spawn tables (GetInsectPeriod: by the hour)
enum InsectPeriod : u8
{
    INSECT_PERIOD_NIGHT = 0,      // 23:00 .. 3:59
    INSECT_PERIOD_MORNING = 1,    // 4:00 .. 7:59
    INSECT_PERIOD_DAY = 2,        // 8:00 .. 15:59
    INSECT_PERIOD_AFTERNOON = 3,  // 16:00 .. 16:59
    INSECT_PERIOD_EVENING = 4,    // 17:00 .. 18:59
    INSECT_PERIOD_LATE_EVENING = 5, // 19:00 .. 22:59
    INSECT_PERIOD_NUM = 6,
};

// the spawn tables of the town by the month (0: January) and the period (up to the entry with the total rate)
extern const BsInsectFieldMgr::SpawnEntry g_TownInsectSpawnTables[12][INSECT_PERIOD_NUM][33];
// the spawn tables of the island (0) and of the insect tours (by the kind of the tour, Func76FB7C)
extern const BsInsectFieldMgr::SpawnEntry g_IslandInsectSpawnTables[14][INSECT_PERIOD_NUM][31];
// the insects of the groups 1..13 of the tours (IsInsectOfTourGroup; group 1: the butterflies)
extern const bool g_TourInsectGroups[13][item::INSECT_ID_NUM];
// the contest points of the insects of the ranks 0..5 of a Bug-Off catch (ChooseContestInsect): at least / at most
extern const u32 g_ContestPointsMin[6];
extern const u32 g_ContestPointsMax[6];
// the exhibition rooms of the insects in the three parts of the museum (GetInsectMuseumRoomList)
extern const MuseumRoomList* g_InsectMuseumRoomLists[3];
