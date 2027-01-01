#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldFly.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVisMat.h"

// vtable +0x93CE4 in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x93DD0 in ModuleOutdoor.cro, offset_to_top -468, 9 entries
// vtable +0x93DFC in ModuleOutdoor.cro, offset_to_top -572, 2 entries
// vtable +0x93E34 in ModuleOutdoor.cro, offset_to_top -616, 11 entries
class AcIsFdFeather : public ::AcInsectFieldFly, public ::ResourceGetSklVisMat, public ::ObjectState<AcIsFdFeather>
{
public:
    AcIsFdFeather(); // ModuleOutdoor.cro +0x019344 (import thunk 0x00150688)
    virtual ~AcIsFdFeather(); // ModuleOutdoor.cro +0x0193FC slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x0189EC, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x019170, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07D938 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07D914 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x019044 slot 0x70
    u8 m_Unknown25C[0x20]; // 0x25C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdFeather, 0x27C);
