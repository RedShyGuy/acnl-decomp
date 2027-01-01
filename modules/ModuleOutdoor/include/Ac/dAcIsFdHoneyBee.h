#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldFly.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x94414 in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x94500 in ModuleOutdoor.cro, offset_to_top -468, 9 entries
// vtable +0x9452C in ModuleOutdoor.cro, offset_to_top -540, 2 entries
// vtable +0x94564 in ModuleOutdoor.cro, offset_to_top -624, 11 entries
class AcIsFdHoneyBee : public ::AcInsectFieldFly, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdHoneyBee>
{
public:
    AcIsFdHoneyBee(); // ModuleOutdoor.cro +0x01FC84 (import thunk 0x00150770)
    virtual ~AcIsFdHoneyBee(); // ModuleOutdoor.cro +0x01FD64 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x01EAE8, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x01FADC, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07DA38 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07DA14 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x01F8A0 slot 0x70
    u8 m_Unknown23C[0x48]; // 0x23C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsFdHoneyBee, 0x284);
