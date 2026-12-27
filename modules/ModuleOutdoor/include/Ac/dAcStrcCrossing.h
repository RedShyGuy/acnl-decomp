#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x94960 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcCrossing : public ::UtlBase<AcStrc>
{
public:
    AcStrcCrossing(); // ModuleOutdoor.cro +0x0233E8 (import thunk 0x001507C8)
    virtual ~AcStrcCrossing(); // ModuleOutdoor.cro +0x023578 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x022FF8 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x022FC4 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x022C74 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x022A24 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x0221E8 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x022F38 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x022E1C slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x022DD8 slot 0xEC
    u8 m_Unknown8C[0x53C]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcCrossing, 0x5C8);
