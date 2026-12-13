#include "Bs/dBsNpcMgr_NpcForeachFunction.h"
#include "Bs/dBsNpcMgr.h"
#include "shopfollower/dVisibleNpcPosGetCB.h"
#include "Ac/dAcNpc.h"

namespace shopfollower {
// 0x0020E734 slot 0x00
void shopfollower::VisibleNpcPosGetCB::Invoke(AcNpc* npc)
{
    if (npc != m_pSelf && npc->m_Action.m_State != 27) {
        m_Positions[m_Num] = npc->m_Position;
        m_Num++;
    }
}

} // namespace shopfollower
