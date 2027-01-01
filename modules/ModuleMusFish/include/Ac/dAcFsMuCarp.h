#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumRiver.h"
#include "Object/dObjectState.h"

// vtable +0x2C324 in ModuleMusFish.cro, offset_to_top 0, 48 entries
// vtable +0x2C3F0 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2C424 in ModuleMusFish.cro, offset_to_top -596, 2 entries
// vtable +0x2C45C in ModuleMusFish.cro, offset_to_top -780, 11 entries
class AcFsMuCarp : public ::AcFishMuseumRiver, public ::ObjectState<AcFsMuCarp>
{
public:
    AcFsMuCarp(); // ModuleMusFish.cro +0x001314 (import thunk 0x00150488)
    virtual ~AcFsMuCarp(); // ModuleMusFish.cro +0x012364 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x000CC0, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A2A4 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x0010C8 slot 0x70
    u8 m_Unknown228[0xF8]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuCarp, 0x320);
