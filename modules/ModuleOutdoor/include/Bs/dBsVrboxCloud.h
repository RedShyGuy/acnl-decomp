#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x93B08 in ModuleOutdoor.cro, offset_to_top 0, 22 entries
class BsVrboxCloud : public ::UtlBase<Base>
{
public:
    BsVrboxCloud(); // ModuleOutdoor.cro +0x018094 (import thunk 0x00150658)
    virtual ~BsVrboxCloud(); // ModuleOutdoor.cro +0x018210 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x017C88 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x017C30 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x017B74 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x017B18 slot 0x44
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x017960 slot 0x48
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x017C1C slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x017C08 slot 0x50
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x017BE4 slot 0x54
    u8 m_Unknown14[0x174]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsVrboxCloud, 0x188);
