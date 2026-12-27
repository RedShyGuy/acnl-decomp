#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x2DABC in ModuleMusFish.cro, offset_to_top 0, 22 entries
class BsAquariumMgr : public ::UtlBase<Base>
{
public:
    BsAquariumMgr(); // ModuleMusFish.cro +0x008390 (import thunk 0x00150718)
    virtual ~BsAquariumMgr(); // ModuleMusFish.cro +0x00EC00 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleMusFish.cro +0x01E814 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleMusFish.cro +0x01E8B0 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleMusFish.cro +0x008260 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMusFish.cro +0x008078 slot 0x30
    u32 GetTypeMask(); // ModuleMusFish.cro +0x01AAE4 slot 0x3C
    virtual bool StartInitialize(); // ModuleMusFish.cro +0x007DEC slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMusFish.cro +0x007DE4 slot 0x44
    virtual bool EndInitialize(); // ModuleMusFish.cro +0x0077E4 slot 0x48
    virtual bool StartFinalize(); // ModuleMusFish.cro +0x008070 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMusFish.cro +0x008068 slot 0x50
    virtual bool EndFinalize(); // ModuleMusFish.cro +0x007FB0 slot 0x54
    u8 m_Unknown14[0x3B4]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsAquariumMgr, 0x3C8);
