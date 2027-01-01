#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x20B44 in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x20C04 in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x20C38 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x20C70 in ModuleMusIns.cro, offset_to_top -796, 11 entries
class AcIsMuHoneyBee : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuHoneyBee>
{
public:
    AcIsMuHoneyBee(); // ModuleMusIns.cro +0x00781C (import thunk 0x00150788)
    virtual ~AcIsMuHoneyBee(); // ModuleMusIns.cro +0x007934 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x007388, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011C4C slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011C28 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x0076D4 slot 0x70
    u8 m_Unknown2E4[0x4C]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuHoneyBee, 0x330);
