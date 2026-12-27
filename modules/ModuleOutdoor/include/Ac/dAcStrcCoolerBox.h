#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Other/dObjTalkRecept.h"
#include "Utl/dUtlBase.h"

// vtable +0x95830 in ModuleOutdoor.cro, offset_to_top 0, 62 entries
// vtable +0x95930 in ModuleOutdoor.cro, offset_to_top -140, 72 entries
// vtable +0x95A58 in ModuleOutdoor.cro, offset_to_top -264, 14 entries
class AcStrcCoolerBox : public ::UtlBase<AcStrc>, public ::ObjTalkRecept
{
public:
    AcStrcCoolerBox(); // ModuleOutdoor.cro +0x03491C (import thunk 0x00150928)
    virtual ~AcStrcCoolerBox(); // ModuleOutdoor.cro +0x0452CC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x034468 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x0343F8 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x03411C slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x033FA8 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x033950 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x034378 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x034374 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x034280 slot 0xEC
    u8 m_Unknown190[0x3BC]; // 0x190 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcCoolerBox, 0x54C);
