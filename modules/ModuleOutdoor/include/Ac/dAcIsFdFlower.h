#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x92FB4 in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x930A0 in ModuleOutdoor.cro, offset_to_top -464, 9 entries
// vtable +0x930CC in ModuleOutdoor.cro, offset_to_top -536, 2 entries
// vtable +0x93104 in ModuleOutdoor.cro, offset_to_top -592, 11 entries
class AcIsFdFlower : public ::AcInsectFieldBase, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdFlower>
{
public:
    AcIsFdFlower(); // ModuleOutdoor.cro +0x00F930 (import thunk 0x00150598)
    virtual ~AcIsFdFlower(); // ModuleOutdoor.cro +0x00F9E4 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x00EF00, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x00F684, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07D6F8 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07D6D4 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x00F54C slot 0x70
    u8 m_Unknown238[0x2C]; // 0x238 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdFlower, 0x264);
