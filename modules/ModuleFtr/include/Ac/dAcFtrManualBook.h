#pragma once

#include "decomp.h"
#include "Ac/dAcFtrFlip.h"

// vtable +0x28FF0 in ModuleFtr.cro, offset_to_top 0, 77 entries
// vtable +0x2912C in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x29144 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x2926C in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrManualBook : public ::AcFtrFlip
{
public:
    virtual ~AcFtrManualBook(); // ModuleFtr.cro +0x00EB7C slot 0x00
    virtual void vf_0x12C(); // ModuleFtr.cro +0x00E778 slot 0x12C
    virtual void vf_0x130(); // ModuleFtr.cro +0x00E6AC slot 0x130

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown83C[0x4];
    Timer m_Timer840; // 0x840 (constructed by the factory)
    u8 m_Unknown848[0x8];
};
ASSERT_OFFSET(AcFtrManualBook, m_Timer840, 0x840);
ASSERT_SIZE(AcFtrManualBook, 0x850);
