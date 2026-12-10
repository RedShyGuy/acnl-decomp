#pragma once

#include "decomp.h"

struct RoadSearchNode;
struct RoadSearchPos;

// the costs of a path search with a goal (RoadSearch::Search; names other than the class are ours)
// RTTI 15RoadSearchAgent @ 0x008CC128
class RoadSearchAgent
{
public:
    // the cost of the step from from to its neighbor to
    virtual f32 GetCost(const RoadSearchNode* from, const RoadSearchNode* to) = 0; // slot 0x00
    // the estimated cost from node to goal
    virtual f32 GetEstimate(const RoadSearchNode* node, const RoadSearchPos* goal) = 0; // slot 0x04
};
