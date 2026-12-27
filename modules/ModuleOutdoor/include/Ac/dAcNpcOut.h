#pragma once

#include "decomp.h"
#include "Ac/dAcNpcNml.h"

// vtable +0x982B0 in ModuleOutdoor.cro, offset_to_top 0, 106 entries
class AcNpcOut : public ::AcNpcNml
{
public:
    class OutTalkRcpt;
    AcNpcOut(); // ModuleOutdoor.cro +0x079800 (import thunk 0x00150DC8)
    virtual ~AcNpcOut(); // ModuleOutdoor.cro +0x079A98 slot 0x00
    virtual void HandleCalcResult(oml::framework::Result); // ModuleOutdoor.cro +0x0658CC slot 0x28
    u8 m_Unknown1038[0x36A0]; // 0x1038 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcOut, 0x46D8);
