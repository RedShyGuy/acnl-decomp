#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x1E564 in ModuleIncSave.cro, offset_to_top 0, 89 entries
class AcNpcSpSecretaryTakumiImport : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpSecretaryTakumiImport(); // ModuleIncSave.cro +0x009514 (import thunk 0x00150DA8)
    virtual ~AcNpcSpSecretaryTakumiImport(); // ModuleIncSave.cro +0x00963C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIncSave.cro +0x009318 slot 0x24
    u8 m_Unknown1DD4[0x7C4]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpSecretaryTakumiImport, 0x2598);
