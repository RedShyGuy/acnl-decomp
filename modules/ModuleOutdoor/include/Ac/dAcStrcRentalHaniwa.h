#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x97214 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcRentalHaniwa : public ::UtlBase<AcStrc>
{
public:
    AcStrcRentalHaniwa(); // ModuleOutdoor.cro +0x05ABC8 (import thunk 0x00150B80)
    virtual ~AcStrcRentalHaniwa(); // ModuleOutdoor.cro +0x05ACC4 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x05AA8C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x05AA4C slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x05A7D0 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x05A6EC slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x05A320 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x05AA10 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x05A93C slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x05A934 slot 0xEC
    u8 m_Unknown8C[0x1A4]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcRentalHaniwa, 0x230);
