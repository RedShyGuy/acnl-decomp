#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumRiver.h"
#include "Object/dObjectState.h"

// vtable +0x2D5B4 in ModuleMusFish.cro, offset_to_top 0, 48 entries
// vtable +0x2D680 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2D6B4 in ModuleMusFish.cro, offset_to_top -596, 2 entries
// vtable +0x2D6EC in ModuleMusFish.cro, offset_to_top -896, 11 entries
class AcFsMuPiranha : public ::AcFishMuseumRiver, public ::ObjectState<AcFsMuPiranha>
{
public:
    AcFsMuPiranha(); // ModuleMusFish.cro +0x006824 (import thunk 0x00150670)
    virtual ~AcFsMuPiranha(); // ModuleMusFish.cro +0x010CA8 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x006104, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A4BC slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x0064E4 slot 0x70
    u8 m_Unknown228[0x16C]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuPiranha, 0x394);
