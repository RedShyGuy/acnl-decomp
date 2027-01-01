#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2C9EC in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2CAB0 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2CAE4 in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2CB1C in ModuleMusFish.cro, offset_to_top -696, 11 entries
class AcFsMuMoray : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuMoray>
{
public:
    AcFsMuMoray(); // ModuleMusFish.cro +0x002E10 (import thunk 0x00150528)
    virtual ~AcFsMuMoray(); // ModuleMusFish.cro +0x002EDC slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x002B2C, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A378 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x002CC0 slot 0x70
    u8 m_Unknown228[0xA4]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuMoray, 0x2CC);
