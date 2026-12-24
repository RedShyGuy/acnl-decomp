#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x2B208 in ModuleFtr.cro, offset_to_top 0, 70 entries
// vtable +0x2B328 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x2B340 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x2B468 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtr2Way : public ::AcFtr
{
public:
    virtual ~AcFtr2Way(); // ModuleFtr.cro +0x01DDAC slot 0x00
    virtual void vf_0x10C(); // ModuleFtr.cro +0x01DA00 slot 0x10C
    virtual void vf_0x110(); // ModuleFtr.cro +0x01DB24 slot 0x110
    virtual void vf_0x114(); // ModuleFtr.cro +0x01F108 slot 0x114
    virtual oml::framework::Result Initialize(); // ModuleFtr.cro +0x0223D4 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleFtr.cro +0x022470 slot 0x18
    u32 GetTypeMask(); // ModuleFtr.cro +0x01EB7C slot 0x3C

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x4];
    Timer m_Timer838; // 0x838 (constructed by the factory)
};
ASSERT_OFFSET(AcFtr2Way, m_Timer838, 0x838);
ASSERT_SIZE(AcFtr2Way, 0x840);
