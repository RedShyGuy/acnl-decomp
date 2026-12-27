#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x67B8 in ModuleReMoCnt.cro, offset_to_top 0, 89 entries
class AcNpcSpRacketsanIn : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpRacketsanIn(); // ModuleReMoCnt.cro +0x00485C (import thunk 0x00150B28)
    virtual ~AcNpcSpRacketsanIn(); // ModuleReMoCnt.cro +0x0049E8 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleReMoCnt.cro +0x005A3C slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleReMoCnt.cro +0x005AD8 slot 0x18
    u32 GetTypeMask(); // ModuleReMoCnt.cro +0x005624 slot 0x3C
    u8 m_Unknown1DD4[0x750]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpRacketsanIn, 0x2524);
