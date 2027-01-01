#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2E8F4 in ModuleMusFish.cro, offset_to_top 0, 47 entries
// vtable +0x2E9BC in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2E9F0 in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2EA28 in ModuleMusFish.cro, offset_to_top -572, 11 entries
class AcFsMuSeaSimple : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuSeaSimple>
{
public:
    AcFsMuSeaSimple(); // ModuleMusFish.cro +0x00C4A4 (import thunk 0x00150850)
    virtual ~AcFsMuSeaSimple(); // ModuleMusFish.cro +0x00C540 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x00C188, the table gets it from the import table of static.crs)
    virtual bool CanCalc() const; // ModuleMusFish.cro +0x00C0A4 slot 0x20
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A678 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x00C324 slot 0x70
    u8 m_Unknown228[0x28]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuSeaSimple, 0x250);
