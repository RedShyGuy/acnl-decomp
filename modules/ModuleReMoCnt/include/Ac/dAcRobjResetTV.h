#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x652C in ModuleReMoCnt.cro, offset_to_top 0, 23 entries
class AcRobjResetTV : public ::UtlBase<Actor>
{
public:
    AcRobjResetTV(); // ModuleReMoCnt.cro +0x0010CC (import thunk 0x001506F8)
    virtual ~AcRobjResetTV(); // ModuleReMoCnt.cro +0x0011FC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleReMoCnt.cro +0x000ED0 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleReMoCnt.cro +0x000EB8 slot 0x30
    virtual bool StartInitialize(); // ModuleReMoCnt.cro +0x000C6C slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleReMoCnt.cro +0x000B98 slot 0x48
    virtual bool EndInitialize(); // ModuleReMoCnt.cro +0x0009EC slot 0x4C
    virtual bool StartFinalize(); // ModuleReMoCnt.cro +0x000EA0 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleReMoCnt.cro +0x000E98 slot 0x54
    virtual bool EndFinalize(); // ModuleReMoCnt.cro +0x000DC0 slot 0x58
    u8 m_Unknown48[0x508]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjResetTV, 0x550);
