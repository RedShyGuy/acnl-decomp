#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2FC30 in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2FCF4 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2FD28 in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2FD60 in ModuleMusFish.cro, offset_to_top -768, 11 entries
class AcFsMuEel : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuEel>
{
public:
    AcFsMuEel(); // ModuleMusFish.cro +0x019880 (import thunk 0x00150DD8)
    virtual ~AcFsMuEel(); // ModuleMusFish.cro +0x019998 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x0192E0, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01AB98 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x019708 slot 0x70
    u8 m_Unknown228[0xEC]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuEel, 0x314);
