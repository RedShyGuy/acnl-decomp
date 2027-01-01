#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2D918 in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2D9DC in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2DA10 in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2DA48 in ModuleMusFish.cro, offset_to_top -760, 11 entries
class AcFsMuSunfish : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuSunfish>
{
public:
    AcFsMuSunfish(); // ModuleMusFish.cro +0x0076C4 (import thunk 0x00150680)
    virtual ~AcFsMuSunfish(); // ModuleMusFish.cro +0x007798 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x0074C4, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A514 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x0075A8 slot 0x70
    u8 m_Unknown228[0xE4]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuSunfish, 0x30C);
