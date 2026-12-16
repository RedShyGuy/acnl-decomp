#include "Ac/dAcVersatileFlow.h"

// 0x00283728 slot 0x00
// 0x002836F0 (deleting dtor)
AcVersatileFlow::~AcVersatileFlow()
{
    // (only the bases are destroyed)
}

// 0x002836D8
void AcVersatileFlow::SetFlow(const char* name)
{
    static_cast<VersatileFlowTalkRecept*>(m_pRecept)->m_FlowName.format("%s", name);
}

// 0x007EF558
template oml::framework::Process* oml::framework::Process::Create<AcVersatileFlow>();
