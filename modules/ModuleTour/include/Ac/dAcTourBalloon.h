#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x10640 in ModuleTour.cro, offset_to_top 0, 23 entries
class AcTourBalloon : public ::UtlBase<Actor>
{
public:
    AcTourBalloon(); // ModuleTour.cro +0x003D58 (import thunk 0x00150710)
    virtual ~AcTourBalloon(); // ModuleTour.cro +0x003E98 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleTour.cro +0x00E9FC slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleTour.cro +0x00EA98 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleTour.cro +0x003BD8 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleTour.cro +0x0038E0 slot 0x30
    virtual bool StartInitialize(); // ModuleTour.cro +0x002D8C slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleTour.cro +0x002D5C slot 0x48
    virtual bool EndInitialize(); // ModuleTour.cro +0x0029C8 slot 0x4C
    virtual bool StartFinalize(); // ModuleTour.cro +0x002DC4 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleTour.cro +0x002DBC slot 0x54
    virtual bool EndFinalize(); // ModuleTour.cro +0x002D94 slot 0x58
    u8 m_Unknown48[0x170]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcTourBalloon, 0x1B8);
