#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x9406C in ModuleOutdoor.cro, offset_to_top 0, 57 entries
// vtable +0x9415C in ModuleOutdoor.cro, offset_to_top -476, 9 entries
// vtable +0x94188 in ModuleOutdoor.cro, offset_to_top -548, 2 entries
// vtable +0x941C0 in ModuleOutdoor.cro, offset_to_top -608, 11 entries
class AcIsFdPillBug : public ::AcInsectFieldRestless, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdPillBug>
{
public:
    // a frame counter that counts up to its limit (the update compares limit > frames and adds one)
    struct FrameCounter
    {
        s32 frames;
        s32 limit;
    };
    // an entry (28 bytes) of the table at 0x25C of Insect/InsectFieldParameter.bin (BsShowMgr::GetInsectFieldParam),
    // chosen by the word at +4 of the insect's entry in the table 0x869890 (slot 0xD0); fields not typed yet
    struct Param;

    AcIsFdPillBug(); // ModuleOutdoor.cro +0x01B3F8 (import thunk 0x00150698)
    virtual ~AcIsFdPillBug(); // ModuleOutdoor.cro +0x01B4E4 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x01A354, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x01AF58, the table gets it from the import table of static.crs)
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x01B24C slot 0x30

    // the unit test of the walk (m_UnitTest): the main-program test 0x00702088 passes and no snowball
    // (g_SnowBalls, while BsSnowBallMgr exists) is on the unit
    static bool TestUnit(s32 x, s32 z, f32 height); // ModuleOutdoor.cro +0x01A1F0

    const Param* m_pParam;          // 0x230 (slot 0xD0)
    FrameCounter m_Unknown234;      // 0x234 limit 120 (+0x01AD1C)
    FrameCounter m_Unknown23C;      // 0x23C limit 60 (+0x01AD10)
    FrameCounter m_Unknown244;      // 0x244 limit = param +0x14 * 30
    FrameCounter m_Unknown24C;      // 0x24C slot 0xD0 starts it at 0 with limit 2
    f32 m_Unknown254;               // 0x254 result of 0x002C3C6C
    s16 m_Unknown258;               // 0x258 ssys::ma::Chase(&x, 256, 16)
    u8 m_Unknown25A;                // 0x25A
    u8 m_Unknown25B;                // 0x25B
    u8 m_Unknown25C;                // 0x25C
    u8 m_Unknown25D;                // 0x25D (not set by the constructor; slots 0x6C/0xD0)
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07D9A4 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07D980 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x01AB7C slot 0x70
};
ASSERT_OFFSET(AcIsFdPillBug, m_pParam, 0x230);
ASSERT_OFFSET(AcIsFdPillBug, m_Unknown25D, 0x25D);
