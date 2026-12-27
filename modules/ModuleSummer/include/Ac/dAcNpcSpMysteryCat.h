#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x4590 in ModuleSummer.cro, offset_to_top 0, 89 entries
class AcNpcSpMysteryCat : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpMysteryCat(); // ModuleSummer.cro +0x002DF0 (import thunk 0x00150A78)
    virtual ~AcNpcSpMysteryCat(); // ModuleSummer.cro +0x003084 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleSummer.cro +0x003BE8 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleSummer.cro +0x003C84 slot 0x18
    u32 GetTypeMask(); // ModuleSummer.cro +0x003940 slot 0x3C
    u8 m_Unknown1DD4[0x1BC8]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpMysteryCat, 0x399C);
