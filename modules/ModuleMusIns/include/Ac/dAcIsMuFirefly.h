#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklMat.h"

// vtable +0x20810 in ModuleMusIns.cro, offset_to_top 0, 47 entries
// vtable +0x208D8 in ModuleMusIns.cro, offset_to_top -396, 9 entries
// vtable +0x20904 in ModuleMusIns.cro, offset_to_top -476, 2 entries
// vtable +0x2093C in ModuleMusIns.cro, offset_to_top -804, 11 entries
class AcIsMuFirefly : public ::AcInsectMuseumBase, public ::ResourceGetSklMat, public ::ObjectState<AcIsMuFirefly>
{
public:
    AcIsMuFirefly(); // ModuleMusIns.cro +0x006674 (import thunk 0x001506A8)
    virtual ~AcIsMuFirefly(); // ModuleMusIns.cro +0x006768 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x006240, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011BD8 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011BB4 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x006490 slot 0x70
};
