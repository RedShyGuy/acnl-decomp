#pragma once

#include "decomp.h"

struct RoadSearchNode;

// decides which nodes that the flood fill reaches become candidates (RoadSearchCandBase::SetupCandidates; names other
// than the class are ours)
// RTTI 21RoadSearchSetupCandCB @ 0x008CCD30
class RoadSearchSetupCandCB
{
public:
    virtual bool Call(const RoadSearchNode* node) = 0; // slot 0x00
};
