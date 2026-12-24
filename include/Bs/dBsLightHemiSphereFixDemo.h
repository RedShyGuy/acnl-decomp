#pragma once

#include "decomp.h"
#include "Bs/dBsLightHemiSphereFix.h"

// The hemisphere light of the stages with demos (host I/O name "半球ライト（固定ライトデモありステージ用）"; the same as
// BsLightFixDemo with the hemisphere parameters, files "Light/<name>_demo*.bltph"). Members and functions are ours.
// RTTI 24BsLightHemiSphereFixDemo @ 0x008CCF84
// vtable 0x008F76F4 (vptr 0x008F76FC), offset_to_top 0, 21 entries
class BsLightHemiSphereFixDemo : public ::BsLightHemiSphereFix
{
public:
    BsLightHemiSphereFixDemo()
    {
    }
    virtual ~BsLightHemiSphereFixDemo(); // 0x00336AA4 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x00336A80 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x00336564 slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x00336A6C slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x00336908 slot 0x24 | slot vf_0x24 of oml::framework::Process
    const char* GetName(); // 0x00336A5C slot 0x48

    // (see BsLightFixDemo)
    static BsLightHemiSphereFixDemo* GetInstance(); // 0x003364A8
    void FadeOut(s32 frames); // 0x003364B8
    void FadeIn(s32 frames, s32 swingFrames); // 0x003364E0
    void ApplyAmiiboCameraLight(); // 0x00336534

    static const char* s_Name;
    static BsLightHemiSphereFixDemo* s_pInstance;
    static const BsLightHemiSphereParam s_DemoDefaultParam;

    BsLightHemiSphereParam m_From;          // 0xC8 the parameters of the stage
    BsLightHemiSphereParam m_Params[3];     // 0x100 the demo parameters (amiibo camera: per light)
    f32 m_FadeRate;                         // 0x1A8
    f32 m_FadeSpeed;                        // 0x1AC
    f32 m_SwingPhase;                       // 0x1B0
    f32 m_SwingSpeed;                       // 0x1B4
    bool m_IsAmiiboApplied;                 // 0x1B8
};
ASSERT_OFFSET(BsLightHemiSphereFixDemo, m_From, 0xC8);
ASSERT_OFFSET(BsLightHemiSphereFixDemo, m_FadeRate, 0x1A8);
ASSERT_SIZE(BsLightHemiSphereFixDemo, 0x1BC);
