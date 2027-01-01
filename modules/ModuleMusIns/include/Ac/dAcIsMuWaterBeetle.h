#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x21ED0 in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x21F90 in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x21FC4 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x21FFC in ModuleMusIns.cro, offset_to_top -756, 11 entries
class AcIsMuWaterBeetle : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuWaterBeetle>
{
public:
    AcIsMuWaterBeetle(); // ModuleMusIns.cro +0x00F968 (import thunk 0x00150A70)
    virtual ~AcIsMuWaterBeetle(); // ModuleMusIns.cro +0x00FA58 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x00F600, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011ED0 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011EAC slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x00F7BC slot 0x70
    u8 m_Unknown2E4[0x24]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuWaterBeetle, 0x308);
