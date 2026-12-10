#pragma once

#include "decomp.h"
#include "Road/dRoadSearchAgent.h"

// the default costs: the distance of the units, plus 0.25 for every coordinate of the step that is odd (names other than
// the class are ours)
// RTTI 22RoadSearchDefaultAgent @ 0x008CCE38
// vtable 0x008F6C3C (vptr 0x008F6C44), offset_to_top 0, 2 entries
class RoadSearchDefaultAgent : public ::RoadSearchAgent
{
public:
    f32 GetCost(const RoadSearchNode* from, const RoadSearchNode* to) override; // 0x007262C8 slot 0x00
    // the distance from node to goal
    f32 GetEstimate(const RoadSearchNode* node, const RoadSearchPos* goal) override; // 0x0072628C slot 0x04
};
