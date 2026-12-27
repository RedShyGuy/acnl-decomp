#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x65E8 in ModuleReMoCnt.cro, offset_to_top 0, 23 entries
class AcRobjResetChair : public ::UtlBase<Actor>
{
public:
    AcRobjResetChair(); // ModuleReMoCnt.cro +0x002194 (import thunk 0x001509C0)
    virtual ~AcRobjResetChair(); // ModuleReMoCnt.cro +0x002354 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleReMoCnt.cro +0x0058A8 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleReMoCnt.cro +0x005944 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleReMoCnt.cro +0x001F44 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleReMoCnt.cro +0x001F2C slot 0x30
    virtual bool StartInitialize(); // ModuleReMoCnt.cro +0x001C14 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleReMoCnt.cro +0x001B44 slot 0x48
    virtual bool EndInitialize(); // ModuleReMoCnt.cro +0x0012E0 slot 0x4C
    virtual bool StartFinalize(); // ModuleReMoCnt.cro +0x001ED8 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleReMoCnt.cro +0x001ED0 slot 0x54
    virtual bool EndFinalize(); // ModuleReMoCnt.cro +0x001D6C slot 0x58
    u8 m_Unknown48[0x4EC]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjResetChair, 0x534);
