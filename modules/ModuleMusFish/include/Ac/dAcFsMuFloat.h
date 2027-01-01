#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2C844 in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2C908 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2C93C in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2C974 in ModuleMusFish.cro, offset_to_top -732, 11 entries
class AcFsMuFloat : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuFloat>
{
public:
    AcFsMuFloat(); // ModuleMusFish.cro +0x0028A0 (import thunk 0x00150520)
    virtual ~AcFsMuFloat(); // ModuleMusFish.cro +0x002998 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x0023F8, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A34C slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x002648 slot 0x70
    u8 m_Unknown228[0xC8]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuFloat, 0x2F0);
