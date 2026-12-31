#include "Bs/dBsNpcMgr_NpcForeachFunction.h"
#include "Bs/dBsNpcMgr.h"
#include "Other/dGetVisitNpcIdxCB.h"
#include "Ac/dAcNpcNml.h"

// 0x002B8638 slot 0x00
void GetVisitNpcIdxCB::Invoke(AcNpc* npc)
{
    if (npc->m_Info.kind != stage::NpcInfo::KIND_ID) {
        const s32 house = m_HouseIndex;
        const s32 villager = static_cast<AcNpcNml*>(npc)->m_VillagerIndex;
        if (villager != house) {
            m_VisitorIndex = villager;
        }
    }
}
