#pragma once

#include "decomp.h"

// (names are ours) The exhibition rooms of the insects and the fish in the museum: a list of the rooms of one part of
// the museum, each with the ids of the creatures shown in it (insect ids for the insects; for the fish the ids of the
// fish list, Func617740 makes the kind (fish / sea creature) and index of them). The lists are read through
// GetInsectMuseumRoomList / GetFishMuseumRoomList with the index of the part (0..2).
struct MuseumRoom
{
    u8 num;         // 0x0 the number of the creatures
    const u8* ids;  // 0x4 their ids
};
ASSERT_SIZE(MuseumRoom, 0x8);

struct MuseumRoomList
{
    u32 roomNum;                     // 0x0
    const MuseumRoom* const* rooms;  // 0x4
};
ASSERT_SIZE(MuseumRoomList, 0x8);
