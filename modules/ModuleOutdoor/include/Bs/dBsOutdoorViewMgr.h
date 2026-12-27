#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x960B0 in ModuleOutdoor.cro, offset_to_top 0, 22 entries
class BsOutdoorViewMgr : public ::UtlBase<Base>
{
public:
    BsOutdoorViewMgr(); // ModuleOutdoor.cro +0x04DCE4 (import thunk 0x00150A10)
    virtual ~BsOutdoorViewMgr(); // ModuleOutdoor.cro +0x04DEFC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x04D048 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x04CECC slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x039BD4 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x0390C0 slot 0x44
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x038D6C slot 0x48
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x03B0A0 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x03AED8 slot 0x50
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x03AE94 slot 0x54
    u8 m_Unknown14[0x6094]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsOutdoorViewMgr, 0x60A8);
