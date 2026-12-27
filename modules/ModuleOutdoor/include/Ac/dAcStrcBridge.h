#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x936C8 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcBridge : public ::UtlBase<AcStrc>
{
public:
    AcStrcBridge(); // ModuleOutdoor.cro +0x013AA8 (import thunk 0x00150628)
    virtual ~AcStrcBridge(); // ModuleOutdoor.cro +0x013BC0 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x0139C8 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x013958 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x013710 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x013238 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x0124AC slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x013950 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x01394C slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x0137B8 slot 0xEC
    u8 m_Unknown8C[0x34C]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcBridge, 0x3D8);
