#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x9730C in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcTableHarvest : public ::UtlBase<AcStrc>
{
public:
    AcStrcTableHarvest(); // ModuleOutdoor.cro +0x05B91C (import thunk 0x00150B88)
    virtual ~AcStrcTableHarvest(); // ModuleOutdoor.cro +0x05BA4C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x05B824 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x05B7AC slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x05B530 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x05B314 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x05AD24 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x05B7A4 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x05B6C8 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x05B6A0 slot 0xEC
    u8 m_Unknown8C[0x2C8]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcTableHarvest, 0x354);
