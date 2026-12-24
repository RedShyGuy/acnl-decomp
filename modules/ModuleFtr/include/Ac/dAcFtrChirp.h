#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x24708 in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x2481C in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x24834 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x2495C in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrChirp : public ::AcFtr
{
public:
    virtual ~AcFtrChirp(); // ModuleFtr.cro +0x002254 slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x4];
    Timer m_Timer838; // 0x838 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrChirp, m_Timer838, 0x838);
ASSERT_SIZE(AcFtrChirp, 0x840);
