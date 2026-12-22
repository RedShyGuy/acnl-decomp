#include <math.h>

#include "Other/dMacroRoadSearch_DefaultMicroAgent.h"

namespace {
// GetCost: the bonus of a step along the direction to the goal
const f32 DIRECTION_BASE = 1.5f;
// GetCost: a step that leaves the start quarter
const f32 OTHER_QUARTER_FACTOR = 2.0f;
} // namespace

// 0x0071BF98 slot 0x00
f32 MacroRoadSearch::DefaultMicroAgent::GetCost(const RoadSearchNode* from, const RoadSearchNode* to)
{
    f32 dx = static_cast<f32>(to->pos.x - from->pos.x);
    f32 dz = static_cast<f32>(to->pos.z - from->pos.z);
    RoadSearchPos toQuarter;
    RoadSearchPos startQuarter;
    const RoadSearchPos unit = to->pos;
    const f32 extra = DIRECTION_BASE - (m_Direction.x * dx + m_Direction.y * dz);
    MacroRoadSearch::ToQuarter(&toQuarter, &unit);
    MacroRoadSearch::ToQuarter(&startQuarter, &m_Start);
    if (startQuarter.x != toQuarter.x || startQuarter.z != toQuarter.z) {
        dx *= OTHER_QUARTER_FACTOR;
        dz *= OTHER_QUARTER_FACTOR;
    }
    return std::sqrt(dx * dx + dz * dz) + extra;
}

// 0x0071BF28 slot 0x04
f32 MacroRoadSearch::DefaultMicroAgent::GetEstimate(const RoadSearchNode* node)
{
    if (m_GoalX > 0) {
        const f32 dx = static_cast<f32>(node->pos.x - m_GoalX);
        if (m_GoalZ <= 0) {
            return dx;
        }
        const f32 dz = static_cast<f32>(node->pos.z - m_GoalZ);
        return std::sqrt(dx * dx + dz * dz);
    }
    if (m_GoalZ <= 0) {
        return 0.0f;
    }
    return static_cast<f32>(node->pos.z - m_GoalZ);
}

// 0x0071C070 slot 0x08
bool MacroRoadSearch::DefaultMicroAgent::IsGoal(const RoadSearchNode* node)
{
    RoadSearchPos quarter;
    const RoadSearchPos unit = node->pos;
    MacroRoadSearch::ToQuarter(&quarter, &unit);
    return m_Quarter.x == quarter.x && m_Quarter.z == quarter.z;
}
