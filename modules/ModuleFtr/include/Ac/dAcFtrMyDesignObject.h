#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"
#include "g3d/dSkeletalModel.h"
#include "Item/dResLoader.h"
#include "ftr/dMannequinResLoader.h"

// vtable +0x2AA38 in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x2AB4C in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x2AB64 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x2AC8C in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrMyDesignObject : public ::AcFtr
{
public:
    virtual ~AcFtrMyDesignObject(); // ModuleFtr.cro +0x01A198 slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    ftr::MannequinResLoader m_MannequinResLoader834; // 0x834 (constructed by the factory)
    item::ResLoader m_ResLoader93C; // 0x93C (constructed by the factory)
    item::ResLoader m_ResLoaderA50; // 0xA50 (constructed by the factory)
    g3d::SkeletalModel m_SkeletalModelB64; // 0xB64 (constructed by the factory)
    u8 m_UnknownB70[0x8];
};
ASSERT_OFFSET(AcFtrMyDesignObject, m_MannequinResLoader834, 0x834);
ASSERT_OFFSET(AcFtrMyDesignObject, m_ResLoader93C, 0x93C);
ASSERT_OFFSET(AcFtrMyDesignObject, m_ResLoaderA50, 0xA50);
ASSERT_OFFSET(AcFtrMyDesignObject, m_SkeletalModelB64, 0xB64);
ASSERT_SIZE(AcFtrMyDesignObject, 0xB78);
