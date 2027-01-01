#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumSea.h"
#include "Object/dObjectState.h"

// vtable +0x2EE24 in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2EEE8 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2EF1C in ModuleMusFish.cro, offset_to_top -632, 2 entries
// vtable +0x2EF54 in ModuleMusFish.cro, offset_to_top -820, 11 entries
class AcFsMuPufferfish : public ::AcFishMuseumSea, public ::ObjectState<AcFsMuPufferfish>
{
public:
    AcFsMuPufferfish(); // ModuleMusFish.cro +0x013F74 (import thunk 0x00150968)
    virtual ~AcFsMuPufferfish(); // ModuleMusFish.cro +0x00F718 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x013A78, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A9B8 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x013BE0 slot 0x70
    u8 m_Unknown228[0x120]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuPufferfish, 0x348);
