#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x8A14 in ModulePrologue.cro, offset_to_top 0, 89 entries
class AcNpcSpSecretaryPlantTree : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpSecretaryPlantTree(); // ModulePrologue.cro +0x006728 (import thunk 0x00150D60)
    virtual ~AcNpcSpSecretaryPlantTree(); // ModulePrologue.cro +0x00694C slot 0x00
    virtual oml::framework::Result Draw(); // ModulePrologue.cro +0x000571 slot 0x30
    u8 m_Unknown1DD4[0x8A0]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpSecretaryPlantTree, 0x2674);
