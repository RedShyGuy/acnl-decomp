#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldFly.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceNone.h"

// vtable +0x93EB0 in ModuleOutdoor.cro, offset_to_top 0, 58 entries
// vtable +0x93FA4 in ModuleOutdoor.cro, offset_to_top -468, 7 entries
// vtable +0x93FC8 in ModuleOutdoor.cro, offset_to_top -516, 2 entries
// vtable +0x94000 in ModuleOutdoor.cro, offset_to_top -580, 11 entries
class AcIsFdFirefly : public ::AcInsectFieldFly, public ::ResourceNone, public ::ObjectState<AcIsFdFirefly>
{
public:
    AcIsFdFirefly(); // ModuleOutdoor.cro +0x01A044 (import thunk 0x00150690)
    virtual ~AcIsFdFirefly(); // ModuleOutdoor.cro +0x01A100 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x0197AC, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x019ED0, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07D964 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07D940 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x019D8C slot 0x70
    u8 m_Unknown224[0x34]; // 0x224 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdFirefly, 0x258);
