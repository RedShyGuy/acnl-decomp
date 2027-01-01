#include "Bs/dBsNpcMgr_NpcForeachFunction.h"
#include "Bs/dBsNpcMgr.h"
#include "Other/dOtherNpcSearchCB.h"
#include "Ac/dAcNpc.h"
#include "Ac/dAcNpcNml.h"
#include "stage/stage_Api.h"

// ctor address unknown
OtherNpcSearchCB::OtherNpcSearchCB()
{
}

// 0x0010B520 slot 0x00 (Thumb)
#pragma thumb
void OtherNpcSearchCB::Invoke(AcNpc* npc)
{
    if (npc->m_Info.kind != stage::NpcInfo::KIND_ID) {
        return;
    }
    if (static_cast<AcNpcNml*>(npc)->m_VillagerIndex != m_VillagerIndex) {
        m_IsFound = true;
    }
}

