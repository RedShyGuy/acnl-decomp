#pragma once

#include "decomp.h"
#include "Ac/dAcNpc.h"

// vtable +0x67B8C in ModuleIndoor.cro, offset_to_top 0, 89 entries
class AcNpcCamp : public ::AcNpc
{
public:
    class CampTalkRcpt;
    AcNpcCamp(); // ModuleIndoor.cro +0x058E18 (import thunk 0x00150E08)
    virtual ~AcNpcCamp(); // ModuleIndoor.cro +0x058F90 slot 0x00
    u8 m_UnknownB0C[0xBA8]; // 0xB0C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcCamp, 0x16B4);
