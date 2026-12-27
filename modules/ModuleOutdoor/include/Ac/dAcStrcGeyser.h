#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x937C0 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcGeyser : public ::UtlBase<AcStrc>
{
public:
    AcStrcGeyser(); // ModuleOutdoor.cro +0x014B78 (import thunk 0x00150630)
    virtual ~AcStrcGeyser(); // ModuleOutdoor.cro +0x014C1C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x014A1C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x014990 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x0146B0 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x01421C slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x013C34 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x01497C slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x014978 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x0147B8 slot 0xEC
    u8 m_Unknown8C[0xE8]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcGeyser, 0x174);
