#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x204D0 in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x20590 in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x205C4 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x205FC in ModuleMusIns.cro, offset_to_top -732, 11 entries
class AcIsMuSpider : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuSpider>
{
public:
    AcIsMuSpider(); // ModuleMusIns.cro +0x005BCC (import thunk 0x001505E0)
    virtual ~AcIsMuSpider(); // ModuleMusIns.cro +0x005CA0 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x005A00, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011B74 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011B50 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x005AE0 slot 0x70
    u8 m_Unknown2E4[0xC]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuSpider, 0x2F0);
