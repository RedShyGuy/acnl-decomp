#pragma once

#include "decomp.h"
#include "Ac/dAcSimpleTalk.h"
#include "Other/dVersatileFlowTalkRecept.h"

// An object that starts a flow its creator sets (class name after the RTTI, the rest is ours; e.g. the board of the
// train station, BsIndoorPlateMgr). Built in the factory Process::Create (zeroed memory, implicit constructor).
// RTTI 15AcVersatileFlow @ 0x008CBEA8
// vtable 0x008F1140 (vptr 0x008F1148), offset_to_top 0, 37 entries
class AcVersatileFlow : public ::AcSimpleTalk<VersatileFlowTalkRecept>
{
public:
    virtual ~AcVersatileFlow(); // 0x00283728 slot 0x00
    // 0x002836F0 slot 0x04 (deleting dtor)

    // the file and label of the flow (VersatileFlowTalkRecept::m_FlowName)
    void SetFlow(const char* name); // 0x002836D8
};
ASSERT_SIZE(AcVersatileFlow, 0x1A8);
