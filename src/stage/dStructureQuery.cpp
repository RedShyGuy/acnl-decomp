// Queries of the structures of the town (names are ours).

#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Other/dAddressBook.h"
#include "Other/dDayHelpers2.h"
#include "Other/dHelpers30.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvStrc.h"
#include "Sv/dSvTown.h"
#include "decomp.h"
#include "event/event_Extern.h"
#include "field/dFieldBuilderUtil.h"
#include "field/dStrcMap.h"
#include "field/field_Extern.h"
#include "stage/stage_Extern.h"
#include "weather/weather_Api.h"
#include <string.h>

// The tables of the structures (STRUCTURE_NUM entries each)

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

// the house of the player of each town slot
// 0x0088F4DC
const u8 g_PlayerHouseStructures[4] = {
    STRUCTURE_PLAYER_1_HOUSE, STRUCTURE_PLAYER_2_HOUSE, STRUCTURE_PLAYER_3_HOUSE, STRUCTURE_PLAYER_4_HOUSE,
};

// the variants of the train station and of the town hall
// 0x0088F4E0
const u8 g_StationStructures[4] = {
    STRUCTURE_STATION_CLASSIC, STRUCTURE_STATION_ZEN, STRUCTURE_STATION_FAIRY_TALE, STRUCTURE_STATION_MODERN,
};

// 0x0088F4E4
const u8 g_TownHallStructures[4] = {
    STRUCTURE_TOWN_HALL_CLASSIC, STRUCTURE_TOWN_HALL_ZEN, STRUCTURE_TOWN_HALL_FAIRY_TALE, STRUCTURE_TOWN_HALL_MODERN,
};

// the houses of the villagers (the villager of a house is structure - STRUCTURE_VILLAGER_1_HOUSE)
// 0x0088F4F4
const u8 g_VillagerHouseStructures[10] = {
    STRUCTURE_VILLAGER_1_HOUSE, STRUCTURE_VILLAGER_2_HOUSE, STRUCTURE_VILLAGER_3_HOUSE, STRUCTURE_VILLAGER_4_HOUSE,
    STRUCTURE_VILLAGER_5_HOUSE, STRUCTURE_VILLAGER_6_HOUSE, STRUCTURE_VILLAGER_7_HOUSE, STRUCTURE_VILLAGER_8_HOUSE,
    STRUCTURE_VILLAGER_9_HOUSE, STRUCTURE_VILLAGER_10_HOUSE,
};

namespace {

// (inline) the first of the structures that the village book has (STRUCTURE_EMPTY_SPACE: none)
inline u8 FindVillageStructure(const u8* structures)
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

// 0x0030940C
bool IsStructurePlaced(u8 structure)
{
    s32 x = 0;
    s32 z = 0;
    if (GetGardenPlus()->data.townData.nextPwpToBuild.GetState() != 0 &&
        !GetGardenPlus()->data.townData.nextPwpToBuild.IsState4() &&
        GetGardenPlus()->data.townData.nextPwpToBuild.GetStrc()->GetId() == structure) {
        // the project of the structure is not built yet (the town hall, the station and the museum are moved)
        bool isMoved = false;
        if (IsTownHallStructure(structure)) {
            isMoved = true;
        }
        if (IsStationStructure(structure)) {
            isMoved = true;
        }
        if (structure != STRUCTURE_MUSEUM && !isMoved) {
            return false;
        }
    }
    return FindStructureUnit(&x, &z, structure);
}

// 0x00527BD4
bool FindStructureUnit(s32* x, s32* z, u32 structure)
{
    for (u32 i = 0; i < ADDRESS_BOOK_NUM; i++) {
        AddressBook* book = GetAddressBook(static_cast<u8>(i));
        const AddressBook::Iterator end = GetAddressBookEnd(book);
        const AddressBook::Iterator it = FindEntryIf(AddressBook::Iterator(book), end, EntryOfStructure(structure));
        if (it != end) {
            *x = it->unitX;
            *z = it->unitZ;
            return true;
        }
    }
    return false;
}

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

// 0x006CB77C (name is ours)
bool IsVillagerHouseStructure(u8 structure)
{
    for (u32 i = 0; i < 10; i++) {
        if (g_VillagerHouseStructures[i] == structure) {
            return true;
        }
    }
    return false;
}

// 0x006CB818
bool Func6CB818(u8 structure)
{
    return static_cast<u32>(structure - STRUCTURE_EXHIBITION_EAST_FIRST) <= 47;
}

// 0x006CB82C (name is ours)
bool IsPlayerHouseStructure(u8 structure)
{
    return structure == STRUCTURE_PLAYER_1_HOUSE || structure == STRUCTURE_PLAYER_2_HOUSE ||
           structure == STRUCTURE_PLAYER_3_HOUSE || structure == STRUCTURE_PLAYER_4_HOUSE;
}

// 0x006CB854 (name is ours)
bool IsPlayerHouseStructureOf(u8 structure, u32 townSlot)
{
    return g_PlayerHouseStructures[townSlot] == structure;
}

// (!weather::IsSnowCoverSeason())
// 0x006CC54C
bool Func6CC54C()
{
    return !weather::IsSnowCoverSeason();
}

// a villager house whose villager exists and has Func11B244
// 0x006CCABC
bool Func6CCABC(u8 structure)
{
    if (!IsVillagerHouseStructure(structure)) {
        return false;
    }
    const SvNpc* npc = static_cast<const SvNpc*>(
        event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, structure - STRUCTURE_VILLAGER_1_HOUSE));
    return npc != NULL && Func11B244(npc);
}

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
