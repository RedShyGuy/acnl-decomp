#include "Bs/dBsNpcMgr_NpcForeachFunction.h"
#include "Bs/dBsNpcMgr.h"
#include "Search/dSearchNpcByProductIdCB.h"
#include "Ac/dAcNpc.h"
#include "stage/stage_Api.h"

// ctor address unknown
SearchNpcByProductIdCB::SearchNpcByProductIdCB()
{
}

namespace {
// (the view of NpcInfo::villager the code below reads it through; the name is ours)
struct VillagerInfo
{
    u16 id;
    u8 netValue;
    s8 netKind;
};
} // namespace

// 0x0010BACD slot 0x00 (Thumb)
#pragma thumb
void SearchNpcByProductIdCB::Invoke(AcNpc* npc)
{
    if (npc->m_Info.kind != stage::NpcInfo::KIND_ID) {
        return;
    }
    const VillagerInfo& villager = reinterpret_cast<const VillagerInfo&>(npc->m_Info.value);
    if (villager.netKind == 0 && villager.id == m_ProductId) {
        m_pNpc = npc;
    }
}

