#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2E74C in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2E810 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2E844 in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2E87C in ModuleMusFish.cro, offset_to_top -748, 11 entries
class AcFsMuSeaShrimp : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuSeaShrimp>
{
public:
    AcFsMuSeaShrimp(); // ModuleMusFish.cro +0x00BF94 (import thunk 0x00150848)
    virtual ~AcFsMuSeaShrimp(); // ModuleMusFish.cro +0x00C058 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x00BAD4, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A64C slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x00BC44 slot 0x70
    u8 m_Unknown228[0xD8]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuSeaShrimp, 0x300);
