#pragma once

#include "decomp.h"
#include "Bs/dBsLightBase.h"
#include "Bs/dBsLightParam.h"
#include "g3d/dAmbientLight.h"
#include "sead/hostio/seadNode.h"

// The ambient light of the fixed light stages with the parameters of the light file of the stage ("Light/<name>.bltpa";
// host I/O name "アンビエントライト（固定ライトステージ用）"; the second light of the fish room, m_Arg 1, has "_fish" files).
// Slot 0x4C and the members are ours.
// RTTI 17BsLightAmbientFix
// vtable 0x008F3498 (vptr 0x008F34A0), offset_to_top 0, 20 entries
class BsLightAmbientFix : public ::BsLightBase
{
public:
    // RTTI N17BsLightAmbientFix22AmbientFixLightHioNodeE
    // vtable (vptr 0x008FBA84), offset_to_top 0, 1 entries
    class AmbientFixLightHioNode : public ::sead::hostio::Node
    {
    public:
        AmbientFixLightHioNode() {}
        // (the code is shared with other nodes)
    };

    // (inline in the factory)
    BsLightAmbientFix() : m_Unknown60(true) {}
    virtual ~BsLightAmbientFix(); // 0x002C768C slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x002C7668 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x002C729C slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x002C762C slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x002C75F0 slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x002C7248 slot 0x30 | slot vf_0x30 of oml::framework::Process
    bool IsEnabled(); // 0x0071F908 slot 0x40
    void SetEnabled(bool isEnabled); // 0x002C764C slot 0x44
    const char* GetName(); // 0x002C761C slot 0x48
    // the light color from m_Param
    virtual void ApplyParam(); // 0x002C7220 slot 0x4C

    static const char* s_Name;
    static const BsLightAmbientParam s_DefaultParam;

    g3d::AmbientLight m_Light;          // 0x18
    BsLightAmbientParam m_Param;        // 0x2C
    AmbientFixLightHioNode m_HioNode;   // 0x44
    u8 _unk48[0x18];                    // (the host I/O; cleared)
    bool m_Unknown60;                   // 0x60 (the factory clears the object first)
    u8 _pad61[3];
};
ASSERT_OFFSET(BsLightAmbientFix, m_Param, 0x2C);
ASSERT_OFFSET(BsLightAmbientFix, m_HioNode, 0x44);
ASSERT_SIZE(BsLightAmbientFix, 0x64);
