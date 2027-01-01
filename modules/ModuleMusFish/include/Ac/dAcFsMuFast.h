#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumRiver.h"
#include "Object/dObjectState.h"

// vtable +0x2C4E0 in ModuleMusFish.cro, offset_to_top 0, 48 entries
// vtable +0x2C5AC in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2C5E0 in ModuleMusFish.cro, offset_to_top -596, 2 entries
// vtable +0x2C618 in ModuleMusFish.cro, offset_to_top -780, 11 entries
class AcFsMuFast : public ::AcFishMuseumRiver, public ::ObjectState<AcFsMuFast>
{
public:
    AcFsMuFast(); // ModuleMusFish.cro +0x001B44 (import thunk 0x00150490)
    virtual ~AcFsMuFast(); // ModuleMusFish.cro +0x012060 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x00185C, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A2D0 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x0019A0 slot 0x70
    u8 m_Unknown228[0xF8]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuFast, 0x320);
