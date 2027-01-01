#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x91B60 in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x91C4C in ModuleOutdoor.cro, offset_to_top -464, 9 entries
// vtable +0x91C78 in ModuleOutdoor.cro, offset_to_top -536, 2 entries
// vtable +0x91CB0 in ModuleOutdoor.cro, offset_to_top -556, 11 entries
class AcIsFdFlea : public ::AcInsectFieldBase, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdFlea>
{
public:
    AcIsFdFlea(); // ModuleOutdoor.cro +0x003774 (import thunk 0x001504A8)
    virtual ~AcIsFdFlea(); // ModuleOutdoor.cro +0x003800 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x003530, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs; in the main program)
    static void PlaceFromNet(ssys::ma::Vec3*, math::Angle16Vec3*, u8) // 0x0018D164
    {
        // empty (in the original too)
    }
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07D1DC slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07D1B8 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x003620 slot 0x70
    u8 m_Unknown238[0x8]; // 0x238 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdFlea, 0x240);
