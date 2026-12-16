#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x22528 in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x225E8 in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x2261C in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x22654 in ModuleMusIns.cro, offset_to_top -784, 11 entries
class AcIsMuFly : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuFly>
{
public:
    AcIsMuFly(); // ctor address unknown
    virtual ~AcIsMuFly(); // ModuleMusIns.cro +0x011978 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id); // (in ModuleMusIns +0x011530, the table gets it from the import table of static.crs)
};
