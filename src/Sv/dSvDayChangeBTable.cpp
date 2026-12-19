#include "Sv/dSvDayChangeB.h"

// (in their own file: GCC would fold them into the code otherwise)

// the tropical fruit trees of the island (PlaceNewTownFruitTrees)
// 0x00953BF8
extern const u16 s_IslandFruitTrees[4] = {
    SvFgName::NAME_DURIAN_TREE,
    SvFgName::NAME_LEMON_TREE,
    SvFgName::NAME_MANGO_TREE,
    SvFgName::NAME_LYCHEE_TREE,
};

// the offsets of the slot items by the orientation (Func1199C4, Func11AC64)
// 0x0088FC98
extern const s8 s_RoomSlotOffsets1A[4][2] = {{0, 0}, {0, 0}, {0, 0}, {0, 0}};
// 0x0088FCA0
extern const s8 s_RoomSlotOffsets1B[4][2] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
// 0x0088FCA8
extern const s8 s_RoomSlotOffsets2A[4][2] = {{0, 0}, {0, 1}, {1, 1}, {1, 0}};
// 0x0088FCB0
extern const s8 s_RoomSlotOffsets2B[4][2] = {{1, 1}, {1, 0}, {0, 0}, {0, 1}};
