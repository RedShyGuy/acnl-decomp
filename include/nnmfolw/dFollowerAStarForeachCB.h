#pragma once

#include "decomp.h"
#include "Road/dRoadSearchForeachNodeCB.h"
#include "Road/dRoadSearch.h"

namespace nnmfolw {
// the nodes that a follower cannot enter are blocked before the road search: units that cannot be stood on
// (Func51D0FC) or that lie higher than one unit below the reference height (Func6FA0C4), except the start (names other
// than the class are ours)
// RTTI N7nnmfolw22FollowerAStarForeachCBE @ 0x008D3F7C
// vtable 0x0090BD74 (vptr 0x0090BD7C), offset_to_top 0, 1 entries
class FollowerAStarForeachCB : public ::RoadSearchForeachNodeCB
{
public:
    // (inline)
    FollowerAStarForeachCB(RoadSearch<IRootLocateRelative>* search, RoadSearchPos start)
        : m_pSearch(search), m_Start(start)
    {
    }

    void Call(RoadSearchNode* node) override; // 0x0062D414 slot 0x00

    RoadSearch<IRootLocateRelative>* m_pSearch; // 0x4
    RoadSearchPos m_Start;                      // 0x8
};
} // namespace nnmfolw
