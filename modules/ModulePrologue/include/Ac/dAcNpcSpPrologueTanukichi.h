#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x88A8 in ModulePrologue.cro, offset_to_top 0, 89 entries
class AcNpcSpPrologueTanukichi : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpPrologueTanukichi(); // ModulePrologue.cro +0x00563C (import thunk 0x00150D40)
    virtual ~AcNpcSpPrologueTanukichi(); // ModulePrologue.cro +0x0057FC slot 0x00
    virtual oml::framework::Result Initialize(); // ModulePrologue.cro +0x007110 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModulePrologue.cro +0x0071AC slot 0x18
    u32 GetTypeMask(); // ModulePrologue.cro +0x006C0C slot 0x3C
    u8 m_Unknown1DD4[0x77C]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpPrologueTanukichi, 0x2550);
