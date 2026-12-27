#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x130E4 in ModuleRealVillage.cro, offset_to_top 0, 89 entries
class AcNpcSpGraceOut : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpGraceOut(); // ModuleRealVillage.cro +0x0055A0 (import thunk 0x001508B8)
    virtual ~AcNpcSpGraceOut(); // ModuleRealVillage.cro +0x005758 slot 0x00
    u8 m_Unknown1DD4[0x754]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpGraceOut, 0x2528);
