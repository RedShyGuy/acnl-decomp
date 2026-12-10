#include "Bs/dBsNpcMgrExtern.h"

// (a global of another file that BsNpcMgr sets; the code that owns it is not decompiled yet)
// 0x00274CBC (name is ours)
WalkMapEntry::WalkMapEntry()
{
    std::memset(&dirs, 0xFF, sizeof(dirs));
    state = RoadSearchNode::STATE_NONE;
}

// 0x00994334
WalkMapEntry g_WalkMap[WALK_MAP_WIDTH * WALK_MAP_HEIGHT];
// 0x00995D04
u16 g_RoomFloor[16];
// 0x00A8513C
UnknownA8513C g_UnknownA8513C;
// 0x00994484
RoadSearchCand<16, 16, IRootLocateRelative> g_Unknown994484;

// (constants of another file)
// 0x008822A4
extern const f32 g_Unknown8822A4 = 20.0f;
// 0x008822A8
extern const f32 g_Unknown8822A8 = 20.0f;
