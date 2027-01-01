#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2C69C in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2C760 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2C794 in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2C7CC in ModuleMusFish.cro, offset_to_top -812, 11 entries
class AcFsMuFrog : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuFrog>
{
public:
    AcFsMuFrog(); // ModuleMusFish.cro +0x002074 (import thunk 0x00150498)
    virtual ~AcFsMuFrog(); // ModuleMusFish.cro +0x011F70 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x001E5C, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A2FC slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x001ED8 slot 0x70
    u8 m_Unknown228[0x118]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuFrog, 0x340);
