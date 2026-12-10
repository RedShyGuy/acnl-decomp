#pragma once

#include "decomp.h"
#include "Road/dRoadSearchForeachNodeCB.h"
#include "Road/dRoadSearch.h"

namespace shopfollower {
// RTTI N12shopfollower26ShopFollowerAStarForeachCBE @ 0x008CD938
// vtable 0x008FB1DC (vptr 0x008FB1E4), offset_to_top 0, 1 entries
class ShopFollowerAStarForeachCB : public ::RoadSearchForeachNodeCB
{
public:
    ShopFollowerAStarForeachCB(); // ctor address unknown
    void Call(RoadSearchNode* node) override; // 0x0020E77C slot 0x00
};
} // namespace shopfollower
