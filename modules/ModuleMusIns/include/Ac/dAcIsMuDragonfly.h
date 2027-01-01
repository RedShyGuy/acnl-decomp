#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x211C4 in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x21284 in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x212B8 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x212F0 in ModuleMusIns.cro, offset_to_top -824, 11 entries
class AcIsMuDragonfly : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuDragonfly>
{
public:
    AcIsMuDragonfly(); // ModuleMusIns.cro +0x00C44C (import thunk 0x00150888)
    virtual ~AcIsMuDragonfly(); // ModuleMusIns.cro +0x00C584 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x009A20, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011D70 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011D4C slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x009DA8 slot 0x70
    u8 m_Unknown2E4[0x68]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuDragonfly, 0x34C);
