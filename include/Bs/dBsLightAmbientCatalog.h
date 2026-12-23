#pragma once

#include "decomp.h"
#include "Bs/dBsLightBase.h"
#include "Bs/dBsLightParam.h"
#include "g3d/dAmbientLight.h"
#include "sead/hostio/seadNode.h"

// The ambient light of the catalog rendering (host I/O name "アンビエントライト（カタログ用）"): only while g3d renders,
// in scene 1 and light set 2 (mask 4), with the parameters of GetCatalogAmbientParam. Slot 0x4C and the members are ours.
// RTTI 21BsLightAmbientCatalog @ 0x008CCC50
// vtable 0x008F5EDC (vptr 0x008F5EE4), offset_to_top 0, 20 entries
class BsLightAmbientCatalog : public ::BsLightBase
{
public:
    // RTTI N21BsLightAmbientCatalog26AmbientCatalogLightHioNodeE @ 0x008CDB68
    // vtable 0x008FBB7C (vptr 0x008FBB84), offset_to_top 0, 1 entries
    class AmbientCatalogLightHioNode : public ::sead::hostio::Node
    {
    public:
        AmbientCatalogLightHioNode() {}
        // (the code is shared with other nodes)
    };

    // (inline in the factory)
    BsLightAmbientCatalog() : m_Unknown60(true) {}
    virtual ~BsLightAmbientCatalog(); // 0x00325398 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x00325374 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x0032525C slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x00325338 slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x003252E0 slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x003251F0 slot 0x30 | slot vf_0x30 of oml::framework::Process
    bool IsEnabled(); // 0x0072582C slot 0x40
    void SetEnabled(bool isEnabled); // 0x00325358 slot 0x44
    const char* GetName(); // 0x00325328 slot 0x48
    // (empty)
    virtual void ApplyParam(); // 0x003251EC slot 0x4C

    static const char* s_Name;
    static const BsLightAmbientParam s_DefaultParam;

    g3d::AmbientLight m_Light;              // 0x18
    BsLightAmbientParam m_Param;            // 0x2C
    AmbientCatalogLightHioNode m_HioNode;   // 0x44
    u8 _unk48[0x18];                        // (the host I/O; cleared)
    bool m_Unknown60;                       // 0x60 (the factory clears the object first)
    u8 _pad61[3];
};
ASSERT_OFFSET(BsLightAmbientCatalog, m_Param, 0x2C);
ASSERT_OFFSET(BsLightAmbientCatalog, m_HioNode, 0x44);
ASSERT_SIZE(BsLightAmbientCatalog, 0x64);
