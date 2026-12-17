#pragma once

#include "decomp.h"

// The items of the loaded room fields go back into the rooms of the save data (floor: the 10 x 10 units from unit
// (3, 4) of the first block, layer 0; on the furniture: the 8 x 8 units from (4, 5), layer 1). Names are ours.

// the rooms of the player houses (fields FIELD_NAME_PLAYER_HOUSE_0_1F..FIELD_NAME_PLAYER_HOUSE_3_BACK)
void SaveHouseRoomFields(); // 0x00180548
// the museum exhibits (fields FIELD_NAME_MUSEUM_SHOWROOM_1..4)
void SaveMuseumRoomFields(); // 0x0017D488
// both (the original falls into SaveMuseumRoomFields)
void SaveRoomFields(); // 0x0017D478
