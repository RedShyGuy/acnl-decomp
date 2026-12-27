#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x94E4C in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcTrashBox : public ::UtlBase<AcStrc>
{
public:
    AcStrcTrashBox(); // ModuleOutdoor.cro +0x02B788 (import thunk 0x001507F8)
    virtual ~AcStrcTrashBox(); // ModuleOutdoor.cro +0x02B80C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x02B670 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x02B5EC slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x02B34C slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x02AEBC slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x02A954 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x02B5D4 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x02B5D0 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x02B414 slot 0xEC
    u8 m_Unknown8C[0xAC]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcTrashBox, 0x138);
