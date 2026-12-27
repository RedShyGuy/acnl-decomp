#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x12958 in ModuleWinter.cro, offset_to_top 0, 89 entries
class AcNpcSpPumpking : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpPumpking(); // ModuleWinter.cro +0x0102C0 (import thunk 0x001508D8)
    virtual ~AcNpcSpPumpking(); // ModuleWinter.cro +0x0104E4 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleWinter.cro +0x01008C slot 0x24
    u8 m_Unknown1DD4[0xE48]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpPumpking, 0x2C1C);
