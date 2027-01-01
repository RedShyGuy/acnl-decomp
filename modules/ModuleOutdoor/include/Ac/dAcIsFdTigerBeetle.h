#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// vtable +0x967C4 in ModuleOutdoor.cro, offset_to_top 0, 57 entries
// vtable +0x968B4 in ModuleOutdoor.cro, offset_to_top -476, 9 entries
// vtable +0x968E0 in ModuleOutdoor.cro, offset_to_top -548, 2 entries
// vtable +0x96918 in ModuleOutdoor.cro, offset_to_top -608, 11 entries
class AcIsFdTigerBeetle : public ::AcInsectFieldRestless, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdTigerBeetle>
{
public:
    // a frame counter that counts up to its limit (the update compares limit > frames and adds one)
    struct FrameCounter
    {
        s32 frames;
        s32 limit;
    };
    // an entry (40 bytes) of the table at 0x7C4 of Insect/InsectFieldParameter.bin (BsShowMgr::GetInsectFieldParam),
    // chosen by the word at +4 of the insect's entry in the table 0x869890 (slot 0xD0); fields not typed yet
    struct Param;

    AcIsFdTigerBeetle(); // ModuleOutdoor.cro +0x051D00 (import thunk 0x00150A40)
    virtual ~AcIsFdTigerBeetle(); // ModuleOutdoor.cro +0x051DC8 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x05113C, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x051AFC, the table gets it from the import table of static.crs)

    // the unit test of the walk (m_UnitTest): inside the current field; on stage::NAME_LOBBY_ISLAND no attribute of
    // FdInfo::IsAttribute02_03_04_A2_A5_F8 and no grown tree, bush, object of SvFgName::Func769DE0 or NAME_HOLE on
    // the unit, elsewhere the main-program test 0x00702088
    static bool TestUnit(s32 x, s32 z, f32 height); // ModuleOutdoor.cro +0x050C5C

    const Param* m_pParam;          // 0x230 (slot 0xD0)
    FrameCounter m_Unknown234;      // 0x234 limit = random in the param range +0x14..+0x18 or +0x1C..+0x20, * 30
    FrameCounter m_Unknown23C;      // 0x23C slot 0xD0 starts it at 0 with limit 60
    FrameCounter m_Unknown244;      // 0x244 slot 0xD0 starts it at 0 with limit 3
    f32 m_Unknown24C;               // 0x24C (only read: slots 0x6C/0xB8 scale it into 0x1A0/0x1D8)
    s16 m_TargetRotationY;          // 0x250 the turn towards the target (slot 0xDC); ChaseAngle of the rotation y to it
    f32 m_TargetDistance;           // 0x254 the distance in x/z from the position to the target (slot 0xDC)
    f32 m_Unknown258;               // 0x258 result of 0x002C3C6C (slot 0xB8)
    u8 m_Unknown25C;                // 0x25C
    u8 m_Unknown25D;                // 0x25D slot 0xDC does nothing while it is 0
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07E2A8 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07E284 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x05184C slot 0x70
};
ASSERT_OFFSET(AcIsFdTigerBeetle, m_pParam, 0x230);
ASSERT_OFFSET(AcIsFdTigerBeetle, m_Unknown25D, 0x25D);
