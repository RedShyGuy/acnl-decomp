#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x219EC in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x21AAC in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x21AE0 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x21B18 in ModuleMusIns.cro, offset_to_top -764, 11 entries
class AcIsMuMoleCricket : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuMoleCricket>
{
public:
    AcIsMuMoleCricket(); // ctor address unknown
    virtual ~AcIsMuMoleCricket(); // ModuleMusIns.cro +0x00EAB4 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id); // (in ModuleMusIns +0x00E4FC, the table gets it from the import table of static.crs)
};
