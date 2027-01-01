#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldFly.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x94FB8 in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x950A4 in ModuleOutdoor.cro, offset_to_top -468, 9 entries
// vtable +0x950D0 in ModuleOutdoor.cro, offset_to_top -540, 2 entries
// vtable +0x95108 in ModuleOutdoor.cro, offset_to_top -632, 11 entries
class AcIsFdButterfly : public ::AcInsectFieldFly, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdButterfly>
{
public:
    AcIsFdButterfly(); // ModuleOutdoor.cro +0x02DB6C (import thunk 0x00150860)
    virtual ~AcIsFdButterfly(); // ModuleOutdoor.cro +0x02DC7C slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x02C7B0, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x02D8D0, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07DF04 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07DEE0 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x02D644 slot 0x70
    u8 m_Unknown23C[0x50]; // 0x23C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdButterfly, 0x28C);
