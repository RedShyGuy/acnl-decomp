#pragma once

#include "decomp.h"
#include "Bs/dBsLightAmbientFix.h"

// The ambient light of the stages with demos (host I/O name "アンビエントライト（固定ライトデモありステージ用）"; the same as
// BsLightFixDemo with the ambient parameters, files "Light/<name>_demo*.bltpa"). Members and functions are ours.
// RTTI 21BsLightAmbientFixDemo @ 0x008CCC5C
// vtable 0x008F5F34 (vptr 0x008F5F3C), offset_to_top 0, 20 entries
class BsLightAmbientFixDemo : public ::BsLightAmbientFix
{
public:
    virtual ~BsLightAmbientFixDemo(); // 0x00325900 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x003258DC slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x00325474 slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x003258BC slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x00325740 slot 0x24 | slot vf_0x24 of oml::framework::Process
    const char* GetName() override; // 0x003258AC slot 0x48

    // (see BsLightFixDemo)
    static BsLightAmbientFixDemo* GetInstance(); // 0x003253B8
    void FadeOut(s32 frames); // 0x003253C8
    void FadeIn(s32 frames, s32 swingFrames); // 0x003253F0
    void ApplyAmiiboCameraLight(); // 0x00325444

    static const char* s_Name;
    static BsLightAmbientFixDemo* s_pInstance;
    static const BsLightAmbientParam s_DemoDefaultParam;

    BsLightAmbientParam m_From;         // 0x64 the parameters of the stage
    BsLightAmbientParam m_Params[3];    // 0x7C the demo parameters (amiibo camera: per light)
    f32 m_FadeRate;                     // 0xC4
    f32 m_FadeSpeed;                    // 0xC8
    f32 m_SwingPhase;                   // 0xCC
    f32 m_SwingSpeed;                   // 0xD0
    bool m_IsAmiiboApplied;             // 0xD4
};
ASSERT_OFFSET(BsLightAmbientFixDemo, m_From, 0x64);
ASSERT_OFFSET(BsLightAmbientFixDemo, m_FadeRate, 0xC4);
ASSERT_SIZE(BsLightAmbientFixDemo, 0xD8);
