#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x28598 in ModuleFtr.cro, offset_to_top 0, 69 entries
// vtable +0x286B4 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x286CC in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x287F4 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrTelephone : public ::AcFtr
{
public:
    virtual ~AcFtrTelephone(); // ModuleFtr.cro +0x00DB98 slot 0x00
    virtual void vf_0x10C(); // ModuleFtr.cro +0x00F300 slot 0x10C
    virtual void vf_0x110(); // ModuleFtr.cro +0x00D530 slot 0x110

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0xC];
};
ASSERT_SIZE(AcFtrTelephone, 0x840);
