#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x21D2C in ModuleMusIns.cro, offset_to_top 0, 46 entries
// vtable +0x21DF0 in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x21E24 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x21E5C in ModuleMusIns.cro, offset_to_top -768, 11 entries
class AcIsMuTigerBeetle : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuTigerBeetle>
{
public:
    AcIsMuTigerBeetle(); // ModuleMusIns.cro +0x00F304 (import thunk 0x00150A68)
    virtual ~AcIsMuTigerBeetle(); // ModuleMusIns.cro +0x00F3E0 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x00EF38, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011EA4 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011E80 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x00F138 slot 0x70
    u8 m_Unknown2E4[0x30]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuTigerBeetle, 0x314);
