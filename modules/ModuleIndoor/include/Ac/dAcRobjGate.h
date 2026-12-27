#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x653C4 in ModuleIndoor.cro, offset_to_top 0, 23 entries
class AcRobjGate : public ::UtlBase<Actor>
{
public:
    AcRobjGate(); // ModuleIndoor.cro +0x005EB0 (import thunk 0x001504E0)
    virtual ~AcRobjGate(); // ModuleIndoor.cro +0x005FBC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x005DA0 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleIndoor.cro +0x005CE0 slot 0x30
    virtual bool StartInitialize(); // ModuleIndoor.cro +0x005A00 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleIndoor.cro +0x005930 slot 0x48
    virtual bool EndInitialize(); // ModuleIndoor.cro +0x0055A0 slot 0x4C
    virtual bool StartFinalize(); // ModuleIndoor.cro +0x005CB8 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleIndoor.cro +0x005CB0 slot 0x54
    virtual bool EndFinalize(); // ModuleIndoor.cro +0x005B50 slot 0x58
    u8 m_Unknown48[0x424]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjGate, 0x46C);
