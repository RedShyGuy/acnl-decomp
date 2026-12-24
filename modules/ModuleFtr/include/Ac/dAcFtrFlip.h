#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x2B4A8 in ModuleFtr.cro, offset_to_top 0, 75 entries
// vtable +0x2B5DC in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x2B5F4 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x2B71C in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrFlip : public ::AcFtr
{
public:
    virtual ~AcFtrFlip(); // ModuleFtr.cro +0x01E204 slot 0x00
    virtual void vf_0x10C(); // ModuleFtr.cro +0x01E110 slot 0x10C
    virtual void vf_0x110(); // ModuleFtr.cro +0x01E010 slot 0x110
    virtual void vf_0x114(); // ModuleFtr.cro +0x01DFC0 slot 0x114
    virtual void vf_0x118(); // ModuleFtr.cro +0x01DE44 slot 0x118
    virtual void vf_0x11C(); // ModuleFtr.cro +0x01E064 slot 0x11C
    virtual void vf_0x120(); // ModuleFtr.cro +0x01DF20 slot 0x120
    virtual void vf_0x124(); // ModuleFtr.cro +0x01DED8 slot 0x124
    virtual void vf_0x128(); // ModuleFtr.cro +0x01DDB0 slot 0x128

    // the members of the module class are not known yet; the factory sizes and constructs them
    Timer m_Timer834; // 0x834 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrFlip, m_Timer834, 0x834);
ASSERT_SIZE(AcFtrFlip, 0x840);
