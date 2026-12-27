#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x6924 in ModuleReMoCnt.cro, offset_to_top 0, 23 entries
class AcRobjResetMachine : public ::UtlBase<Actor>
{
public:
    AcRobjResetMachine(); // ModuleReMoCnt.cro +0x00532C (import thunk 0x00150B60)
    virtual ~AcRobjResetMachine(); // ModuleReMoCnt.cro +0x005464 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleReMoCnt.cro +0x00515C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleReMoCnt.cro +0x005130 slot 0x30
    virtual bool StartInitialize(); // ModuleReMoCnt.cro +0x004EBC slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleReMoCnt.cro +0x004DD0 slot 0x48
    virtual bool EndInitialize(); // ModuleReMoCnt.cro +0x004AD4 slot 0x4C
    virtual bool StartFinalize(); // ModuleReMoCnt.cro +0x00510C slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleReMoCnt.cro +0x005104 slot 0x54
    virtual bool EndFinalize(); // ModuleReMoCnt.cro +0x005014 slot 0x58
    u8 m_Unknown48[0x38C]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjResetMachine, 0x3D4);
