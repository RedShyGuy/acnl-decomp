#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x27328 in ModuleShop.cro, offset_to_top 0, 23 entries
class AcRobjPermaMachine : public ::UtlBase<Actor>
{
public:
    AcRobjPermaMachine(); // ModuleShop.cro +0x017A10 (import thunk 0x00150B50)
    virtual ~AcRobjPermaMachine(); // ModuleShop.cro +0x017C28 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleShop.cro +0x017714 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleShop.cro +0x0176FC slot 0x30
    virtual bool StartInitialize(); // ModuleShop.cro +0x0170F4 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleShop.cro +0x017024 slot 0x48
    virtual bool EndInitialize(); // ModuleShop.cro +0x016B28 slot 0x4C
    virtual bool StartFinalize(); // ModuleShop.cro +0x017590 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleShop.cro +0x017588 slot 0x54
    virtual bool EndFinalize(); // ModuleShop.cro +0x017260 slot 0x58
    u8 m_Unknown48[0x460]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjPermaMachine, 0x4A8);
