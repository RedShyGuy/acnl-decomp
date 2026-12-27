#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x97024 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcCountDownBBS : public ::UtlBase<AcStrc>
{
public:
    AcStrcCountDownBBS(); // ModuleOutdoor.cro +0x059084 (import thunk 0x00150B68)
    virtual ~AcStrcCountDownBBS(); // ModuleOutdoor.cro +0x059228 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x058B88 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x058B10 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x0587B4 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x0583D4 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x05788C slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x058AF8 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x0589F8 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x0589E0 slot 0xEC
    u8 m_Unknown8C[0x6D4]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcCountDownBBS, 0x760);
