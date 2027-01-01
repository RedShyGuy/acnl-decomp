#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumRiver.h"
#include "Object/dObjectState.h"

// vtable +0x2DB20 in ModuleMusFish.cro, offset_to_top 0, 48 entries
// vtable +0x2DBEC in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2DC20 in ModuleMusFish.cro, offset_to_top -596, 2 entries
// vtable +0x2DC58 in ModuleMusFish.cro, offset_to_top -788, 11 entries
class AcFsMuBaseMove : public ::AcFishMuseumRiver, public ::ObjectState<AcFsMuBaseMove>
{
public:
    AcFsMuBaseMove(); // ModuleMusFish.cro +0x008E2C (import thunk 0x00150748)
    virtual ~AcFsMuBaseMove(); // ModuleMusFish.cro +0x01071C slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x0089C8, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A540 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x008C30 slot 0x70
    u8 m_Unknown228[0x100]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuBaseMove, 0x328);
