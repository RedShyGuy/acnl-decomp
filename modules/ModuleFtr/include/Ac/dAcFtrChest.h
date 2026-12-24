#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x24470 in ModuleFtr.cro, offset_to_top 0, 68 entries
// vtable +0x24588 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x245A0 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x246C8 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrChest : public ::AcFtr
{
public:
    virtual ~AcFtrChest(); // ModuleFtr.cro +0x001F18 slot 0x00
    virtual void vf_0x10C(); // ModuleFtr.cro +0x000F30 slot 0x10C

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x8];
    Timer m_Timer83C; // 0x83C (constructed by the factory)
    Timer m_Timer844; // 0x844 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrChest, m_Timer83C, 0x83C);
ASSERT_OFFSET(AcFtrChest, m_Timer844, 0x844);
ASSERT_SIZE(AcFtrChest, 0x850);
