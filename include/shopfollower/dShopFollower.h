#pragma once

#include "decomp.h"
#include "Road/dRoadSearchCand.h"
#include "ssys/ma/dVec3.h"

class AcNpc;

// The walk of a shop NPC (AcNpcSpShop) to a place in its shop (the namespace after the RTTI of its callbacks
// ShopFollowerAStarForeachCB, ShopFollowerAStarForeachCBRoadOnly, ShopFollowerRoadSearchAgent and VisibleNpcPosGetCB;
// the class name and all other names are ours, like nnmfolw::Follower). The shop covers the units 0..15 of its field;
// the units that cannot be walked on and the units of the other visible NPCs are blocked before the road search.
namespace shopfollower {

class ShopFollower
{
public:
    // the search frames after which UpdateTarget gives up
    static const s32 MAX_FRAMES = 300;

    ShopFollower(AcNpc* npc); // 0x0020A918

    // the next position on the way (false: none, or the target is reached)
    bool UpdateTarget(ssys::ma::Vec3* out, const ssys::ma::Vec3* position); // 0x0020A4FC
    // a new target: the second unit of the path of the road search from from to to (roadOnly: only units with
    // FdInfo::IsUnknownFlag80; false: none)
    bool SearchTarget(const ssys::ma::Vec3* from, const ssys::ma::Vec3* to, bool roadOnly); // 0x0020A5B0

    // (inline) the next node of the path that was found (NULL: none)
    RoadSearchNode* PopPathNode()
    {
        RoadSearchNode* node = m_Search.m_pResult;
        if (node != NULL) {
            m_Search.m_pResult = node->next;
        }
        return node;
    }

    // a position is reached when it is nearer than this in x and z
    static f32 s_ArriveDistance;

    AcNpc* m_pNpc;                                      // 0x0000
    RoadSearchCand<16, 16, IRootLocateZero> m_Search;   // 0x0004
    ssys::ma::Vec3 m_Target;                            // 0x1470 the position the NPC walks to
    bool m_HasTarget;                                   // 0x147C m_Target is a unit of the path
    u8 _147D[3];
    s32 m_Frames;                                       // 0x1480 the frames since SearchTarget
};
ASSERT_OFFSET(ShopFollower, m_Target, 0x1470);
ASSERT_SIZE(ShopFollower, 0x1484);

} // namespace shopfollower
