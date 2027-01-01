#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x1FE4C in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x1FF0C in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x1FF40 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x1FF78 in ModuleMusIns.cro, offset_to_top -732, 11 entries
class AcIsMuCicada : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuCicada>
{
public:
    AcIsMuCicada(); // ModuleMusIns.cro +0x003C70 (import thunk 0x001505C0)
    virtual ~AcIsMuCicada(); // ModuleMusIns.cro +0x003D44 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x00398C, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011ABC slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011A98 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x003AC4 slot 0x70
    u8 m_Unknown2E4[0xC]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuCicada, 0x2F0);
