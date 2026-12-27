#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x2101C in ModuleVillage.cro, offset_to_top 0, 23 entries
class AcBalloon : public ::UtlBase<Actor>
{
public:
    AcBalloon(); // ModuleVillage.cro +0x01B6D4 (import thunk 0x00150DD0)
    virtual ~AcBalloon(); // ModuleVillage.cro +0x01B9CC slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleVillage.cro +0x01CE08 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleVillage.cro +0x01CEA4 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleVillage.cro +0x01B494 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleVillage.cro +0x01AFF4 slot 0x30
    u32 GetTypeMask(); // ModuleVillage.cro +0x01BBD4 slot 0x3C
    virtual bool StartInitialize(); // ModuleVillage.cro +0x019D68 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleVillage.cro +0x019D04 slot 0x48
    virtual bool EndInitialize(); // ModuleVillage.cro +0x01955C slot 0x4C
    virtual bool StartFinalize(); // ModuleVillage.cro +0x01A03C slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleVillage.cro +0x01A034 slot 0x54
    virtual bool EndFinalize(); // ModuleVillage.cro +0x019FF0 slot 0x58
    u8 m_Unknown48[0x334]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcBalloon, 0x37C);
