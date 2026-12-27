#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x4544 in ModuleKotobuki.cro, offset_to_top 0, 89 entries
class AcNpcSpKotobukiAnnounce : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpKotobukiAnnounce(); // ModuleKotobuki.cro +0x002A9C (import thunk 0x00150D10)
    virtual ~AcNpcSpKotobukiAnnounce(); // ModuleKotobuki.cro +0x002C64 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleKotobuki.cro +0x0030F0 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleKotobuki.cro +0x00318C slot 0x18
    u32 GetTypeMask(); // ModuleKotobuki.cro +0x002DE4 slot 0x3C
    u8 m_Unknown1DD4[0x768]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpKotobukiAnnounce, 0x253C);
