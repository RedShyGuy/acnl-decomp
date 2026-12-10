#include "Road/dRoadSearchDefaultAgent.h"
#include "nnmfolw/dFollowerRoadSearchAgent.h"

namespace nnmfolw {
// ctor address unknown
nnmfolw::FollowerRoadSearchAgent::FollowerRoadSearchAgent()
{
}

// 0x007607C8 slot 0x00 (branches to the function of RoadSearchDefaultAgent)
f32 nnmfolw::FollowerRoadSearchAgent::GetCost(const RoadSearchNode* from, const RoadSearchNode* to)
{
    return RoadSearchDefaultAgent::GetCost(from, to);
}

// 0x007607C4 slot 0x04 (branches to the function of RoadSearchDefaultAgent)
f32 nnmfolw::FollowerRoadSearchAgent::GetEstimate(const RoadSearchNode* node, const RoadSearchPos* goal)
{
    return RoadSearchDefaultAgent::GetEstimate(node, goal);
}

} // namespace nnmfolw
