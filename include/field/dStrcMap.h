#pragma once

#include "decomp.h"
#include "field/dFieldAttribute.h"
#include "field/dFieldTypes.h"
#include "field/dJmpBlock.h"
#include "Other/dAddressBook.h"
#include "sead/seadCheckedArray.h"
#include "stage/stage_Api.h"

namespace nn {
namespace math {
struct VEC3_;
} // namespace math
} // namespace nn
namespace sead {
class Random;
} // namespace sead

// The structures of the fields (game code 0x00240240..0x00244584; all names are ours). The address books
// (Other/dAddressBook.h) list the structures of a field; a map of the units of a field (StrcUnitMap) keeps for each unit
// the index of the entry of the address book that stands there. There are four maps: the one of the current stage and
// the ones of the town, of the island of the tours (LobbyIsland) and of the current tour. The structures are placed in
// and removed from the save data (SvStrcData), the maps and the jump data of the field here.

// the maps of the units (the index into s_pStrcUnitMaps)
enum StrcUnitMapId : u8
{
    STRC_UNIT_MAP_STAGE = 0, // the current stage: the map of its field, or a map of its own (SetupStageStrcUnitMap)
    STRC_UNIT_MAP_TOWN = 1,
    STRC_UNIT_MAP_LOBBY_ISLAND = 2,
    STRC_UNIT_MAP_TOUR = 3,
    STRC_UNIT_MAP_NUM = 4,
};

// the units of a field (112 x 96) with the index of the address book entry on them
struct StrcUnitMap {
    static const s32 WIDTH = 112;
    static const s32 HEIGHT = 96;
    // no entry at the unit
    static const u8 NONE = 255;

    // (the copies of these functions lie in another file) all zero / no entry anywhere / the entry of a unit
    StrcUnitMap(); // 0x002E6080
    void Clear(); // 0x002E6034
    void Set(s32 x, s32 z, u8 index); // 0x002E6018
    // (copies in the shared area) a unit has an entry / the index of its entry (-1: none)
    DECOMP_NOINLINE bool Has(s32 x, s32 z) const; // 0x00721370
    DECOMP_NOINLINE s32 Get(s32 x, s32 z) const; // 0x00721398

    sead::CheckedArray<sead::CheckedArray<u8, WIDTH>, HEIGHT> m_Units;
};
ASSERT_SIZE(StrcUnitMap, 0x2A00);

// the start of the data file of a structure (StrcDataMgr; the rest is not known; name is ours): the jump units of the
// 16 x 16 units around the structure, which stands at [CENTER][CENTER]
struct StrcFileData {
    static const s32 CENTER = 7;

    JmpUnit units[UNIT_BASE_NUM][UNIT_BASE_NUM];
};

// the maps (STRC_UNIT_MAP_NUM; the map of the stage is one of the others or the map of its own, s_pOwnStrcUnitMap)
extern sead::CheckedArray<StrcUnitMap*, STRC_UNIT_MAP_NUM> s_pStrcUnitMaps;
// the number of the structures of each kind in the town (CountStructures; the project being built is not counted)
extern u8 s_StructureCounts[STRUCTURE_EMPTY_SPACE + 1];

// the entry of the address book at the unit of a map (the empty entry when there is none; the event structures belong to
// the town, the other sections of the Happy Home Showcase to the sections)
AddressBook::Entry GetStrcEntryAt(s32 x, s32 z, u32 map); // 0x00240240
// the position of a structure (the center of its unit at the height of the ground; false if no book has it)
bool GetStructureUnitPosition(nn::math::VEC3_* position, u32 structure); // 0x00240574
// a map (the first one for an index out of range)
StrcUnitMap* GetStrcUnitMap(u32 map); // 0x002405CC
// the structure whose actor has the id (the id holds the unit; STRUCTURE_EMPTY_SPACE if it is no structure actor)
u8 GetStructureOfActorId(u32 actorId, u32 map); // 0x002405E4
// the index of the entry at the unit of a map (-1: none; 0 without the map)
s32 GetStrcEntryIndexAt(s32 x, s32 z, u32 map); // 0x0024063C
// the design of a bridge structure (0..5 for 0x90..0xA7 in groups of four: cobblestone, suspension, brick, modern, zen,
// fairy-tale; 6: not a bridge)
u32 GetBridgeDesign(u32 structure); // 0x0024066C
// an object of this file (meaning unknown; its destructor 0x001AA730 is registered by the static initializer 0x00798C1C)
struct Unknown958235 {};
extern Unknown958235 g_Unknown958235;
Unknown958235* GetUnknown958235(); // 0x00240728
// the state of the structure with the name number (GetStructureNameNumber): 2 it stands in the town, 1 it is the public
// works project that is being built, 0 neither
s32 GetStructureBuildState(s32 nameNumber); // 0x00240734
// the event structures start again: the two at the position of Func6FB074, the tent of the camper becomes the campsite
// and the boat of Kapp'n is removed from the town
void ResetEventStructures(); // 0x00240868
// the public works project that is paid (or in the state 1) is the structure at the unit
bool IsProjectStructureAt(s32 x, s32 z, u8 structure); // 0x00240A6C
// the number of the structures of the kind in the town (s_StructureCounts; 0 for 253 or more)
u8 GetStructureCount(u32 structure); // 0x00240B30
// the event structures are taken from the field (their units get the units of the ground) and from the save data
// (RemoveEventStructuresEntry only falls into it: armlink removed its body)
void RemoveEventStructuresEntry(); // 0x00240B48
void RemoveEventStructures(); // 0x00240B4C
// the structure of the kind is taken from the town (RemoveTownStructureAt)
void RemoveTownStructureOfKind(u8 structure); // 0x00240E48
// the event structures of the day are placed (after RemoveEventStructures)
void PlaceEventStructures(); // 0x00240EF8
// the houses of the villagers 8.. (num) are placed with g_StrcPlacer in a new town
void PlaceVillagerHouses(u32 num, sead::Random* random); // 0x0024123C
// the number of the public works that are built (for the census)
u32 CountBuiltPublicWorks(); // 0x002413A0
// the actor id of the structure the player came out of (0 if none)
u32 GetEntranceStructureActorId(); // 0x00241598
// the structures of a stage are set up (the boat of Kapp'n, the campground, the units of the structures, the grass of the
// Happy Home Showcase), then the map of the stage
bool SetupStageStructures(stage::Name stage); // 0x0024167C
// the number of structures of the book (0..13) in the block that are not of the kinds of Func5CAF84 (strcbld allows a
// structure in a block with fewer than five)
u32 CountStructuresInBlock(s32 blockX, s32 blockZ, u32 book); // 0x002418B8
// the structure at a unit of the town (STRUCTURE_EMPTY_SPACE: none)
u32 GetTownStructureAt(s32 x, s32 z); // 0x0024199C
// the map of the stage: the one of the town, the island or the tour, or a map of its own filled from the book of the
// stage (false without the heap)
bool SetupStageStrcUnitMap(stage::Name stage); // 0x002419D0
// the structure at a unit of the town is taken away (save data, map, jump data; a design stand of it too)
void RemoveTownStructureAt(s32 x, s32 z); // 0x00241E2C
// the attribute is one of the eight river crossings where a bridge can stand (table 0x888468)
bool IsBridgeAttribute(FieldAttribute attribute); // 0x002422AC
// the attributes of IsBridgeAttribute, in pairs (in its own file: GCC folds the table otherwise)
static const u32 BRIDGE_ATTRIBUTE_NUM = 8;
extern const u8 s_BridgeAttributes[BRIDGE_ATTRIBUTE_NUM];
// the maps are filled again from the books (town with the event structures, island) and the book of the campground is
// built
void RebuildStrcUnitMaps(); // 0x002422F0
// the entries of the book of the current tour are cleared
void ClearTourIslandBook(); // 0x002425C0
// a structure is placed at a unit of the town (the field gets the structure, bridges become public works)
void PlaceTownStructure(s32 x, s32 z, u8 structure); // 0x002425D8
// the map of its own of the stage is deleted
bool DestroyStageStrcUnitMap(); // 0x00242714
// the index of the entry of a section of the Happy Home Showcase (0 east, 1 west, 2 north)
s32 GetExhibitionEntryIndex(u32 section, u32 index); // 0x00242768
// a structure is placed at a unit of the tour
void PlaceTourStructure(s32 x, s32 z, u32 structure); // 0x002427C8
// a structure of the town passes Func6CC848
bool HasTownStructureOf6CC848(); // 0x0024285C
// the jump data of the town starts again from the grounds (the lock of the fence open, the grass, Func6A7A28), then
// ApplyTownStructureUnits(false, false)
void ResetTownJmpUnits(); // 0x0024295C
// the structures of the town (with the project being built and the event structures) and the lock of the fence of the
// campground put their units into the jump data of the town
void ApplyTownStructureUnits(bool isPlaced, bool isFenceLockForced); // 0x00242A28
// s_StructureCounts is counted again
void CountStructures(); // 0x00242D00
// a villager house could be built in an inner town block (g_StrcPlacer)
bool CanPlaceVillagerHouse(); // 0x00242E38
// the structure of the kind is built at the unit of the town: the structures under it are removed first
void BuildTownStructure(s32 x, s32 z, u8 structure); // 0x00242E44
// the structures of the island put their units into its jump data
void ApplyLobbyIslandStructureUnits(); // 0x00243280
// the structures of the book of the current stage put their units into the jump data (exhibition sections: also the
// other sections)
void ApplyStageStructureUnits(); // 0x0024334C
// the bridge structure of the design (0..5) for such an attribute (STRUCTURE_EMPTY_SPACE for other attributes)
u8 GetBridgeStructureOfAttribute(FieldAttribute attribute, u32 design); // 0x002435F4
// all address books are built, then the maps (always true)
bool BuildAddressBooks(); // 0x00243668
// the public works at the start of a day: the structure that was removed (unk_0x1AE90) is taken away, the finished
// project is built (with its effects on the town) and the census counted
void UpdatePublicWorks(bool isNewDay); // 0x002436C8
// the maps of the town, the island and the tour and the fourteen address books are made
void CreateAddressBooks(); // 0x0024418C
// the public works project is cleared when no structure of the town stands at its unit (while it is in a state)
void CheckProjectSite(); // 0x00244434

// (game code of another file 0x00527BD4..0x00528EE4, not decompiled yet; names are ours) the unit of the first entry of
// the structure in all books (false: none) / the entry is put into a map at the units of its structure / is taken out of
// it / the units of the structure at a unit of a field are put into its jump data (isPlaced: meaning unknown)
bool FindStructureUnit(s32* x, s32* z, u8 structure); // 0x00527BD4
void RegisterStrcUnits(u32 map, s32 x, s32 z, u8 structure, s32 index); // 0x005280D8
void Func5282E0(const Vector2i* unit, u8 structure, FieldName field, bool isPlaced); // 0x005282E0
void UnregisterStrcUnits(u32 map, s32 x, s32 z, u8 structure); // 0x00528B64
