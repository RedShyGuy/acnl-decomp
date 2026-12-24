#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x297F8 in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x2990C in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x29924 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x29A4C in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrLoopTrigger : public ::AcFtr
{
public:
    virtual ~AcFtrLoopTrigger(); // ModuleFtr.cro +0x016C04 slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x4];
    Timer m_Timer838; // 0x838 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrLoopTrigger, m_Timer838, 0x838);
ASSERT_SIZE(AcFtrLoopTrigger, 0x840);
