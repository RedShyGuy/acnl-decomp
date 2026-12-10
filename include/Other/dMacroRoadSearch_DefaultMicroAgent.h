#pragma once

#include "decomp.h"
#include "nn/math/math_Vector2.h"
#include "Other/dMacroRoadSearch.h"
#include "Road/dRoadSearchAgentHasGoal.h"

// the agent of the micro search (MacroRoadSearch::SearchMicro sets it up): its goal is the next quarter of the route; the
// steps along the direction to the goal are cheaper, a step out of the start quarter counts double (names other than the
// class are ours)
// RTTI N15MacroRoadSearch17DefaultMicroAgentE @ 0x008CDA78
// vtable 0x008FB9EC (vptr 0x008FB9F4), offset_to_top 0, 3 entries
class MacroRoadSearch::DefaultMicroAgent : public ::RoadSearchAgentHasGoal
{
public:
    // (inline)
    DefaultMicroAgent() : m_LineA(0.0f), m_LineB(0.0f), m_LineC(0.0f) {}

    f32 GetCost(const RoadSearchNode* from, const RoadSearchNode* to) override; // 0x0071BF98 slot 0x00
    // the distance to the goal column / row of the window (-1: none)
    f32 GetEstimate(const RoadSearchNode* node) override; // 0x0071BF28 slot 0x04
    // node lies in m_Quarter
    bool IsGoal(const RoadSearchNode* node) override; // 0x0071C070 slot 0x08

    s32 m_GoalX;                  // 0x04 the column of the goal in the window (-1: the route does not move in x)
    s32 m_GoalZ;                  // 0x08 the row (-1: the route does not move in z)
    RoadSearchPos m_Quarter;      // 0x0C the next quarter of the route
    RoadSearchPos m_Start;        // 0x0E the start unit
    f32 m_LineA;                  // 0x10 the line from the start to the goal of MacroRoadSearch: a * x + b * z + c = 0
    f32 m_LineB;                  // 0x14
    f32 m_LineC;                  // 0x18
    nn::math::VEC2 m_Direction;   // 0x1C the direction from the start to the goal
};
ASSERT_SIZE(MacroRoadSearch::DefaultMicroAgent, 0x24);
