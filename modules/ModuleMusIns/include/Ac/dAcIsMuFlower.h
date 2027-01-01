#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x1FFEC in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x200AC in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x200E0 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x20118 in ModuleMusIns.cro, offset_to_top -748, 11 entries
class AcIsMuFlower : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuFlower>
{
public:
    AcIsMuFlower(); // ModuleMusIns.cro +0x004620 (import thunk 0x001505C8)
    virtual ~AcIsMuFlower(); // ModuleMusIns.cro +0x0046F4 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x004130, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011AF0 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011ACC slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x00447C slot 0x70
    u8 m_Unknown2E4[0x1C]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuFlower, 0x300);
