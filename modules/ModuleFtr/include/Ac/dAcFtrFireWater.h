#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x27DD4 in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x27EE8 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x27F00 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x28028 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrFireWater : public ::AcFtr
{
public:
    virtual ~AcFtrFireWater(); // ModuleFtr.cro +0x00A738 slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x4];
    MaterialDayNightList m_MaterialDayNightList838; // 0x838 (constructed by the factory)
    Timer m_Timer8DC; // 0x8DC (constructed by the factory)
    Timer m_Timer8E4; // 0x8E4 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrFireWater, m_MaterialDayNightList838, 0x838);
ASSERT_OFFSET(AcFtrFireWater, m_Timer8DC, 0x8DC);
ASSERT_OFFSET(AcFtrFireWater, m_Timer8E4, 0x8E4);
ASSERT_SIZE(AcFtrFireWater, 0x8F0);
