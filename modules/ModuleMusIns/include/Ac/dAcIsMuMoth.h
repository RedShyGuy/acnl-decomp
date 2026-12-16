#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x1F79C in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x1F85C in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x1F890 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x1F8C8 in ModuleMusIns.cro, offset_to_top -760, 11 entries
class AcIsMuMoth : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuMoth>
{
public:
    AcIsMuMoth(); // ctor address unknown
    virtual ~AcIsMuMoth(); // ModuleMusIns.cro +0x00178C slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id); // (in ModuleMusIns +0x0012DC, the table gets it from the import table of static.crs)
};
