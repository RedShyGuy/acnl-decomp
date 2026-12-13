#include "honma/dGetTanukichiFunction.h"
#include "Ac/dAcNpcSpHonma.h"
#include "Bs/dBsNpcMgrExtern.h"

namespace honma {
// 0x005A4224
void GetTanukichiFunction::Invoke(AcNpc* npc)
{
    if (npc != NULL && npc != m_pOwner && npc->m_Info.kind == stage::NpcInfo::KIND_MODEL &&
        IsEqualString(npc->m_Info.model, "rci")) {
        m_pOwner->m_pTanukichi = npc;
    }
}
} // namespace honma
