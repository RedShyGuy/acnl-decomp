#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x65E0C in ModuleIndoor.cro, offset_to_top 0, 89 entries
class AcNpcSpYutarou : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpYutarou(); // ModuleIndoor.cro +0x017818 (import thunk 0x001507B0)
    virtual ~AcNpcSpYutarou(); // ModuleIndoor.cro +0x017A04 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x01739C slot 0x24
    virtual bool CanDraw() const; // ModuleIndoor.cro +0x0177A8 slot 0x2C
    u8 m_Unknown1DD4[0x804]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpYutarou, 0x25D8);
