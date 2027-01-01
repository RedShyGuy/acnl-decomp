#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumSea.h"
#include "Object/dObjectState.h"

// vtable +0x2F670 in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2F734 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2F768 in ModuleMusFish.cro, offset_to_top -632, 2 entries
// vtable +0x2F7A0 in ModuleMusFish.cro, offset_to_top -824, 11 entries
class AcFsMuBaseMoveSea : public ::AcFishMuseumSea, public ::ObjectState<AcFsMuBaseMoveSea>
{
public:
    AcFsMuBaseMoveSea(); // ModuleMusFish.cro +0x016010 (import thunk 0x00150A20)
    virtual ~AcFsMuBaseMoveSea(); // ModuleMusFish.cro +0x00F220 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x015B10, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01AA68 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x015CD8 slot 0x70
    u8 m_Unknown228[0x124]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuBaseMoveSea, 0x34C);
