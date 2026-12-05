#pragma once

#include "decomp.h"
#include "Bs/dBsLightBase.h"
#include "g3d/dSpotFragmentLight.h"
#include "nn/math/math_Vector3.h"
#include "sead/seadColor4f.h"

// A spot light (host I/O name "スポットライト"): above the player, one unit up and one unit away, turning once a day about
// the player; black at the start, then red (no use known; its process name is not in a list of BsLightMgr). Members ours.
// RTTI 11BsLightSpot @ 0x008CB258
// vtable 0x008EC878 (vptr 0x008EC880), offset_to_top 0, 19 entries
class BsLightSpot : public ::BsLightBase
{
public:
    virtual ~BsLightSpot(); // 0x001C2FCC slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x001C2FA8 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x001C2D90 slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x001C2F6C slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x001C2E1C slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x001C2D54 slot 0x30 | slot vf_0x30 of oml::framework::Process
    bool IsEnabled() override; // 0x0070E3C4 slot 0x40
    void SetEnabled(bool isEnabled) override; // 0x001C2F8C slot 0x44
    const char* GetName() override; // 0x001C2F5C slot 0x48

    static const char* s_Name;

    sead::Color4f m_Color;              // 0x18
    g3d::SpotFragmentLight m_Light;     // 0x28
    nn::math::VEC3 m_Direction;         // 0x144
    nn::math::VEC3 m_Position;          // 0x150
};
ASSERT_OFFSET(BsLightSpot, m_Light, 0x28);
ASSERT_SIZE(BsLightSpot, 0x15C);
