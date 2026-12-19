#pragma once

#include "decomp.h"
#include "g3d/dResourceLoader.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "sead/seadCheckedArray.h"
#include "ssys/ma/dHeapAllocator.h"
#include "Utl/dUtlBase.h"

class Actor;

// The snowballs and snowmen of the town in the snow season (class name after the RTTI, the rest is ours): the manager
// loads Other/snowball.bcres and creates the AcSnowBall actors of ModuleWinter (PROC_AC_SNOW_BALL; the argument is the
// index in g_SnowBalls): two snowballs at random places of the town (0, 1) and one for each built snowman (2..5 = the
// snowman 0..3 of the town data, standing on its field item SvFgName::NAME_SNOWMAN_SLOT_0 + index).
// RTTI 13BsSnowBallMgr @ 0x008CB970
// vtable 0x008EF08C (vptr 0x008EF094), offset_to_top 0, 22 entries
class BsSnowBallMgr : public ::UtlBase<Base>
{
public:
    // the indices of g_SnowBalls
    enum Index : u8
    {
        INDEX_SNOW_BALL_0 = 0, // the two snowballs at random places
        INDEX_SNOW_BALL_1 = 1,
        INDEX_SNOWMAN_0 = 2,   // the snowmen 0..3 (SvTownData::snowmen)
        INDEX_NUM = 6,
    };

    // the number of snowballs at random places and of snowmen
    static const u32 SNOW_BALL_NUM = 2;
    static const s32 SNOWMAN_NUM = 4;

    // a place of a snowball (kept while the manager does not exist, so that the snowballs come back to it)
    struct Place
    {
        DECOMP_NOINLINE Place() : unknown0C(0.5f), isValid(false) {} // 0x00225ECC

        nn::math::VEC3 position; // 0x00
        f32 unknown0C;           // 0x0C 0.5 (meaning unknown)
        bool isValid;            // 0x10
    };

    BsSnowBallMgr(); // 0x0022705C
    virtual ~BsSnowBallMgr(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Calc() override; // 0x00226F5C slot 0x24
    oml::framework::Result Draw() override; // 0x00226F54 slot 0x30
    bool StartInitialize() override; // 0x00225CF8 slot 0x40
    oml::framework::Result UpdateInitialize() override; // 0x00225C9C slot 0x44
    bool EndInitialize() override; // 0x00225C64 slot 0x48
    bool StartFinalize() override; // 0x0022616C slot 0x4C
    oml::framework::Result UpdateFinalize() override; // 0x00226164 slot 0x50
    bool EndFinalize() override; // 0x00225EE4 slot 0x54

    // something is built on the units x0..x1, z0..z1 (BsNpcMgr::OnBuild): the snowballs there are told so (flag unused)
    void OnBuild(s32 x0, s32 z0, s32 x1, s32 z1, u8 flag); // 0x00225DE8
    // the same for the preview (bit 4 of the flags +0x5AF of the snowballs) and its end
    void OnPreview(s32 x0, s32 z0, s32 x1, s32 z1, u8 flag); // 0x00226434
    void OnPreviewEnd(); // 0x00226D0C

    // Func14FEA0(ball, true, false) for the actor at index (called through the entry by player code with an index the
    // player actor keeps)
    static void Func225F08Entry(u32 index); // 0x00225F04
    static void Func225F08(u32 index); // 0x00225F08
    // the snowmen of the town data: the snowmen with an age of 4 and more (Func75A338), all built ones for mode < 0, all
    // that are not built for mode != 0 are cleared, for mode != 0 also bits 2 and 3 of topSnowBallSize and
    // bottomSnowBallSize; the items of the cleared built ones are removed (no caller in code.bin)
    static void UpdateSnowmen(s32 mode); // 0x002261AC
    // the actors of the built snowmen on their items (false: none / not in the town / more items than snowmen)
    DECOMP_NOINLINE static bool CreateSnowmen(); // 0x00225F40
    // the two snowballs at random places of the town (the places are kept; false: none made)
    DECOMP_NOINLINE static bool CreateSnowBalls(); // 0x00226724
    // the built snowmen in the rectangle x0..x1, z0..z1 are cleared and their items removed (on the units that
    // StrcUnitMap::Has accepts)
    static void RemoveSnowmen(s32 x0, s32 z0, s32 x1, s32 z1); // 0x00226508
    // the item at the unit of the town is the item of a snowman
    static bool IsSnowmanItemAt(s32 x, s32 z); // 0x00226680
    // a snowball / snowman actor stands on the unit
    static bool IsSnowBallAt(s32 x, s32 z); // 0x00226C84
    // the snowman letter of a kind (bit of SvSnowmanMailFlags) for the current player: the snowman gets bit 1 of
    // topSnowBallSize; for the snowboy gift (4) a random item of the snowman series is chosen (called by ModuleWinter)
    static void RequestSnowmanLetter(u32 letter, s32 snowman); // 0x00226F64
    // a snowman of the town is built
    static bool HasSnowman(); // 0x00226D48
    // the places of the two snowballs are forgotten
    static void ClearSnowBallPlaces(); // 0x00226DA0
    // all snowman items are removed from the town
    static void RemoveSnowmanItems(); // 0x00226DE4

    static BsSnowBallMgr* s_pInstance;
    // (set by the static initializer, read nowhere in code.bin: maybe by ModuleWinter) the unit size * 0.2 as a whole
    // number (6) / 5 units
    static f32 s_Unknown9516A8;
    static f32 s_Unknown9516AC;
    // the places of the two snowballs
    static sead::CheckedArray<Place, SNOW_BALL_NUM> s_Places;

    u32 m_Unknown14;                       // 0x014 (unused)
    ssys::ma::HeapAllocator m_Allocator;   // 0x018 "BsSnowBallMgr"
    g3d::ResourceLoader m_Loader;          // 0x020 Other/snowball.bcres
};
ASSERT_OFFSET(BsSnowBallMgr, m_Allocator, 0x18);
ASSERT_SIZE(BsSnowBallMgr, 0x128);

// the snowball and snowman actors (AcSnowBall of ModuleWinter; BsSnowBallMgr::Index; they enter themselves)
extern Actor* g_SnowBalls[BsSnowBallMgr::INDEX_NUM];

// (AcPlayer) the player pushes one of the two snowballs at random places: RollSnowBallByPlayer for each of them, true
// with the first that rolls (name is ours)
bool RollSnowBalls(nn::math::VEC3* position, math::Angle16* angleY, f32* speed, math::Angle16 inputAngle,
                  f32 inputMagnitude); // 0x0018E4D0
