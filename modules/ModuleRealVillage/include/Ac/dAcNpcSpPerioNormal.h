#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x13528 in ModuleRealVillage.cro, offset_to_top 0, 89 entries
class AcNpcSpPerioNormal : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpPerioNormal(); // ModuleRealVillage.cro +0x0077F4 (import thunk 0x00150B18)
    virtual ~AcNpcSpPerioNormal(); // ModuleRealVillage.cro +0x007970 slot 0x00
    u8 m_Unknown1DD4[0x750]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpPerioNormal, 0x2524);
