#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x27524 in ModuleShop.cro, offset_to_top 0, 23 entries
class AcRobjSewingMachine : public ::UtlBase<Actor>
{
public:
    AcRobjSewingMachine(); // ModuleShop.cro +0x01BA34 (import thunk 0x00150BF0)
    virtual ~AcRobjSewingMachine(); // ModuleShop.cro +0x01BB90 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleShop.cro +0x01B824 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleShop.cro +0x01B7FC slot 0x30
    virtual bool StartInitialize(); // ModuleShop.cro +0x01B298 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleShop.cro +0x01B158 slot 0x48
    virtual bool EndInitialize(); // ModuleShop.cro +0x01ABAC slot 0x4C
    virtual bool StartFinalize(); // ModuleShop.cro +0x01B688 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleShop.cro +0x01B680 slot 0x54
    virtual bool EndFinalize(); // ModuleShop.cro +0x01B538 slot 0x58
    u8 m_Unknown48[0x5B8]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjSewingMachine, 0x600);
