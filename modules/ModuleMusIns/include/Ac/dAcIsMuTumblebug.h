#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x21508 in ModuleMusIns.cro, offset_to_top 0, 46 entries
// vtable +0x215CC in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x21600 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x21638 in ModuleMusIns.cro, offset_to_top -1180, 11 entries
class AcIsMuTumblebug : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuTumblebug>
{
public:
    AcIsMuTumblebug(); // ctor address unknown
    virtual ~AcIsMuTumblebug(); // ModuleMusIns.cro +0x00D600 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id); // (in ModuleMusIns +0x00CF8C, the table gets it from the import table of static.crs)
    virtual oml::framework::Result Draw(); // ModuleMusIns.cro +0x00D178 slot 0x30
};
