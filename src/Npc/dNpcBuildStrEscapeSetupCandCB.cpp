#include "Npc/dNpcBuildStrEscapeSetupCandCB.h"

// 0x00343B4C slot 0x00
bool NpcBuildStrEscapeSetupCandCB::Call(const RoadSearchNode* node)
{
    const s32 x = node->pos.x;
    const s32 z = node->pos.z;
    if (m_X0 < x && x < m_X1 && m_Z0 < z && z < m_Z1) {
        return false;
    }
    return true;
}
