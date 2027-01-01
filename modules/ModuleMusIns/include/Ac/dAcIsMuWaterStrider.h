#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x221EC in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x222AC in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x222E0 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x22318 in ModuleMusIns.cro, offset_to_top -748, 11 entries
class AcIsMuWaterStrider : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuWaterStrider>
{
public:
    AcIsMuWaterStrider(); // ModuleMusIns.cro +0x0109B8 (import thunk 0x00150B10)
    virtual ~AcIsMuWaterStrider(); // ModuleMusIns.cro +0x010A94 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x0106A8, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011F18 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011EF4 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x010820 slot 0x70
    u8 m_Unknown2E4[0x1C]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuWaterStrider, 0x300);
