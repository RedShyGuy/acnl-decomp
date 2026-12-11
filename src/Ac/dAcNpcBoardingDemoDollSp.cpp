#include "Ac/dAcNpcBoardingDemoDollSp.h"

// 0x007F2498
template oml::framework::Process* oml::framework::Process::Create<AcNpcBoardingDemoDollSp>();

// 0x0033316C
bool AcNpcBoardingDemoDollSp::EndInitialize()
{
    const bool result = AcNpcDemoDollBase::EndInitialize();
    if (m_IsSitting) {
        m_Model.PlayChairSitAnim();
    }
    return result;
}

// 0x003331EC
bool AcNpcBoardingDemoDollSp::LoadModel()
{
    return m_Model.Prepare(&m_Info, 0);
}

// 0x00333214
bool AcNpcBoardingDemoDollSp::UnloadModel()
{
    return m_Model.NpcModelBase::vf_0x2C();
}

// 0x00333220
NpcModel* AcNpcBoardingDemoDollSp::vf_0xFC()
{
    return &m_Model;
}

// 0x0033322C
NpcModelBase* AcNpcBoardingDemoDollSp::vf_0xF4()
{
    return &m_Model;
}

// 0x00333334
// 0x00333238 (deleting dtor)
AcNpcBoardingDemoDollSp::~AcNpcBoardingDemoDollSp()
{
    // (only the members are destroyed)
}

// 0x00726530
bool AcNpcBoardingDemoDollSp::vf_0xA8(u16* index)
{
    *index = s_Sequence.nextDemoIndex++;
    return true;
}

// 0x00726550
void* AcNpcBoardingDemoDollSp::vf_0x100()
{
    return &m_Model;
}

// 0x0072655C
void* AcNpcBoardingDemoDollSp::vf_0xF8()
{
    return &m_Model;
}
