#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x14204 in ModuleClub.cro, offset_to_top 0, 23 entries
class AcRobjProjector : public ::UtlBase<Actor>
{
public:
    AcRobjProjector(); // ModuleClub.cro +0x00CBEC (import thunk 0x00150920)
    virtual ~AcRobjProjector(); // ModuleClub.cro +0x00CD4C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleClub.cro +0x00C9DC slot 0x24
    virtual oml::framework::Result Draw(); // ModuleClub.cro +0x00C850 slot 0x30
    virtual bool StartInitialize(); // ModuleClub.cro +0x00BDB8 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleClub.cro +0x00BC94 slot 0x48
    virtual bool EndInitialize(); // ModuleClub.cro +0x0088E0 slot 0x4C
    virtual bool StartFinalize(); // ModuleClub.cro +0x00C084 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleClub.cro +0x00C070 slot 0x54
    virtual bool EndFinalize(); // ModuleClub.cro +0x00BF90 slot 0x58
    u8 m_Unknown48[0x5B8]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjProjector, 0x600);
