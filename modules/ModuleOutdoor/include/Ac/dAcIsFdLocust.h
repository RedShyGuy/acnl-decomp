#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldStraight.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// The locust of the field (class name after the RTTI, the rest is ours). The virtual base ObjectResource is at 0x274.
// vtable +0x93348 in ModuleOutdoor.cro, offset_to_top 0, 57 entries
// vtable +0x93438 in ModuleOutdoor.cro, offset_to_top -496, 9 entries
// vtable +0x93464 in ModuleOutdoor.cro, offset_to_top -568, 2 entries
// vtable +0x9349C in ModuleOutdoor.cro, offset_to_top -628, 11 entries
class AcIsFdLocust : public ::AcInsectFieldStraight, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdLocust>
{
public:
    // the parameters of a locust: an entry (24 bytes) of the table at 0x538 of Insect/InsectFieldParameter.bin
    // (BsShowMgr::GetInsectFieldParam), chosen by the word at +4 of the insect's entry in the table 0x869890 (slot 0xD0)
    struct Param
    {
        u8 _unk00[4];
        f32 unk04; // 0x04 copied to m_Acceleration
        f32 unk08; // 0x08
        u8 _unk0C[4];
        f32 unk10; // 0x10
        u8 _unk14[4];
    };

    AcIsFdLocust(); // ModuleOutdoor.cro +0x01150C (import thunk 0x001505A8)
    virtual ~AcIsFdLocust(); // ModuleOutdoor.cro +0x0115E8 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x010AD0, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x011360, the table gets it from the import table of static.crs)

    const Param* m_pParam;  // 0x244 (slot 0xD0)
    // pairs of frames counting up to a limit
    s32 m_Frames248;        // 0x248
    s32 m_FrameLimit24C;    // 0x24C
    s32 m_Frames250;        // 0x250
    s32 m_FrameLimit254;    // 0x254
    s32 m_Frames258;        // 0x258
    s32 m_FrameLimit25C;    // 0x25C
    f32 m_Unknown260;       // 0x260
    f32 m_Unknown264;       // 0x264
    f32 m_Unknown268;       // 0x268
    f32 m_Unknown26C;       // 0x26C (1.0 after the constructor)
    u8 m_Unknown270;        // 0x270 (1 after the constructor)
    u8 m_Unknown271;        // 0x271
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07D780 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07D75C slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x011228 slot 0x70
};
ASSERT_SIZE(AcIsFdLocust::Param, 0x18);
ASSERT_OFFSET(AcIsFdLocust, m_pParam, 0x244);
ASSERT_OFFSET(AcIsFdLocust, m_Unknown271, 0x271);
