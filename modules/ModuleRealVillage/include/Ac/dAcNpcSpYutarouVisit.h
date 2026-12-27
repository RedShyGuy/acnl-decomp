#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x139C4 in ModuleRealVillage.cro, offset_to_top 0, 89 entries
class AcNpcSpYutarouVisit : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpYutarouVisit(); // ModuleRealVillage.cro +0x0098B8 (import thunk 0x00150BE8)
    virtual ~AcNpcSpYutarouVisit(); // ModuleRealVillage.cro +0x009A4C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleRealVillage.cro +0x009488 slot 0x24
    virtual bool CanDraw() const; // ModuleRealVillage.cro +0x0094AC slot 0x2C
    u8 m_Unknown1DD4[0x754]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpYutarouVisit, 0x2528);
