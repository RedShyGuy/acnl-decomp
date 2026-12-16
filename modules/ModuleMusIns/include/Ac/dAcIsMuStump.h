#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x1F93C in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x1F9FC in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x1FA30 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x1FA68 in ModuleMusIns.cro, offset_to_top -744, 11 entries
class AcIsMuStump : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuStump>
{
public:
    AcIsMuStump(); // ctor address unknown
    virtual ~AcIsMuStump(); // ModuleMusIns.cro +0x001C30 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id); // (in ModuleMusIns +0x001970, the table gets it from the import table of static.crs)
};
