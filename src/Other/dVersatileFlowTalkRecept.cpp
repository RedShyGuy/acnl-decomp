#include "Other/dVersatileFlowTalkRecept.h"

// 0x00335DB8
VersatileFlowTalkRecept::VersatileFlowTalkRecept(DemoActor* actor) : ObjTalkRecept(actor)
{
}

// 0x00335D68 slot 0x104
void VersatileFlowTalkRecept::SetupTalk()
{
    if (!m_FlowName.isEmpty()) {
        SetStart(m_FlowName.getCString(), m_FlowName.getCString());
    }
}
