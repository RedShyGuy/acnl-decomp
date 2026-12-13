#pragma once

#include "decomp.h"
#include "Road/dRoadSearchDefaultAgent.h"

namespace shopfollower {
// the costs of the road search of a shop NPC (the default ones)
// RTTI N12shopfollower27ShopFollowerRoadSearchAgentE @ 0x008CD944
// vtable 0x008FB1E8 (vptr 0x008FB1F0), offset_to_top 0, 2 entries
class ShopFollowerRoadSearchAgent : public ::RoadSearchDefaultAgent
{
public:
    // (inline)
    ShopFollowerRoadSearchAgent() {}
    f32 GetCost(const RoadSearchNode* from, const RoadSearchNode* to) override; // 0x007262C4 slot 0x00
    f32 GetEstimate(const RoadSearchNode* node, const RoadSearchPos* goal) override; // 0x00726288 slot 0x04
};
} // namespace shopfollower
