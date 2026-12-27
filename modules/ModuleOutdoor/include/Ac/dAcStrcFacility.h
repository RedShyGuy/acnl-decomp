#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x94B50 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcFacility : public ::UtlBase<AcStrc>
{
public:
    AcStrcFacility(); // ModuleOutdoor.cro +0x026D20 (import thunk 0x001507D8)
    virtual ~AcStrcFacility(); // ModuleOutdoor.cro +0x026EA8 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x0263E4 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x026398 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x025B7C slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x0253A8 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x024220 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x025E68 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x025D58 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x025D50 slot 0xEC
    u8 m_Unknown8C[0x530]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcFacility, 0x5BC);
