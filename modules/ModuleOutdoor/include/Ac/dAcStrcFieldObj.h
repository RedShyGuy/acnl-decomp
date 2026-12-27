#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x94C48 in ModuleOutdoor.cro, offset_to_top 0, 65 entries
class AcStrcFieldObj : public ::UtlBase<AcStrc>
{
public:
    AcStrcFieldObj(); // ModuleOutdoor.cro +0x028F18 (import thunk 0x001507E0)
    virtual ~AcStrcFieldObj(); // ModuleOutdoor.cro +0x029058 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x028B60 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x028B2C slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x02830C slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x027E7C slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x026F2C slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x0289EC slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x0289E8 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x02880C slot 0xEC
    u8 m_Unknown8C[0x1C8]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcFieldObj, 0x254);
