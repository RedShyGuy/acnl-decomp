#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x956C4 in ModuleOutdoor.cro, offset_to_top 0, 89 entries
class AcNpcSpRakosuke : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpRakosuke(); // ModuleOutdoor.cro +0x0335A0 (import thunk 0x001508E0)
    virtual ~AcNpcSpRakosuke(); // ModuleOutdoor.cro +0x033828 slot 0x00
    u8 m_Unknown1DD4[0x848]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpRakosuke, 0x261C);
