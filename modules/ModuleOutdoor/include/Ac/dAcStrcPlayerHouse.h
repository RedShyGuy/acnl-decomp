#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x96C44 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcPlayerHouse : public ::UtlBase<AcStrc>
{
public:
    AcStrcPlayerHouse(); // ModuleOutdoor.cro +0x0545C4 (import thunk 0x00150AC8)
    virtual ~AcStrcPlayerHouse(); // ModuleOutdoor.cro +0x054644 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x054318 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x0542BC slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x053E24 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x053DD4 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x053920 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x0540C0 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x054064 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x05405C slot 0xEC
    u8 m_Unknown8C[0x550]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcPlayerHouse, 0x5DC);
