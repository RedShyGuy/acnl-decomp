#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x9711C in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcMyDesignSign : public ::UtlBase<AcStrc>
{
public:
    AcStrcMyDesignSign(); // ModuleOutdoor.cro +0x05A1E0 (import thunk 0x00150B78)
    virtual ~AcStrcMyDesignSign(); // ModuleOutdoor.cro +0x05A2C4 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x05A170 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x05A0F0 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x059E18 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x0598A4 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x0592B8 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x05A0CC slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x05A0C8 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x059F24 slot 0xEC
    u8 m_Unknown8C[0x3B4]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcMyDesignSign, 0x440);
