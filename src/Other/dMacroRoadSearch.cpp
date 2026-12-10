#include "Other/dMacroRoadSearch.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "field/dFdInfo.h"
#include "Other/dMacroRoadSearch_DefaultMicroAgent.h"
#include "Other/dMacroRoadSearch_DefaultMicroForeachCB.h"
#include "Road/dRoadSearchDefaultAgent.h"
#include "sead/seadMathCalcCommon.h"

// (the static initializer of the default agents)
// 0x0079B250 (static initializer)

// 0x00A19658
MacroRoadSearch::DefaultMicroAgent MacroRoadSearch::s_DefaultMicroAgent;
// 0x0095437C
RoadSearchDefaultAgent MacroRoadSearch::s_DefaultAgent;

namespace {
// SearchMicro: the offsets of the root of the window from the current unit when the route moves in +/- x (z)
const s32 WINDOW_OFFSET_FORWARD = 3;
const s32 WINDOW_OFFSET_BACKWARD = 9;
// when the route does not move in x (z): by the place of the unit in its half of the block
const s32 WINDOW_OFFSET_NEAR = 5;
const s32 WINDOW_OFFSET_FAR = 7;

// (inline) the offset of the window when the route goes straight on in the other axis
inline s32 GetSideOffset(bool isLowHalf, u8 unit)
{
    if (isLowHalf) {
        return (unit & 15) < 4 ? WINDOW_OFFSET_NEAR : WINDOW_OFFSET_FAR;
    }
    return (unit & 15) < 12 ? WINDOW_OFFSET_NEAR : WINDOW_OFFSET_FAR;
}
} // namespace

// 0x0029BE78 (name is ours)
void MacroRoadSearch::SetupMacro()
{
    m_Macro.m_pFlood = NULL;
    m_Macro.m_pOpen = NULL;
    const s32 width = m_Macro.m_Width;
    s32 x = 0;
    s32 z = 0;
    for (u32 i = 0; i < m_Macro.m_Num; i++) {
        RoadSearchNode* node = &m_MacroNodes[i];
        node->Setup(x, z);
        node->dirs = g_WalkMap[i].dirs;
        node->state = g_WalkMap[i].state;
        x++;
        if (x == width) {
            x = 0;
            z++;
        }
    }
    m_Macro.Reset();
}

// 0x0029BF3C (name is ours)
bool MacroRoadSearch::SearchMicro(DefaultMicroForeachCB* callback, DefaultMicroAgent* microAgent, RoadSearchAgent* agent)
{
    RoadSearchNode* route = m_pRoute;
    if (route != NULL && route->next != NULL) {
        // the window reaches into the next quarter of the route
        const RoadSearchPos next = route->next->pos;
        const s32 dx = next.x - route->pos.x;
        const s32 dz = next.z - route->pos.z;
        s32 offsetX;
        if (dx > 0) {
            offsetX = WINDOW_OFFSET_FORWARD;
        } else if (dx < 0) {
            offsetX = WINDOW_OFFSET_BACKWARD;
        } else {
            const u8 kind = FdInfo::GetKind(m_Current.x, m_Current.z, FIELD_NAME_TOWN);
            offsetX = GetSideOffset(IsQuarterLowX(kind), m_Current.x);
        }
        s32 offsetZ;
        if (dz > 0) {
            offsetZ = WINDOW_OFFSET_FORWARD;
        } else if (dz < 0) {
            offsetZ = WINDOW_OFFSET_BACKWARD;
        } else {
            const u8 kind = FdInfo::GetKind(m_Current.x, m_Current.z, FIELD_NAME_TOWN);
            offsetZ = GetSideOffset(IsQuarterLowZ(kind), m_Current.z);
        }
        m_Micro.SetRoot(m_Current.x - offsetX, m_Current.z - offsetZ);
        m_Micro.Initialize();
        u8 goalX = m_Goal.x;
        u8 goalZ = m_Goal.z;
        m_Micro.ClampInside(goalX, goalZ, m_Micro.m_Width, m_Micro.m_Height);
        callback->m_pSearch = &m_Micro;
        m_Micro.ForEachNode(callback);
        microAgent->m_GoalX = dx == 0 ? -1 : goalX;
        microAgent->m_GoalZ = dz == 0 ? -1 : goalZ;
        microAgent->m_Quarter = next;
        const f32 currentX = m_Current.x;
        const f32 currentZ = m_Current.z;
        const f32 targetX = m_Goal.x;
        const f32 targetZ = m_Goal.z;
        microAgent->m_LineA = targetZ - currentZ;
        microAgent->m_LineB = -(targetX - currentX);
        microAgent->m_LineC = -(microAgent->m_LineA * currentX + microAgent->m_LineB * currentZ);
        microAgent->m_Direction.x = static_cast<f32>(m_Goal.x - m_Current.x);
        microAgent->m_Direction.y = static_cast<f32>(m_Goal.z - m_Current.z);
        sead::Vector2CalcCtr<f32>::normalize(microAgent->m_Direction);
        microAgent->m_Start = m_Current;
        if (m_Micro.Search<ROAD_SEARCH_DIR_NUM>(m_Current, microAgent) != RoadSearch<IRootLocateRelative>::RESULT_FOUND) {
            return false;
        }
    } else {
        // the goal lies on the last quarter: a window around the current unit
        m_Micro.SetRoot(m_Current.x - ((m_Current.x & 7) + 2), m_Current.z - ((m_Current.z & 7) + 2));
        m_Micro.Initialize();
        callback->m_pSearch = &m_Micro;
        m_Micro.ForEachNode(callback);
        if (m_Micro.Search<ROAD_SEARCH_DIR_NUM>(m_Current, m_Goal, agent) != RoadSearch<IRootLocateRelative>::RESULT_FOUND) {
            return false;
        }
    }
    if (m_pRoute != NULL) {
        m_pRoute = m_pRoute->next;
    }
    return true;
}

// 0x0029C3A4 (name is ours)
void MacroRoadSearch::ToQuarter(RoadSearchPos* out, const RoadSearchPos* unit)
{
    s32 blockX;
    s32 blockZ;
    s32 unitX;
    s32 unitZ;
    FdInfo::ToBlockAndLocalUnit(blockX, blockZ, unitX, unitZ, unit->x, unit->z);
    const u8 kind = FdInfo::GetKind(blockX, blockZ, unitX, unitZ, FIELD_NAME_TOWN);
    out->x = blockX * 2;
    if (!IsQuarterLowX(kind)) {
        out->x++;
    }
    out->z = blockZ * 2;
    if (!IsQuarterLowZ(kind)) {
        out->z++;
    }
}

// 0x0029C448 (name is ours)
bool MacroRoadSearch::Search(u8 startX, u8 startZ, u8 goalX, u8 goalZ, RoadSearchAgent* agent)
{
    RoadSearchDefaultAgent defaultAgent;
    m_Start.x = startX;
    m_Start.z = startZ;
    m_Current = m_Start;
    m_Goal.x = goalX;
    m_Goal.z = goalZ;
    RoadSearchPos startQuarter;
    RoadSearchPos goalQuarter;
    if (agent == NULL) {
        agent = &defaultAgent;
    }
    ToQuarter(&startQuarter, &m_Start);
    ToQuarter(&goalQuarter, &m_Goal);
    m_Macro.Reset();
    if (m_Macro.Search<ROAD_SEARCH_DIR_STRAIGHT_NUM>(startQuarter, goalQuarter, agent) !=
        RoadSearch<IRootLocateZero>::RESULT_FOUND) {
        return false;
    }
    m_pRoute = m_Macro.m_pResult;
    return true;
}

// 0x0057C658 (name is ours; a copy in the shared code)
bool MacroRoadSearch::IsQuarterLowX(u8 kind)
{
    return kind == 0 || kind == 2;
}

// 0x0057C66C (name is ours; a copy in the shared code)
bool MacroRoadSearch::IsQuarterLowZ(u8 kind)
{
    return kind == 0 || kind == 1;
}
