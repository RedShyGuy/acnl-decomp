#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x3320 in ModuleMuseum.cro, offset_to_top 0, 23 entries
class AcRobjPoster : public ::UtlBase<Actor>
{
public:
    AcRobjPoster(); // ModuleMuseum.cro +0x001D68 (import thunk 0x00150620)
    virtual ~AcRobjPoster(); // ModuleMuseum.cro +0x001E60 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleMuseum.cro +0x002AA0 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleMuseum.cro +0x002B3C slot 0x18
    virtual oml::framework::Result Calc(); // ModuleMuseum.cro +0x001334 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMuseum.cro +0x00131C slot 0x30
    virtual bool StartInitialize(); // ModuleMuseum.cro +0x0010D4 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleMuseum.cro +0x000F8C slot 0x48
    virtual bool EndInitialize(); // ModuleMuseum.cro +0x000514 slot 0x4C
    virtual bool StartFinalize(); // ModuleMuseum.cro +0x001314 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleMuseum.cro +0x00130C slot 0x54
    virtual bool EndFinalize(); // ModuleMuseum.cro +0x001230 slot 0x58
    u8 m_Unknown48[0x3A8]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjPoster, 0x3F0);
