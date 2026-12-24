#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"
#include "g3d/dSkeletalModel.h"
#include "ftr/dMannequinResLoader.h"

// vtable +0x24EC4 in ModuleFtr.cro, offset_to_top 0, 67 entries
// vtable +0x24FD8 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x24FF0 in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x25118 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrStand : public ::AcFtr
{
public:
    virtual ~AcFtrStand(); // ModuleFtr.cro +0x0030B8 slot 0x00

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x4];
    ftr::MannequinResLoader m_MannequinResLoader838; // 0x838 (constructed by the factory)
    g3d::SkeletalModel m_SkeletalModel940; // 0x940 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrStand, m_MannequinResLoader838, 0x838);
ASSERT_OFFSET(AcFtrStand, m_SkeletalModel940, 0x940);
ASSERT_SIZE(AcFtrStand, 0x950);
