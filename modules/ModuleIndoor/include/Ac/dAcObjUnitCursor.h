#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x66238 in ModuleIndoor.cro, offset_to_top 0, 23 entries
class AcObjUnitCursor : public ::UtlBase<Actor>
{
public:
    AcObjUnitCursor(); // ModuleIndoor.cro +0x01A494 (import thunk 0x00150908)
    virtual ~AcObjUnitCursor(); // ModuleIndoor.cro +0x01A538 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleIndoor.cro +0x05FA60 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleIndoor.cro +0x05FAFC slot 0x18
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x01A2C4 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleIndoor.cro +0x01A120 slot 0x30
    virtual bool StartInitialize(); // ModuleIndoor.cro +0x01A030 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleIndoor.cro +0x01A028 slot 0x48
    virtual bool EndInitialize(); // ModuleIndoor.cro +0x019E54 slot 0x4C
    virtual bool StartFinalize(); // ModuleIndoor.cro +0x01A0AC slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleIndoor.cro +0x01A0A4 slot 0x54
    virtual bool EndFinalize(); // ModuleIndoor.cro +0x01A090 slot 0x58
    u8 m_Unknown48[0x1F18]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcObjUnitCursor, 0x1F60);
