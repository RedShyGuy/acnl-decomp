#include "Ac/dAcNpc_WanderSearchCandCB.h"

// 0x00579C60 slot 0x00
bool AcNpc::WanderSearchCandCB::Call(const RoadSearchNode* node)
{
    s32 dx = node->pos.x - m_X;
    if (dx < 0) {
        dx = -dx;
    }
    s32 dz = node->pos.z - m_Z;
    if (dz < 0) {
        dz = -dz;
    }
    return m_Radius <= dx || m_Radius <= dz;
}
