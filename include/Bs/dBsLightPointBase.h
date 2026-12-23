#pragma once

#include "decomp.h"
#include "Bs/dBsLightBase.h"
#include "Bs/dBsLightParam.h"
#include "g3d/dPointFragmentLight.h"
#include "nn/math/math_Vector3.h"
#include "sead/hostio/seadNode.h"
#include "ssys/ma/dHeapAllocator.h"

// A point light from "Environment/PointLight.bcres" in an own heap (host I/O name of the base: the one of BsLightBase): the
// position of m_Param on the curve of the world. While on, the end of the distance attenuation grows to the one of
// m_Param; in Katrina's shops, on the Camping Grounds and at the Fire Pit of the Auto camp it then flickers (a triangle wave
// above it), when off it shrinks to 0. Slot and member names are ours.
// RTTI 16BsLightPointBase @ 0x008CC1D4
// vtable 0x008F23F8 (vptr 0x008F2400), offset_to_top 0, 20 entries
class BsLightPointBase : public ::BsLightBase
{
public:
    // RTTI N16BsLightPointBase17PointLightHioNodeE
    // vtable (vptr 0x008FBA58), offset_to_top 0, 1 entries
    class PointLightHioNode : public ::sead::hostio::Node
    {
    public:
        PointLightHioNode() {}
        // (the code is shared with other nodes)
    };

    // (inline in the factory)
    BsLightPointBase() : m_Unknown94(true) {}
    virtual ~BsLightPointBase(); // 0x002AE48C slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x002AE460 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x002AE0DC slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x002AE414 slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x002AE1D8 slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x002AE078 slot 0x30 | slot vf_0x30 of oml::framework::Process
    bool IsEnabled(); // 0x0071D8E4 slot 0x40
    void SetEnabled(bool isEnabled); // 0x002AE444 slot 0x44
    // (GetName: the one of BsLightBase)
    // the light from m_Param
    virtual void ApplyParam(); // 0x002ADF84 slot 0x4C

    static const char* s_FileName;
    static BsLightPointBase* s_pInstance;
    // the steps of the end of the distance attenuation per frame and the heights of the flickering
    static f32 s_GrowSpeed;
    static f32 s_ShrinkSpeed;
    static f32 s_FortuneFlickerSpeed;
    static f32 s_FortuneFlickerHeight;
    static f32 s_CampFlickerSpeed;
    static f32 s_CampFlickerHeight;
    static f32 s_FirePitFlickerSpeed;
    static f32 s_FirePitFlickerHeight;

    PointLightHioNode m_HioNode;            // 0x18
    BsLightPointParam m_HioParam;           // 0x1C (a copy of m_Param for the host I/O)
    bool m_Unknown94;                       // 0x94 (the factory clears the object first)
    u8 _pad95[3];
    nn::math::VEC3 m_Position;              // 0x98 (on the curve of the world)
    BsLightPointParam m_Param;              // 0xA4
    g3d::PointFragmentLight m_Light;        // 0x11C
    ssys::ma::HeapAllocator m_Allocator;    // 0x238
    f32 m_AttenuationEnd;                   // 0x240
    bool m_IsOn;                            // 0x244
    u8 _pad245[3];
};
ASSERT_OFFSET(BsLightPointBase, m_Param, 0xA4);
ASSERT_OFFSET(BsLightPointBase, m_Light, 0x11C);
ASSERT_OFFSET(BsLightPointBase, m_Allocator, 0x238);
ASSERT_SIZE(BsLightPointBase, 0x248);
