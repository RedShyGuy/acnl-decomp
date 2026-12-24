#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"
#include "ftr/dBaseModelResLoader.h"

// vtable +0x29D38 in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x29E4C in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x29E64 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x29F8C in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrMusicJacket : public ::AcFtr
{
public:
    virtual ~AcFtrMusicJacket(); // ModuleFtr.cro +0x017158 slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    ftr::BaseModelResLoader m_BaseModelResLoader834; // 0x834 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrMusicJacket, m_BaseModelResLoader834, 0x834);
ASSERT_SIZE(AcFtrMusicJacket, 0x940);
