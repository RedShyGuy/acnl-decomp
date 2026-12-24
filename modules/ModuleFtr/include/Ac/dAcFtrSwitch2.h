#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x26E00 in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x26F14 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x26F2C in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x27054 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrSwitch2 : public ::AcFtr
{
public:
    virtual ~AcFtrSwitch2(); // ModuleFtr.cro +0x006BCC slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x8];
    MaterialDayNightList m_MaterialDayNightList83C; // 0x83C (constructed by the factory)
};
ASSERT_OFFSET(AcFtrSwitch2, m_MaterialDayNightList83C, 0x83C);
ASSERT_SIZE(AcFtrSwitch2, 0x8E0);
