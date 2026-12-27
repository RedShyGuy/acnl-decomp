#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x920A4 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcBoat : public ::UtlBase<AcStrc>
{
public:
    AcStrcBoat(); // ModuleOutdoor.cro +0x006F64 (import thunk 0x001504F0)
    virtual ~AcStrcBoat(); // ModuleOutdoor.cro +0x007354 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x0065D8 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x00659C slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x005C90 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x005AE0 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x005658 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x005FAC slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x005FA8 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x005E68 slot 0xEC
    u8 m_Unknown8C[0x2F04]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcBoat, 0x2F90);
