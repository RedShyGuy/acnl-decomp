#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x664C in ModuleReMoCnt.cro, offset_to_top 0, 89 entries
class AcNpcSpResetsanIn : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpResetsanIn(); // ModuleReMoCnt.cro +0x003E6C (import thunk 0x00150A88)
    virtual ~AcNpcSpResetsanIn(); // ModuleReMoCnt.cro +0x004068 slot 0x00
    u8 m_Unknown1DD4[0x798]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpResetsanIn, 0x256C);
