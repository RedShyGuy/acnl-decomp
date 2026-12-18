#pragma once

#include "decomp.h"
#include "Other/ddLoadSplit.h"
#include "stage/stage_Extern.h"
#include "Other/dAddressBook.h"

namespace sead {
class Random;
} // namespace sead

// Places structures at random blocks of the town and of the tour field with the helpers of strcbld (an object without
// members: the global g_StrcPlacer and locals of the tour builders; class and function names are ours). The functions
// return whether the structure was placed.
class StrcPlacer
{
public:
    // (the global object; the destructor is registered by a static initializer of several files)
    ~StrcPlacer(); // 0x001DE954

    // a bridge of the design (0..5) at a random river crossing of the town blocks (2, 2)..(4, 3) of Func6D0004
    bool PlaceTownBridge(u8 design, sead::Random* random); // 0x001DBDAC
    // the structure in a random inner town block
    bool PlaceInInnerBlock(u8 structure, sead::Random* random); // 0x001DC02C
    // the structure in a random inner town block with a villager house
    bool PlaceInVillagerBlock(u8 structure, sead::Random* random); // 0x001DC1C0
    // two bridges in blocks of the tour field of Func6D0004 that are not next to each other (false if not both fit)
    bool PlaceTourBridges(sead::Random* random); // 0x001DC370
    // the structure in a random inner block of the tour (hide and seek: the huts STRUCTURE_TOUR_HUT_0..)
    bool PlaceInTourBlock(u8 structure, sead::Random* random); // 0x001DC77C
    // the structure in a random block of the tour field (without its edge) that holds no object of the list 4 and is not
    // the block of Func6FAD4C (the borrowing race: one hut each)
    bool PlaceInFreeTourBlock(u8 structure, sead::Random* random); // 0x001DC910
    // the structure at the best place (strcbld::PlaceStructureInBlockBest) of a random inner town block
    bool PlaceInInnerBlockBest(u8 structure, sead::Random* random, bool avoidPatterns); // 0x001DCCA4
    // the structure in a random inner town block without a villager house that is not only diagonal to the blocks with
    // villager houses (some block with a villager house is not diagonal to it)
    bool PlaceApartFromVillagers(u8 structure, sead::Random* random); // 0x001DCE38
    // the structure in a random inner town block without a villager house that is diagonal to a block with one
    bool PlaceDiagonalToVillagers(u8 structure, sead::Random* random); // 0x001DD14C
    // the structure at the best place of a random inner town block with a villager house
    bool PlaceInVillagerBlockBest(u8 structure, sead::Random* random, bool avoidPatterns); // 0x001DD460
    // two huts side by side in an inner block of the tour field that is free (as PlaceInFreeTourBlock) and of Func6D0004
    // (the fossil dig: one pair for each player)
    bool PlaceHutPair(u8 first, u8 second, sead::Random* random); // 0x001DD618
    // a villager house could be built in an inner town block
    bool CanPlaceVillagerHouse(); // 0x001DD8F4
    // the structure at the best place of a random inner town block with the house of the player in the town slot (-1:
    // any player house)
    bool PlaceInPlayerBlockBest(u8 structure, sead::Random* random, s32 townSlot, bool avoidPatterns); // 0x001DDA68
    // PlaceApartFromVillagers / PlaceDiagonalToVillagers with the best place of the block
    bool PlaceApartFromVillagersBest(u8 structure, sead::Random* random, bool avoidPatterns); // 0x001DDF58
    bool PlaceDiagonalToVillagersBest(u8 structure, sead::Random* random, bool avoidPatterns); // 0x001DE270
    // STRUCTURE_ISLAND_STORAGE_BIN at a random unit that strcbld::Checker finds in a random town block of Func6CFDAC
    bool PlaceIslandStorageBin(sead::Random* random); // 0x001DE588
};

// the object of the town builders (0x00242E38 calls CanPlaceVillagerHouse on it)
extern StrcPlacer g_StrcPlacer;

// an object of the field object list in the block (a copy of an inline function of another file; names are ours)
struct ObjectInBlock {
    ObjectInBlock(s32 blockX, s32 blockZ) : m_X(blockX), m_Z(blockZ) {}
    DECOMP_NOINLINE bool operator()(const AddressBook::Entry& entry) const; // 0x0070E334

    s32 m_X;
    s32 m_Z;
};

// the fixed structures of the acres (StrcData/strc.bin: the number of acres, a count of structures for each acre, then
// the structures; names are ours)
struct StrcDataEntry {
    u16 structure; // 0x0 StructureId (only the low byte is used)
    u8 unitX;      // 0x2 the unit in the acre
    u8 unitZ;      // 0x3
};
ASSERT_SIZE(StrcDataEntry, 0x4);
extern dLoadSplit g_StrcData;
// loads StrcData/strc.bin into the heap of the real estate (true without the heap)
bool LoadStrcData(); // 0x001DE958
// copies the structures of the acre into entries (size in bytes); the number, 0 if they do not fit
u32 GetStrcDataEntries(StrcDataEntry* entries, u32 size, u16 bgName); // 0x001DE9BC
