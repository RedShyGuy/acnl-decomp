#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"
#include "math/dAngle16.h"

// The scorpion of the field (class name after the RTTI, the rest is ours). The virtual base ObjectResource is at
// 0x264.
// vtable +0x9479C in ModuleOutdoor.cro, offset_to_top 0, 57 entries
// vtable +0x9488C in ModuleOutdoor.cro, offset_to_top -476, 9 entries
// vtable +0x948B8 in ModuleOutdoor.cro, offset_to_top -548, 2 entries
// vtable +0x948F0 in ModuleOutdoor.cro, offset_to_top -612, 11 entries
class AcIsFdScorpion : public ::AcInsectFieldRestless, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdScorpion>
{
public:
    // the parameters of a scorpion: an entry (24 bytes) of the table at 0x1CC of Insect/InsectFieldParameter.bin
    // (BsShowMgr::GetInsectFieldParam), chosen by the word at +4 of the insect's entry in the table 0x869890 (slot 0xD0)
    struct Param
    {
        f32 unk00; // 0x00
        f32 unk04; // 0x04 plus m_Unknown254 becomes m_Speed
        f32 unk08; // 0x08 copied to m_Speed
        f32 unk0C; // 0x0C copied to m_FallSpeed
        f32 unk10; // 0x10 an argument of ResourceGetSklVis::SetAnim
        f32 unk14; // 0x14 (slot 0xD0)
    };

    AcIsFdScorpion(); // ModuleOutdoor.cro +0x0220F4 (import thunk 0x00150780)
    virtual ~AcIsFdScorpion(); // ModuleOutdoor.cro +0x0221D8 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x020DB0, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs; in the main program)
    static void PlaceFromNet(ssys::ma::Vec3*, math::Angle16Vec3*, u8) // 0x0024FAA0
    {
        // empty (in the original too)
    }

    const Param* m_pParam;       // 0x230 (slot 0xD0)
    // pairs of frames counting up to a limit
    s32 m_Frames234;             // 0x234
    s32 m_FrameLimit238;         // 0x238
    s32 m_Frames23C;             // 0x23C
    s32 m_FrameLimit240;         // 0x240
    s32 m_Frames244;             // 0x244
    s32 m_FrameLimit248;         // 0x248
    s32 m_Frames24C;             // 0x24C
    s32 m_FrameLimit250;         // 0x250
    f32 m_Unknown254;            // 0x254 added to m_pParam->unk04 (set by the type of the net game)
    s16 m_Unknown258;            // 0x258 (0 or 0x500)
    math::Angle16 m_Unknown25A;  // 0x25A (an argument of ssys::ma::RotateY)
    u8 m_Unknown25C;             // 0x25C
    s16 m_TargetRotationY;       // 0x25E a random angle, m_PrevRotation.y is brought to it (ssys::ma::ChaseAngle)
    u8 m_Unknown260;             // 0x260
    u8 m_Unknown261;             // 0x261
    u8 m_Unknown262;             // 0x262 (0 .. 3)
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07DAA4 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07DA80 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x021910 slot 0x70
};
ASSERT_SIZE(AcIsFdScorpion::Param, 0x18);
ASSERT_OFFSET(AcIsFdScorpion, m_pParam, 0x230);
ASSERT_OFFSET(AcIsFdScorpion, m_TargetRotationY, 0x25E);
ASSERT_OFFSET(AcIsFdScorpion, m_Unknown262, 0x262);
