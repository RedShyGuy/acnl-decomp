#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x278AC in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x279C0 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x279D8 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x27B00 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrTrashBox : public ::AcFtr
{
public:
    virtual ~AcFtrTrashBox(); // ModuleFtr.cro +0x00A2C8 slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x4];
    Timer m_Timer838; // 0x838 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrTrashBox, m_Timer838, 0x838);
ASSERT_SIZE(AcFtrTrashBox, 0x840);
