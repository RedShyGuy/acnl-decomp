#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x13F78 in ModuleClub.cro, offset_to_top 0, 23 entries
class AcRobjPinLight : public ::UtlBase<Actor>
{
public:
    AcRobjPinLight(); // ModuleClub.cro +0x005520 (import thunk 0x001507C0)
    virtual ~AcRobjPinLight(); // ModuleClub.cro +0x005584 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleClub.cro +0x005464 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleClub.cro +0x00544C slot 0x30
    virtual bool StartInitialize(); // ModuleClub.cro +0x005420 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleClub.cro +0x0053C8 slot 0x48
    virtual bool EndInitialize(); // ModuleClub.cro +0x005178 slot 0x4C
    virtual bool StartFinalize(); // ModuleClub.cro +0x005444 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleClub.cro +0x00543C slot 0x54
    virtual bool EndFinalize(); // ModuleClub.cro +0x005428 slot 0x58
    u8 m_Unknown48[0x64]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjPinLight, 0xAC);
