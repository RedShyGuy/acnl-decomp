// The Thumb part of AcNpcNml (the steps of the initialization and finalization).
#include "Ac/dAcNpcNml.h"
#include "Npc/dNpcFeeling.h"
#include "Npc/dNpcTalkRecept.h"
#include "Npc/dNpcVillager.h"
#include "event/event_Extern.h"
#include "Sv/dSvNpc.h"

// 0x00116F4D
bool AcNpcNml::EndInitialize()
{
    if (!AcNpc::EndInitialize()) {
        return false;
    }
    const u16 villager = m_Info.villager.id;
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(villager);
    if (entry == NULL) {
        return false;
    }
    // (a female personality)
    m_pRecept->SetUnknown208((entry->kinds >> 4) > 3);
    m_Audio.Func1DA318(villager);
    m_Flags.Set(34, true);
    return true;
}

// 0x00116FB1
oml::framework::Result AcNpcNml::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    const oml::framework::Result result = AcNpc::UpdateInitialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (m_pSvNpc != NULL) {
        m_Action.m_pPendingTops = &m_pSvNpc->shirt;
        m_Model.SetItem37C(m_pSvNpc->shirt);
    }
    NpcNmlRecord* record = m_pRecord;
    if (record != NULL) {
        u8* bits = &record->bits1E;
        NpcNmlRecord::Func1AF1BC(bits, 0);
        NpcNmlRecord::Func1AF204(bits, false);
        NpcNmlRecord::Func1AF1D4(bits, false);
        NpcNmlRecord::Func1AF1EC(bits, false);
        NpcNmlRecord::Func309828(record, 0, false);
        record->feeling.UpdateEnd();
    }
    if (!m_Unknown1036) {
        vf_0x16C();
        m_Unknown1036 = true;
    }
    if (!m_Model.UpdateItems()) {
        return oml::framework::RESULT_RETRY;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00117065
bool AcNpcNml::StartInitialize()
{
    if (!AcNpc::StartInitialize()) {
        return false;
    }
    vf_0x19C();
    return true;
}

// 0x00117081
oml::framework::Result AcNpcNml::UpdateFinalize()
{
    const oml::framework::Result result = AcNpc::UpdateFinalize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (!m_Model.vf_0x2C()) {
        return oml::framework::RESULT_RETRY;
    }
    return oml::framework::RESULT_SUCCESS;
}
