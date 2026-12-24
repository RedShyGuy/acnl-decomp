#pragma once

#include "decomp.h"
#include "Bs/dBsLightHemiSphereBase.h"

// The hemisphere light of the catalog rendering (host I/O name "半球ライト（カタログ用）"): only while g3d renders, in scene 1
// and light set 2 (mask 4), with the parameters of GetCatalogHemiSphereParam.
// RTTI 24BsLightHemiSphereCatalog @ 0x008CCF78
// vtable 0x008F7698 (vptr 0x008F76A0), offset_to_top 0, 21 entries
class BsLightHemiSphereCatalog : public ::BsLightHemiSphereBase
{
public:
    BsLightHemiSphereCatalog()
    {
    }
    virtual ~BsLightHemiSphereCatalog(); // 0x00336488 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x00336464 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x003363AC slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x0033642C slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x00336384 slot 0x30 | slot vf_0x30 of oml::framework::Process
    const char* GetName(); // 0x00336454 slot 0x48
    // the direction of m_Param
    void ApplyDirection(); // 0x00336350 slot 0x4C

    static const char* s_Name;
    static const BsLightHemiSphereParam s_DefaultParam;
};
ASSERT_SIZE(BsLightHemiSphereCatalog, 0xC8);
