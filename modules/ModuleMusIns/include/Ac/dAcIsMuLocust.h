#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x2032C in ModuleMusIns.cro, offset_to_top 0, 46 entries
// vtable +0x203F0 in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x20424 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x2045C in ModuleMusIns.cro, offset_to_top -764, 11 entries
class AcIsMuLocust : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuLocust>
{
public:
    AcIsMuLocust(); // ModuleMusIns.cro +0x005700 (import thunk 0x001505D8)
    virtual ~AcIsMuLocust(); // ModuleMusIns.cro +0x0057F8 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x0053F4, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011B48 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011B24 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x005518 slot 0x70
    u8 m_Unknown2E4[0x2C]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuLocust, 0x310);
