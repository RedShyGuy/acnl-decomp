#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x943A4 in ModuleOutdoor.cro, offset_to_top 0, 22 entries
class BsVrboxForest : public ::UtlBase<Base>
{
public:
    BsVrboxForest(); // ModuleOutdoor.cro +0x01E12C (import thunk 0x00150738)
    virtual ~BsVrboxForest(); // ModuleOutdoor.cro +0x01E1A8 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x01E11C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x01E0FC slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x01E030 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x01DE88 slot 0x44
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x01DD1C slot 0x48
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x01E0E8 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x01E0C8 slot 0x50
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x01E0A4 slot 0x54
    u8 m_Unknown14[0x224]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsVrboxForest, 0x238);
