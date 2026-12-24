#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x27094 in ModuleFtr.cro, offset_to_top 0, 72 entries
// vtable +0x271BC in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x271D4 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x272FC in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrTrigger : public ::AcFtr
{
public:
    virtual ~AcFtrTrigger(); // ModuleFtr.cro +0x006F88 slot 0x00
    virtual void vf_0x10C(); // ModuleFtr.cro +0x006BD0 slot 0x10C
    virtual void vf_0x110(); // ModuleFtr.cro +0x006E70 slot 0x110
    virtual void vf_0x114(); // ModuleFtr.cro +0x006D7C slot 0x114
    virtual void vf_0x118(); // ModuleFtr.cro +0x006E0C slot 0x118
    virtual void vf_0x11C(); // ModuleFtr.cro +0x006C2C slot 0x11C

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x4];
    Timer m_Timer838; // 0x838 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrTrigger, m_Timer838, 0x838);
ASSERT_SIZE(AcFtrTrigger, 0x840);
