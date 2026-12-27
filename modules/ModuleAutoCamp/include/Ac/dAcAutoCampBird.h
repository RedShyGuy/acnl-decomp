#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0xDABC in ModuleAutoCamp.cro, offset_to_top 0, 24 entries
class AcAutoCampBird : public ::UtlBase<Actor>
{
public:
    AcAutoCampBird(); // ModuleAutoCamp.cro +0x003FD4 (import thunk 0x00150740)
    virtual ~AcAutoCampBird(); // ModuleAutoCamp.cro +0x004108 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleAutoCamp.cro +0x00C1C4 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleAutoCamp.cro +0x00C260 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleAutoCamp.cro +0x003E18 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleAutoCamp.cro +0x003D9C slot 0x30
    u32 GetTypeMask(); // ModuleAutoCamp.cro +0x00B5C8 slot 0x3C
    virtual bool StartInitialize(); // ModuleAutoCamp.cro +0x0017C8 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleAutoCamp.cro +0x0016EC slot 0x48
    virtual bool EndInitialize(); // ModuleAutoCamp.cro +0x000FBC slot 0x4C
    virtual bool StartFinalize(); // ModuleAutoCamp.cro +0x001A98 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleAutoCamp.cro +0x001A90 slot 0x54
    virtual bool EndFinalize(); // ModuleAutoCamp.cro +0x00196C slot 0x58
    u8 m_Unknown48[0x1DC]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcAutoCampBird, 0x224);
