#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumRiver.h"
#include "Object/dObjectState.h"

// vtable +0x2FA74 in ModuleMusFish.cro, offset_to_top 0, 48 entries
// vtable +0x2FB40 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2FB74 in ModuleMusFish.cro, offset_to_top -596, 2 entries
// vtable +0x2FBAC in ModuleMusFish.cro, offset_to_top -768, 11 entries
class AcFsMuSoftShelledTurtle : public ::AcFishMuseumRiver, public ::ObjectState<AcFsMuSoftShelledTurtle>
{
public:
    AcFsMuSoftShelledTurtle(); // ModuleMusFish.cro +0x017630 (import thunk 0x00150D08)
    virtual ~AcFsMuSoftShelledTurtle(); // ModuleMusFish.cro +0x00EA30 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x01738C, the table gets it from the import table of static.crs)
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01AAC0 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x0174E0 slot 0x70
    u8 m_Unknown228[0xEC]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuSoftShelledTurtle, 0x314);
