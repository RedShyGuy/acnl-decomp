#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x9219C in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcPier : public ::UtlBase<AcStrc>
{
public:
    AcStrcPier(); // ModuleOutdoor.cro +0x007ED0 (import thunk 0x001504F8)
    virtual ~AcStrcPier(); // ModuleOutdoor.cro +0x007FC8 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x007EC8 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x007E58 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x007A18 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x007838 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x007400 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x007E50 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x007D74 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x007D50 slot 0xEC
    u8 m_Unknown8C[0x304]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcPier, 0x390);
