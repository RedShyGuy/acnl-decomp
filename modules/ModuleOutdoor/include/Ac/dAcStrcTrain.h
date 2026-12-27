#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x92808 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcTrain : public ::UtlBase<AcStrc>
{
public:
    AcStrcTrain(); // ModuleOutdoor.cro +0x00CA68 (import thunk 0x00150570)
    virtual ~AcStrcTrain(); // ModuleOutdoor.cro +0x00CC08 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x00C800 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x00C7DC slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x00C4FC slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x00C388 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x00BB30 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x00C7D4 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x00C6E8 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x00C6D4 slot 0xEC
    u8 m_Unknown8C[0x338]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcTrain, 0x3C4);
