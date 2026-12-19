#include "field/dStrcMap.h"

#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSnowBallMgrExtern.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "event/event_Api.h"
#include "Exhibition/dExhibitionEastBook.h"
#include "Exhibition/dExhibitionEntranceBook.h"
#include "Exhibition/dExhibitionNorthBook.h"
#include "Exhibition/dExhibitionOtherEastBook.h"
#include "Exhibition/dExhibitionOtherNorthBook.h"
#include "Exhibition/dExhibitionOtherWestBook.h"
#include "Exhibition/dExhibitionWestBook.h"
#include "field/dBgJmpData.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/dFieldQuery.h"
#include "field/dFieldRect.h"
#include "field/dStrcPlacer.h"
#include "field/field_Extern.h"
#include "netgame/netgame_Api.h"
#include "Other/dAutoCampBook.h"
#include "Other/dDemoActor.h"
#include "Other/dDowntownBook.h"
#include "Other/dEventBook.h"
#include "Other/dHeapInit.h"
#include "Other/dLobbyIslandBook.h"
#include "Other/dPWorkDeleteList.h"
#include "Other/dStrcDataMgr.h"
#include "Other/dTourIslandBook.h"
#include "Other/dVillageBook.h"
#include "Other/dVillageSpBook.h"
#include "sead/seadNew.h"
#include "sead/seadRandom.h"
#include "Sound/sound_Extern.h"
#include "stage/dTransitionMgr.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvStrc.h"
#include "Sv/dSvTown.h"

// The structures of the fields: the address books, the maps of their units and the structures in the save data (game
// code 0x00240240..0x00244584; all names are ours). The globals of the file lie at 0x00958234.. and 0x00AB8DE4.. (the static
// initializer 0x00798C1C builds them together with the globals of other files).

// 0x00AB8DE4
sead::CheckedArray<StrcUnitMap*, STRC_UNIT_MAP_NUM> s_pStrcUnitMaps;
// 0x00AB8E2C
u8 s_StructureCounts[STRUCTURE_EMPTY_SPACE + 1];
// 0x00958235
Unknown958235 g_Unknown958235;

namespace {
// (inline) GetAddressBook: the original inlines it in this file (except in ResetTownJmpUnits, which calls the copy)
DECOMP_ALWAYS_INLINE AddressBook* GetBook(u32 id)
{
    if (id < ADDRESS_BOOK_NUM) {
        return AddressBook::s_pBooks[id];
    }
    return AddressBook::s_pBooks[0];
}

// the map of its own of the current stage (SetupStageStrcUnitMap)
// 0x00958238
StrcUnitMap* s_pOwnStrcUnitMap;

// (inline) the book of the structures of a stage (false: the stage has none)
DECOMP_ALWAYS_INLINE bool GetStageBook(u32* book, stage::Name stage)
{
    if (stage::IsKind(stage::KIND_VILLAGE, stage)) {
        *book = ADDRESS_BOOK_VILLAGE;
    } else if (stage == stage::NAME_DOWNTOWN) {
        *book = ADDRESS_BOOK_DOWNTOWN;
    } else if (stage::IsKind(stage::KIND_ISLAND, stage)) {
        *book = ADDRESS_BOOK_LOBBY_ISLAND;
    } else if (stage::IsKind(stage::KIND_TOUR, stage)) {
        *book = ADDRESS_BOOK_TOUR_ISLAND;
    } else if (stage == stage::NAME_EXHIBITION_ENTRANCE) {
        *book = ADDRESS_BOOK_EXHIBITION_ENTRANCE;
    } else if (stage == stage::NAME_EXHIBITION_NORTH) {
        *book = ADDRESS_BOOK_EXHIBITION_NORTH;
    } else if (stage == stage::NAME_EXHIBITION_EAST) {
        *book = ADDRESS_BOOK_EXHIBITION_EAST;
    } else if (stage == stage::NAME_EXHIBITION_WEST) {
        *book = ADDRESS_BOOK_EXHIBITION_WEST;
    } else if (stage::IsKind(stage::KIND_AUTO_CAMP, stage)) {
        *book = ADDRESS_BOOK_AUTO_CAMP;
    } else {
        return false;
    }
    return true;
}

// (inline) the entry of a book with the index (false: none; entry stays)
DECOMP_ALWAYS_INLINE bool FindEntryOfIndex(AddressBook* book, s32 index, AddressBook::Entry* entry)
{
    const AddressBook::Iterator it = FindEntryIf(book, EntryOfIndex(index));
    if (it != GetAddressBookEnd(book)) {
        *entry = *it;
        return true;
    }
    return false;
}

// (inline) the entries of a book are put into a map
DECOMP_ALWAYS_INLINE void RegisterBook(AddressBook* book, u32 map)
{
    const AddressBook::Iterator end = GetAddressBookEnd(book);
    for (AddressBook::Iterator it(book); it != end; ++it) {
        RegisterStrcUnits(map, it->unitX, it->unitZ, it->structure, it->index);
    }
}

// (inline) the units of the entries of a book are put into the jump data of a field
DECOMP_ALWAYS_INLINE void ApplyBookUnits(AddressBook* book, FieldName field, bool isPlaced)
{
    const AddressBook::Iterator end = GetAddressBookEnd(book);
    for (AddressBook::Iterator it(book); it != end; ++it) {
        const Vector2i unit(it->unitX, it->unitZ);
        Func5282E0(&unit, it->structure, field, isPlaced);
    }
}

// (inline) the units of the entries of a book by their index (Get) are put into the jump data of the current field
DECOMP_ALWAYS_INLINE void ApplyBookUnitsByIndex(AddressBook* book, bool isPlaced)
{
    const u32 num = book->GetNum();
    for (u32 i = 0; i < num; i++) {
        const AddressBook::Entry entry = book->Get(i);
        const Vector2i unit(entry.unitX, entry.unitZ);
        Func5282E0(&unit, entry.structure, FIELD_NAME_CURRENT, isPlaced);
    }
}

// (inline) the entry of a book at the unit (the end if none)
DECOMP_ALWAYS_INLINE AddressBook::Iterator FindEntryAt(AddressBook* book, s32 x, s32 z)
{
    const AddressBook::Iterator end = GetAddressBookEnd(book);
    for (AddressBook::Iterator it(book); it != end; ++it) {
        if (x == it->unitX && z == it->unitZ) {
            return it;
        }
    }
    return end;
}

// (inline) the book has an entry of the structure
DECOMP_ALWAYS_INLINE bool ContainsStructure(AddressBook* book, u8 structure)
{
    const AddressBook::Iterator end = GetAddressBookEnd(book);
    for (AddressBook::Iterator it(book); it != end; ++it) {
        if (structure == it->structure) {
            return true;
        }
    }
    return false;
}

// (inline) the public works project of the town
DECOMP_ALWAYS_INLINE SvPwpProject* GetProject()
{
    return &GetGardenPlus()->data.townData.nextPwpToBuild;
}

// (inline) the units of the town around unit get the units of the ground again where the structure file has a unit
// (data: the units of the structure at the center of the file; offset: the first unit of rect relative to unit)
DECOMP_ALWAYS_INLINE void RestoreGroundUnits(Field* field, const FieldRect& rect, const Vector2i& unit, const StrcFileData* data,
                               bool isTestedInData)
{
    Vector2i block;
    Vector2i local;
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        block = FdInfo::ToBlock(*it);
        local = FdInfo::ToLocalUnit(*it);
        BgInfo* bg = field->GetBg(block.x, block.y);
        if (bg == NULL) {
            continue;
        }
        const JmpUnit* units = BgJmpData::GetInstance()->GetOutdoorUnits(bg->GetName());
        if (units == NULL) {
            continue;
        }
        const JmpUnit& ground = units[local.y * UNIT_BASE_NUM + local.x];
        if (isTestedInData) {
            const JmpUnit& part = data->units[(*it).y - unit.y + StrcFileData::CENTER]
                                             [(*it).x - unit.x + StrcFileData::CENTER];
            if (part.GetAttributeInline() == FIELD_ATTRIBUTE_UNKNOWN_00) {
                continue;
            }
        } else if (ground.GetAttributeInline() == FIELD_ATTRIBUTE_UNKNOWN_00) {
            continue;
        }
        JmpBlock* jmpBlock = field->GetJmpBlock(block.x, block.y);
        if (jmpBlock != NULL) {
            jmpBlock->SetUnit(local.x, local.y, ground);
        }
    }
}

// (inline) the other section of the Happy Home Showcase of a section book (false: the book is no section)
DECOMP_ALWAYS_INLINE bool GetOtherExhibitionBook(u32* other, u32 book)
{
    switch (book) {
    case ADDRESS_BOOK_EXHIBITION_NORTH:
        *other = ADDRESS_BOOK_EXHIBITION_OTHER_NORTH;
        return true;
    case ADDRESS_BOOK_EXHIBITION_EAST:
        *other = ADDRESS_BOOK_EXHIBITION_OTHER_EAST;
        return true;
    case ADDRESS_BOOK_EXHIBITION_WEST:
        *other = ADDRESS_BOOK_EXHIBITION_OTHER_WEST;
        return true;
    default:
        return false;
    }
}

// (BuildTownStructure; std::for_each over the units of the new structure) the structures under a new structure are taken
// away
struct RemoveUnderFunctor {
    RemoveUnderFunctor(s32 x, s32 z, u8 structure)
        : origin(x - StrcFileData::CENTER, z - StrcFileData::CENTER), data(NULL)
    {
        if (IsPlayerHouseStructure(structure)) {
            data = strcdata::StrcDataMgr::GetInstance()->GetPlayerHouseData(structure);
        } else if (Func5CAF84(structure) || Func5CB000(structure)) {
            data = strcdata::StrcDataMgr::GetInstance()->GetPlanData(structure);
        }
    }

    void operator()(const Vector2i& unit) const
    {
        if (data == NULL) {
            return;
        }
        const Vector2i offset = unit - origin;
        JmpUnit part;
        part = reinterpret_cast<const StrcFileData*>(data)->units[offset.y][offset.x];
        if (part.GetAttributeInline() == FIELD_ATTRIBUTE_UNKNOWN_00) {
            return;
        }
        const AddressBook::Entry entry = GetStrcEntryAt(unit.x, unit.y, STRC_UNIT_MAP_TOWN);
        const u8 structure = entry.structure;
        if (structure >= STRUCTURE_EMPTY_SPACE || !Func6CCE54(entry.unitX, entry.unitZ, structure)) {
            return;
        }
        RemoveTownStructureAt(entry.unitX, entry.unitZ);
        const SvTownDataUnk1AE90* removed = &GetGardenPlus()->data.townData.unk_0x1AE90;
        if (removed->HasStructure() && GetGardenPlus()->data.townData.unk_0x1AE90.strc.xCoord == entry.unitX &&
            GetGardenPlus()->data.townData.unk_0x1AE90.strc.yCoord == entry.unitZ &&
            GetGardenPlus()->data.townData.unk_0x1AE90.strc.GetId() == structure) {
            GetGardenData()->townData.unk_0x1AE90.Clear();
        }
        if (GetProject()->IsState4() && GetProject()->strcs.xCoord == entry.unitX &&
            GetProject()->strcs.yCoord == entry.unitZ && GetProject()->strcs.GetId() == structure) {
            GetGardenData()->townData.nextPwpToBuild.Clear();
        }
    }

    Vector2i origin;
    const u8* data;
};
} // namespace

// 0x00240240 (name is ours)
AddressBook::Entry GetStrcEntryAt(s32 x, s32 z, u32 map)
{
    AddressBook::Entry entry;
    entry.Clear();
    StrcUnitMap* unitMap = s_pStrcUnitMaps[map];
    const s32 index = unitMap != NULL ? unitMap->Get(x, z) : 0;
    u32 book;
    switch (map) {
    case STRC_UNIT_MAP_TOWN:
        book = ADDRESS_BOOK_VILLAGE;
        break;
    case STRC_UNIT_MAP_LOBBY_ISLAND:
        book = ADDRESS_BOOK_LOBBY_ISLAND;
        break;
    case STRC_UNIT_MAP_TOUR:
        book = ADDRESS_BOOK_TOUR_ISLAND;
        break;
    case STRC_UNIT_MAP_STAGE:
        if (!GetStageBook(&book, stage::GetCurrent())) {
            return entry;
        }
        break;
    default:
        return entry;
    }
    if (FindEntryOfIndex(GetBook(book), index, &entry)) {
        return entry;
    }
    u32 other;
    if (book == ADDRESS_BOOK_VILLAGE) {
        AddressBook* events = GetBook(ADDRESS_BOOK_EVENT);
        if (events->GetNum() != 0) {
            FindEntryOfIndex(events, index, &entry);
        }
    } else if (GetOtherExhibitionBook(&other, book)) {
        FindEntryOfIndex(GetBook(other), index, &entry);
    }
    return entry;
}

// 0x00240574 (name is ours)
bool GetStructureUnitPosition(nn::math::VEC3_* position, u32 structure)
{
    s32 x = 0;
    s32 z = 0;
    if (!FindStructureUnit(&x, &z, structure)) {
        return false;
    }
    nn::math::VEC3* result = static_cast<nn::math::VEC3*>(position);
    FdInfo::ToCenterWorld(result, x, z);
    result->y = FdInfo::GetBgHeight(*result, FIELD_NAME_CURRENT);
    return true;
}

// 0x002405CC (name is ours)
StrcUnitMap* GetStrcUnitMap(u32 map)
{
    return s_pStrcUnitMaps[map];
}

// 0x002405E4 (name is ours)
u8 GetStructureOfActorId(u32 actorId, u32 map)
{
    if (IsStructureActorId(actorId)) {
        const u16 index = actorId;
        const AddressBook::Entry entry = GetStrcEntryAt((index & 0xFF00) >> 8, index & 0xFF, map);
        if (entry.structure < STRUCTURE_EMPTY_SPACE) {
            return entry.structure;
        }
    }
    return STRUCTURE_EMPTY_SPACE;
}

// 0x0024063C (name is ours)
s32 GetStrcEntryIndexAt(s32 x, s32 z, u32 map)
{
    StrcUnitMap* unitMap = s_pStrcUnitMaps[map];
    if (unitMap == NULL) {
        return 0;
    }
    return unitMap->Get(x, z);
}

// 0x0024066C (name is ours)
u32 GetBridgeDesign(u32 structure)
{
    u32 design = 6;
    if (IsBridgeStructure(structure)) {
        switch (structure - STRUCTURE_BRIDGE_FIRST) {
        case 0:
        case 1:
        case 2:
        case 3:
            design = 0;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            design = 1;
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            design = 2;
            break;
        case 12:
        case 13:
        case 14:
        case 15:
            design = 3;
            break;
        case 16:
        case 17:
        case 18:
        case 19:
            design = 4;
            break;
        case 20:
        case 21:
        case 22:
        case 23:
            design = 5;
            break;
        }
    }
    return design;
}

// 0x00240728 (name is ours)
Unknown958235* GetUnknown958235()
{
    return &g_Unknown958235;
}

// 0x00240734 (name is ours)
s32 GetStructureBuildState(s32 nameNumber)
{
    AddressBook* village = GetBook(ADDRESS_BOOK_VILLAGE);
    const AddressBook::Iterator end = GetAddressBookEnd(village);
    for (AddressBook::Iterator it(village); it != end; ++it) {
        if (GetStructureNameNumber(it->structure) == nameNumber) {
            return 2;
        }
    }
    if (GetProject()->unk_0x2 != 0 && !GetProject()->IsState4() &&
        GetStructureNameNumber(GetProject()->strcs.GetId()) == nameNumber) {
        return 1;
    }
    return 0;
}

// 0x00240868 (name is ours)
void ResetEventStructures()
{
    SvStrcData& strcData = GetGardenData()->strcData;
    strcData.ClearEventPwps();
    Vector2i block;
    Func6FB074(&block.x, &block.y);
    const Vector2i unit = FdInfo::ToUnit(block, Vector2i::Zero());
    strcData.AddEventPwp(STRUCTURE_DREAM_WORLD_BED, unit.x + 8, unit.y + 12);
    strcData.AddEventPwp(STRUCTURE_LLOID, unit.x + 5, unit.y + 12);
    AddressBook* village = GetBook(ADDRESS_BOOK_VILLAGE);
    const AddressBook::Iterator tent = FindEntryIf(AddressBook::Iterator(village), GetAddressBookEnd(village),
                                                   EntryOfStructure(STRUCTURE_CAMPERS_TENT));
    if (tent != GetAddressBookEnd(village)) {
        GetGardenData()->strcData.GetStrc(tent->index)->ReplaceId(STRUCTURE_CAMPSITE);
    }
    const AddressBook::Iterator boat = FindEntryIf(AddressBook::Iterator(village), GetAddressBookEnd(village),
                                                   EntryOfStructure(STRUCTURE_KAPPNS_BOAT));
    if (boat != GetAddressBookEnd(village)) {
        strcData.RemoveStrc(boat->structure, boat->unitX, boat->unitZ);
    }
}

// 0x00240A6C (name is ours)
bool IsProjectStructureAt(s32 x, s32 z, u8 structure)
{
    bool result = false;
    if ((GetProject()->unk_0x2 == 1 || GetProject()->IsPaid()) && GetProject()->strcs.xCoord == x &&
        GetProject()->strcs.yCoord == z && GetProject()->strcs.GetId() == structure) {
        result = true;
    }
    return result;
}

// 0x00240B30 (name is ours)
u8 GetStructureCount(u32 structure)
{
    if (structure < STRUCTURE_EMPTY_SPACE + 1) {
        return s_StructureCounts[structure];
    }
    return 0;
}

// 0x00240B48 (name is ours)
// (armlink removed the body: a nop that falls into RemoveEventStructures)
void RemoveEventStructuresEntry()
{
    RemoveEventStructures();
}

// 0x00240B4C (name is ours)
void RemoveEventStructures()
{
    AddressBook* events = GetBook(ADDRESS_BOOK_EVENT);
    const AddressBook::Iterator end = GetAddressBookEnd(events);
    for (AddressBook::Iterator it(events); it != end; ++it) {
        const Vector2i unit(it->unitX, it->unitZ);
        const u8 structure = it->structure;
        Field* field = stage::GetField(FIELD_NAME_TOWN);
        if (field != NULL) {
            const s8* footprint = GetStructureFootprint(structure);
            const FieldRect rect =
                FieldRect(Vector2i(footprint[0], footprint[1]), Vector2i(footprint[2], footprint[3])) + unit;
            RestoreGroundUnits(field, rect, unit, NULL, false);
        }
        UnregisterStrcUnits(STRC_UNIT_MAP_TOWN, it->unitX, it->unitZ, it->structure);
    }
    GetGardenData()->strcData.ClearEventPwps();
}

// 0x00240E48 (name is ours)
void RemoveTownStructureOfKind(u8 structure)
{
    AddressBook* village = GetBook(ADDRESS_BOOK_VILLAGE);
    const AddressBook::Iterator it =
        FindEntryIf(AddressBook::Iterator(village), GetAddressBookEnd(village), EntryOfStructure(structure));
    if (it != GetAddressBookEnd(village)) {
        RemoveTownStructureAt(it->unitX, it->unitZ);
    }
}

// 0x00240EF8 (name is ours)
void PlaceEventStructures()
{
    RemoveEventStructures();
    SvStrcData& strcData = GetGardenData()->strcData;
    Vector2i block;
    Func6FB074(&block.x, &block.y);
    const Vector2i unit = FdInfo::ToUnit(block, Vector2i::Zero());
    // (the meaning of the values of Func58EE68 is unknown: 0 Katrina, 4 Redd)
    switch (event::Func58EE68()) {
    case 0:
        strcData.AddEventPwp(STRUCTURE_KATRINAS_TENT, unit.x + 11, unit.y + 11);
        break;
    case 4:
        strcData.AddEventPwp(STRUCTURE_REDDS_TENT, unit.x + 11, unit.y + 11);
        break;
    }
    switch (event::GetActiveSpecialEventId()) {
    case event::EVENT_ID_FISHING_TOURNEY:
        strcData.AddEventPwp(STRUCTURE_CHIPS_TENT, unit.x + 11, unit.y + 11);
        break;
    case event::EVENT_ID_BUG_OFF:
        strcData.AddEventPwp(STRUCTURE_NATS_TENT, unit.x + 11, unit.y + 11);
        break;
    case event::EVENT_ID_HARVEST_FESTIVAL:
        strcData.AddEventPwp(STRUCTURE_FRANKLINS_TABLE, unit.x + 11, unit.y + 11);
        break;
    case event::EVENT_ID_FESTIVALE:
        strcData.AddEventPwp(STRUCTURE_PAVES_DANCE_STAGE, unit.x + 11, unit.y + 11);
        break;
    case event::EVENT_ID_COUNTDOWN:
        strcData.AddEventPwp(STRUCTURE_REDDS_STAND, unit.x + 11, unit.y + 12);
        strcData.AddEventPwp(STRUCTURE_COUNTDOWN_BOARD, unit.x + 5, unit.y + 11);
        break;
    case event::EVENT_ID_FIREWORKS_SHOW:
        strcData.AddEventPwp(STRUCTURE_REDDS_STAND, unit.x + 11, unit.y + 12);
        break;
    }
    const u8 standee = Func3335F0(Func30BA74());
    if (standee != STRUCTURE_EMPTY_SPACE) {
        strcData.AddEventPwp(standee, unit.x + 4, unit.y + 10);
    }
    AddressBook* events = GetBook(ADDRESS_BOOK_EVENT);
    const AddressBook::Iterator end = GetAddressBookEnd(events);
    for (AddressBook::Iterator it(events); it != end; ++it) {
        const Vector2i entryUnit(it->unitX, it->unitZ);
        Func5282E0(&entryUnit, it->structure, FIELD_NAME_TOWN, true);
        RegisterStrcUnits(STRC_UNIT_MAP_TOWN, it->unitX, it->unitZ, it->structure, it->index);
    }
}

// 0x0024123C (name is ours)
void PlaceVillagerHouses(u32 num, sead::Random* random)
{
    u32 i = 0;
    while (i < num) {
        const u8 structure = static_cast<u8>(STRUCTURE_VILLAGER_1_HOUSE + i);
        if (i <= 2) {
            if (i == 2) {
                // (the third house is placed again until it fits)
                if (g_StrcPlacer.PlaceInInnerBlock(structure, random)) {
                    i++;
                }
            } else {
                if (!g_StrcPlacer.PlaceApartFromVillagers(structure, random)) {
                    g_StrcPlacer.PlaceInInnerBlock(structure, random);
                }
                i++;
            }
        } else {
            if (random->getU32() % 100 < 40) {
                if (!g_StrcPlacer.PlaceInVillagerBlock(structure, random) &&
                    !g_StrcPlacer.PlaceDiagonalToVillagers(structure, random)) {
                    g_StrcPlacer.PlaceInInnerBlock(structure, random);
                }
            } else if (!g_StrcPlacer.PlaceApartFromVillagers(structure, random)) {
                g_StrcPlacer.PlaceInInnerBlock(structure, random);
            }
            i++;
        }
    }
}

// 0x002413A0 (name is ours)
u32 CountBuiltPublicWorks()
{
    AddressBook* village = GetBook(ADDRESS_BOOK_VILLAGE);
    u32 count = 0;
    AddressBook::Iterator end = GetAddressBookEnd(village);
    for (AddressBook::Iterator it(village); it != end; ++it) {
        if (IsBridgeStructure(it->structure)) {
            continue;
        }
        if (Func5CAF84(it->structure)) {
            count++;
            continue;
        }
        switch (it->structure) {
        case STRUCTURE_POLICE_STATION_MODERN:
        case STRUCTURE_POLICE_STATION_CLASSIC:
        case STRUCTURE_CAFE:
        case STRUCTURE_RESET_CENTER:
        case STRUCTURE_CAMPERS_TENT:
            count++;
            break;
        }
    }
    // (the first bridge is the one of a new town)
    u32 bridges = 0;
    end = GetAddressBookEnd(village);
    for (AddressBook::Iterator it(village); it != end; ++it) {
        if (IsBridgeStructure(it->structure)) {
            bridges++;
        }
    }
    if (bridges > 1) {
        count += bridges - 1;
    }
    if (GetTownHallStructure() != STRUCTURE_TOWN_HALL_CLASSIC) {
        count++;
    }
    if (GetStationStructure() != STRUCTURE_STATION_CLASSIC) {
        count++;
    }
    SvTownShops* shops = &GetGardenPlus()->data.townData.shops;
    const u8* dreamSuite = &shops->dreamSuiteUnlockStatus;
    if (dreamSuite != NULL && *dreamSuite != 0) {
        count++;
    }
    const u8* fortuneTeller = &shops->fortuneTellerUnlockStatus;
    if (fortuneTeller != NULL && *fortuneTeller != 0) {
        count++;
    }
    const u8* museumShop = &shops->museumShop.unlockState;
    if (museumShop != NULL && *museumShop == 1) {
        count++;
    }
    if (GetProject()->unk_0x2 == 1) {
        count--;
    }
    return count;
}

// 0x00241598 (name is ours)
u32 GetEntranceStructureActorId()
{
    const stage::Name previous = stage::GetPrevious();
    const stage::Name current = stage::GetCurrent();
    u8 structure;
    if (previous == stage::NAME_PLAYER_SELECT && current == stage::NAME_VILLAGE) {
        // (the house of the player who comes out of the title)
        structure = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
    } else {
        if (!stage::GetTransitionMgr()->m_IsToStructure) {
            return 0;
        }
        structure = stage::GetTransitionMgr()->m_Structure;
        if (stage::IsKind(stage::KIND_ISLAND_DEMO, current)) {
            return 0;
        }
        if (structure == STRUCTURE_EMPTY_SPACE) {
            structure = STRUCTURE_PLAYER_1_HOUSE;
        }
    }
    s32 x = 0;
    s32 z = 0;
    if (!FindStructureUnit(&x, &z, structure)) {
        return 0;
    }
    return DemoActor::MakeId(Func5CA378(structure), MakeStructureActorIndex(x, z));
}

// 0x0024167C (name is ours)
bool SetupStageStructures(stage::Name stage)
{
    if (stage::IsKind(stage::KIND_VILLAGE, stage) && netgame::GetNetgameType() != netgame::TYPE_DREAM) {
        AddressBook* village = GetBook(ADDRESS_BOOK_VILLAGE);
        const bool hasBoat = ContainsStructure(village, STRUCTURE_KAPPNS_BOAT);
        // the boat lies at the island storage bin
        const AddressBook::Iterator bin = FindEntryIf(AddressBook::Iterator(village), GetAddressBookEnd(village),
                                                      EntryOfStructure(STRUCTURE_ISLAND_STORAGE_BIN));
        const Vector2i offset(-1, 8);
        Vector2i unit(bin->unitX, bin->unitZ);
        unit += offset;
        if (BsNpcMgr::IsKappnUnlocked()) {
            if (!hasBoat) {
                PlaceTownStructure(unit.x, unit.y, STRUCTURE_KAPPNS_BOAT);
            }
        } else if (hasBoat) {
            RemoveTownStructureAt(unit.x, unit.y);
        }
    }
    if (stage::IsKind(stage::KIND_AUTO_CAMP, stage)) {
        static_cast<AutoCampBook*>(GetBook(ADDRESS_BOOK_AUTO_CAMP))->Setup(stage == stage::NAME_AUTO_CAMP_L);
    }
    ApplyStageStructureUnits();
    if (stage::IsKind(stage::KIND_EXHIBITION, stage)) {
        ClampFieldGrass(FdInfo::GetCurrentField());
    }
    return SetupStageStrcUnitMap(stage);
}

// 0x002418B8 (name is ours)
u32 CountStructuresInBlock(s32 blockX, s32 blockZ, u32 book)
{
    u32 count = 0;
    AddressBook* entries = GetBook(book);
    const AddressBook::Iterator end = GetAddressBookEnd(entries);
    for (AddressBook::Iterator it(entries); it != end; ++it) {
        if (Func5CAF84(it->structure)) {
            continue;
        }
        s32 x = 0;
        s32 z = 0;
        FdInfo::ToBlock(x, z, it->unitX, it->unitZ);
        if (blockX == x && blockZ == z) {
            count++;
        }
    }
    return count;
}

// 0x0024199C (name is ours)
u32 GetTownStructureAt(s32 x, s32 z)
{
    const u8 structure = GetStrcEntryAt(x, z, STRC_UNIT_MAP_TOWN).structure;
    if (structure >= STRUCTURE_EMPTY_SPACE) {
        return STRUCTURE_EMPTY_SPACE;
    }
    return structure;
}

// 0x002419D0 (name is ours)
bool SetupStageStrcUnitMap(stage::Name stage)
{
    if (stage::IsKind(stage::KIND_VILLAGE, stage)) {
        s_pStrcUnitMaps[STRC_UNIT_MAP_STAGE] = s_pStrcUnitMaps[STRC_UNIT_MAP_TOWN];
        return true;
    }
    if (stage::IsKind(stage::KIND_ISLAND, stage)) {
        s_pStrcUnitMaps[STRC_UNIT_MAP_STAGE] = s_pStrcUnitMaps[STRC_UNIT_MAP_LOBBY_ISLAND];
        return true;
    }
    if (stage::IsKind(stage::KIND_TOUR, stage)) {
        s_pStrcUnitMaps[STRC_UNIT_MAP_STAGE] = s_pStrcUnitMaps[STRC_UNIT_MAP_TOUR];
        return true;
    }
    sead::Heap* heap = HeapInit::s_pRealEstateHeap;
    if (heap == NULL) {
        return false;
    }
    StrcUnitMap* map = new (heap, 4) StrcUnitMap;
    s_pOwnStrcUnitMap = map;
    if (map == NULL) {
        return false;
    }
    s_pStrcUnitMaps[STRC_UNIT_MAP_STAGE] = map;
    map->Clear();
    u32 book;
    if (!GetStageBook(&book, stage)) {
        return true;
    }
    RegisterBook(GetBook(book), STRC_UNIT_MAP_STAGE);
    u32 other;
    if (GetOtherExhibitionBook(&other, book)) {
        RegisterBook(GetBook(other), STRC_UNIT_MAP_STAGE);
    }
    return true;
}

// 0x00241E2C (name is ours)
void RemoveTownStructureAt(s32 x, s32 z)
{
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return;
    }
    AddressBook* village = GetBook(ADDRESS_BOOK_VILLAGE);
    const AddressBook::Iterator it = FindEntryAt(village, x, z);
    if (it == GetAddressBookEnd(village)) {
        return;
    }
    const s32 entryX = it->unitX;
    const s32 entryZ = it->unitZ;
    const u8 structure = it->structure;
    if (Func5CAD4C(structure) == 12) {
        RemoveDesignStandAt(GetGardenData()->strcData.stands, entryX, entryZ);
    }
    const StrcFileData* data =
        reinterpret_cast<const StrcFileData*>(strcdata::StrcDataMgr::GetStructureOrPlanData(entryX, entryZ, structure));
    if (data == NULL) {
        return;
    }
    const Vector2i unit(x, z);
    const FieldRect local = BgInfo::GetLocalUnitRect();
    const FieldRect rect = (local - Vector2i(StrcFileData::CENTER, StrcFileData::CENTER)) + Vector2i(x, z);
    RestoreGroundUnits(field, rect, unit, data, true);
    UnregisterStrcUnits(STRC_UNIT_MAP_TOWN, it->unitX, it->unitZ, it->structure);
    GetGardenData()->strcData.RemoveStrc(it->structure, it->unitX, it->unitZ);
}

// 0x002422AC (name is ours)
bool IsBridgeAttribute(FieldAttribute attribute)
{
    for (u32 i = 0; i < BRIDGE_ATTRIBUTE_NUM; i += 2) {
        if (s_BridgeAttributes[i] == attribute || s_BridgeAttributes[i + 1] == attribute) {
            return true;
        }
    }
    return false;
}

// 0x002422F0 (name is ours)
void RebuildStrcUnitMaps()
{
    for (u32 i = 0; i < STRC_UNIT_MAP_NUM; i++) {
        if (s_pStrcUnitMaps[i] != NULL) {
            s_pStrcUnitMaps[i]->Clear();
        }
    }
    RegisterBook(GetBook(ADDRESS_BOOK_VILLAGE), STRC_UNIT_MAP_TOWN);
    AddressBook* events = GetBook(ADDRESS_BOOK_EVENT);
    if (events->GetNum() != 0) {
        RegisterBook(events, STRC_UNIT_MAP_TOWN);
    }
    RegisterBook(GetBook(ADDRESS_BOOK_LOBBY_ISLAND), STRC_UNIT_MAP_LOBBY_ISLAND);
    GetBook(ADDRESS_BOOK_AUTO_CAMP)->Build();
}

// 0x002425C0 (name is ours)
void ClearTourIslandBook()
{
    GetBook(ADDRESS_BOOK_TOUR_ISLAND)->Clear();
}

// 0x002425D8 (name is ours)
void PlaceTownStructure(s32 x, s32 z, u8 structure)
{
    const Vector2i unit(x, z);
    Func5282E0(&unit, structure, FIELD_NAME_TOWN, true);
    const s32 index = GetGardenData()->strcData.AddStrc(structure, x, z);
    RegisterStrcUnits(STRC_UNIT_MAP_TOWN, x, z, structure, index);
    if (IsBridgeStructure(structure) && GetProject()->unk_0x2 != 0 && !GetProject()->IsState4() &&
        GetProject()->strcs.GetId() == structure && GetProject()->strcs.xCoord == x &&
        GetProject()->strcs.yCoord == z) {
        // (the bridge that is being built)
        Func6F9E80(x + GetProject()->unk_0x0, z + GetProject()->unk_0x1);
    }
}

// 0x00242714 (name is ours)
bool DestroyStageStrcUnitMap()
{
    if (s_pOwnStrcUnitMap != NULL) {
        delete s_pOwnStrcUnitMap;
        s_pOwnStrcUnitMap = NULL;
    }
    s_pStrcUnitMaps[STRC_UNIT_MAP_STAGE] = NULL;
    return true;
}

// 0x00242768 (name is ours)
s32 GetExhibitionEntryIndex(u32 section, u32 index)
{
    u32 book = ADDRESS_BOOK_NUM;
    if (section == 0) {
        book = ADDRESS_BOOK_EXHIBITION_EAST;
    } else if (section == 1) {
        book = ADDRESS_BOOK_EXHIBITION_WEST;
    } else if (section == 2) {
        book = ADDRESS_BOOK_EXHIBITION_NORTH;
    }
    return GetBook(book)->Get(index).index;
}

// 0x002427C8 (name is ours)
void PlaceTourStructure(s32 x, s32 z, u32 structure)
{
    const Vector2i unit(x, z);
    Func5282E0(&unit, structure, FIELD_NAME_TOUR, true);
    AddressBook* tour = GetBook(ADDRESS_BOOK_TOUR_ISLAND);
    // (the result is not used)
    tour->GetNum();
    AddressBook::Location location;
    location.unitX = x;
    location.unitZ = z;
    location.structure = structure;
    const s32 index = tour->Add(&location);
    RegisterStrcUnits(STRC_UNIT_MAP_TOUR, location.unitX, location.unitZ, location.structure, index);
}

// 0x0024285C (name is ours)
bool HasTownStructureOf6CC848()
{
    AddressBook* village = GetBook(ADDRESS_BOOK_VILLAGE);
    const AddressBook::Iterator end = GetAddressBookEnd(village);
    for (AddressBook::Iterator it(village); it != end; ++it) {
        if (it->structure < STRUCTURE_EMPTY_SPACE) {
            SvStrc strc;
            strc.Clear();
            strc.Set(it->structure, it->unitX, it->unitZ);
            if (Func6CC848(&strc)) {
                return true;
            }
        }
    }
    return false;
}

// 0x0024295C (name is ours)
void ResetTownJmpUnits()
{
    // (the only call of the copy of GetAddressBook in this file, 0x00242750)
    static_cast<VillageSpBook*>(GetAddressBook(ADDRESS_BOOK_VILLAGE_SP))->UpdateFenceLock(false);
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    for (s32 blockZ = 0; blockZ < 6; blockZ++) {
        for (s32 blockX = 0; blockX < 7; blockX++) {
            BgInfo* bg = field->GetBg(blockX, blockZ);
            JmpBlock* jmpBlock = field->GetJmpBlock(blockX, blockZ);
            if (jmpBlock != NULL && bg != NULL) {
                const JmpUnit* units = BgJmpData::GetInstance()->GetOutdoorUnits(bg->GetName());
                if (units != NULL) {
                    jmpBlock->SetUnits(units, JmpBlock::DATA_SIZE);
                }
            }
        }
    }
    Func6FAA84(field);
    Func6A7A28();
    // (a nop that falls into ApplyTownStructureUnits)
    ApplyTownStructureUnits(false, false);
}

// 0x00242A28 (name is ours)
void ApplyTownStructureUnits(bool isPlaced, bool isFenceLockForced)
{
    ApplyBookUnits(GetBook(ADDRESS_BOOK_VILLAGE), FIELD_NAME_TOWN, isPlaced);
    if (GetProject()->unk_0x2 != 0 && !GetProject()->IsState4() && IsBridgeStructure(GetProject()->strcs.GetId())) {
        Func6F9E80(GetProject()->strcs.xCoord + GetProject()->unk_0x0,
                   GetProject()->strcs.yCoord + GetProject()->unk_0x1);
    }
    ApplyBookUnits(GetBook(ADDRESS_BOOK_EVENT), FIELD_NAME_TOWN, isPlaced);
    VillageSpBook* special = static_cast<VillageSpBook*>(GetBook(ADDRESS_BOOK_VILLAGE_SP));
    special->UpdateFenceLock(isFenceLockForced);
    const AddressBook::Entry* lock = special->GetEntry(0);
    if (lock->structure < STRUCTURE_EMPTY_SPACE) {
        const Vector2i unit(lock->unitX, lock->unitZ);
        Func5282E0(&unit, lock->structure, FIELD_NAME_TOWN, isPlaced);
    }
}

// 0x00242D00 (name is ours)
void CountStructures()
{
    memset(s_StructureCounts, 0, sizeof(s_StructureCounts));
    AddressBook* village = GetBook(ADDRESS_BOOK_VILLAGE);
    for (s32 structure = 0; structure < STRUCTURE_EMPTY_SPACE; structure++) {
        u8 count = 0;
        const AddressBook::Iterator end = GetAddressBookEnd(village);
        for (AddressBook::Iterator it(village); it != end; ++it) {
            if (static_cast<u8>(structure) == it->structure) {
                count++;
            }
        }
        s_StructureCounts[structure] = count;
    }
    // (the project is counted as a structure of the town once it is paid)
    if (GetProject()->unk_0x2 == 1 || GetProject()->IsPaid()) {
        const u8 id = GetProject()->strcs.GetId();
        if (id < STRUCTURE_EMPTY_SPACE && s_StructureCounts[id] != 0) {
            s_StructureCounts[id]--;
        }
    }
}

// 0x00242E38 (name is ours)
bool CanPlaceVillagerHouse()
{
    return g_StrcPlacer.CanPlaceVillagerHouse();
}

// 0x00242E44 (name is ours)
void BuildTownStructure(s32 x, s32 z, u8 structure)
{
    const s8* footprint = GetStructureFootprint(structure);
    const FieldRect rect(Vector2i(footprint[0] + x, footprint[1] + z), Vector2i(footprint[2] + x, footprint[3] + z));
    std::for_each(rect.begin(), rect.end(), RemoveUnderFunctor(x, z, structure));
    const Vector2i unit(x, z);
    Func5282E0(&unit, structure, FIELD_NAME_TOWN, true);
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field != NULL) {
        Func6FAA84(field);
    }
    const s32 index = GetGardenData()->strcData.AddStrc(structure, x, z);
    RegisterStrcUnits(STRC_UNIT_MAP_TOWN, x, z, structure, index);
}

// 0x00243280 (name is ours)
void ApplyLobbyIslandStructureUnits()
{
    ApplyBookUnits(GetBook(ADDRESS_BOOK_LOBBY_ISLAND), FIELD_NAME_LOBBY_ISLAND, false);
}

// 0x0024334C (name is ours)
void ApplyStageStructureUnits()
{
    const stage::Name stage = stage::GetCurrent();
    // (the town, the island and the tour have their own functions)
    if (stage::IsKind(stage::KIND_VILLAGE, stage)) {
        return;
    }
    u32 book;
    if (stage == stage::NAME_DOWNTOWN) {
        book = ADDRESS_BOOK_DOWNTOWN;
    } else if (stage::IsKind(stage::KIND_ISLAND, stage) || stage::IsKind(stage::KIND_TOUR, stage)) {
        return;
    } else if (stage == stage::NAME_EXHIBITION_ENTRANCE) {
        book = ADDRESS_BOOK_EXHIBITION_ENTRANCE;
    } else if (stage == stage::NAME_EXHIBITION_NORTH) {
        book = ADDRESS_BOOK_EXHIBITION_NORTH;
    } else if (stage == stage::NAME_EXHIBITION_EAST) {
        book = ADDRESS_BOOK_EXHIBITION_EAST;
    } else if (stage == stage::NAME_EXHIBITION_WEST) {
        book = ADDRESS_BOOK_EXHIBITION_WEST;
    } else if (stage::IsKind(stage::KIND_AUTO_CAMP, stage)) {
        book = ADDRESS_BOOK_AUTO_CAMP;
    } else {
        return;
    }
    ApplyBookUnitsByIndex(GetBook(book), true);
    u32 other;
    if (GetOtherExhibitionBook(&other, book)) {
        ApplyBookUnitsByIndex(GetBook(other), false);
    }
}

// 0x002435F4 (name is ours)
u8 GetBridgeStructureOfAttribute(FieldAttribute attribute, u32 design)
{
    u8 structure = STRUCTURE_EMPTY_SPACE;
    switch (attribute) {
    case FIELD_ATTRIBUTE_UNKNOWN_94:
    case FIELD_ATTRIBUTE_UNKNOWN_98:
        structure = STRUCTURE_COBBLESTONE_BRIDGE_W_E;
        break;
    case FIELD_ATTRIBUTE_UNKNOWN_95:
    case FIELD_ATTRIBUTE_UNKNOWN_99:
        structure = STRUCTURE_COBBLESTONE_BRIDGE_SW_NE;
        break;
    case FIELD_ATTRIBUTE_UNKNOWN_96:
    case FIELD_ATTRIBUTE_UNKNOWN_9A:
        structure = STRUCTURE_COBBLESTONE_BRIDGE_N_S;
        break;
    case FIELD_ATTRIBUTE_UNKNOWN_97:
    case FIELD_ATTRIBUTE_UNKNOWN_9B:
        structure = STRUCTURE_COBBLESTONE_BRIDGE_NW_SE;
        break;
    default:
        break;
    }
    if (IsBridgeStructure(structure)) {
        // the four directions of each design follow each other
        structure = structure + design * 4;
    }
    return structure;
}

// 0x00243668 (name is ours)
bool BuildAddressBooks()
{
    for (u32 i = 0; i < ADDRESS_BOOK_NUM; i++) {
        if (GetBook(i) != NULL) {
            GetBook(i)->Build();
        }
    }
    RebuildStrcUnitMaps();
    return true;
}

// 0x002436C8 (name is ours)
void UpdatePublicWorks(bool isNewDay)
{
    if (isNewDay) {
        // the structure that is taken away today
        if (GetGardenPlus()->data.townData.unk_0x1AE90.HasStructure()) {
            const SvStrc& removed = GetGardenPlus()->data.townData.unk_0x1AE90.strc;
            if (IsBridgeStructure(removed.GetId())) {
                Field* field = stage::GetField(FIELD_NAME_TOWN);
                if (field != NULL) {
                    const s8* footprint = GetStructureFootprint(GetGardenPlus()->data.townData.unk_0x1AE90.strc.GetId());
                    FieldRect rect(Vector2i(footprint[0], footprint[1]), Vector2i(footprint[2], footprint[3]));
                    rect += Vector2i(GetGardenPlus()->data.townData.unk_0x1AE90.strc.xCoord,
                                     GetGardenPlus()->data.townData.unk_0x1AE90.strc.yCoord);
                    const FieldRect::iterator end = rect.end();
                    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
                        if (FdInfo::HasPartIn891697((*it).x, (*it).y, FIELD_NAME_TOWN)) {
                            Func6FC05C((*it).x, (*it).y, field);
                        }
                    }
                }
            }
            SvStrcData& strcData = GetGardenData()->strcData;
            strcData.RemoveStrc(GetGardenPlus()->data.townData.unk_0x1AE90.strc.GetId(),
                                GetGardenPlus()->data.townData.unk_0x1AE90.strc.xCoord,
                                GetGardenPlus()->data.townData.unk_0x1AE90.strc.yCoord);
            if (Func5CAD4C(GetGardenPlus()->data.townData.unk_0x1AE90.strc.GetId()) == 12) {
                RemoveDesignStandAt(GetGardenData()->strcData.stands,
                                    GetGardenPlus()->data.townData.unk_0x1AE90.strc.xCoord,
                                    GetGardenPlus()->data.townData.unk_0x1AE90.strc.yCoord);
            }
            const u8 id = GetGardenPlus()->data.townData.unk_0x1AE90.strc.GetId();
            GetGardenData()->townData.history.RemoveStructure(id);
            GetGardenData()->townData.unk_0x1AE90.Clear();
        }
        if (GetProject()->IsState3()) {
            // the project is given up: its plan is taken from the town
            SvStrcData& strcData = GetGardenData()->strcData;
            SvStrc& strc = GetGardenData()->townData.nextPwpToBuild.strcs;
            const u8 id = strc.GetId();
            if (Func5CAD4C(id) == 12) {
                RemoveDesignStandAt(GetGardenData()->strcData.stands, strc.xCoord, strc.yCoord);
            }
            if (!IsTownHallStructure(id) && !IsStationStructure(id) && id != STRUCTURE_MUSEUM &&
                id != STRUCTURE_FORTUNE_SHOP && id != STRUCTURE_DREAM_SUITE) {
                strcData.RemoveStrc(strc.GetId(), strc.xCoord, strc.yCoord);
            }
            GetGardenData()->townData.nextPwpToBuild.Clear();
        } else if (GetProject()->IsPaid()) {
            // the paid project is finished
            SvPwpProject* project = &GetGardenData()->townData.nextPwpToBuild;
            if (project->strcs.GetId() == STRUCTURE_CAMPSITE) {
                SvNpcData* npcData = GetGardenData()->GetNpcData();
                if (npcData->villagers.unk_0x172F0_2 == 0) {
                    npcData->villagers.unk_0x172F0_2 = 1;
                }
            }
            SvTownData& townData = GetGardenData()->townData;
            const u8 id = project->strcs.GetId();
            townData.townFlags.unk_0x9_3 = 1;
            GetGardenData()->townData.history.AddStructure(id);
            switch (id) {
            case STRUCTURE_POLICE_STATION_MODERN:
            case STRUCTURE_POLICE_STATION_CLASSIC:
                townData.townFlags.unk_0x3_7 = 1;
                GetGardenData()->townData.lostAndFound.AddRandomFurniture();
                break;
            case STRUCTURE_CAFE:
                townData.townFlags.unk_0x3_6 = 1;
                break;
            case STRUCTURE_RESET_CENTER:
                townData.townFlags.unk_0x4_0 = 1;
                break;
            case STRUCTURE_TOWN_HALL_CLASSIC:
            case STRUCTURE_TOWN_HALL_ZEN:
            case STRUCTURE_TOWN_HALL_FAIRY_TALE:
            case STRUCTURE_TOWN_HALL_MODERN: {
                // the town hall gets the new design
                AddressBook* village = GetBook(ADDRESS_BOOK_VILLAGE);
                AddressBook::Iterator it = GetAddressBookEnd(village);
                const AddressBook::Iterator end = GetAddressBookEnd(village);
                for (AddressBook::Iterator i(village); i != end; ++i) {
                    if (IsTownHallStructure(i->structure)) {
                        it = i;
                        break;
                    }
                }
                if (it != GetAddressBookEnd(village)) {
                    GetGardenData()->strcData.GetStrc(it->index)->ReplaceId(id);
                }
                break;
            }
            case STRUCTURE_STATION_CLASSIC:
            case STRUCTURE_STATION_ZEN:
            case STRUCTURE_STATION_FAIRY_TALE:
            case STRUCTURE_STATION_MODERN: {
                // the station gets the new design
                AddressBook* village = GetBook(ADDRESS_BOOK_VILLAGE);
                AddressBook::Iterator it = GetAddressBookEnd(village);
                const AddressBook::Iterator end = GetAddressBookEnd(village);
                for (AddressBook::Iterator i(village); i != end; ++i) {
                    if (IsStationStructure(i->structure)) {
                        it = i;
                        break;
                    }
                }
                if (it != GetAddressBookEnd(village)) {
                    GetGardenData()->strcData.GetStrc(it->index)->ReplaceId(id);
                }
                break;
            }
            case STRUCTURE_FORTUNE_SHOP:
                SetFortuneTellerUnlockStatus(&GetGardenData()->townData.shops.fortuneTellerUnlockStatus, 1);
                break;
            case STRUCTURE_DREAM_SUITE:
                SetDreamSuiteUnlockStatus(&GetGardenData()->townData.shops.dreamSuiteUnlockStatus, 1);
                break;
            case STRUCTURE_MUSEUM:
                GetGardenData()->townData.shops.museumShop.SetMuseumShopUnlockState(1);
                break;
            }
            project->AdvanceFromState2();
            if (id == STRUCTURE_RESET_CENTER) {
                project->Clear();
            }
        }
    }
    // the camper's tent and the campsite
    SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
    AddressBook* village = GetBook(ADDRESS_BOOK_VILLAGE);
    if (SvVillagers::FromNpcs(npcs)->unk_0x17676.unk_0x0.Func302050() &&
        (!SvVillagers::FromNpcs(npcs)->Func11926C() || SvVillagers::FromNpcs(npcs)->unk_0x172F0_0 == 2)) {
        const AddressBook::Iterator site = FindEntryIf(AddressBook::Iterator(village), GetAddressBookEnd(village),
                                                       EntryOfStructure(STRUCTURE_CAMPSITE));
        if (site != GetAddressBookEnd(village)) {
            GetGardenData()->strcData.GetStrc(site->index)->ReplaceId(STRUCTURE_CAMPERS_TENT);
        }
    } else {
        const AddressBook::Iterator tent = FindEntryIf(AddressBook::Iterator(village), GetAddressBookEnd(village),
                                                       EntryOfStructure(STRUCTURE_CAMPERS_TENT));
        if (tent != GetAddressBookEnd(village)) {
            GetGardenData()->strcData.GetStrc(tent->index)->ReplaceId(STRUCTURE_CAMPSITE);
        }
    }
    CountStructures();
    GetCensus()->SetPublicWorksBuiltTotal(CountBuiltPublicWorks());
    CheckProjectSite();
}

// 0x0024418C (name is ours)
void CreateAddressBooks()
{
    sead::Heap* heap = HeapInit::s_pRealEstateHeap;
    if (heap != NULL) {
        for (u32 i = STRC_UNIT_MAP_TOWN; i < STRC_UNIT_MAP_NUM; i++) {
            s_pStrcUnitMaps[i] = new (heap, 4) StrcUnitMap;
            if (s_pStrcUnitMaps[i] == NULL) {
                break;
            }
        }
    }
    heap = HeapInit::s_pRealEstateHeap;
    AddressBook::s_pBooks[ADDRESS_BOOK_VILLAGE] = new (heap, 4) VillageBook;
    AddressBook::s_pBooks[ADDRESS_BOOK_EVENT] = new (heap, 4) EventBook;
    AddressBook::s_pBooks[ADDRESS_BOOK_DOWNTOWN] = new (heap, 4) DowntownBook;
    AddressBook::s_pBooks[ADDRESS_BOOK_LOBBY_ISLAND] = new (heap, 4) LobbyIslandBook;
    AddressBook::s_pBooks[ADDRESS_BOOK_TOUR_ISLAND] = new (heap, 4) TourIslandBook;
    AddressBook::s_pBooks[ADDRESS_BOOK_EXHIBITION_ENTRANCE] = new (heap, 4) ExhibitionEntranceBook;
    AddressBook::s_pBooks[ADDRESS_BOOK_EXHIBITION_NORTH] = new (heap, 4) ExhibitionNorthBook;
    AddressBook::s_pBooks[ADDRESS_BOOK_EXHIBITION_EAST] = new (heap, 4) ExhibitionEastBook;
    AddressBook::s_pBooks[ADDRESS_BOOK_EXHIBITION_WEST] = new (heap, 4) ExhibitionWestBook;
    AddressBook::s_pBooks[ADDRESS_BOOK_EXHIBITION_OTHER_NORTH] = new (heap, 4) ExhibitionOtherNorthBook;
    AddressBook::s_pBooks[ADDRESS_BOOK_EXHIBITION_OTHER_EAST] = new (heap, 4) ExhibitionOtherEastBook;
    AddressBook::s_pBooks[ADDRESS_BOOK_EXHIBITION_OTHER_WEST] = new (heap, 4) ExhibitionOtherWestBook;
    AddressBook::s_pBooks[ADDRESS_BOOK_VILLAGE_SP] = new (heap, 4) VillageSpBook;
    AddressBook::s_pBooks[ADDRESS_BOOK_AUTO_CAMP] = new (heap, 4) AutoCampBook;
}

// 0x00244434 (name is ours)
void CheckProjectSite()
{
    if (GetProject()->unk_0x2 == 0) {
        return;
    }
    AddressBook* village = GetBook(ADDRESS_BOOK_VILLAGE);
    const AddressBook::Iterator it = FindEntryAt(village, GetProject()->strcs.xCoord, GetProject()->strcs.yCoord);
    if (it == GetAddressBookEnd(village)) {
        GetGardenData()->townData.nextPwpToBuild.Clear();
    }
}
