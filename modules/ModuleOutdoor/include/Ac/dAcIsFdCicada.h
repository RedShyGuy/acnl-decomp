#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x92DF8 in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x92EE4 in ModuleOutdoor.cro, offset_to_top -464, 9 entries
// vtable +0x92F10 in ModuleOutdoor.cro, offset_to_top -536, 2 entries
// vtable +0x92F48 in ModuleOutdoor.cro, offset_to_top -560, 11 entries
class AcIsFdCicada : public ::AcInsectFieldBase, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdCicada>
{
public:
    AcIsFdCicada(); // ModuleOutdoor.cro +0x00E91C (import thunk 0x00150590)
    virtual ~AcIsFdCicada(); // ModuleOutdoor.cro +0x00E9B8 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x00DEE4, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x00E530, the table gets it from the import table of static.crs)
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x00E698 slot 0x30
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07D658 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07D634 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x00E3C4 slot 0x70
    u8 m_Unknown238[0xC]; // 0x238 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdCicada, 0x244);
