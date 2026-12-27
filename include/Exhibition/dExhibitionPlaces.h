#pragma once

#include "decomp.h"

// a place of a structure of the Happy Home Showcase (names are ours)
struct ExhibitionPlace
{
    s32 unitX; // 0x0
    s32 unitZ; // 0x4
};

// the 16 places of the structures of the west, north and east sections (a grid of 4 x 4 units); the books take the
// unit of each of their structures from here (names are ours)
static const u32 EXHIBITION_PLACE_NUM = 16;
extern ExhibitionPlace g_ExhibitionPlaces[EXHIBITION_PLACE_NUM];
