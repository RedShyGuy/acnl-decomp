#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldFlyPursue.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSkeletal.h"

// vtable +0x945D8 in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x946C4 in ModuleOutdoor.cro, offset_to_top -484, 9 entries
// vtable +0x946F0 in ModuleOutdoor.cro, offset_to_top -532, 2 entries
// vtable +0x94728 in ModuleOutdoor.cro, offset_to_top -592, 11 entries
class AcIsFdMosquito : public ::AcInsectFieldFlyPursue, public ::ResourceGetSkeletal, public ::ObjectState<AcIsFdMosquito>
{
public:
    AcIsFdMosquito(); // ModuleOutdoor.cro +0x020680 (import thunk 0x00150778)
    virtual ~AcIsFdMosquito(); // ModuleOutdoor.cro +0x02077C slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x020020, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs; in the main program)
    static void PlaceFromNet(ssys::ma::Vec3*, math::Angle16Vec3*, u8) // 0x0024FA9C
    {
        // empty (in the original too)
    }
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07DA64 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07DA40 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x0203FC slot 0x70
    u8 m_Unknown234[0x30]; // 0x234 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdMosquito, 0x264);
