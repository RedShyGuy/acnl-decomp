#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x9238C in ModuleOutdoor.cro, offset_to_top 0, 22 entries
class BsVrboxSky : public ::UtlBase<Base>
{
public:
    BsVrboxSky(); // ModuleOutdoor.cro +0x009BE4 (import thunk 0x00150510)
    virtual ~BsVrboxSky(); // ModuleOutdoor.cro +0x009EDC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x0095BC slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x009528 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x00929C slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x0091BC slot 0x44
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x008C50 slot 0x48
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x0094E8 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x0094C0 slot 0x50
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x00949C slot 0x54
    u8 m_Unknown14[0x46C]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsVrboxSky, 0x480);
