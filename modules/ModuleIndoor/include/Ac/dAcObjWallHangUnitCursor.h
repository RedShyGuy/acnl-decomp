#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x6735C in ModuleIndoor.cro, offset_to_top 0, 23 entries
class AcObjWallHangUnitCursor : public ::UtlBase<Actor>
{
public:
    AcObjWallHangUnitCursor(); // ModuleIndoor.cro +0x03F02C (import thunk 0x00150D30)
    virtual ~AcObjWallHangUnitCursor(); // ModuleIndoor.cro +0x03F0C0 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x03EF48 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleIndoor.cro +0x03EEC8 slot 0x30
    virtual bool StartInitialize(); // ModuleIndoor.cro +0x03ED68 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleIndoor.cro +0x03ED60 slot 0x48
    virtual bool EndInitialize(); // ModuleIndoor.cro +0x03EBF0 slot 0x4C
    virtual bool StartFinalize(); // ModuleIndoor.cro +0x03EE58 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleIndoor.cro +0x03EE50 slot 0x54
    virtual bool EndFinalize(); // ModuleIndoor.cro +0x03EE3C slot 0x58
    u8 m_Unknown48[0x78]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcObjWallHangUnitCursor, 0xC0);
