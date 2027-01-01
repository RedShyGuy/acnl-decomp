#include "Bs/dBsNpcMgr_NpcForeachFunction.h"
#include "Bs/dBsNpcMgr.h"
#include "nmlasspacket/dSearchNpcCB.h"
#include "Ac/dAcNpc.h"

namespace nmlasspacket {
// ctor candidate(s) 0x0034306C, 0x00343A80, 0x004DB830, 0x004DB94C, 0x004DBAE8 (unverified)
nmlasspacket::SearchNpcCB::SearchNpcCB()
{
}

// 0x0020E720 slot 0x00 | virtual slot, introduced by nmlasspacket::SearchNpcCB
void nmlasspacket::SearchNpcCB::Invoke(AcNpc* npc)
{
    if (npc->m_NetIndex == m_NetIndex) {
        m_pNpc = npc;
    }
}

} // namespace nmlasspacket
