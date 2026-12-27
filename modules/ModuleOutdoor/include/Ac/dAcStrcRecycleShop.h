#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x96D3C in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcRecycleShop : public ::UtlBase<AcStrc>
{
public:
    AcStrcRecycleShop(); // ModuleOutdoor.cro +0x055DF8 (import thunk 0x00150AD0)
    virtual ~AcStrcRecycleShop(); // ModuleOutdoor.cro +0x055F64 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x055858 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x055714 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x055294 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x054FBC slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x05466C slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x055504 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x055410 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x0553FC slot 0xEC
    u8 m_Unknown8C[0x568]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcRecycleShop, 0x5F4);
