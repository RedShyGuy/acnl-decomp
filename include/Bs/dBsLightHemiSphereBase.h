#pragma once

#include "decomp.h"
#include "Bs/dBsLightBase.h"
#include "Bs/dBsLightParam.h"
#include "g3d/dHemiSphereLight.h"
#include "sead/hostio/seadNode.h"
#include "sead/seadColor4f.h"

// The base of the hemisphere lights (host I/O name of the base: the one of BsLightBase): the colors and the lerp factor of
// m_Param; the direction comes from the slot 0x4C of the derived classes. Slot and member names are ours.
// RTTI 21BsLightHemiSphereBase @ 0x008CCC74
// vtable 0x008F5FE8 (vptr 0x008F5FF0), offset_to_top 0, 21 entries
class BsLightHemiSphereBase : public ::BsLightBase
{
public:
    // RTTI N21BsLightHemiSphereBase22HemiSphereLightHioNodeE
    // vtable (vptr 0x008FBB90), offset_to_top 0, 1 entries
    class HemiSphereLightHioNode : public ::sead::hostio::Node
    {
    public:
        HemiSphereLightHioNode() {}
        // (the code is shared with other nodes)
    };

    // (also called by the factories of the module classes)
    BsLightHemiSphereBase(); // 0x00325BA0
    // 0x00325C4C slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    // (inline: the derived destructors embed it, nothing calls it)
    virtual ~BsLightHemiSphereBase() // 0x00325C70 slot 0x00 | slot vf_0x00 of oml::framework::Process
    {
        // (only the members are destroyed)
    }
    virtual oml::framework::Result Initialize(); // 0x00325A84 slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x00325B64 slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x00325B28 slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x00325A30 slot 0x30 | slot vf_0x30 of oml::framework::Process
    bool IsEnabled(); // 0x0072584C slot 0x40
    void SetEnabled(bool isEnabled); // 0x00325B84 slot 0x44
    // (GetName: the one of BsLightBase)
    // the direction of the light
    virtual void ApplyDirection() = 0; // slot 0x4C
    // the colors and the lerp factor of m_Param (placed by armlink in the code of g3d: it falls into
    // g3d::HemiSphereLight::SetLerpFactor)
    virtual void ApplyParam(); // 0x004EF0D8 slot 0x50

    HemiSphereLightHioNode m_HioNode;       // 0x18
    u8 _unk1C[0x38];                        // (the host I/O; cleared)
    bool m_Unknown54;                       // 0x54 (1)
    bool m_Unknown55;                       // 0x55
    u8 _pad56[2];
    sead::Color4f m_GroundColor;            // 0x58
    sead::Color4f m_SkyColor;               // 0x68
    f32 m_LerpFactor;                       // 0x78
    g3d::HemiSphereLight m_Light;           // 0x7C
    BsLightHemiSphereParam m_Param;         // 0x90
};
ASSERT_OFFSET(BsLightHemiSphereBase, m_GroundColor, 0x58);
ASSERT_OFFSET(BsLightHemiSphereBase, m_Light, 0x7C);
ASSERT_OFFSET(BsLightHemiSphereBase, m_Param, 0x90);
ASSERT_SIZE(BsLightHemiSphereBase, 0xC8);
