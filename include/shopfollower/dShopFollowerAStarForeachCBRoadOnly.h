#pragma once

#include "decomp.h"
#include "Road/dRoadSearchForeachNodeCB.h"
#include "Road/dRoadSearch.h"

namespace shopfollower {
// RTTI N12shopfollower34ShopFollowerAStarForeachCBRoadOnlyE @ 0x008CD950
// vtable 0x008FB1F8 (vptr 0x008FB200), offset_to_top 0, 1 entries
class ShopFollowerAStarForeachCBRoadOnly : public ::RoadSearchForeachNodeCB
{
public:
    ShopFollowerAStarForeachCBRoadOnly(); // ctor address unknown
    void Call(RoadSearchNode* node) override; // 0x0020E810 slot 0x00
};
} // namespace shopfollower
