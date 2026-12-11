#include "Ac/dAcNpcTopsChangeDemoDollSpBase.h"

// 0x00343B88
bool AcNpcTopsChangeDemoDollSpBase::EndInitialize()
{
    const bool result = AcNpcDemoDollBase::EndInitialize();
    if (m_IsSitting) {
        m_pNpcModel->PlayChairSitAnim();
    }
    return result;
}

// 0x00343C04
bool AcNpcTopsChangeDemoDollSpBase::LoadModel()
{
    return m_pNpcModel->Prepare(&m_Info, 0);
}

// 0x00343C2C
bool AcNpcTopsChangeDemoDollSpBase::UnloadModel()
{
    return m_pNpcModel->vf_0x2C();
}

// 0x00343C3C
NpcModel* AcNpcTopsChangeDemoDollSpBase::vf_0xFC()
{
    return m_pNpcModel;
}

// 0x00343C44
NpcModelBase* AcNpcTopsChangeDemoDollSpBase::vf_0xF4()
{
    return m_pNpcModel;
}

// 0x00343C98
// 0x00343C4C (deleting dtor)
AcNpcTopsChangeDemoDollSpBase::~AcNpcTopsChangeDemoDollSpBase()
{
    // (only the members are destroyed)
}

// 0x00726818
bool AcNpcTopsChangeDemoDollSpBase::vf_0xA8(u16* index)
{
    *index = s_Sequence.nextDemoIndex++;
    return true;
}

// 0x00726838
void* AcNpcTopsChangeDemoDollSpBase::vf_0x100()
{
    return m_pNpcModel;
}

// 0x00726840
void* AcNpcTopsChangeDemoDollSpBase::vf_0xF8()
{
    return m_pNpcModel;
}
