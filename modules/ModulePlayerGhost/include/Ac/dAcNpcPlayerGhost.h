#pragma once

#include "decomp.h"
#include "Ac/dAcNpc.h"

// vtable +0x3098 in ModulePlayerGhost.cro, offset_to_top 0, 89 entries
class AcNpcPlayerGhost : public ::AcNpc
{
public:
    class TalkRecept;
    AcNpcPlayerGhost(); // ModulePlayerGhost.cro +0x001940 (import thunk 0x001509A0)
    virtual ~AcNpcPlayerGhost(); // ModulePlayerGhost.cro +0x001A58 slot 0x00
    virtual oml::framework::Result Initialize(); // ModulePlayerGhost.cro +0x002034 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModulePlayerGhost.cro +0x0020D0 slot 0x18
    u32 GetTypeMask(); // ModulePlayerGhost.cro +0x001D18 slot 0x3C
    u8 m_UnknownB0C[0x570]; // 0xB0C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcPlayerGhost, 0x107C);
