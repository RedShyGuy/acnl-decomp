#pragma once

#include "decomp.h"

struct RoadSearchNode;

// the costs of a path search whose goal the agent decides (RoadSearch::Search without a goal; names other than the class
// are ours)
// RTTI 22RoadSearchAgentHasGoal @ 0x008CCE30
class RoadSearchAgentHasGoal
{
public:
    // the cost of the step from from to its neighbor to
    virtual f32 GetCost(const RoadSearchNode* from, const RoadSearchNode* to) = 0; // slot 0x00
    // the estimated cost from node to the goal
    virtual f32 GetEstimate(const RoadSearchNode* node) = 0; // slot 0x04
    // node is a goal
    virtual bool IsGoal(const RoadSearchNode* node) = 0; // slot 0x08
};
