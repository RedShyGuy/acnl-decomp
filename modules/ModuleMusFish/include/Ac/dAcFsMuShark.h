#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2CB94 in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2CC58 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2CC8C in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2CCC4 in ModuleMusFish.cro, offset_to_top -728, 11 entries
class AcFsMuShark : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuShark>
{
public:
    AcFsMuShark(); // ModuleMusFish.cro +0x0037C8 (import thunk 0x00150530)
    virtual ~AcFsMuShark(); // ModuleMusFish.cro +0x0038A8 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x00345C, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A3EC slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x003654 slot 0x70
    u8 m_Unknown228[0xC4]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuShark, 0x2EC);
