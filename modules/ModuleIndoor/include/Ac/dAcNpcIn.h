#pragma once

#include "decomp.h"
#include "Ac/dAcNpcNml.h"

// vtable +0x67934 in ModuleIndoor.cro, offset_to_top 0, 105 entries
class AcNpcIn : public ::AcNpcNml
{
public:
    class InTalkRcpt;
    AcNpcIn(); // ModuleIndoor.cro +0x051000 (import thunk 0x00150DB8)
    virtual ~AcNpcIn(); // ModuleIndoor.cro +0x0511AC slot 0x00
    u8 m_Unknown1038[0x11B8]; // 0x1038 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcIn, 0x21F0);
