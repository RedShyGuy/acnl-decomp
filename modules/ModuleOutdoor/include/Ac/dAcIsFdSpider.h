#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x93510 in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x935FC in ModuleOutdoor.cro, offset_to_top -464, 9 entries
// vtable +0x93628 in ModuleOutdoor.cro, offset_to_top -536, 2 entries
// vtable +0x93660 in ModuleOutdoor.cro, offset_to_top -588, 11 entries
class AcIsFdSpider : public ::AcInsectFieldBase, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdSpider>
{
public:
    AcIsFdSpider(); // ModuleOutdoor.cro +0x0123B4 (import thunk 0x001505B0)
    virtual ~AcIsFdSpider(); // ModuleOutdoor.cro +0x012450 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x011950, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs; in the main program)
    static void PlaceFromNet(ssys::ma::Vec3*, math::Angle16Vec3*, u8) // 0x001EDAD8
    {
        // empty (in the original too)
    }
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x0121E4 slot 0x30
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07D7C0 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07D79C slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x011ED4 slot 0x70
    u8 m_Unknown238[0x28]; // 0x238 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdSpider, 0x260);
