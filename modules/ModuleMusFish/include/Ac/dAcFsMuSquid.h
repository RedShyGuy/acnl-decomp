#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumSea.h"
#include "Object/dObjectState.h"

// vtable +0x2CD3C in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2CE00 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2CE34 in ModuleMusFish.cro, offset_to_top -632, 2 entries
// vtable +0x2CE6C in ModuleMusFish.cro, offset_to_top -808, 11 entries
class AcFsMuSquid : public ::AcFishMuseumSea, public ::ObjectState<AcFsMuSquid>
{
public:
    AcFsMuSquid(); // ModuleMusFish.cro +0x00411C (import thunk 0x00150538)
    virtual ~AcFsMuSquid(); // ModuleMusFish.cro +0x011150 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x003E70, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A418 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x003EC4 slot 0x70
    u8 m_Unknown228[0x114]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuSquid, 0x33C);
