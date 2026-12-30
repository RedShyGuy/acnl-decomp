#pragma once

#include "decomp.h"
#include "Bs/dBsLightBase.h"
#include "Bs/dBsLightParam.h"
#include "g3d/dDirectionalFragmentLight.h"
#include "nn/math/math_Vector3.h"
#include "sead/hostio/seadNode.h"

// The base of the directional lights of the CRO modules BsLightDiffuseInObj/InBg (ModuleIndoor), OutObj/OutBg (ModuleOutdoor): the
// direction turns once a day about y and follows the tilt of the world at the camera. The slots 0x5C/0x60 are defined by the
// module classes (rotation and colors for the time of the day); slot and member names are ours.
// RTTI 18BsLightDiffuseBase @ 0x008CC740
// vtable 0x008F4068 (vptr 0x008F4070), offset_to_top 0, 26 entries
class BsLightDiffuseBase : public ::BsLightBase
{
public:
    // RTTI N18BsLightDiffuseBase19DiffuseLightHioNodeE
    // vtable (vptr 0x008FBAC4), offset_to_top 0, 1 entries
    class DiffuseLightHioNode : public ::sead::hostio::Node
    {
    public:
        DiffuseLightHioNode() {}
        // (the code is shared with other nodes)
    };

    // (called by the factories of the module classes, which clear the object first)
    BsLightDiffuseBase(); // 0x002D7684
    // 0x002D7720 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual ~BsLightDiffuseBase() // 0x002D7744 slot 0x00 | slot vf_0x00 of oml::framework::Process
    {
        // (only the members are destroyed)
    }
    virtual oml::framework::Result Initialize(); // 0x002D7460 slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x002D758C slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x002D750C slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x002D7414 slot 0x30 | slot vf_0x30 of oml::framework::Process
    bool IsEnabled(); // 0x007210F4 slot 0x40
    void SetEnabled(bool isEnabled); // 0x002D7678 slot 0x44
    // (GetName: the one of BsLightBase)
    virtual bool IsLightEnabled(); // 0x007210D4 slot 0x4C
    virtual void SetLightEnabled(bool isEnabled); // 0x002D73F8 slot 0x50
    // (empty; no module class overrides it; before the slots 0x5C/0x60 in Calc, after them in Initialize)
    virtual void vf_0x54(); // 0x002D728C slot 0x54
    // the colors of m_Param and of the light
    virtual void SetColors(const BsLightColor& diffuse, const BsLightColor& specular, const BsLightColor& ambient); // 0x002D75AC slot 0x58
    // m_Param.rotationY for the time of the day (the module classes: UpdateRotationYA/B)
    virtual void UpdateRotation() = 0; // slot 0x5C
    // the colors for the time of the day (the module classes: SetColors with the colors of env::GetColor)
    virtual void UpdateColors() = 0; // slot 0x60
    // the direction: m_Direction turned about x by rotationY, about y by the time of the day and about x by rotationX and the
    // tilt of the world at the camera target
    virtual void UpdateDirection(); // 0x002D7194 slot 0x64

    // m_Param.rotationY over the day between four values at 0, 6, 12 and 18 o'clock (helpers of the module classes:
    // A is imported by ModuleIndoor and ModuleOutdoor, B by ModuleOutdoor)
    void UpdateRotationYA(); // 0x002D7290
    void UpdateRotationYB(); // 0x002D7344

    static const s16 s_RotationYA[4];
    static const s16 s_RotationYB[4];
    static const BsLightFixParamData s_DefaultParam;

    DiffuseLightHioNode m_HioNode;          // 0x18
    u8 _unk1C[0xC];                         // (the host I/O; cleared)
    u16 m_Unknown28;                        // 0x28 (the host I/O; only cleared)
    u8 m_Unknown2A;                         // 0x2A
    u8 m_Unknown2B;                         // 0x2B
    u8 _unk2C[0x30];
    u16 m_Unknown5C;                        // 0x5C
    u16 m_Unknown5E;                        // 0x5E
    u32 m_Unknown60;                        // 0x60
    u32 m_Unknown64;                        // 0x64
    bool m_Unknown68;                       // 0x68
    bool m_Unknown69;                       // 0x69
    bool m_Unknown6A;                       // 0x6A (1)
    bool m_Unknown6B;                       // 0x6B
    BsLightFixParamData m_Param;            // 0x6C
    nn::math::VEC3 m_Direction;             // 0xA8 (up)
    g3d::DirectionalFragmentLight m_Light;  // 0xB4
    bool m_IsCalculated;                    // 0x1D0 (while the flag of env::IsPaused is set, the light is calculated once)
    u8 _pad1D1[3];
};
ASSERT_OFFSET(BsLightDiffuseBase, m_Param, 0x6C);
ASSERT_OFFSET(BsLightDiffuseBase, m_Light, 0xB4);
ASSERT_OFFSET(BsLightDiffuseBase, m_IsCalculated, 0x1D0);
ASSERT_SIZE(BsLightDiffuseBase, 0x1D4);
