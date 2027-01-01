#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x21364 in ModuleMusIns.cro, offset_to_top 0, 46 entries
// vtable +0x21428 in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x2145C in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x21494 in ModuleMusIns.cro, offset_to_top -748, 11 entries
class AcIsMuSeaSlater : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuSeaSlater>
{
public:
    AcIsMuSeaSlater(); // ModuleMusIns.cro +0x00C968 (import thunk 0x00150890)
    virtual ~AcIsMuSeaSlater(); // ModuleMusIns.cro +0x00CA48 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x00C71C, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011D9C slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011D78 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x00C83C slot 0x70
    u8 m_Unknown2E4[0x1C]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuSeaSlater, 0x300);
