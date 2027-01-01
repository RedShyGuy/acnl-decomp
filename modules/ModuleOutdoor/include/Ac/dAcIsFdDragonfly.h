#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldStraight.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// the part of Insect/InsectFieldParameter.bin at 0x510 (defined in dBsShowMgr.cpp; only AcIsFdDragonfly reads it)
extern const u8* g_pInsectFieldParam510;

// The dragonflies of the field (class name after the RTTI, the rest is ours). The virtual base ObjectResource is at
// 0x288.
// vtable +0x9517C in ModuleOutdoor.cro, offset_to_top 0, 57 entries
// vtable +0x9526C in ModuleOutdoor.cro, offset_to_top -496, 9 entries
// vtable +0x95298 in ModuleOutdoor.cro, offset_to_top -568, 2 entries
// vtable +0x952D0 in ModuleOutdoor.cro, offset_to_top -648, 11 entries
class AcIsFdDragonfly : public ::AcInsectFieldStraight, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdDragonfly>
{
public:
    // the parameters of a dragonfly: an entry (20 bytes) of the table at 0x4C0 of Insect/InsectFieldParameter.bin
    // (BsShowMgr::GetInsectFieldParam), chosen by the word at +4 of the insect's entry in the table 0x869890 (slot 0xD0)
    struct Param
    {
        u8 _unk00[4];
        f32 unk04;     // 0x04
        f32 unk08;     // 0x08 a factor of the sine of m_SinePhase
        s32 unk0C;     // 0x0C added to m_SinePhase each frame
        u8 _unk10[2];
        s16 unk12;     // 0x12
    };

    // the parameters of all dragonflies (g_pInsectFieldParam510)
    struct SharedParam
    {
        f32 unk00;     // 0x00
        f32 unk04;     // 0x04
        u8 _unk08[4];
        f32 unk0C;     // 0x0C
        f32 unk10;     // 0x10
        f32 unk14;     // 0x14 in seconds: m_FrameLimit254
        f32 unk18;     // 0x18 in seconds: m_FrameLimit25C
        f32 unk1C;     // 0x1C
        u8 _unk20[4];
        f32 unk24;     // 0x24
    };

    AcIsFdDragonfly(); // ModuleOutdoor.cro +0x02EE98 (import thunk 0x00150868)
    virtual ~AcIsFdDragonfly(); // ModuleOutdoor.cro +0x02EFB8 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x02E13C, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x02EB70, the table gets it from the import table of static.crs)

    static const SharedParam* GetSharedParam()
    {
        return reinterpret_cast<const SharedParam*>(g_pInsectFieldParam510);
    }

    const Param* m_pParam;  // 0x244 (slot 0xD0)
    // pairs of frames counting up to a limit
    s32 m_Frames248;        // 0x248
    s32 m_FrameLimit24C;    // 0x24C
    s32 m_Frames250;        // 0x250
    s32 m_FrameLimit254;    // 0x254
    s32 m_Frames258;        // 0x258
    s32 m_FrameLimit25C;    // 0x25C
    s32 m_Frames260;        // 0x260
    s32 m_FrameLimit264;    // 0x264
    u16 m_SinePhase;        // 0x268 the angle of nn::math::SinIdx (grows by m_pParam->unk0C)
    f32 m_Unknown26C;       // 0x26C (brought to a value with ssys::ma::Chase)
    u8 m_Unknown270;        // 0x270
    f32 m_Unknown274;       // 0x274 (the height of the position at the setup)
    f32 m_Unknown278;       // 0x278 (the same)
    f32 m_Unknown27C;       // 0x27C (brought to a value with ssys::ma::Chase)
    s32 m_PrevUnitX;        // 0x280 the last m_UnitX / m_UnitZ (-1: none; FdInfo::GetHeight when it changes)
    s32 m_PrevUnitZ;        // 0x284
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07DF74 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07DF50 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x02EA44 slot 0x70
};
ASSERT_SIZE(AcIsFdDragonfly::Param, 0x14);
ASSERT_OFFSET(AcIsFdDragonfly::SharedParam, unk24, 0x24);
ASSERT_OFFSET(AcIsFdDragonfly, m_pParam, 0x244);
ASSERT_OFFSET(AcIsFdDragonfly, m_SinePhase, 0x268);
ASSERT_OFFSET(AcIsFdDragonfly, m_PrevUnitZ, 0x284);
