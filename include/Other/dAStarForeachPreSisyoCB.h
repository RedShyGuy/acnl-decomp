#pragma once

#include "decomp.h"
#include "Road/dRoadSearch.h"
#include "Road/dRoadSearchForeachNodeCB.h"

// the units of the road search of Shrunk (AcNpcSpPreSisyo::SetupSearchRoot): a unit stays open when it may be walked on
// (Func51D0FC), has no part of the table 0x89166C, is flat or has a part of the table 0x891697 and is not higher than
// Func6FA0C4 plus half a unit; all others are blocked (class name after the RTTI, all other names are ours)
// RTTI 22AStarForeachPreSisyoCB @ 0x008CCD4C
// vtable 0x008F65D4 (vptr 0x008F65DC), offset_to_top 0, 1 entries
class AStarForeachPreSisyoCB : public ::RoadSearchForeachNodeCB
{
public:
    // (inline)
    explicit AStarForeachPreSisyoCB(RoadSearch<IRootLocateRelative>* search) : m_pSearch(search) {}
    void Call(RoadSearchNode* node) override; // 0x0032D524 slot 0x00

    RoadSearch<IRootLocateRelative>* m_pSearch; // 0x4
};
ASSERT_SIZE(AStarForeachPreSisyoCB, 0x8);
