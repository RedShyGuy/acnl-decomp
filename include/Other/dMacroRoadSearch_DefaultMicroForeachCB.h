#pragma once

#include "decomp.h"
#include "Other/dMacroRoadSearch.h"
#include "Road/dRoadSearchForeachNodeCB.h"

// the callback that blocks the units of the micro window (MacroRoadSearch::SearchMicro sets m_pSearch; the derived classes
// lie in the modules; names other than the class are ours)
// RTTI N15MacroRoadSearch21DefaultMicroForeachCBE @ 0x008CDA84
class MacroRoadSearch::DefaultMicroForeachCB : public ::RoadSearchForeachNodeCB
{
public:
    RoadSearch<IRootLocateRelative>* m_pSearch; // 0x04
};
