#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x1424C in ModuleRealVillage.cro, offset_to_top 0, 89 entries
class AcNpcSpSecretaryCompass : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpSecretaryCompass(); // ModuleRealVillage.cro +0x00FDD4 (import thunk 0x00150D18)
    virtual ~AcNpcSpSecretaryCompass(); // ModuleRealVillage.cro +0x00FF58 slot 0x00
    u8 m_Unknown1DD4[0x750]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpSecretaryCompass, 0x2524);
