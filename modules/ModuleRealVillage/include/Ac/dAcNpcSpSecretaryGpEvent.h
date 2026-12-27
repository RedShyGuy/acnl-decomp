#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x143B8 in ModuleRealVillage.cro, offset_to_top 0, 89 entries
class AcNpcSpSecretaryGpEvent : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpSecretaryGpEvent(); // ModuleRealVillage.cro +0x010974 (import thunk 0x00150D20)
    virtual ~AcNpcSpSecretaryGpEvent(); // ModuleRealVillage.cro +0x010AF0 slot 0x00
    u8 m_Unknown1DD4[0x750]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpSecretaryGpEvent, 0x2524);
