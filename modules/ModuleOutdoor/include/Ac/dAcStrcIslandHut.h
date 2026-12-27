#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x95A98 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcIslandHut : public ::UtlBase<AcStrc>
{
public:
    AcStrcIslandHut(); // ModuleOutdoor.cro +0x0350C4 (import thunk 0x00150930)
    virtual ~AcStrcIslandHut(); // ModuleOutdoor.cro +0x03516C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x03501C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x034F4C slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x034D74 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x034D38 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x034A38 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x034EC0 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x034E90 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x034E88 slot 0xEC
    u8 m_Unknown8C[0xB80]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcIslandHut, 0xC0C);
