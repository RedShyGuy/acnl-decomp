#pragma once

#include "decomp.h"
#include "Other/dMenuBase.h"
#include "state/dMode.h"

// vtable +0x13794 in ModuleDream.cro, offset_to_top 0, 25 entries
// vtable +0x13800 in ModuleDream.cro, offset_to_top -40, 3 entries
class BsMenuAreaSelect : public ::MenuBase, public ::state::Mode<BsMenuAreaSelect>
{
public:
    BsMenuAreaSelect(); // ModuleDream.cro +0x0087B0 (import thunk 0x00150A08)
    virtual ~BsMenuAreaSelect(); // ModuleDream.cro +0x004C00 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleDream.cro +0x0082AC slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleDream.cro +0x008710 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleDream.cro +0x0085B8 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleDream.cro +0x008270 slot 0x30
    u8 m_Unknown4C[0xA300]; // 0x4C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsMenuAreaSelect, 0xA34C);
