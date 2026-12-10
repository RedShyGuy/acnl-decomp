#include "Road/dRoadSearchDefaultAgent.h"
#include "shopfollower/dShopFollowerRoadSearchAgent.h"

namespace shopfollower {
// ctor address unknown
shopfollower::ShopFollowerRoadSearchAgent::ShopFollowerRoadSearchAgent()
{
}

// 0x007262C4 slot 0x00 (falls into the function of RoadSearchDefaultAgent)
f32 shopfollower::ShopFollowerRoadSearchAgent::GetCost(const RoadSearchNode* from, const RoadSearchNode* to)
{
    return RoadSearchDefaultAgent::GetCost(from, to);
}

// 0x00726288 slot 0x04 (falls into the function of RoadSearchDefaultAgent)
f32 shopfollower::ShopFollowerRoadSearchAgent::GetEstimate(const RoadSearchNode* node, const RoadSearchPos* goal)
{
    return RoadSearchDefaultAgent::GetEstimate(node, goal);
}

} // namespace shopfollower
