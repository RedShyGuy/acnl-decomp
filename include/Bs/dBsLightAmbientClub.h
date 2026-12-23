#pragma once

#include "decomp.h"
#include "Bs/dBsLightBase.h"
#include "Bs/dBsLightParam.h"
#include "g3d/dAmbientLight.h"
#include "sead/hostio/seadNode.h"

// The ambient light of Club LOL (host I/O name "アンビエントライト（Club444用）"): it fades between presets of light files
// ("Light/CLUB444_off/_on.bltpa", in the night disco CLUB444_DJKK "_DJKK_muramero/_song/_intro/_outro/_haniwa"), chosen by
// ModuleClub through BsLightMgr::SetClubLights. Members, functions and the modes are ours.
// RTTI 18BsLightAmbientClub @ 0x008CC734
// vtable 0x008F4010 (vptr 0x008F4018), offset_to_top 0, 20 entries
class BsLightAmbientClub : public ::BsLightBase
{
public:
    // RTTI N18BsLightAmbientClub23AmbientClubLightHioNodeE
    // vtable (vptr 0x008FBAB8), offset_to_top 0, 1 entries
    class AmbientClubLightHioNode : public ::sead::hostio::Node
    {
    public:
        AmbientClubLightHioNode() {}
        // (the code is shared with other nodes)
    };

    // the preset of a mode: 0 and 2 the first (off / town tune), 1 and 3 the second (on / song), 4..6 the others of the night
    // disco (intro, outro, gyroids); the meanings of the modes themselves are unknown (ModuleClub)
    enum Mode
    {
        MODE_UNKNOWN_0 = 0,
        MODE_UNKNOWN_1 = 1,
        MODE_UNKNOWN_2 = 2,
        MODE_UNKNOWN_3 = 3,
        MODE_UNKNOWN_4 = 4,
        MODE_UNKNOWN_5 = 5,
        MODE_UNKNOWN_6 = 6,
        MODE_NUM = 7,
    };

    static const s32 PRESET_NUM = 5;

    // (inline in the factory)
    BsLightAmbientClub() : m_Unknown108(true) {}
    virtual ~BsLightAmbientClub(); // 0x002D7174 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x002D7150 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x002D6D54 slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x002D7104 slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x002D7064 slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x002D6D00 slot 0x30 | slot vf_0x30 of oml::framework::Process
    bool IsEnabled(); // 0x007210B4 slot 0x40
    void SetEnabled(bool isEnabled); // 0x002D7134 slot 0x44
    const char* GetName(); // 0x002D70F4 slot 0x48
    // (empty)
    virtual void ApplyParam(); // 0x002D6CFC slot 0x4C

    static BsLightAmbientClub* GetInstance(); // 0x002D6C20
    // fades from the current target to the preset of mode in frames (<= 0: at once)
    void SetMode(s32 mode, s32 frames); // 0x002D6C30

    static const char* s_Name;
    static BsLightAmbientClub* s_pInstance;

    g3d::AmbientLight m_Light;                      // 0x18
    BsLightAmbientParam m_From;                     // 0x2C
    BsLightAmbientParam m_To;                       // 0x44
    BsLightAmbientParam m_Presets[PRESET_NUM];      // 0x5C
    BsLightAmbientParam m_Current;                  // 0xD4
    AmbientClubLightHioNode m_HioNode;              // 0xEC
    u8 _unkF0[0x18];                                // (the host I/O; cleared)
    bool m_Unknown108;                              // 0x108 (the factory clears the object first)
    f32 m_FadeRate;                                 // 0x10C
    f32 m_FadeSpeed;                                // 0x110
};
ASSERT_OFFSET(BsLightAmbientClub, m_Presets, 0x5C);
ASSERT_OFFSET(BsLightAmbientClub, m_HioNode, 0xEC);
ASSERT_OFFSET(BsLightAmbientClub, m_FadeRate, 0x10C);
ASSERT_SIZE(BsLightAmbientClub, 0x114);
