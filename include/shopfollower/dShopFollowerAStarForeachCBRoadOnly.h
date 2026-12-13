#pragma once

#include "decomp.h"
#include "Road/dRoadSearchForeachNodeCB.h"
#include "Road/dRoadSearch.h"

namespace shopfollower {
// like ShopFollowerAStarForeachCB, the free units must also have FdInfo::IsUnknownFlag80 (names other than the class
// are ours)
// RTTI N12shopfollower34ShopFollowerAStarForeachCBRoadOnlyE @ 0x008CD950
// vtable 0x008FB1F8 (vptr 0x008FB200), offset_to_top 0, 1 entries
class ShopFollowerAStarForeachCBRoadOnly : public ::RoadSearchForeachNodeCB
{
public:
    // (inline)
    ShopFollowerAStarForeachCBRoadOnly(RoadSearch<IRootLocateZero>* search) : m_pSearch(search) {}

    void Call(RoadSearchNode* node) override; // 0x0020E810 slot 0x00

    RoadSearch<IRootLocateZero>* m_pSearch; // 0x4
};
} // namespace shopfollower
