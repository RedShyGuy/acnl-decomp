#pragma once

#include "decomp.h"
#include "Other/dBase.h"

// vtable +0x2206C in ModuleMusIns.cro, offset_to_top 0, 16 entries
class BsInsectMuseumMgr : public ::Base
{
public:
    BsInsectMuseumMgr(); // ModuleMusIns.cro +0x00FFF4 (import thunk 0x00150AE0)
    virtual ~BsInsectMuseumMgr(); // ModuleMusIns.cro +0x0100A4 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleMusIns.cro +0x00FC30 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleMusIns.cro +0x00FF50 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleMusIns.cro +0x00FF04 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMusIns.cro +0x00FC28 slot 0x30
    u32 GetTypeMask(); // ModuleMusIns.cro +0x011F20 slot 0x3C
    u8 m_Unknown14[0x174]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsInsectMuseumMgr, 0x188);
