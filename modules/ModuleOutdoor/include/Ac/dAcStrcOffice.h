#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x938B8 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcOffice : public ::UtlBase<AcStrc>
{
public:
    AcStrcOffice(); // ModuleOutdoor.cro +0x0163AC (import thunk 0x00150638)
    virtual ~AcStrcOffice(); // ModuleOutdoor.cro +0x01650C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x015EC4 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x015E04 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x015898 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x0154A4 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x014C64 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x015B20 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x015A2C slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x015A18 slot 0xEC
    u8 m_Unknown8C[0x44C]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcOffice, 0x4D8);
