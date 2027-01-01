#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldFlyPursue.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVisMat.h"

// vtable +0x93170 in ModuleOutdoor.cro, offset_to_top 0, 57 entries
// vtable +0x93260 in ModuleOutdoor.cro, offset_to_top -484, 9 entries
// vtable +0x9328C in ModuleOutdoor.cro, offset_to_top -588, 2 entries
// vtable +0x932C4 in ModuleOutdoor.cro, offset_to_top -668, 11 entries
class AcIsFdHornet : public ::AcInsectFieldFlyPursue, public ::ResourceGetSklVisMat, public ::ObjectState<AcIsFdHornet>
{
public:
    AcIsFdHornet(); // ModuleOutdoor.cro +0x010428 (import thunk 0x001505A0)
    virtual ~AcIsFdHornet(); // ModuleOutdoor.cro +0x01052C slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x00FC24, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs; in the main program)
    static void PlaceFromNet(ssys::ma::Vec3*, math::Angle16Vec3*, u8) // 0x001EDAD4
    {
        // empty (in the original too)
    }
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07D724 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07D700 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x01017C slot 0x70
    u8 m_Unknown26C[0x44]; // 0x26C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdHornet, 0x2B0);
