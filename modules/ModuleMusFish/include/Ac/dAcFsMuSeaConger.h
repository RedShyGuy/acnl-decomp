#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2E3F8 in ModuleMusFish.cro, offset_to_top 0, 47 entries
// vtable +0x2E4C0 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2E4F4 in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2E52C in ModuleMusFish.cro, offset_to_top -580, 11 entries
class AcFsMuSeaConger : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuSeaConger>
{
public:
    AcFsMuSeaConger(); // ModuleMusFish.cro +0x00B1C4 (import thunk 0x00150838)
    virtual ~AcFsMuSeaConger(); // ModuleMusFish.cro +0x00B280 slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x00AD10, the table gets it from the import table of static.crs)
    virtual oml::framework::Result Finalize(); // ModuleMusFish.cro +0x00B178 slot 0x18
    virtual bool CanCalc() const; // ModuleMusFish.cro +0x00A984 slot 0x20
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A5D8 slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x00AF9C slot 0x70
    u8 m_Unknown228[0x30]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuSeaConger, 0x258);
