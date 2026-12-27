#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x1336C in ModuleDream.cro, offset_to_top 0, 89 entries
class AcNpcSpDream : public ::AcNpcSp
{
public:
    class AsyncNetAccessHandleHook;
    class TalkRecept;
    AcNpcSpDream(); // ModuleDream.cro +0x00693C (import thunk 0x001505F0)
    virtual ~AcNpcSpDream(); // ModuleDream.cro +0x006B78 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleDream.cro +0x00AA88 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleDream.cro +0x00AB24 slot 0x18
    u32 GetTypeMask(); // ModuleDream.cro +0x00A140 slot 0x3C
    u8 m_Unknown1DD4[0x884]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpDream, 0x2658);
