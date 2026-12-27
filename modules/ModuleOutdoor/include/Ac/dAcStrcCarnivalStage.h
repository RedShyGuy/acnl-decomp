#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x97614 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcCarnivalStage : public ::UtlBase<AcStrc>
{
public:
    AcStrcCarnivalStage(); // ModuleOutdoor.cro +0x05D0B4 (import thunk 0x00150BF8)
    virtual ~AcStrcCarnivalStage(); // ModuleOutdoor.cro +0x05D1C0 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x05CF2C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x05CEB4 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x05CC3C slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x05CA5C slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x05C60C slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x05CEAC slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x05CDC0 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x05CDA8 slot 0xEC
    u8 m_Unknown8C[0x2E0]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcCarnivalStage, 0x36C);
