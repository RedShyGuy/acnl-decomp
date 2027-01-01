#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldFly.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x96600 in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x966EC in ModuleOutdoor.cro, offset_to_top -468, 9 entries
// vtable +0x96718 in ModuleOutdoor.cro, offset_to_top -540, 2 entries
// vtable +0x96750 in ModuleOutdoor.cro, offset_to_top -580, 11 entries
class AcIsFdSnowCrystal : public ::AcInsectFieldFly, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdSnowCrystal>
{
public:
    AcIsFdSnowCrystal(); // ModuleOutdoor.cro +0x050A30 (import thunk 0x00150A38)
    virtual ~AcIsFdSnowCrystal(); // ModuleOutdoor.cro +0x050AE4 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x0501A0, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x0508B0, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07E268 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07E244 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x0507DC slot 0x70
    u8 m_Unknown23C[0x1C]; // 0x23C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdSnowCrystal, 0x258);
