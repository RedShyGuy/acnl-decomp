#include "shopfollower/dShopFollower.h"
#include "shopfollower/dShopFollowerAStarForeachCB.h"
#include "shopfollower/dShopFollowerAStarForeachCBRoadOnly.h"
#include "shopfollower/dShopFollowerRoadSearchAgent.h"
#include "shopfollower/dVisibleNpcPosGetCB.h"
#include "Ac/dAcNpc.h"
#include "Bs/dBsNpcMgr.h"
#include "field/dFdInfo.h"
#include <math.h>

namespace {
inline f32 LengthXZ(const nn::math::VEC3& v)
{
    return std::sqrt(v.x * v.x + v.z * v.z);
}
} // namespace

// (the static initializer of the file: the arrive distance)
// 0x0079770C (static initializer)

namespace shopfollower {

// 0x0095833C
f32 ShopFollower::s_ArriveDistance = FdInfo::UNIT_WORLD_SIZE_XF * 0.45f;

// 0x0020A918
ShopFollower::ShopFollower(AcNpc* npc) : m_pNpc(npc), m_HasTarget(false), m_Frames(0)
{
}

// 0x0020A4FC
bool ShopFollower::UpdateTarget(nn::math::VEC3* out, const nn::math::VEC3* position)
{
    if (++m_Frames >= MAX_FRAMES) {
        return false;
    }
    if (!m_HasTarget) {
        return false;
    }
    if (!(LengthXZ(m_Target - *position) > s_ArriveDistance)) {
        m_HasTarget = false;
        return false;
    }
    *out = m_Target;
    return true;
}

// 0x0020A5B0
bool ShopFollower::SearchTarget(const nn::math::VEC3* from, const nn::math::VEC3* to, bool roadOnly)
{
    BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
    m_Frames = 0;
    m_HasTarget = false;
    m_Target = *from;
    s32 startX = 0;
    s32 startZ = 0;
    s32 goalX = 0;
    s32 goalZ = 0;
    FdInfo::ToUnit(startX, startZ, *from);
    FdInfo::ToUnit(goalX, goalZ, *to);
    RoadSearchPos start;
    start.x = startX;
    start.z = startZ;
    RoadSearchPos goal;
    goal.x = goalX;
    goal.z = goalZ;
    m_Search.ClampInside(goal.x, goal.z, m_Search.m_Width, m_Search.m_Height);
    if (start.x == goal.x && start.z == goal.z) {
        return false;
    }
    m_Search.Initialize();
    if (roadOnly) {
        ShopFollowerAStarForeachCBRoadOnly callback(&m_Search);
        m_Search.ForEachNode(&callback);
    } else {
        ShopFollowerAStarForeachCB callback(&m_Search);
        m_Search.ForEachNode(&callback);
    }
    if (mgr != NULL) {
        VisibleNpcPosGetCB callback(m_pNpc);
        mgr->ForeachImpl(callback);
        const s32 num = callback.m_Num;
        for (s32 i = 0; i < num; i++) {
            s32 x = 0;
            s32 z = 0;
            FdInfo::ToUnit(x, z, callback.GetPosition(i));
            RoadSearchPos pos;
            pos.x = x;
            pos.z = z;
            if (m_Search.IsInRange(pos, m_Search.m_Width, m_Search.m_Height)) {
                m_Search.Block(x, z);
            }
        }
    }
    ShopFollowerRoadSearchAgent agent;
    switch (m_Search.Search<8>(start, goal, &agent)) {
    case RoadSearch<IRootLocateZero>::RESULT_FOUND:
        break;
    default:
        return false;
    }
    PopPathNode();
    RoadSearchNode* node = PopPathNode();
    if (node == NULL) {
        return false;
    }
    FdInfo::ToCenterWorld(&m_Target, node->pos.x, node->pos.z);
    m_Target.y = FdInfo::GetHeight(m_Target, FIELD_NAME_CURRENT);
    m_HasTarget = true;
    return true;
}

} // namespace shopfollower
