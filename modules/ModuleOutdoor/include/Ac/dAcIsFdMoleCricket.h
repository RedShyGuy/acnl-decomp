#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x96438 in ModuleOutdoor.cro, offset_to_top 0, 57 entries
// vtable +0x96528 in ModuleOutdoor.cro, offset_to_top -476, 9 entries
// vtable +0x96554 in ModuleOutdoor.cro, offset_to_top -548, 2 entries
// vtable +0x9658C in ModuleOutdoor.cro, offset_to_top -608, 11 entries
class AcIsFdMoleCricket : public ::AcInsectFieldRestless, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdMoleCricket>
{
public:
    // a frame counter that counts up to its limit (the update compares limit > frames and adds one)
    struct FrameCounter
    {
        s32 frames;
        s32 limit;
    };
    // an entry (24 bytes) of the table at 0x6CC of Insect/InsectFieldParameter.bin (BsShowMgr::GetInsectFieldParam),
    // chosen by the word at +4 of the insect's entry in the table 0x869890 (slot 0xD0); fields not typed yet
    struct Param;

    AcIsFdMoleCricket(); // ModuleOutdoor.cro +0x04FD08 (import thunk 0x00150A30)
    virtual ~AcIsFdMoleCricket(); // ModuleOutdoor.cro +0x04FDF0 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x04EF24, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x04F998, the table gets it from the import table of static.crs)
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x04FB80 slot 0x30

    // the unit test of the walk (m_UnitTest): the main-program test 0x00702088 passes and no snowball
    // (g_SnowBalls, while BsSnowBallMgr exists) is on the unit (the same code as AcIsFdPillBug::TestUnit)
    static bool TestUnit(s32 x, s32 z, f32 height); // ModuleOutdoor.cro +0x04ED0C

    const Param* m_pParam;          // 0x230 (slot 0xD0)
    FrameCounter m_Unknown234;      // 0x234 limit 120 (+0x04F840)
    FrameCounter m_Unknown23C;      // 0x23C limit = param +0x10 * 30 (+0x04F830)
    FrameCounter m_Unknown244;      // 0x244 limit 60 (+0x04F834)
    FrameCounter m_Unknown24C;      // 0x24C slot 0xD0 sets frames and limit to 2
    f32 m_Unknown254;               // 0x254
    s16 m_Unknown258;               // 0x258 ssys::ma::Chase(&x, 1280, 256) (+0x04EFC4)
    u8 m_Unknown25A;                // 0x25A
    u8 m_Unknown25B;                // 0x25B
    u8 m_Unknown25C;                // 0x25C (not set by the constructor)
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07E23C slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07E218 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x04F690 slot 0x70
};
ASSERT_OFFSET(AcIsFdMoleCricket, m_pParam, 0x230);
ASSERT_OFFSET(AcIsFdMoleCricket, m_Unknown25C, 0x25C);
