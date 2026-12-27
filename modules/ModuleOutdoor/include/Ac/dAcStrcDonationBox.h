#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x96B4C in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcDonationBox : public ::UtlBase<AcStrc>
{
public:
    AcStrcDonationBox(); // ModuleOutdoor.cro +0x0537B0 (import thunk 0x00150AB0)
    virtual ~AcStrcDonationBox(); // ModuleOutdoor.cro +0x0538BC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x0535AC slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x053588 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x0531CC slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x052EF8 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x0529A8 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x0533B4 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x0532EC slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x0532E4 slot 0xEC
    u8 m_Unknown8C[0x1F4]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcDonationBox, 0x280);
