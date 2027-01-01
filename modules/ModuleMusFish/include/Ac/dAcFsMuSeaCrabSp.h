#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2E5A4 in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2E668 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2E69C in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2E6D4 in ModuleMusFish.cro, offset_to_top -576, 11 entries
class AcFsMuSeaCrabSp : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuSeaCrabSp>
{
public:
    AcFsMuSeaCrabSp(); // ModuleMusFish.cro +0x00B73C (import thunk 0x00150840)
    virtual ~AcFsMuSeaCrabSp(); // ModuleMusFish.cro +0x00B7E4 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x00B420, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A620 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x00B560 slot 0x70
    u8 m_Unknown228[0x2C]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuSeaCrabSp, 0x254);
