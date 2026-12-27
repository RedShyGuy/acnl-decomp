#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x95FB8 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcSymboltree : public ::UtlBase<AcStrc>
{
public:
    AcStrcSymboltree(); // ModuleOutdoor.cro +0x038BA8 (import thunk 0x001509D8)
    virtual ~AcStrcSymboltree(); // ModuleOutdoor.cro +0x038D08 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x038584 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x03847C slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x038020 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x037C5C slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x0372C8 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x038394 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x0382B8 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x038290 slot 0xEC
    u8 m_Unknown8C[0x460]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcSymboltree, 0x4EC);
