#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x65D40 in ModuleIndoor.cro, offset_to_top 0, 23 entries
class AcRobjRailway : public ::UtlBase<Actor>
{
public:
    AcRobjRailway(); // ModuleIndoor.cro +0x0137CC (import thunk 0x001506F0)
    virtual ~AcRobjRailway(); // ModuleIndoor.cro +0x0138E8 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x0137C4 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleIndoor.cro +0x0137AC slot 0x30
    virtual bool StartInitialize(); // ModuleIndoor.cro +0x01353C slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleIndoor.cro +0x01336C slot 0x48
    virtual bool EndInitialize(); // ModuleIndoor.cro +0x012F28 slot 0x4C
    virtual bool StartFinalize(); // ModuleIndoor.cro +0x0137A4 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleIndoor.cro +0x01379C slot 0x54
    virtual bool EndFinalize(); // ModuleIndoor.cro +0x0136C8 slot 0x58
    u8 m_Unknown48[0x5FC]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjRailway, 0x644);
