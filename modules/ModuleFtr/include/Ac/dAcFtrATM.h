#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x2AF60 in ModuleFtr.cro, offset_to_top 0, 72 entries
// vtable +0x2B088 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x2B0A0 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x2B1C8 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrATM : public ::AcFtr
{
public:
    virtual ~AcFtrATM(); // ModuleFtr.cro +0x01D78C slot 0x00
    virtual void vf_0x10C(); // ModuleFtr.cro +0x01D3F8 slot 0x10C
    virtual void vf_0x110(); // ModuleFtr.cro +0x01D580 slot 0x110
    virtual void vf_0x114(); // ModuleFtr.cro +0x01D548 slot 0x114
    virtual void vf_0x118(); // ModuleFtr.cro +0x01D594 slot 0x118
    virtual void vf_0x11C(); // ModuleFtr.cro +0x01D494 slot 0x11C
};
ASSERT_SIZE(AcFtrATM, 0x838);
