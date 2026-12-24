#pragma once

#include "decomp.h"
#include "Ac/dAcFtrTrigger.h"

// vtable +0x29548 in ModuleFtr.cro, offset_to_top 0, 74 entries
// vtable +0x29678 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x29690 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x297B8 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrGossipStone : public ::AcFtrTrigger
{
public:
    virtual ~AcFtrGossipStone(); // ModuleFtr.cro +0x01683C slot 0x00
    virtual void vf_0x120(); // ModuleFtr.cro +0x016560 slot 0x120
    virtual void vf_0x124(); // ModuleFtr.cro +0x0164B8 slot 0x124

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown840[0x8];
};
ASSERT_SIZE(AcFtrGossipStone, 0x848);
