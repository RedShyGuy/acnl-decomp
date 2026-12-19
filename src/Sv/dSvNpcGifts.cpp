// The ARM data of the item lists of a villager (Sv/dSvNpcGifts.h; names are ours). A file of its own, else GCC folds the
// table into PlaceItemInNpcRoom.

#include "Sv/dSvNpcGifts.h"

// 0x0088FEB0
extern const s8 s_NpcRoomItemRanges[3][2][2] = {
    {{5, 10}, {5, 10}},
    {{1, 5}, {2, 5}},
    {{0, 1}, {0, 2}},
};
