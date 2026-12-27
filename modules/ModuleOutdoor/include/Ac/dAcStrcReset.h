#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x92710 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcReset : public ::UtlBase<AcStrc>
{
public:
    AcStrcReset(); // ModuleOutdoor.cro +0x00B9B0 (import thunk 0x00150568)
    virtual ~AcStrcReset(); // ModuleOutdoor.cro +0x00BAC4 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x00B920 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x00B8A8 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x00B45C slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x00AEC0 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x00AA84 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x00B7DC slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x00B6F0 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x00B6CC slot 0xEC
    u8 m_Unknown8C[0x314]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcReset, 0x3A0);
