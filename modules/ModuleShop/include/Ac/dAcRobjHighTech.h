#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x267DC in ModuleShop.cro, offset_to_top 0, 23 entries
class AcRobjHighTech : public ::UtlBase<Actor>
{
public:
    AcRobjHighTech(); // ModuleShop.cro +0x004560 (import thunk 0x001507B8)
    virtual ~AcRobjHighTech(); // ModuleShop.cro +0x004650 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleShop.cro +0x024230 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleShop.cro +0x0242CC slot 0x18
    virtual oml::framework::Result Calc(); // ModuleShop.cro +0x004510 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleShop.cro +0x0044F8 slot 0x30
    virtual bool StartInitialize(); // ModuleShop.cro +0x0042B0 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleShop.cro +0x0041E0 slot 0x48
    virtual bool EndInitialize(); // ModuleShop.cro +0x003F44 slot 0x4C
    virtual bool StartFinalize(); // ModuleShop.cro +0x0044F0 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleShop.cro +0x0044E8 slot 0x54
    virtual bool EndFinalize(); // ModuleShop.cro +0x004404 slot 0x58
    u8 m_Unknown48[0x2D8]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjHighTech, 0x320);
