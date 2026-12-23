#pragma once

#include "decomp.h"
#include "Bs/dBsLightBase.h"
#include "g3d/dAmbientLight.h"
#include "sead/hostio/seadNode.h"
#include "sead/seadColor4f.h"

// The ambient light of the outdoor and indoor stages (host I/O name "アンビエント"): its color follows the time of the day
// (env::GetColor). Members and slot 0x4C are ours.
// RTTI 14BsLightAmbient @ 0x008CBB8C
// vtable 0x008EFC74 (vptr 0x008EFC7C), offset_to_top 0, 20 entries
class BsLightAmbient : public ::BsLightBase
{
public:
    // RTTI N14BsLightAmbient19AmbientLightHioNodeE @ 0x008CD9D0
    // vtable 0x008FB424 (vptr 0x008FB42C), offset_to_top 0, 1 entries
    class AmbientLightHioNode : public ::sead::hostio::Node
    {
    public:
        AmbientLightHioNode() {}
        // (the code is shared with other nodes)
    };

    // (inline in the factory)
    BsLightAmbient() : m_IsHioColorUsed(false), m_Unknown41(true) {}
    virtual ~BsLightAmbient(); // 0x00256830 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x0025680C slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x002566F0 slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x002567D0 slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x00256750 slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x0025669C slot 0x30 | slot vf_0x30 of oml::framework::Process
    bool IsEnabled(); // 0x00719244 slot 0x40
    void SetEnabled(bool isEnabled); // 0x002567F0 slot 0x44
    const char* GetName(); // 0x002567C0 slot 0x48
    // (empty) the light after the color
    virtual void ApplyParam(); // 0x00256698 slot 0x4C

    static const char* s_Name;

    g3d::AmbientLight m_Light;          // 0x18
    AmbientLightHioNode m_HioNode;      // 0x2C
    sead::Color4f m_HioColor;           // 0x30 (the host I/O)
    bool m_IsHioColorUsed;              // 0x40
    bool m_Unknown41;                   // 0x41 (the factory clears the object first)
    sead::Color4f m_Color;              // 0x44
};
ASSERT_OFFSET(BsLightAmbient, m_HioNode, 0x2C);
ASSERT_OFFSET(BsLightAmbient, m_Color, 0x44);
ASSERT_SIZE(BsLightAmbient, 0x54);
