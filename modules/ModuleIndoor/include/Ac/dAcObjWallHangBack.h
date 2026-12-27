#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x6687C in ModuleIndoor.cro, offset_to_top 0, 23 entries
class AcObjWallHangBack : public ::UtlBase<Actor>
{
public:
    AcObjWallHangBack(); // ModuleIndoor.cro +0x0242B4 (import thunk 0x00150AA8)
    virtual ~AcObjWallHangBack(); // ModuleIndoor.cro +0x024334 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x024224 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleIndoor.cro +0x0240DC slot 0x30
    virtual bool StartInitialize(); // ModuleIndoor.cro +0x024030 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleIndoor.cro +0x023FD0 slot 0x48
    virtual bool EndInitialize(); // ModuleIndoor.cro +0x023EC8 slot 0x4C
    virtual bool StartFinalize(); // ModuleIndoor.cro +0x0240D4 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleIndoor.cro +0x0240CC slot 0x54
    virtual bool EndFinalize(); // ModuleIndoor.cro +0x02409C slot 0x58
    u8 m_Unknown48[0x140]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcObjWallHangBack, 0x188);
