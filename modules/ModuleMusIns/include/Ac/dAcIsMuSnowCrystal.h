#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x21B8C in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x21C4C in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x21C80 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x21CB8 in ModuleMusIns.cro, offset_to_top -720, 11 entries
class AcIsMuSnowCrystal : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuSnowCrystal>
{
public:
    AcIsMuSnowCrystal(); // ctor address unknown
    virtual ~AcIsMuSnowCrystal(); // ModuleMusIns.cro +0x00ED04 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id); // (in ModuleMusIns +0x00EAF4, the table gets it from the import table of static.crs)
};
