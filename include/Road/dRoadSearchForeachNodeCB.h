#pragma once

#include "decomp.h"

struct RoadSearchNode;

// a callback for every node of a grid (RoadSearch::ForEachNode; the derived classes block nodes; names other than the
// class are ours)
// RTTI 23RoadSearchForeachNodeCB @ 0x008CCF38
class RoadSearchForeachNodeCB
{
public:
    virtual void Call(RoadSearchNode* node) = 0; // slot 0x00
};
