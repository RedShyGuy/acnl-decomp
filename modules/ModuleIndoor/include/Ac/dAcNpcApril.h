#pragma once

#include "decomp.h"
#include "Ac/dAcNpcNml.h"

// vtable +0x65218 in ModuleIndoor.cro, offset_to_top 0, 105 entries
class AcNpcApril : public ::AcNpcNml
{
public:
    class AprilTalkRcpt;
    AcNpcApril(); // ModuleIndoor.cro +0x005424 (import thunk 0x001504D8)
    virtual ~AcNpcApril(); // ModuleIndoor.cro +0x00552C slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleIndoor.cro +0x05FBF4 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleIndoor.cro +0x05FC90 slot 0x18
    u8 m_Unknown1038[0x2F0]; // 0x1038 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcApril, 0x1328);
