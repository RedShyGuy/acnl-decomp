#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x9627C in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x96368 in ModuleOutdoor.cro, offset_to_top -464, 9 entries
// vtable +0x96394 in ModuleOutdoor.cro, offset_to_top -536, 2 entries
// vtable +0x963CC in ModuleOutdoor.cro, offset_to_top -552, 11 entries
class AcIsFdCastOffSkin : public ::AcInsectFieldBase, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdCastOffSkin>
{
public:
    AcIsFdCastOffSkin(); // ModuleOutdoor.cro +0x04EA90 (import thunk 0x00150A28)
    virtual ~AcIsFdCastOffSkin(); // ModuleOutdoor.cro +0x04EB1C slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x04E3E0, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x04E6B4, the table gets it from the import table of static.crs)
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x04E7A0 slot 0x30
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07E1FC slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07E1D8 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x04E5FC slot 0x70
    u8 m_Unknown238[0x4]; // 0x238 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdCastOffSkin, 0x23C);
