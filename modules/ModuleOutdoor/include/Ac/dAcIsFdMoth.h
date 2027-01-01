#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldFly.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x91EE4 in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x91FD0 in ModuleOutdoor.cro, offset_to_top -468, 9 entries
// vtable +0x91FFC in ModuleOutdoor.cro, offset_to_top -540, 2 entries
// vtable +0x92034 in ModuleOutdoor.cro, offset_to_top -616, 11 entries
class AcIsFdMoth : public ::AcInsectFieldFly, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdMoth>
{
public:
    AcIsFdMoth(); // ModuleOutdoor.cro +0x005528 (import thunk 0x001504B8)
    virtual ~AcIsFdMoth(); // ModuleOutdoor.cro +0x0055E8 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x004A50, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x005380, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07D248 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07D224 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x00528C slot 0x70
    u8 m_Unknown23C[0x40]; // 0x23C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdMoth, 0x27C);
