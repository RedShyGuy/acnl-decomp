#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x46FC in ModuleSummer.cro, offset_to_top 0, 89 entries
class AcNpcSpPumpkingPre : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpPumpkingPre(); // ModuleSummer.cro +0x0035C4 (import thunk 0x00150B20)
    virtual ~AcNpcSpPumpkingPre(); // ModuleSummer.cro +0x003768 slot 0x00
    u8 m_Unknown1DD4[0x758]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpPumpkingPre, 0x252C);
