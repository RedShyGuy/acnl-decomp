#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x20670 in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x20730 in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x20764 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x2079C in ModuleMusIns.cro, offset_to_top -720, 11 entries
class AcIsMuFeather : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuFeather>
{
public:
    AcIsMuFeather(); // ModuleMusIns.cro +0x005E74 (import thunk 0x001506A0)
    virtual ~AcIsMuFeather(); // ModuleMusIns.cro +0x005F3C slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x005D2C, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011BAC slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011B88 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x005D38 slot 0x70
};
