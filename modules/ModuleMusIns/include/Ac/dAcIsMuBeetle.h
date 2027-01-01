#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x1FCAC in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x1FD6C in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x1FDA0 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x1FDD8 in ModuleMusIns.cro, offset_to_top -796, 11 entries
class AcIsMuBeetle : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuBeetle>
{
public:
    AcIsMuBeetle(); // ModuleMusIns.cro +0x003650 (import thunk 0x001505B8)
    virtual ~AcIsMuBeetle(); // ModuleMusIns.cro +0x003778 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x002590, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011A90 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011A6C slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x002E90 slot 0x70
    u8 m_Unknown2E4[0x4C]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuBeetle, 0x330);
