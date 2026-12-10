#pragma once

#include "decomp.h"
#include "Road/dRoadSearchDefaultAgent.h"

namespace nnmfolw {
// RTTI N7nnmfolw23FollowerRoadSearchAgentE @ 0x008D3F88
// vtable 0x0090BD80 (vptr 0x0090BD88), offset_to_top 0, 2 entries
class FollowerRoadSearchAgent : public ::RoadSearchDefaultAgent
{
public:
    FollowerRoadSearchAgent(); // ctor address unknown
    f32 GetCost(const RoadSearchNode* from, const RoadSearchNode* to) override; // 0x007607C8 slot 0x00
    f32 GetEstimate(const RoadSearchNode* node, const RoadSearchPos* goal) override; // 0x007607C4 slot 0x04
};
} // namespace nnmfolw
