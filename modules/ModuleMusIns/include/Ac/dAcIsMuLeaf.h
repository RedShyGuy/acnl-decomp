#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x1F5FC in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x1F6BC in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x1F6F0 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x1F728 in ModuleMusIns.cro, offset_to_top -744, 11 entries
class AcIsMuLeaf : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuLeaf>
{
public:
    AcIsMuLeaf(); // ModuleMusIns.cro +0x000F14 (import thunk 0x001504C8)
    virtual ~AcIsMuLeaf(); // ModuleMusIns.cro +0x000FE8 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x000C98, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x0119FC slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x0119D8 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x000E90 slot 0x70
    u8 m_Unknown2E4[0x18]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuLeaf, 0x2FC);
