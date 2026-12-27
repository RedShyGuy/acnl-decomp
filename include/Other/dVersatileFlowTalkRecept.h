#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"
#include "sead/seadFixedSafeString.h"

// The talk of AcVersatileFlow (class name after the RTTI, the rest is ours): the flow whose file and label the creator
// of the actor sets (AcVersatileFlow::SetFlow; e.g. the board of the train station, BsIndoorPlateMgr).
// RTTI 23VersatileFlowTalkRecept @ 0x008CCF4C
// vtable 0x008F732C (vptr 0x008F7334), offset_to_top 0, 72 entries
// vtable 0x008F7454 (vptr 0x008F745C), offset_to_top -124, 14 entries
class VersatileFlowTalkRecept : public ::ObjTalkRecept
{
public:
    explicit VersatileFlowTalkRecept(DemoActor* actor); // 0x00335DB8
    // 0x00335E34 (deleting dtor)
    // 0x00773D8C (thunk)
    // 0x00773D68 (deleting thunk)
    virtual ~VersatileFlowTalkRecept() {} // 0x00335E58 slot 0x00
    // 0x00335E34 slot 0x04 (deleting dtor)
    // the flow m_FlowName (file and label), if it is set
    void SetupTalk(); // 0x00335D68 slot 0x104

    sead::FixedSafeString<32> m_FlowName; // 0x104
};
ASSERT_SIZE(VersatileFlowTalkRecept, 0x130);
