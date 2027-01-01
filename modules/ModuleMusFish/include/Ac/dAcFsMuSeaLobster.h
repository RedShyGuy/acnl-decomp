#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2EFD8 in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2F09C in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2F0D0 in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2F108 in ModuleMusFish.cro, offset_to_top -736, 11 entries
class AcFsMuSeaLobster : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuSeaLobster>
{
public:
    AcFsMuSeaLobster(); // ModuleMusFish.cro +0x0147E4 (import thunk 0x00150970)
    virtual ~AcFsMuSeaLobster(); // ModuleMusFish.cro +0x0148A8 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x014450, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A9E4 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x0145DC slot 0x70
    u8 m_Unknown228[0xCC]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuSeaLobster, 0x2F4);
