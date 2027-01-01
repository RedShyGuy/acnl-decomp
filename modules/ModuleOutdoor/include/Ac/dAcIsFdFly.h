#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldFly.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSkeletal.h"

// vtable +0x9862C in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x98718 in ModuleOutdoor.cro, offset_to_top -468, 9 entries
// vtable +0x98744 in ModuleOutdoor.cro, offset_to_top -516, 2 entries
// vtable +0x9877C in ModuleOutdoor.cro, offset_to_top -600, 11 entries
class AcIsFdFly : public ::AcInsectFieldFly, public ::ResourceGetSkeletal, public ::ObjectState<AcIsFdFly>
{
public:
    AcIsFdFly(); // ModuleOutdoor.cro +0x07AE8C (import thunk 0x00150DF0)
    virtual ~AcIsFdFly(); // ModuleOutdoor.cro +0x07AF78 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x07A39C, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs; in the main program)
    static void PlaceFromNet(ssys::ma::Vec3*, math::Angle16Vec3*, u8) // 0x006CDBA4
    {
        // empty (in the original too)
    }
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07F4B4 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07F490 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x07AC08 slot 0x70
    u8 m_Unknown224[0x48]; // 0x224 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdFly, 0x26C);
