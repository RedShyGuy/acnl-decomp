#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x141A0 in ModuleClub.cro, offset_to_top 0, 23 entries
class AcRobjLiveChair : public ::UtlBase<Actor>
{
public:
    AcRobjLiveChair(); // ModuleClub.cro +0x0087AC (import thunk 0x00150918)
    virtual ~AcRobjLiveChair(); // ModuleClub.cro +0x008884 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleClub.cro +0x011BB8 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleClub.cro +0x011C54 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleClub.cro +0x0087A4 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleClub.cro +0x00878C slot 0x30
    virtual bool StartInitialize(); // ModuleClub.cro +0x008558 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleClub.cro +0x00848C slot 0x48
    virtual bool EndInitialize(); // ModuleClub.cro +0x0082FC slot 0x4C
    virtual bool StartFinalize(); // ModuleClub.cro +0x008784 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleClub.cro +0x00877C slot 0x54
    virtual bool EndFinalize(); // ModuleClub.cro +0x0086AC slot 0x58
    u8 m_Unknown48[0x288]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjLiveChair, 0x2D0);
