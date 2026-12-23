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
    virtual bool Unk0(); // ModuleDream.cro +0x00A140 slot 0x3C
};
