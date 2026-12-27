#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x14034 in ModuleClub.cro, offset_to_top 0, 89 entries
class AcNpcSpTotakeke : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpTotakeke(); // ModuleClub.cro +0x008044 (import thunk 0x00150900)
    virtual ~AcNpcSpTotakeke(); // ModuleClub.cro +0x008208 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleClub.cro +0x007C70 slot 0x24
    u8 m_Unknown1DD4[0x888]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpTotakeke, 0x265C);
