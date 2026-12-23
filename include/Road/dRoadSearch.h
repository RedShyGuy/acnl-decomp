#pragma once

#include <string.h>

#include "decomp.h"
#include "Other/dBitFlag8.h"

class RoadSearchAgent;
class RoadSearchAgentHasGoal;
class RoadSearchCandCore;
class RoadSearchForeachNodeCB;
class RoadSearchSetupCandCB;

// The path search on a grid of units (an A* search with the agents RoadSearchAgent / RoadSearchAgentHasGoal; the callback
// classes RoadSearchForeachNodeCB and RoadSearchSetupCandCB are named after the RTTI, everything else is ours). A grid
// RoadSearch<TRoot> has width x height nodes; with IRootLocateZero it covers the units 0..width-1, with IRootLocateRelative
// a window that starts at a root unit. The nodes are linked to their neighbors in eight directions; a blocked node is cut
// off. The code of the grids lies in the template area of the original: armlink folded the copies of all sizes, so there
// is one copy per kind of root.

// a unit on the grid (passed by value in a register)
struct RoadSearchPos
{
    RoadSearchPos() : x(0), z(0) {}

    u8 x; // 0x0
    u8 z; // 0x1
};
ASSERT_SIZE(RoadSearchPos, 0x2);

// the directions from a node to its neighbors (the opposite direction is dir ^ 1)
enum RoadSearchDirection
{
    ROAD_SEARCH_DIR_NEG_X = 0,
    ROAD_SEARCH_DIR_POS_X = 1,
    ROAD_SEARCH_DIR_NEG_Z = 2,
    ROAD_SEARCH_DIR_POS_Z = 3,
    ROAD_SEARCH_DIR_NEG_X_NEG_Z = 4,
    ROAD_SEARCH_DIR_POS_X_POS_Z = 5,
    ROAD_SEARCH_DIR_POS_X_NEG_Z = 6,
    ROAD_SEARCH_DIR_NEG_X_POS_Z = 7,
    ROAD_SEARCH_DIR_NUM = 8,
    // the macro search of MacroRoadSearch only goes straight
    ROAD_SEARCH_DIR_STRAIGHT_NUM = 4,
};

// a node of a grid (20 bytes)
struct RoadSearchNode
{
    enum State
    {
        STATE_NONE = 0,
        STATE_OPEN = 1,    // in the open list (or the list of the flood fill)
        STATE_CLOSED = 2,  // visited
        STATE_BLOCKED = 3, // cannot be entered (Block; Reset keeps it)
        STATE_PATH = 4,    // a node of the path that was found
    };

    RoadSearchNode(); // 0x00274CE0

    // (inline) the node at x, z with all directions open
    void Setup(u8 newX, u8 newZ);
    // (inline) the state of the search is cleared
    void Clear();

    RoadSearchPos pos;      // 0x00
    BitFlag8 dirs;          // 0x02 the directions to the neighbors (RoadSearchDirection)
    u8 state;               // 0x03 State
    f32 cost;               // 0x04 the cost from the start
    f32 score;              // 0x08 the cost plus the estimate of the agent (the open list is sorted by it)
    RoadSearchNode* parent; // 0x0C the node it was reached from
    RoadSearchNode* next;   // 0x10 the next node of the open list, of the flood fill or of the path
};
ASSERT_SIZE(RoadSearchNode, 0x14);

// the grid covers the units 0..width-1, 0..height-1
struct IRootLocateZero
{
    // (inline) the index of the node of x, z
    s32 GetIndex(s32 x, s32 z, s32 width) const { return z * width + x; }
    // (inline) whether x, z lies on the grid / x, z are moved onto it (only from above)
    bool IsInside(s32 x, s32 z, s32 width, s32 height) const { return (x >= 0 && width > x) && (z >= 0 && height > z); }
    void ClampInside(u8& x, u8& z, s32 width, s32 height) const
    {
        if (x > static_cast<u8>(width - 1)) {
            x = width - 1;
        }
        if (z > static_cast<u8>(height - 1)) {
            z = height - 1;
        }
    }
    bool IsInRange(RoadSearchPos pos, s32 width, s32 height) const
    {
        return pos.x <= static_cast<u8>(width - 1) && pos.z <= static_cast<u8>(height - 1);
    }
    // (inline) the first unit of the grid
    u8 GetRootX() const { return 0; }
    u8 GetRootZ() const { return 0; }
    // (inline) the root at construction (nothing to do)
    void SetupBounds(s32 /* width */, s32 /* height */) {}
};

// the grid is a window that starts at the root x, z; the root stays within the bounds
struct IRootLocateRelative
{
    IRootLocateRelative() : m_X(0), m_Z(0), m_MinX(0), m_MinZ(0), m_MaxX(255), m_MaxZ(255) {}

    // (inline) the bounds; the root is clamped into them
    void SetBounds(u8 minX, u8 minZ, u8 maxX, u8 maxZ)
    {
        m_MinX = minX;
        m_MinZ = minZ;
        m_MaxX = maxX;
        m_MaxZ = maxZ;
        SetRoot(m_X, m_Z);
    }
    // (inline) the root, clamped into the bounds
    void SetRoot(u8 x, u8 z)
    {
        if (x < m_MinX) {
            x = m_MinX;
        } else if (x > m_MaxX) {
            x = m_MaxX;
        }
        m_X = x;
        if (z < m_MinZ) {
            z = m_MinZ;
        } else if (z > m_MaxZ) {
            z = m_MaxZ;
        }
        m_Z = z;
    }
    // (inline) the bounds at construction: the window stays on the units 16..95
    void SetupBounds(s32 width, s32 height) { SetBounds(BOUND_MIN, BOUND_MIN, BOUND_END - width, BOUND_END - height); }

    s32 GetIndex(s32 x, s32 z, s32 width) const { return (z - m_Z) * width + (x - m_X); }
    bool IsInside(s32 x, s32 z, s32 width, s32 height) const
    {
        const s32 dx = x - m_X;
        const s32 dz = z - m_Z;
        return (dx >= 0 && width > dx) && (dz >= 0 && height > dz);
    }
    void ClampInside(u8& x, u8& z, s32 width, s32 height) const
    {
        const u8 maxX = m_X + width - 1;
        if (x < m_X) {
            x = m_X;
        } else if (x > maxX) {
            x = maxX;
        }
        const u8 maxZ = m_Z + height - 1;
        if (z < m_Z) {
            z = m_Z;
        } else if (z > maxZ) {
            z = maxZ;
        }
    }
    bool IsInRange(RoadSearchPos pos, s32 width, s32 height) const
    {
        return (pos.x >= m_X && static_cast<u8>(m_X + width - 1) >= pos.x) &&
               (pos.z >= m_Z && static_cast<u8>(m_Z + height - 1) >= pos.z);
    }
    u8 GetRootX() const { return m_X; }
    u8 GetRootZ() const { return m_Z; }

    static const u8 BOUND_MIN = 16;
    static const s32 BOUND_END = 96;

    u8 m_X;    // 0x0 the root
    u8 m_Z;    // 0x1
    u8 m_MinX; // 0x2 the bounds of the root
    u8 m_MinZ; // 0x3
    u8 m_MaxX; // 0x4
    u8 m_MaxZ; // 0x5
};
ASSERT_SIZE(IRootLocateRelative, 0x6);

// a grid of nodes (the nodes lie in the derived class)
template <typename TRoot>
class RoadSearch : public TRoot
{
public:
    // the results of the searches
    enum Result
    {
        RESULT_NOT_FOUND = 0,
        RESULT_OUT_OF_RANGE = 1, // the start or the goal is not on the grid
        RESULT_FOUND = 2,        // m_pResult is the start, its next nodes are the path
    };

    // (inline)
    RoadSearch(s32 width, s32 height, RoadSearchNode* nodes)
        : m_Width(width), m_Height(height), m_Num(width * height), m_pNodes(nodes), m_pOpen(NULL), m_pFlood(NULL),
          m_pResult(NULL)
    {
    }

    // the nodes are set up with their units; the directions out of the grid are closed
    void Initialize();
    // callback is called for every node
    void ForEachNode(RoadSearchForeachNodeCB* callback);
    // the state of the search is cleared (blocked nodes stay blocked)
    void Reset();
    // the node of x, z cannot be entered any more: its links and the diagonals past it are cut
    void Block(s32 x, s32 z);
    // the neighbor in dir (NULL: the direction is closed)
    RoadSearchNode* GetNeighbor(RoadSearchNode* node, u8 dir);
    // the node goes into the open list, sorted by its score
    void InsertOpen(RoadSearchNode* node);
    // the path from start to goal (Result; DIR_NUM: the directions that are used)
    template <s32 DIR_NUM>
    s32 Search(RoadSearchPos start, RoadSearchPos goal, RoadSearchAgent* agent);
    // the path from start to the first node that the agent takes as its goal (Result)
    template <s32 DIR_NUM>
    s32 Search(RoadSearchPos start, RoadSearchAgentHasGoal* agent);

    // (inline) the node of x, z
    RoadSearchNode* GetNode(s32 x, s32 z) { return &m_pNodes[this->GetIndex(x, z, m_Width)]; }

    s32 m_Width;               // 0x00 (relative: 0x08)
    s32 m_Height;              // 0x04
    u32 m_Num;                 // 0x08 width * height
    RoadSearchNode* m_pNodes;  // 0x0C
    RoadSearchNode* m_pOpen;   // 0x10 the open list
    RoadSearchNode* m_pFlood;  // 0x14 the list of the flood fill (RoadSearchCandBase::SetupCandidates)
    RoadSearchNode* m_pResult; // 0x18 the start of the path that was found
};

// a grid with a set of candidates: the units that a flood fill reaches from a start
template <typename TRoot>
class RoadSearchCandBase : public RoadSearch<TRoot>
{
public:
    // (inline)
    RoadSearchCandBase(s32 width, s32 height, RoadSearchNode* nodes, RoadSearchCandCore* candidates)
        : RoadSearch<TRoot>(width, height, nodes), m_pCandidates(candidates)
    {
    }

    // the units reached from x, z (moved onto the grid) for which callback holds (NULL: all) become the candidates
    void SetupCandidates(s32 x, s32 z, RoadSearchSetupCandCB* callback);

    RoadSearchCandCore* m_pCandidates; // 0x1C (relative: 0x24)
};

// (the inline function and the copy that the original calls)
inline void RoadSearchNode::Setup(u8 newX, u8 newZ)
{
    pos.x = newX;
    pos.z = newZ;
    state = STATE_NONE;
    cost = 0.0f;
    score = 0.0f;
    parent = NULL;
    next = NULL;
    std::memset(&dirs, 0xFF, sizeof(dirs));
}

inline void RoadSearchNode::Clear()
{
    state = STATE_NONE;
    cost = 0.0f;
    score = 0.0f;
    parent = NULL;
    next = NULL;
}
