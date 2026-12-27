#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x94D54 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcNpcHouse : public ::UtlBase<AcStrc>
{
public:
    AcStrcNpcHouse(); // ModuleOutdoor.cro +0x02A714 (import thunk 0x001507E8)
    virtual ~AcStrcNpcHouse(); // ModuleOutdoor.cro +0x02A8C0 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x02A568 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x02A49C slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x029EB4 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x029B2C slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x0290B0 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x02A308 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x02A1CC slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x02A1C4 slot 0xEC
    u8 m_Unknown8C[0x1068]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcNpcHouse, 0x10F4);
