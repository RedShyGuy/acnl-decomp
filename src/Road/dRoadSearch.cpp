#include "Road/dRoadSearch.h"
#include "Road/dRoadSearchCand.h"
#include "Road/dRoadSearchAgent.h"
#include "Road/dRoadSearchAgentHasGoal.h"
#include "Road/dRoadSearchCandCore.h"
#include "Road/dRoadSearchForeachNodeCB.h"
#include "Road/dRoadSearchSetupCandCB.h"

// 0x00274CE0 (name is ours)
RoadSearchNode::RoadSearchNode() : cost(0.0f), score(0.0f), parent(NULL), next(NULL)
{
    dirs.m_Bits = 0;
    state = STATE_NONE;
}

namespace {
// (inline) the directions out of the grid at the edges are closed
inline void CloseEdges(RoadSearchNode* node, u8 x, u8 z, u8 firstX, u8 lastX, u8 firstZ, u8 lastZ)
{
    if (x == firstX) {
        node->dirs.Set(ROAD_SEARCH_DIR_NEG_X, false);
        node->dirs.Set(ROAD_SEARCH_DIR_NEG_X_NEG_Z, false);
        node->dirs.Set(ROAD_SEARCH_DIR_NEG_X_POS_Z, false);
    } else if (x == lastX) {
        node->dirs.Set(ROAD_SEARCH_DIR_POS_X, false);
        node->dirs.Set(ROAD_SEARCH_DIR_POS_X_NEG_Z, false);
        node->dirs.Set(ROAD_SEARCH_DIR_POS_X_POS_Z, false);
    }
    if (z == firstZ) {
        node->dirs.Set(ROAD_SEARCH_DIR_NEG_Z, false);
        node->dirs.Set(ROAD_SEARCH_DIR_NEG_X_NEG_Z, false);
        node->dirs.Set(ROAD_SEARCH_DIR_POS_X_NEG_Z, false);
    } else if (z == lastZ) {
        node->dirs.Set(ROAD_SEARCH_DIR_POS_Z, false);
        node->dirs.Set(ROAD_SEARCH_DIR_NEG_X_POS_Z, false);
        node->dirs.Set(ROAD_SEARCH_DIR_POS_X_POS_Z, false);
    }
}

// (inline) the opposite direction
inline u8 GetOpposite(u8 dir)
{
    return (dir & 1) == 0 ? dir + 1 : dir - 1;
}
} // namespace

template <typename TRoot>
void RoadSearch<TRoot>::Initialize()
{
    m_pFlood = NULL;
    m_pOpen = NULL;
    const u8 firstX = this->GetRootX();
    const u8 firstZ = this->GetRootZ();
    const s32 endX = m_Width + firstX;
    const s32 endZ = m_Height + firstZ;
    s32 x = firstX;
    s32 z = firstZ;
    for (u32 i = 0; i < m_Num; i++) {
        RoadSearchNode* node = GetNode(x, z);
        node->Setup(x, z);
        CloseEdges(node, x, z, firstX, endX - 1, firstZ, endZ - 1);
        x++;
        if (x == endX) {
            x = firstX;
            z++;
        }
    }
}

template <typename TRoot>
void RoadSearch<TRoot>::ForEachNode(RoadSearchForeachNodeCB* callback)
{
    const u8 firstX = this->GetRootX();
    const s32 endX = m_Width + firstX;
    s32 x = firstX;
    s32 z = this->GetRootZ();
    for (u32 i = 0; i < m_Num; i++) {
        callback->Call(GetNode(x, z));
        x++;
        if (x == endX) {
            x = firstX;
            z++;
        }
    }
}

template <typename TRoot>
DECOMP_NOINLINE void RoadSearch<TRoot>::Reset()
{
    m_pOpen = NULL;
    m_pFlood = NULL;
    const u8 firstX = this->GetRootX();
    const s32 endX = m_Width + firstX;
    s32 x = firstX;
    s32 z = this->GetRootZ();
    for (u32 i = 0; i < m_Num; i++) {
        RoadSearchNode* node = GetNode(x, z);
        if (node->state != RoadSearchNode::STATE_BLOCKED) {
            node->Clear();
        }
        x++;
        if (x == endX) {
            x = firstX;
            z++;
        }
    }
}

template <typename TRoot>
void RoadSearch<TRoot>::Block(s32 x, s32 z)
{
    RoadSearchNode* node = GetNode(x, z);
    node->state = RoadSearchNode::STATE_BLOCKED;
    for (u8 dir = 0; dir < ROAD_SEARCH_DIR_NUM; dir++) {
        RoadSearchNode* neighbor = GetNeighbor(node, dir);
        if (neighbor == NULL) {
            continue;
        }
        const u8 opposite = GetOpposite(dir);
        node->dirs.Set(dir, false);
        neighbor->dirs.Set(opposite, false);
        // the diagonals of the neighbor that pass the blocked node
        switch (dir) {
        case ROAD_SEARCH_DIR_NEG_X:
            neighbor->dirs.Set(ROAD_SEARCH_DIR_POS_X_NEG_Z, false);
            neighbor->dirs.Set(ROAD_SEARCH_DIR_POS_X_POS_Z, false);
            break;
        case ROAD_SEARCH_DIR_POS_X:
            neighbor->dirs.Set(ROAD_SEARCH_DIR_NEG_X_NEG_Z, false);
            neighbor->dirs.Set(ROAD_SEARCH_DIR_NEG_X_POS_Z, false);
            break;
        case ROAD_SEARCH_DIR_NEG_Z:
            neighbor->dirs.Set(ROAD_SEARCH_DIR_NEG_X_POS_Z, false);
            neighbor->dirs.Set(ROAD_SEARCH_DIR_POS_X_POS_Z, false);
            break;
        case ROAD_SEARCH_DIR_POS_Z:
            neighbor->dirs.Set(ROAD_SEARCH_DIR_NEG_X_NEG_Z, false);
            neighbor->dirs.Set(ROAD_SEARCH_DIR_POS_X_NEG_Z, false);
            break;
        }
    }
}

template <typename TRoot>
DECOMP_NOINLINE RoadSearchNode* RoadSearch<TRoot>::GetNeighbor(RoadSearchNode* node, u8 dir)
{
    // (BitFlag8::Test, inline here)
    if (dir >= ROAD_SEARCH_DIR_NUM || ((node->dirs.m_Bits >> (dir & 7)) & 1) == 0) {
        return NULL;
    }
    RoadSearchPos pos = node->pos;
    switch (dir) {
    case ROAD_SEARCH_DIR_NEG_X:
        pos.x--;
        break;
    case ROAD_SEARCH_DIR_POS_X:
        pos.x++;
        break;
    case ROAD_SEARCH_DIR_NEG_Z:
        pos.z--;
        break;
    case ROAD_SEARCH_DIR_POS_Z:
        pos.z++;
        break;
    case ROAD_SEARCH_DIR_NEG_X_NEG_Z:
        pos.x--;
        pos.z--;
        break;
    case ROAD_SEARCH_DIR_POS_X_POS_Z:
        pos.x++;
        pos.z++;
        break;
    case ROAD_SEARCH_DIR_POS_X_NEG_Z:
        pos.x++;
        pos.z--;
        break;
    case ROAD_SEARCH_DIR_NEG_X_POS_Z:
        pos.x--;
        pos.z++;
        break;
    default:
        return NULL;
    }
    return GetNode(pos.x, pos.z);
}

template <typename TRoot>
DECOMP_NOINLINE void RoadSearch<TRoot>::InsertOpen(RoadSearchNode* node)
{
    RoadSearchNode** link = &m_pOpen;
    for (RoadSearchNode* other = *link; other != NULL; other = *link) {
        if (other->score > node->score) {
            node->next = other;
            node->state = RoadSearchNode::STATE_OPEN;
            *link = node;
            return;
        }
        link = &other->next;
    }
    node->next = NULL;
    *link = node;
}

namespace {
// (inline) the path from goal back to start is linked from start on (RoadSearch::m_pResult is start)
inline void LinkPath(RoadSearchNode* goal, RoadSearchNode* start)
{
    RoadSearchNode* node = goal;
    node->next = NULL;
    if (node == start) {
        return;
    }
    do {
        RoadSearchNode* parent = node->parent;
        if (parent != NULL) {
            parent->next = node;
        }
        node->state = RoadSearchNode::STATE_PATH;
        node = parent;
    } while (node != start);
}

// (inline) the node leaves the open list
inline void RemoveOpen(RoadSearchNode** list, RoadSearchNode* node)
{
    RoadSearchNode** link = list;
    for (RoadSearchNode* other = *link; other != NULL; other = *link) {
        if (other == node) {
            *link = node->next;
            break;
        }
        link = &other->next;
    }
}
} // namespace

template <typename TRoot>
template <s32 DIR_NUM>
s32 RoadSearch<TRoot>::Search(RoadSearchPos start, RoadSearchPos goal, RoadSearchAgent* agent)
{
    if (!this->IsInRange(start, m_Width, m_Height) || !this->IsInRange(goal, m_Width, m_Height)) {
        return RESULT_OUT_OF_RANGE;
    }
    Reset();
    RoadSearchNode* startNode = GetNode(start.x, start.z);
    RoadSearchNode* goalNode = GetNode(goal.x, goal.z);
    startNode->cost = 0.0f;
    InsertOpen(startNode);
    m_pResult = NULL;
    RoadSearchNode* node;
    while ((node = m_pOpen) != NULL) {
        m_pOpen = node->next;
        node->state = RoadSearchNode::STATE_NONE;
        if (node == goalNode) {
            LinkPath(node, startNode);
            m_pResult = startNode;
            return RESULT_FOUND;
        }
        for (u8 dir = 0; dir < DIR_NUM; dir++) {
            RoadSearchNode* neighbor = GetNeighbor(node, dir);
            if (neighbor == NULL) {
                continue;
            }
            const f32 cost = agent->GetCost(node, neighbor) + node->cost;
            if ((neighbor->state == RoadSearchNode::STATE_OPEN || neighbor->state == RoadSearchNode::STATE_CLOSED) &&
                neighbor->cost <= cost) {
                continue;
            }
            neighbor->parent = node;
            neighbor->cost = cost;
            neighbor->score = cost + agent->GetEstimate(neighbor, &goal);
            // (InsertOpen only marks a node that it puts in front of another one as open)
            if (neighbor->state == RoadSearchNode::STATE_CLOSED) {
                neighbor->state = RoadSearchNode::STATE_NONE;
            }
            if (neighbor->state == RoadSearchNode::STATE_OPEN) {
                RemoveOpen(&m_pOpen, neighbor);
                InsertOpen(neighbor);
            } else {
                InsertOpen(neighbor);
                neighbor->state = RoadSearchNode::STATE_OPEN;
            }
        }
        node->state = RoadSearchNode::STATE_CLOSED;
    }
    return RESULT_NOT_FOUND;
}

template <typename TRoot>
template <s32 DIR_NUM>
s32 RoadSearch<TRoot>::Search(RoadSearchPos start, RoadSearchAgentHasGoal* agent)
{
    if (!this->IsInRange(start, m_Width, m_Height)) {
        return RESULT_OUT_OF_RANGE;
    }
    Reset();
    RoadSearchNode* startNode = GetNode(start.x, start.z);
    startNode->cost = 0.0f;
    InsertOpen(startNode);
    m_pResult = NULL;
    RoadSearchNode* node;
    while ((node = m_pOpen) != NULL) {
        m_pOpen = node->next;
        node->state = RoadSearchNode::STATE_NONE;
        if (agent->IsGoal(node)) {
            LinkPath(node, startNode);
            m_pResult = startNode;
            return RESULT_FOUND;
        }
        for (u8 dir = 0; dir < DIR_NUM; dir++) {
            RoadSearchNode* neighbor = GetNeighbor(node, dir);
            if (neighbor == NULL) {
                continue;
            }
            const f32 cost = agent->GetCost(node, neighbor) + node->cost;
            if ((neighbor->state == RoadSearchNode::STATE_OPEN || neighbor->state == RoadSearchNode::STATE_CLOSED) &&
                neighbor->cost <= cost) {
                continue;
            }
            neighbor->parent = node;
            neighbor->cost = cost;
            neighbor->score = cost + agent->GetEstimate(neighbor);
            // (InsertOpen only marks a node that it puts in front of another one as open)
            if (neighbor->state == RoadSearchNode::STATE_CLOSED) {
                neighbor->state = RoadSearchNode::STATE_NONE;
            }
            if (neighbor->state == RoadSearchNode::STATE_OPEN) {
                RemoveOpen(&m_pOpen, neighbor);
                InsertOpen(neighbor);
            } else {
                InsertOpen(neighbor);
                neighbor->state = RoadSearchNode::STATE_OPEN;
            }
        }
        node->state = RoadSearchNode::STATE_CLOSED;
    }
    return RESULT_NOT_FOUND;
}

template <typename TRoot>
void RoadSearchCandBase<TRoot>::SetupCandidates(s32 x, s32 z, RoadSearchSetupCandCB* callback)
{
    this->Reset();
    if (!this->IsInside(x, z, this->m_Width, this->m_Height)) {
        u8 clampedX = x;
        u8 clampedZ = z;
        this->ClampInside(clampedX, clampedZ, this->m_Width, this->m_Height);
        x = clampedX;
        z = clampedZ;
    }
    RoadSearchNode* node = this->GetNode(x, z);
    m_pCandidates->Clear();
    if (node->state == RoadSearchNode::STATE_BLOCKED) {
        return;
    }
    node->next = this->m_pFlood;
    this->m_pFlood = node;
    node->state = RoadSearchNode::STATE_OPEN;
    while ((node = this->m_pFlood) != NULL) {
        this->m_pFlood = node->next;
        if (callback == NULL || callback->Call(node)) {
            m_pCandidates->Add(this->GetIndex(node->pos.x, node->pos.z, m_pCandidates->m_Width));
        }
        for (u8 dir = 0; dir < ROAD_SEARCH_DIR_NUM; dir++) {
            RoadSearchNode* neighbor = this->GetNeighbor(node, dir);
            if (neighbor == NULL || neighbor->state == RoadSearchNode::STATE_OPEN ||
                neighbor->state == RoadSearchNode::STATE_CLOSED) {
                continue;
            }
            neighbor->next = this->m_pFlood;
            this->m_pFlood = neighbor;
            neighbor->state = RoadSearchNode::STATE_OPEN;
        }
        node->state = RoadSearchNode::STATE_CLOSED;
    }
}

// the grids from the units 0, 0 (one copy of all sizes in the original)
// 0x007CF740 (name is ours)
template void RoadSearch<IRootLocateZero>::Initialize();
// 0x007CF8F0 (name is ours)
template void RoadSearch<IRootLocateZero>::ForEachNode(RoadSearchForeachNodeCB*);
// 0x007CF960 (name is ours)
template void RoadSearch<IRootLocateZero>::Reset();
// 0x007CF168 (name is ours)
template void RoadSearch<IRootLocateZero>::Block(s32, s32);
// 0x007CF2BC (name is ours)
template RoadSearchNode* RoadSearch<IRootLocateZero>::GetNeighbor(RoadSearchNode*, u8);
// 0x007CF458 (name is ours)
template void RoadSearch<IRootLocateZero>::InsertOpen(RoadSearchNode*);
// 0x007CEED0 (name is ours)
template s32 RoadSearch<IRootLocateZero>::Search<8>(RoadSearchPos, RoadSearchPos, RoadSearchAgent*);
// 0x007CF4A8 (name is ours; MacroRoadSearch)
template s32 RoadSearch<IRootLocateZero>::Search<4>(RoadSearchPos, RoadSearchPos, RoadSearchAgent*);
// 0x007D2F64 (name is ours)
template void RoadSearchCandBase<IRootLocateZero>::SetupCandidates(s32, s32, RoadSearchSetupCandCB*);

// the windows from a root
// 0x007D02C0 (name is ours)
template void RoadSearch<IRootLocateRelative>::Initialize();
// 0x007D04AC (name is ours)
template void RoadSearch<IRootLocateRelative>::ForEachNode(RoadSearchForeachNodeCB*);
// 0x007D0534 (name is ours)
template void RoadSearch<IRootLocateRelative>::Reset();
// 0x007CFF58 (name is ours)
template void RoadSearch<IRootLocateRelative>::Block(s32, s32);
// 0x007D00BC (name is ours)
template RoadSearchNode* RoadSearch<IRootLocateRelative>::GetNeighbor(RoadSearchNode*, u8);
// 0x007D0270 (name is ours)
template void RoadSearch<IRootLocateRelative>::InsertOpen(RoadSearchNode*);
// 0x007CFC80 (name is ours)
template s32 RoadSearch<IRootLocateRelative>::Search<8>(RoadSearchPos, RoadSearchPos, RoadSearchAgent*);
// 0x007CF9F0 (name is ours; MacroRoadSearch)
template s32 RoadSearch<IRootLocateRelative>::Search<8>(RoadSearchPos, RoadSearchAgentHasGoal*);
// 0x007D30D4 (name is ours)
template void RoadSearchCandBase<IRootLocateRelative>::SetupCandidates(s32, s32, RoadSearchSetupCandCB*);

// (the copy of the inline constructor that ModuleOutdoor calls)
// 0x007D05DC (name is ours)
template RoadSearchCand<16, 16, IRootLocateZero>::RoadSearchCand();
