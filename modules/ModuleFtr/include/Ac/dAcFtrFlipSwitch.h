#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x28834 in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x28948 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x28960 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x28A88 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrFlipSwitch : public ::AcFtr
{
public:
    virtual ~AcFtrFlipSwitch(); // ModuleFtr.cro +0x00E004 slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x4];
    Timer m_Timer838; // 0x838 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrFlipSwitch, m_Timer838, 0x838);
ASSERT_SIZE(AcFtrFlipSwitch, 0x840);
