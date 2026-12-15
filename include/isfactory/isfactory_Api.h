#pragma once

#include "decomp.h"
#include "field/dFieldTypes.h"
#include "isfactory/dTourType.h"

class Field;
class FieldBuilder;
class TourData;
namespace sead {
class Heap;
class Random;
} // namespace sead

// The builders of the fields of the tours of the island (namespace and class names from the RTTI; the rest is ours).
namespace isfactory {
// the builder of the field of the tour of tourData on heap (NULL without heap or for other types)
FieldBuilder* CreateBuilder(sead::Heap* heap, Field* field, sead::Random* random, TourData* tourData); // 0x007034A8

// the keys of the fossil layout for the four even huts of the tour of type 9: the four keys of the level of the tour
// (level 0: 0..3, 1: 4..7, 2: 8..11) in a random order (keys has 12 bytes, all cleared first)
void GetHutFossilKeys(u8* keys, TourData* tourData, sead::Random* random); // 0x00707DBC

// one random cell of the kind in the blocks 2..4 x 2..3 of the acre map becomes newKind (false if there is none)
bool ReplaceRandomInnerCell(u8* map, u8 kind, u8 newKind, sead::Random* random); // 0x00706EB8

// the units at the west edge of the block column left, the east edge of the column right and the north edge of the
// block row 1 get other attributes (soil 0x14 -> 0x32, sand 0x16 -> 0x80; not in this file in the original)
void SetEdgeAttributes(Field* field, s32 left, s32 right); // 0x005279A4

// the number of the players (1 without multiplayer; game code, not decompiled yet)
u32 Func6E1510(); // 0x006E1510
} // namespace isfactory
