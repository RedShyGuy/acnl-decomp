#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"
#include "Item/dResLoader.h"
#include "ftr/dBaseModelResLoader.h"

// vtable +0x29FCC in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x2A0E0 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x2A0F8 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x2A220 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrOnlyCatalog : public ::AcFtr
{
public:
    virtual ~AcFtrOnlyCatalog(); // ModuleFtr.cro +0x0174DC slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    ftr::BaseModelResLoader m_BaseModelResLoader834; // 0x834 (constructed by the factory)
    item::ResLoader m_ResLoader93C; // 0x93C (constructed by the factory)
};
ASSERT_OFFSET(AcFtrOnlyCatalog, m_BaseModelResLoader834, 0x834);
ASSERT_OFFSET(AcFtrOnlyCatalog, m_ResLoader93C, 0x93C);
ASSERT_SIZE(AcFtrOnlyCatalog, 0xA50);
