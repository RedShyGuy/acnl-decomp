#pragma once

#include "decomp.h"
#include "Road/dRoadSearch.h"
#include "Road/dRoadSearchCand.h"

class RoadSearchAgent;
class RoadSearchDefaultAgent;

// The path search over the whole town in two levels (the class and its nested classes are named after the RTTI, everything
// else is ours; ModuleOutdoor uses it): Search finds a route over the quarters of the blocks (the macro grid, set up from
// g_WalkMap by SetupMacro, searched in the four straight directions); SearchMicro then finds the units of the path on a
// window of 12 x 12 units, either up to the next quarter of the route (DefaultMicroAgent) or, on the last quarter, up to
// the goal.
class MacroRoadSearch
{
public:
    class DefaultMicroAgent;
    class DefaultMicroForeachCB;

    // the macro grid from the walk map of the town
    void SetupMacro(); // 0x0029BE78
    // the path of the next part of the route on the micro window; callback blocks the units of the window (false: none)
    bool SearchMicro(DefaultMicroForeachCB* callback, DefaultMicroAgent* microAgent, RoadSearchAgent* agent); // 0x0029BF3C
    // the route over the quarters from the start unit to the goal unit (agent: the costs, NULL: RoadSearchDefaultAgent;
    // false: none)
    bool Search(u8 startX, u8 startZ, u8 goalX, u8 goalZ, RoadSearchAgent* agent); // 0x0029C448

    // the quarter of the town of a unit (out: 2 * block + 0/1 for the half of the block)
    static void ToQuarter(RoadSearchPos* out, const RoadSearchPos* unit); // 0x0029C3A4
    // the kind of a unit (FdInfo::GetKind: the quarter 0..3 of the block) lies in the half of the block at its lower x /
    // lower z
    DECOMP_NOINLINE static bool IsQuarterLowX(u8 kind); // 0x0057C658
    DECOMP_NOINLINE static bool IsQuarterLowZ(u8 kind); // 0x0057C66C

    // the default agents of the searches
    static DefaultMicroAgent s_DefaultMicroAgent;
    static RoadSearchDefaultAgent s_DefaultAgent;

    RoadSearchCand<12, 12, IRootLocateRelative> m_Micro; // 0x0000 the window of the micro search
    RoadSearch<IRootLocateZero> m_Macro;                   // 0x0BA8 the grid of the quarters of the town
    RoadSearchNode m_MacroNodes[14 * 12];                  // 0x0BC4
    RoadSearchPos m_Current;                               // 0x18E4 the unit the path has reached
    RoadSearchPos m_Start;                                 // 0x18E6
    RoadSearchPos m_Goal;                                  // 0x18E8
    RoadSearchNode* m_pRoute;                              // 0x18EC the current quarter of the route (m_Macro.m_pResult)
};
ASSERT_OFFSET(MacroRoadSearch, m_Macro, 0xBA8);
ASSERT_OFFSET(MacroRoadSearch, m_MacroNodes, 0xBC4);
ASSERT_OFFSET(MacroRoadSearch, m_Current, 0x18E4);
ASSERT_SIZE(MacroRoadSearch, 0x18F0);
