#pragma once

#include "decomp.h"
#include "Road/dRoadSearchForeachNodeCB.h"
#include "Road/dRoadSearch.h"

// RTTI 24PlHouseGhostSetForeachCB @ 0x008CD024
// vtable 0x008F793C (vptr 0x008F7944), offset_to_top 0, 1 entries
class PlHouseGhostSetForeachCB : public ::RoadSearchForeachNodeCB
{
public:
    // (inline; BsNpcMgr::CreatePlayerGhostInHouse)
    explicit PlHouseGhostSetForeachCB(void* search) : m_pSearch(search) {}
    void Call(RoadSearchNode* node) override; // 0x0010BAF5 slot 0x00

    void* m_pSearch; // 0x04 the road search (names are ours)
};
