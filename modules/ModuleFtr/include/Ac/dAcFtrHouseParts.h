#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"
#include "ftr/dBaseModelResLoader.h"
#include "ftr/dHousePartsTexLoader.h"

// vtable +0x28AC8 in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x28BDC in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x28BF4 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x28D1C in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrHouseParts : public ::AcFtr
{
public:
    virtual ~AcFtrHouseParts(); // ModuleFtr.cro +0x00E40C slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    ftr::HousePartsTexLoader m_HousePartsTexLoader834; // 0x834 (constructed by the factory)
    ftr::HousePartsTexLoader m_HousePartsTexLoader93C; // 0x93C (constructed by the factory)
    ftr::BaseModelResLoader m_BaseModelResLoaderA44; // 0xA44 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrHouseParts, m_HousePartsTexLoader834, 0x834);
ASSERT_OFFSET(AcFtrHouseParts, m_HousePartsTexLoader93C, 0x93C);
ASSERT_OFFSET(AcFtrHouseParts, m_BaseModelResLoaderA44, 0xA44);
ASSERT_SIZE(AcFtrHouseParts, 0xB50);
