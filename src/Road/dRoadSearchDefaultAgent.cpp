#include <math.h>

#include "Road/dRoadSearch.h"
#include "Road/dRoadSearchDefaultAgent.h"

namespace {
// the extra cost of a step against the lane of its row or column (the parity of the other coordinate)
const f32 LANE_COST = 0.25f;
} // namespace

// 0x007262C8 slot 0x00
f32 RoadSearchDefaultAgent::GetCost(const RoadSearchNode* from, const RoadSearchNode* to)
{
    const f32 dx = static_cast<f32>(from->pos.x - to->pos.x);
    const f32 dz = static_cast<f32>(from->pos.z - to->pos.z);
    f32 extra = 0.0f;
    if (dx > 0.0f ? (to->pos.z & 1) != 0 : (to->pos.z & 1) == 0) {
        extra = LANE_COST;
    }
    if (dz > 0.0f ? (to->pos.x & 1) != 0 : (to->pos.x & 1) == 0) {
        extra += LANE_COST;
    }
    return std::sqrt(dx * dx + dz * dz) + extra;
}

// 0x0072628C slot 0x04
f32 RoadSearchDefaultAgent::GetEstimate(const RoadSearchNode* node, const RoadSearchPos* goal)
{
    const f32 dx = static_cast<f32>(node->pos.x - goal->x);
    const f32 dz = static_cast<f32>(node->pos.z - goal->z);
    return std::sqrt(dx * dx + dz * dz);
}
