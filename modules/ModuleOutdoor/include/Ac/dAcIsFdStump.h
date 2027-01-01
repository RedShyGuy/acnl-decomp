#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x92558 in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x92644 in ModuleOutdoor.cro, offset_to_top -464, 9 entries
// vtable +0x92670 in ModuleOutdoor.cro, offset_to_top -536, 2 entries
// vtable +0x926A8 in ModuleOutdoor.cro, offset_to_top -576, 11 entries
class AcIsFdStump : public ::AcInsectFieldBase, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdStump>
{
public:
    AcIsFdStump(); // ModuleOutdoor.cro +0x00A9DC (import thunk 0x00150540)
    virtual ~AcIsFdStump(); // ModuleOutdoor.cro +0x00AA74 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x00A43C, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x00A7A4, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07D51C slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07D4F8 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x00A730 slot 0x70
    u8 m_Unknown238[0x1C]; // 0x238 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdStump, 0x254);
