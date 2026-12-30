#pragma once

#include "decomp.h"
#include "Bs/dBsLightBase.h"
#include "Bs/dBsLightParam.h"
#include "g3d/dDirectionalFragmentLight.h"
#include "nn/math/math_Vector3.h"
#include "sead/hostio/seadNode.h"

// A directional fragment light with the parameters of a light file (host I/O name "固定ライト"; the base of the fixed
// lights of BsLightMgr). Slots 0x4C/0x50 and the members are ours.
// RTTI 14BsLightFixBase @ 0x008CBB98
// vtable 0x008EFCCC (vptr 0x008EFCD4), offset_to_top 0, 21 entries
class BsLightFixBase : public ::BsLightBase
{
public:
    // RTTI N14BsLightFixBase15FixLightHioNodeE
    // vtable (vptr 0x008FB438), offset_to_top 0, 1 entries
    class FixLightHioNode : public ::sead::hostio::Node
    {
    public:
        FixLightHioNode() {}
        // (the code is shared with other nodes)
    };

    BsLightFixBase(); // 0x00256B44
    // 0x00256BCC slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual ~BsLightFixBase() // 0x00256BF0 slot 0x00 | slot vf_0x00 of oml::framework::Process
    {
        // (only the members are destroyed)
    }
    virtual oml::framework::Result Initialize(); // 0x00256994 slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x00256B08 slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x00256ACC slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x00256948 slot 0x30 | slot vf_0x30 of oml::framework::Process
    bool IsEnabled(); // 0x00719264 slot 0x40
    void SetEnabled(bool isEnabled); // 0x00256B28 slot 0x44
    const char* GetName(); // 0x00256AF8 slot 0x48
    // the light from m_Param (colors, direction), then ApplyValue
    virtual void ApplyParam(); // 0x00256868 slot 0x4C
    // (scene 0) m_Param.value for env::SetShadowAlpha
    virtual void ApplyValue(); // 0x00256850 slot 0x50

    // the direction of m_Param (down, turned about x, then about y)
    void SetupDirection();

    static const char* s_Name;
    static const BsLightFixParamData s_DefaultParam;

    FixLightHioNode m_HioNode;              // 0x18
    u16 m_Unknown1C;                        // 0x1C (the host I/O; only cleared)
    u8 m_Unknown1E;                         // 0x1E
    u8 m_Unknown1F;                         // 0x1F
    u8 _unk20[0x30];
    u16 m_Unknown50;                        // 0x50
    u16 m_Unknown52;                        // 0x52
    u32 m_Unknown54;                        // 0x54
    bool m_Unknown58;                       // 0x58 (1)
    bool m_Unknown59;                       // 0x59
    u8 _pad5A[2];
    g3d::DirectionalFragmentLight m_Light;  // 0x5C
    nn::math::VEC3 m_Direction;             // 0x178
    BsLightFixParamData m_Param;            // 0x184
};
ASSERT_OFFSET(BsLightFixBase, m_Light, 0x5C);
ASSERT_OFFSET(BsLightFixBase, m_Param, 0x184);
ASSERT_SIZE(BsLightFixBase, 0x1C0);
