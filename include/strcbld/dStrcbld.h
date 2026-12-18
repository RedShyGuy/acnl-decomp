#pragma once

#include "decomp.h"
#include "field/dFieldRect.h"
#include "field/dFieldTypes.h"
#include "sead/seadObjArray.h"

namespace sead {
class Random;
} // namespace sead

// The helpers of the placement of structures on the town and on the tour field (the file of strcbld::Checker; the
// namespace from its RTTI, the function names are ours). The units are those of the field, the blocks its acres.
namespace strcbld {
// both blocks are inner town blocks (IsInnerTownBlock) that touch diagonally (the distances are taken as floats)
bool IsDiagonalBlock(const Vector2i& a, const Vector2i& b); // 0x0062DB38
// the structure can be built at the unit (mode as StrcPlaceCheck: 1 the town, 3 the tour): a bridge needs a river
// crossing whose bridge of the design is the structure, other structures the tests of StrcPlaceCheck on their units
bool CanPlaceStructure(const Vector2i& unit, u8 structure, u8 mode); // 0x0062DBCC
// none of the tests of StrcPlaceCheck forbids the units of rect around the unit
bool CanPlaceRect(const Vector2i& unit, const FieldRect& rect, u8 mode); // 0x0062DCBC
// a bridge of the design at a random river crossing of the town block (bgName: the acre of the block)
bool PlaceTownBridgeInBlock(const Vector2i& block, u16 bgName, u8 design, sead::Random* random); // 0x0062DD90
// the inner blocks (1, 1)..(5, 4) of the town (function-local statics)
const FieldRect& GetInnerBlockRect(); // 0x0062DFB8
// a villager house (IsVillagerHouseStructure) stands in the block (field object list 0)
bool HasVillagerHouseInBlock(const Vector2i& block); // 0x0062E0B4
// the structure at a random unit of the inner town block where it can be built (a block holds at most five)
bool PlaceStructureInBlock(const Vector2i& block, u8 structure, sead::Random* random); // 0x0062E214
// the same at the best of up to 256 such units: the one whose units have the lowest value of the items on them
// (avoidPatterns: no pattern may lie around the unit)
bool PlaceStructureInBlockBest(const Vector2i& block, u8 structure, sead::Random* random, bool avoidPatterns); // 0x0062E448
// a bridge at a random river crossing of a block of the tour (design 0)
bool PlaceTourBridgeInBlock(const Vector2i& block, u16 bgName, sead::Random* random); // 0x0062ED2C
// the structure at a random unit (2..13 in the block) of a block of the tour where it can be built
bool PlaceTourStructureInBlock(const Vector2i& block, u8 structure, sead::Random* random); // 0x0062EF54
// a villager house could be built in the inner town block (true at the first unit without a pattern on its units; true
// also if all such units have patterns)
bool CanPlaceVillagerHouseInBlock(const Vector2i& block); // 0x0062F1A8
// two huts of the tour side by side (first two units west, second three units east of a random free unit of the block)
bool PlaceHutPair(const Vector2i& block, u8 first, u8 second, sead::Random* random); // 0x0062F550
} // namespace strcbld

// the blocks of the placements (copies of the constructor)
template <>
DECOMP_NOINLINE sead::FixedObjArray<Vector2i, 20>::FixedObjArray();
template <>
DECOMP_NOINLINE sead::FixedObjArray<Vector2i, 256>::FixedObjArray();
