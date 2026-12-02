#pragma once

#include "decomp.h"

// the region of the system (nn::cfg, cached by the game) as an index (GetRegionIndex, GetRegionIndexOf; names are ours)
enum RegionIndex : u32
{
    REGION_INDEX_JAPAN = 0,
    REGION_INDEX_AMERICAS = 1,
    REGION_INDEX_EUROPE = 2,
    REGION_INDEX_KOREA = 3,
    REGION_INDEX_OTHER = 4, // GetRegionIndexOf: a region of the game without an index
};

// the RegionIndex of the system (game code that is not decompiled yet; name is ours)
u32 GetRegionIndex(); // 0x003012B8 (name is ours)

// the region of the game (event::Region, 0..9: Japan, America English/Spanish/French, Europe English/Spanish/French/
// Italian/German, Korea) from the region and the language of the console; reads the two bytes the start code 0x11DA38
// sets from nn::cfg (0x95823C region, 0x95823D language). Game code that is not decompiled yet (between math helpers and
// script, file unknown; name is ours).
s32 GetRegion(); // 0x005D51AC
// the region index (as GetRegionIndex) of a region of the game (event::Region; 4 for others; table 0x008884E5;
// game code that is not decompiled yet, name is ours)
u32 GetRegionIndexOf(s32 region); // 0x005D5258
