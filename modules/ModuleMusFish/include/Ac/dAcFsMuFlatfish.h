#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumSea.h"
#include "Object/dObjectState.h"

// vtable +0x2DE84 in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2DF48 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2DF7C in ModuleMusFish.cro, offset_to_top -632, 2 entries
// vtable +0x2DFB4 in ModuleMusFish.cro, offset_to_top -892, 11 entries
class AcFsMuFlatfish : public ::AcFishMuseumSea, public ::ObjectState<AcFsMuFlatfish>
{
public:
    AcFsMuFlatfish(); // ModuleMusFish.cro +0x00A010 (import thunk 0x00150758)
    virtual ~AcFsMuFlatfish(); // ModuleMusFish.cro +0x0103B4 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x009D48, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A598 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x009EA8 slot 0x70
    u8 m_Unknown228[0x168]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuFlatfish, 0x390);
