#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x13F14 in ModuleClub.cro, offset_to_top 0, 23 entries
class AcRobjSpeaker : public ::UtlBase<Actor>
{
public:
    AcRobjSpeaker(); // ModuleClub.cro +0x004FC8 (import thunk 0x00150700)
    virtual ~AcRobjSpeaker(); // ModuleClub.cro +0x0050E0 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleClub.cro +0x004F1C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleClub.cro +0x004F04 slot 0x30
    virtual bool StartInitialize(); // ModuleClub.cro +0x004BFC slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleClub.cro +0x004B2C slot 0x48
    virtual bool EndInitialize(); // ModuleClub.cro +0x00480C slot 0x4C
    virtual bool StartFinalize(); // ModuleClub.cro +0x004E30 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleClub.cro +0x004E28 slot 0x54
    virtual bool EndFinalize(); // ModuleClub.cro +0x004D50 slot 0x58
    u8 m_Unknown48[0x2F4]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjSpeaker, 0x33C);
