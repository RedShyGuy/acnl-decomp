#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x9550C in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x955F8 in ModuleOutdoor.cro, offset_to_top -464, 9 entries
// vtable +0x95624 in ModuleOutdoor.cro, offset_to_top -536, 2 entries
// vtable +0x9565C in ModuleOutdoor.cro, offset_to_top -636, 11 entries
class AcIsFdTumblebug : public ::AcInsectFieldBase, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdTumblebug>
{
public:
    AcIsFdTumblebug(); // ModuleOutdoor.cro +0x030BF8 (import thunk 0x00150878)
    virtual ~AcIsFdTumblebug(); // ModuleOutdoor.cro +0x030CA8 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x030228, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs; in the main program)
    static void PlaceFromNet(ssys::ma::Vec3*, math::Angle16Vec3*, u8) // 0x0027E330
    {
        // empty (in the original too)
    }
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07DFF4 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07DFD0 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x0304DC slot 0x70
    u8 m_Unknown238[0x58]; // 0x238 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdTumblebug, 0x290);
