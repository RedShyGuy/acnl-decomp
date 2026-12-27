#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x94A58 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcDemoPier : public ::UtlBase<AcStrc>
{
public:
    AcStrcDemoPier(); // ModuleOutdoor.cro +0x0240C8 (import thunk 0x001507D0)
    virtual ~AcStrcDemoPier(); // ModuleOutdoor.cro +0x0241C0 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x024070 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x02404C slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x023D00 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x023A54 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x023614 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x024044 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x023F68 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x023F60 slot 0xEC
    u8 m_Unknown8C[0x290]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcDemoPier, 0x31C);
