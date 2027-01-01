#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVisMat.h"

// vtable +0x98464 in ModuleOutdoor.cro, offset_to_top 0, 57 entries
// vtable +0x98554 in ModuleOutdoor.cro, offset_to_top -464, 9 entries
// vtable +0x98580 in ModuleOutdoor.cro, offset_to_top -568, 2 entries
// vtable +0x985B8 in ModuleOutdoor.cro, offset_to_top -592, 11 entries
class AcIsFdAnt : public ::AcInsectFieldBase, public ::ResourceGetSklVisMat, public ::ObjectState<AcIsFdAnt>
{
public:
    AcIsFdAnt(); // ModuleOutdoor.cro +0x079EC4 (import thunk 0x00150DE8)
    virtual ~AcIsFdAnt(); // ModuleOutdoor.cro +0x079F50 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x079CAC, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs; in the main program)
    static void PlaceFromNet(ssys::ma::Vec3*, math::Angle16Vec3*, u8) // 0x006CDBA0
    {
        // empty (in the original too)
    }
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07F444 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07F420 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x079D60 slot 0x70
    u8 m_Unknown258[0xC]; // 0x258 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdAnt, 0x264);
