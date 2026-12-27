#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x31CC in ModuleEventNpc.cro, offset_to_top 0, 89 entries
class AcNpcSpBerlina : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpBerlina(); // ModuleEventNpc.cro +0x001C08 (import thunk 0x001507A0)
    virtual ~AcNpcSpBerlina(); // ModuleEventNpc.cro +0x001DD4 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleEventNpc.cro +0x0020C0 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleEventNpc.cro +0x00215C slot 0x18
    virtual oml::framework::Result Calc(); // ModuleEventNpc.cro +0x001A30 slot 0x24
    u32 GetTypeMask(); // ModuleEventNpc.cro +0x001F5C slot 0x3C
    u8 m_Unknown1DD4[0x788]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpBerlina, 0x255C);
