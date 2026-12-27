#pragma once

#include "decomp.h"
#include "Ac/dAcNpc.h"

// vtable +0x658FC in ModuleIndoor.cro, offset_to_top 0, 89 entries
class AcNpcAutoCamp : public ::AcNpc
{
public:
    class AutoCampTalkRcpt;
    AcNpcAutoCamp(); // ModuleIndoor.cro +0x0121C4 (import thunk 0x001506B8)
    virtual ~AcNpcAutoCamp(); // ModuleIndoor.cro +0x012374 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x011FC8 slot 0x24
    u8 m_UnknownB0C[0x9E8]; // 0xB0C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcAutoCamp, 0x14F4);
