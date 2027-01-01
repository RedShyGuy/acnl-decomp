#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x20E84 in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x20F44 in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x20F78 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x20FB0 in ModuleMusIns.cro, offset_to_top -772, 11 entries
class AcIsMuScorpion : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuScorpion>
{
public:
    AcIsMuScorpion(); // ModuleMusIns.cro +0x008CAC (import thunk 0x00150798)
    virtual ~AcIsMuScorpion(); // ModuleMusIns.cro +0x008DA4 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x008328, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011CA4 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011C80 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x008584 slot 0x70
    u8 m_Unknown2E4[0x34]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuScorpion, 0x318);
