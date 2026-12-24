#pragma once

#include "decomp.h"
#include "Bs/dBsLightFixParam.h"

// The fixed light of the stages with demos (host I/O name "フラグメントライト（固定ライトデモありステージ用）"): fades from
// the parameters of the stage (m_From) to those of the demo file ("Light/<name>_demo.bltpf"); in the Reset Centre it
// swings between two demo parameters, in the amiibo camera it takes the parameters of the light of the camera
// (amiibo.dat). Members and functions are ours.
// RTTI 14BsLightFixDemo @ 0x008CBBA4
// vtable 0x008EFD28 (vptr 0x008EFD30), offset_to_top 0, 21 entries
class BsLightFixDemo : public ::BsLightFixParam
{
public:
    BsLightFixDemo()
    {
    }
    virtual ~BsLightFixDemo(); // 0x00257258 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x00257234 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x00256D10 slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x00257214 slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x00257080 slot 0x24 | slot vf_0x24 of oml::framework::Process
    const char* GetName(); // 0x00257204 slot 0x48

    // the instance (NULL: none)
    static BsLightFixDemo* GetInstance(); // 0x00256C10
    // towards the stage parameters over frames
    void FadeOut(s32 frames); // 0x00256C20
    // from the stage parameters towards the demo over frames; the swing (Reset Centre) takes swingFrames per half
    void FadeIn(s32 frames, s32 swingFrames); // 0x00256C48
    // the parameters of the light of the amiibo camera
    void ApplyAmiiboCameraLight(); // 0x00256C9C

    static const char* s_Name;
    static BsLightFixDemo* s_pInstance;

    BsLightFixParamData m_From;         // 0x1C0 the parameters of the stage
    BsLightFixParamData m_Params[3];    // 0x1FC the demo parameters (amiibo camera: per light)
    f32 m_FadeRate;                     // 0x2B0 0 stage .. 1 demo
    f32 m_FadeSpeed;                    // 0x2B4
    f32 m_SwingPhase;                   // 0x2B8 0..2
    f32 m_SwingSpeed;                   // 0x2BC
    bool m_IsAmiiboApplied;             // 0x2C0
};
ASSERT_OFFSET(BsLightFixDemo, m_From, 0x1C0);
ASSERT_OFFSET(BsLightFixDemo, m_FadeRate, 0x2B0);
ASSERT_SIZE(BsLightFixDemo, 0x2C4);
