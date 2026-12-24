#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x25BAC in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x25CC0 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x25CD8 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x25E00 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrSwitch : public ::AcFtr
{
public:
    virtual ~AcFtrSwitch(); // ModuleFtr.cro +0x0048B8 slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x4];
    MaterialDayNightList m_MaterialDayNightList838; // 0x838 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrSwitch, m_MaterialDayNightList838, 0x838);
ASSERT_SIZE(AcFtrSwitch, 0x8E0);
