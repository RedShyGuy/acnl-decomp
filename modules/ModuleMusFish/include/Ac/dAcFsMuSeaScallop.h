#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2F328 in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2F3EC in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2F420 in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2F458 in ModuleMusFish.cro, offset_to_top -836, 11 entries
class AcFsMuSeaScallop : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuSeaScallop>
{
public:
    AcFsMuSeaScallop(); // ModuleMusFish.cro +0x0153FC (import thunk 0x00150980)
    virtual ~AcFsMuSeaScallop(); // ModuleMusFish.cro +0x00F4FC slot 0x00
    // the place of the fish in the museum (g_FishMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusFish +0x0151A4, the table gets it from the import table of static.crs)
    virtual bool CanCalc() const; // ModuleMusFish.cro +0x014F98 slot 0x20
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01AA3C slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x0152E8 slot 0x70
    u8 m_Unknown228[0x130]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuSeaScallop, 0x358);
