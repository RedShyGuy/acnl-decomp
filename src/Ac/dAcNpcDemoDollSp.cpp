#include "Ac/dAcNpcDemoDollSp.h"
#include "Bs/dBsNpcMgrExtern.h"

// 0x007EF1D4
template oml::framework::Process* oml::framework::Process::Create<AcNpcDemoDollSp>();

// 0x0027E334
bool AcNpcDemoDollSp::EndInitialize()
{
    const bool result = AcNpcDemoDollBase::EndInitialize();
    if (m_IsSitting) {
        m_Model.PlayChairSitAnim();
    }
    return result;
}

// 0x0027E3B4
bool AcNpcDemoDollSp::LoadModel()
{
    u16 modelIndex = 0;
    if (m_Info.kind == stage::NpcInfo::KIND_MODEL && IsEqualString(m_Info.model, "seo") &&
        !(m_Info.kind == stage::NpcInfo::KIND_MODEL && m_Info.flag == 1)) {
        modelIndex = 1;
    }
    return m_Model.Prepare(&m_Info, modelIndex);
}

// 0x0027E424
bool AcNpcDemoDollSp::UnloadModel()
{
    return m_Model.NpcModelBase::vf_0x2C();
}

// 0x0027E430
NpcModel* AcNpcDemoDollSp::vf_0xFC()
{
    return &m_Model;
}

// 0x0027E43C
NpcModelBase* AcNpcDemoDollSp::vf_0xF4()
{
    return &m_Model;
}

// 0x0027E54C
// 0x0027E448 (deleting dtor)
AcNpcDemoDollSp::~AcNpcDemoDollSp()
{
    // (only the members are destroyed)
}

// 0x0071B59C
bool AcNpcDemoDollSp::vf_0xA8(u16* index)
{
    *index = s_Sequence.nextDemoIndex++;
    return true;
}

// 0x0071B5BC
void* AcNpcDemoDollSp::vf_0x100()
{
    return &m_Model;
}

// 0x0071B5C8
void* AcNpcDemoDollSp::vf_0xF8()
{
    return &m_Model;
}
