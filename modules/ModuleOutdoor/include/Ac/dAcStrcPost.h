#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x92294 in ModuleOutdoor.cro, offset_to_top 0, 60 entries
class AcStrcPost : public ::UtlBase<AcStrc>
{
public:
    AcStrcPost(); // ModuleOutdoor.cro +0x008BDC (import thunk 0x00150500)
    virtual ~AcStrcPost(); // ModuleOutdoor.cro +0x008C30 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x0086D0 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x008638 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x008408 slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x0083EC slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x00802C slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x008628 slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x00860C slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x008604 slot 0xEC
    u8 m_Unknown8C[0x400]; // 0x8C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcPost, 0x48C);
