#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x127EC in ModuleWinter.cro, offset_to_top 0, 89 entries
class AcNpcSpFrankrin : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpFrankrin(); // ModuleWinter.cro +0x00E108 (import thunk 0x001508B0)
    virtual ~AcNpcSpFrankrin(); // ModuleWinter.cro +0x00E318 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleWinter.cro +0x010EEC slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleWinter.cro +0x010F88 slot 0x18
    u32 GetTypeMask(); // ModuleWinter.cro +0x0109A0 slot 0x3C
    u8 m_Unknown1DD4[0x7D8]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpFrankrin, 0x25AC);
