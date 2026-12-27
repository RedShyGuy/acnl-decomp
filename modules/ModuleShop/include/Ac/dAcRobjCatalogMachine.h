#pragma once

#include "decomp.h"
#include "Other/dDemoActor.h"
#include "Other/dObjTalkRecept.h"
#include "Utl/dUtlBase.h"

// vtable +0x27D80 in ModuleShop.cro, offset_to_top 0, 39 entries
// vtable +0x27E24 in ModuleShop.cro, offset_to_top -104, 72 entries
// vtable +0x27F4C in ModuleShop.cro, offset_to_top -228, 14 entries
class AcRobjCatalogMachine : public ::UtlBase<DemoActor>, public ::ObjTalkRecept
{
public:
    AcRobjCatalogMachine(); // ModuleShop.cro +0x0221C8 (import thunk 0x00150C90)
    virtual ~AcRobjCatalogMachine(); // ModuleShop.cro +0x022268 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleShop.cro +0x022044 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleShop.cro +0x02203C slot 0x30
    virtual bool StartInitialize(); // ModuleShop.cro +0x021DFC slot 0x78
    virtual oml::framework::Result UpdateInitialize(); // ModuleShop.cro +0x021DF4 slot 0x7C
    virtual bool EndInitialize(); // ModuleShop.cro +0x021D84 slot 0x80
    virtual bool StartFinalize(); // ModuleShop.cro +0x021ED0 slot 0x84
    virtual oml::framework::Result UpdateFinalize(); // ModuleShop.cro +0x021EC8 slot 0x88
    virtual bool EndFinalize(); // ModuleShop.cro +0x021EA4 slot 0x8C
    u8 m_Unknown16C[0x50]; // 0x16C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjCatalogMachine, 0x1BC);
