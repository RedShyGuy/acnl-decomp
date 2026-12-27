#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x136EC in ModuleRealVillage.cro, offset_to_top 0, 89 entries
class AcNpcSpPerioSpecial : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpPerioSpecial(); // ModuleRealVillage.cro +0x007E30 (import thunk 0x00150BD0)
    virtual ~AcNpcSpPerioSpecial(); // ModuleRealVillage.cro +0x007FD0 slot 0x00
    u8 m_Unknown1DD4[0x798]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpPerioSpecial, 0x256C);
