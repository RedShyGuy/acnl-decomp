#include "Bs/dBsNpcMgr_NpcForeachFunction.h"
#include "Bs/dBsNpcMgr.h"
#include "npcutil/dNpcSearchCB.h"
#include "Ac/dAcNpc.h"
#include "Ac/dAcNpcNml.h"
#include "stage/stage_Api.h"

namespace npcutil {
// ctor address unknown
npcutil::NpcSearchCB::NpcSearchCB()
{
}

// 0x0062D4A0 slot 0x00
void npcutil::NpcSearchCB::Invoke(AcNpc* npc)
{
    if (npc->m_Info.kind == stage::NpcInfo::KIND_ID
        && static_cast<AcNpcNml*>(npc)->m_VillagerIndex == m_VillagerIndex) {
        m_pNpc = npc;
    }
}

} // namespace npcutil
