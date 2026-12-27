#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x873C in ModulePrologue.cro, offset_to_top 0, 89 entries
class AcNpcSpSecretaryOut : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpSecretaryOut(); // ModulePrologue.cro +0x003180 (import thunk 0x00150BE0)
    virtual ~AcNpcSpSecretaryOut(); // ModulePrologue.cro +0x003358 slot 0x00
    virtual oml::framework::Result Calc(); // ModulePrologue.cro +0x002FD8 slot 0x24
    u8 m_Unknown1DD4[0x788]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpSecretaryOut, 0x255C);
