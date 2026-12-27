#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x95EC0 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcLightHouse : public ::UtlBase<AcStrc>
{
public:
    AcStrcLightHouse(); // ModuleOutdoor.cro +0x037164 (import thunk 0x001509C8)
    virtual ~AcStrcLightHouse(); // ModuleOutdoor.cro +0x037264 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x036F70 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x036ED4 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x036C4C slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x0367B4 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x036134 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x036EC0 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x036EBC slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x036CF4 slot 0xEC
    u8 m_Unknown8C[0x2DC]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcLightHouse, 0x368);
