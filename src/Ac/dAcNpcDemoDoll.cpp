#include "Ac/dAcNpcDemoDoll.h"
#include "event/event_Extern.h"
#include "Human/dHumanAnimName.h"
#include "Npc/dNpcVillager.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvNpc.h"

namespace {
// the villagers of g_UnknownA8449C
const u32 VILLAGER_NUM = 399;

DECOMP_ALWAYS_INLINE void SetTops(NpcModel* model, SvFgName tops)
{
    model->m_Item37C = SvFgName(tops);
}
} // namespace

// 0x007EDD74
template oml::framework::Process* oml::framework::Process::Create<AcNpcDemoDoll>();

// 0x0020E9D0
bool AcNpcDemoDoll::EndInitialize()
{
    const bool result = AcNpcDemoDollBase::EndInitialize();
    if (m_IsSitting) {
        m_Model.PlayChairSitAnim();
        m_Anims.waitId = HumanAnimName::CHAIR_SITDOWN_WAIT_1;
    }
    return result;
}

// 0x0020EA5C
bool AcNpcDemoDoll::LoadModel()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return false;
    }
    void* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
    const SvNpc* npc = NULL;
    if (m_Info.kind == stage::NpcInfo::KIND_ID && IsTownVillager(&m_Info.villager.id)) {
        npc = static_cast<SvNpc*>(event::Func300928(npcs, static_cast<s8>(m_Info.villager.netValue)));
    }
    if (npc != NULL) {
        SetTops(&m_Model, npc->shirt);
    } else {
        const UnknownA8449CEntry* entries = g_UnknownA8449C.entries;
        const u32 id = m_Info.kind == stage::NpcInfo::KIND_ID ? m_Info.villager.id : 0;
        if (entries != NULL && id < VILLAGER_NUM) {
            const UnknownA8449CEntry* entry = &entries[id];
            if (entry != NULL) {
                m_Model.m_Item37C = SvFgName(*reinterpret_cast<const SvFgName*>(entry->tops));
            }
        }
    }
    return m_Model.UpdateItems();
}

// 0x0020EBA0
NpcModel* AcNpcDemoDoll::vf_0xFC()
{
    return &m_Model;
}

// 0x0020EBAC
NpcModelBase* AcNpcDemoDoll::vf_0xF4()
{
    return &m_Model;
}

// 0x0020ECB8
// 0x0020EBB8 (deleting dtor)
AcNpcDemoDoll::~AcNpcDemoDoll()
{
    // (only the members are destroyed)
}

// 0x00304254
bool AcNpcDemoDoll::UnloadModel()
{
    return m_Model.NpcModelBase::vf_0x2C();
}

// 0x00713F08
void* AcNpcDemoDoll::vf_0x100()
{
    return &m_Model;
}

// 0x00713F14
void* AcNpcDemoDoll::vf_0xF8()
{
    return &m_Model;
}
