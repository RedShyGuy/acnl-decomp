#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x26670 in ModuleShop.cro, offset_to_top 0, 89 entries
class AcNpcSpAsami : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpAsami(); // ModuleShop.cro +0x003320 (import thunk 0x001505E8)
    virtual ~AcNpcSpAsami(); // ModuleShop.cro +0x0034A0 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleShop.cro +0x0243C4 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleShop.cro +0x024460 slot 0x18
    u32 GetTypeMask(); // ModuleShop.cro +0x0230D0 slot 0x3C
    u8 m_Unknown1DD4[0x754]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpAsami, 0x2528);
