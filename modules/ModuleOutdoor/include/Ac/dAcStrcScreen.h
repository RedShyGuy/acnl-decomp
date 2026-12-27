#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x939B0 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcScreen : public ::UtlBase<AcStrc>
{
public:
    AcStrcScreen(); // ModuleOutdoor.cro +0x01734C (import thunk 0x00150640)
    virtual ~AcStrcScreen(); // ModuleOutdoor.cro +0x0173C8 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x0172DC slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x01725C slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x016FDC slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x016B48 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x016588 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x017248 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x017244 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x0170A4 slot 0xEC
    u8 m_Unknown8C[0xAC]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcScreen, 0x138);
