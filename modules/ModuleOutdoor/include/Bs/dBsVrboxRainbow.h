#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x94F44 in ModuleOutdoor.cro, offset_to_top 0, 22 entries
class BsVrboxRainbow : public ::UtlBase<Base>
{
public:
    BsVrboxRainbow(); // ModuleOutdoor.cro +0x02BC70 (import thunk 0x00150828)
    virtual ~BsVrboxRainbow(); // ModuleOutdoor.cro +0x02BD0C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x02BAE0 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x02BA94 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x02B9D8 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x02B93C slot 0x44
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x02B844 slot 0x48
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x02BA80 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x02BA6C slot 0x50
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x02BA48 slot 0x54
    u8 m_Unknown14[0x128]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsVrboxRainbow, 0x13C);
