#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x65770 in ModuleIndoor.cro, offset_to_top 0, 23 entries
class AcRobjHaniwa : public ::UtlBase<Actor>
{
public:
    AcRobjHaniwa(); // ModuleIndoor.cro +0x00D2AC (import thunk 0x00150618)
    virtual ~AcRobjHaniwa(); // ModuleIndoor.cro +0x00D3AC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x00D13C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleIndoor.cro +0x00D124 slot 0x30
    virtual bool StartInitialize(); // ModuleIndoor.cro +0x00CCF0 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleIndoor.cro +0x00CC20 slot 0x48
    virtual bool EndInitialize(); // ModuleIndoor.cro +0x00C8E4 slot 0x4C
    virtual bool StartFinalize(); // ModuleIndoor.cro +0x00CF50 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleIndoor.cro +0x00CF48 slot 0x54
    virtual bool EndFinalize(); // ModuleIndoor.cro +0x00CE58 slot 0x58
    u8 m_Unknown48[0x2F0]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjHaniwa, 0x338);
