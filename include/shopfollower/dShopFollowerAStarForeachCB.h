#pragma once

#include "decomp.h"
#include "Road/dRoadSearchForeachNodeCB.h"
#include "Road/dRoadSearch.h"

namespace shopfollower {
// the nodes that a shop NPC cannot enter are blocked before the road search: all units except those that can be stood
// on (Func51FDB8), lie lower than one unit and have an empty field object (names other than the class are ours)
// RTTI N12shopfollower26ShopFollowerAStarForeachCBE @ 0x008CD938
// vtable 0x008FB1DC (vptr 0x008FB1E4), offset_to_top 0, 1 entries
class ShopFollowerAStarForeachCB : public ::RoadSearchForeachNodeCB
{
public:
    // (inline)
    ShopFollowerAStarForeachCB(RoadSearch<IRootLocateZero>* search) : m_pSearch(search) {}

    void Call(RoadSearchNode* node) override; // 0x0020E77C slot 0x00

    RoadSearch<IRootLocateZero>* m_pSearch; // 0x4
};
} // namespace shopfollower
