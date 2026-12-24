#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x268C8 in ModuleFtr.cro, offset_to_top 0, 71 entries
// vtable +0x269EC in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x26A04 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x26B2C in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrMonitor : public ::AcFtr
{
public:
    virtual ~AcFtrMonitor(); // ModuleFtr.cro +0x006540 slot 0x00
    virtual void vf_0x10C(); // ModuleFtr.cro +0x006030 slot 0x10C
    virtual void vf_0x110(); // ModuleFtr.cro +0x006064 slot 0x110
    virtual void vf_0x114(); // ModuleFtr.cro +0x01EA54 slot 0x114
    virtual void vf_0x118(); // ModuleFtr.cro +0x01EA34 slot 0x118

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x4];
    MaterialDayNightList m_MaterialDayNightList838; // 0x838 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrMonitor, m_MaterialDayNightList838, 0x838);
ASSERT_SIZE(AcFtrMonitor, 0x8E0);
