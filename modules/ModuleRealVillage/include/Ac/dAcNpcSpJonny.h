#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x12DB4 in ModuleRealVillage.cro, offset_to_top 0, 89 entries
class AcNpcSpJonny : public ::AcNpcSp
{
public:
    class MyModel;
    class TalkRecept;
    AcNpcSpJonny(); // ModuleRealVillage.cro +0x002F0C (import thunk 0x001505F8)
    virtual ~AcNpcSpJonny(); // ModuleRealVillage.cro +0x0030A8 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleRealVillage.cro +0x002EB4 slot 0x24
    u8 m_Unknown1DD4[0x790]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpJonny, 0x2564);
