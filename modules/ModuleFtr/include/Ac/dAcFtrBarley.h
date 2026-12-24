#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x25158 in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x2526C in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x25284 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x253AC in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrBarley : public ::AcFtr
{
public:
    virtual ~AcFtrBarley(); // ModuleFtr.cro +0x0033F8 slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x4];
    Timer m_Timer838; // 0x838 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrBarley, m_Timer838, 0x838);
ASSERT_SIZE(AcFtrBarley, 0x840);
