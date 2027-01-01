#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2D0C0 in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2D184 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2D1B8 in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2D1F0 in ModuleMusFish.cro, offset_to_top -744, 11 entries
class AcFsMuWander : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuWander>
{
public:
    AcFsMuWander(); // ModuleMusFish.cro +0x004AA0 (import thunk 0x00150578)
    virtual ~AcFsMuWander(); // ModuleMusFish.cro +0x004B90 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x0047B0, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A444 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x004940 slot 0x70
    u8 m_Unknown228[0xD4]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuWander, 0x2FC);
