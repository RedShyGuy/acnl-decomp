#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2D770 in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2D834 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2D868 in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2D8A0 in ModuleMusFish.cro, offset_to_top -724, 11 entries
class AcFsMuSeaCrab : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuSeaCrab>
{
public:
    AcFsMuSeaCrab(); // ModuleMusFish.cro +0x007030 (import thunk 0x00150678)
    virtual ~AcFsMuSeaCrab(); // ModuleMusFish.cro +0x00712C slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x006CD0, the table gets it from the import table of static.crs)
    virtual bool CanCalc() const; // ModuleMusFish.cro +0x0068DC slot 0x20
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A4E8 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x006E9C slot 0x70
    u8 m_Unknown228[0xC0]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuSeaCrab, 0x2E8);
