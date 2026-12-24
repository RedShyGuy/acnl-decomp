#pragma once

#include "decomp.h"
#include "Ac/dAcFtr2Way.h"

// vtable +0x29A8C in ModuleFtr.cro, offset_to_top 0, 73 entries
// vtable +0x29BB8 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x29BD0 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x29CF8 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrMiniGame3DS : public ::AcFtr2Way
{
public:
    virtual ~AcFtrMiniGame3DS(); // ModuleFtr.cro +0x016FA4 slot 0x00
    virtual void vf_0x118(); // ModuleFtr.cro +0x016E14 slot 0x118
    virtual void vf_0x11C(); // ModuleFtr.cro +0x016E38 slot 0x11C
    virtual void vf_0x120(); // ModuleFtr.cro +0x016C30 slot 0x120

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown840[0x8];
};
ASSERT_SIZE(AcFtrMiniGame3DS, 0x848);
