#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x133BC in ModuleRealVillage.cro, offset_to_top 0, 89 entries
class AcNpcSpPalloncino : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpPalloncino(); // ModuleRealVillage.cro +0x007234 (import thunk 0x00150A80)
    virtual ~AcNpcSpPalloncino(); // ModuleRealVillage.cro +0x0073EC slot 0x00
    u8 m_Unknown1DD4[0x75C]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpPalloncino, 0x2530);
