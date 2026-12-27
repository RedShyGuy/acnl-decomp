#pragma once

#include "decomp.h"
#include "Other/dBase.h"

// vtable +0x2FA28 in ModuleMusFish.cro, offset_to_top 0, 16 entries
class BsSealifeMuseumMgr : public ::Base
{
public:
    BsSealifeMuseumMgr(); // ModuleMusFish.cro +0x016DDC (import thunk 0x00150B98)
    virtual ~BsSealifeMuseumMgr(); // ModuleMusFish.cro +0x016E80 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleMusFish.cro +0x016960 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleMusFish.cro +0x016D1C slot 0x18
    virtual oml::framework::Result Calc(); // ModuleMusFish.cro +0x016CE8 slot 0x24
    u8 m_Unknown14[0x118]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsSealifeMuseumMgr, 0x12C);
