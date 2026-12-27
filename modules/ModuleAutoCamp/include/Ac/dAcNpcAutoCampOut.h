#pragma once

#include "decomp.h"
#include "Ac/dAcNpc.h"

// vtable +0xDD6C in ModuleAutoCamp.cro, offset_to_top 0, 89 entries
class AcNpcAutoCampOut : public ::AcNpc
{
public:
    class AutoCampOutTalkRcpt;
    AcNpcAutoCampOut(); // ModuleAutoCamp.cro +0x008D7C (import thunk 0x00150998)
    virtual ~AcNpcAutoCampOut(); // ModuleAutoCamp.cro +0x008EEC slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleAutoCamp.cro +0x00C358 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleAutoCamp.cro +0x00C3F4 slot 0x18
    u8 m_UnknownB0C[0x750]; // 0xB0C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcAutoCampOut, 0x125C);
