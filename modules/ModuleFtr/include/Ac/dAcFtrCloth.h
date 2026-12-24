#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"
#include "ftr/dMannequinResLoader.h"

// vtable +0x24C30 in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x24D44 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x24D5C in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x24E84 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrCloth : public ::AcFtr
{
public:
    virtual ~AcFtrCloth(); // ModuleFtr.cro +0x002BBC slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x4];
    ftr::MannequinResLoader m_MannequinResLoader838; // 0x838 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrCloth, m_MannequinResLoader838, 0x838);
ASSERT_SIZE(AcFtrCloth, 0x940);
