#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x140E0 in ModuleRealVillage.cro, offset_to_top 0, 89 entries
class AcNpcSpSecretaryPWorks : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpSecretaryPWorks(); // ModuleRealVillage.cro +0x00F6B4 (import thunk 0x00150D00)
    virtual ~AcNpcSpSecretaryPWorks(); // ModuleRealVillage.cro +0x00F88C slot 0x00
    u8 m_Unknown1DD4[0x76C]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpSecretaryPWorks, 0x2540);
