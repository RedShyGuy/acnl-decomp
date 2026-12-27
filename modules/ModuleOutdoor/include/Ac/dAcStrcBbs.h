#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x987E4 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcBbs : public ::UtlBase<AcStrc>
{
public:
    AcStrcBbs(); // ModuleOutdoor.cro +0x07B8CC (import thunk 0x00150E18)
    virtual ~AcStrcBbs(); // ModuleOutdoor.cro +0x07B9C0 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleOutdoor.cro +0x0830C4 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleOutdoor.cro +0x083160 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x07B710 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x07B6DC slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x07B468 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x07B2F4 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x07AF88 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x07B6AC slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x07B5D0 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x07B5C8 slot 0xEC
    u8 m_Unknown8C[0x2D8]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcBbs, 0x364);
