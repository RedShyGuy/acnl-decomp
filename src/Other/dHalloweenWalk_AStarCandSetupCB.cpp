#include "Road/dRoadSearchSetupCandCB.h"
#include "Other/dHalloweenWalk_AStarCandSetupCB.h"

// ctor address unknown
HalloweenWalk::AStarCandSetupCB::AStarCandSetupCB()
{
}

// 0x0022D2B4 slot 0x00 | virtual slot, introduced by HalloweenWalk::AStarCandSetupCB
bool HalloweenWalk::AStarCandSetupCB::Call(const RoadSearchNode* node)
{
    const u8 x = node->pos.x;
    const u8 z = node->pos.z;
    const s32 dx = x - m_pSearch->m_X;
    const s32 dz = z - m_pSearch->m_Z;
    const RoadSearchNode* searchNode = &m_pSearch->m_pNodes[m_pSearch->m_Width * dz + dx];
    if (searchNode != NULL &&
        (searchNode->state == RoadSearchNode::STATE_OPEN || searchNode->state == RoadSearchNode::STATE_PATH)) {
        return true;
    }
    return false;
}
