#pragma once

#include "decomp.h"
#include "Other/dHalloweenWalk.h"
#include "Road/dRoadSearchForeachNodeCB.h"
#include "Road/dRoadSearch.h"

// RTTI N13HalloweenWalk14AStarForeachCBE @ 0x008CD968
// vtable 0x008FB3B8 (vptr 0x008FB3C0), offset_to_top 0, 1 entries
class HalloweenWalk::AStarForeachCB : public ::RoadSearchForeachNodeCB
{
public:
    AStarForeachCB(); // ctor address unknown
    void Call(RoadSearchNode* node); // 0x0022D204 slot 0x00

    RoadSearch<IRootLocateRelative>* m_pSearch; // 0x4
};
ASSERT_SIZE(HalloweenWalk::AStarForeachCB, 0x8);
