#pragma once

#include "decomp.h"
#include "Bs/dBsLightHemiSphereBase.h"

// The hemisphere light of the fixed light stages with the parameters of the light file of the stage ("Light/<name>.bltph";
// host I/O name "半球ライト（固定ライトステージ用）"; the second light of the fish room, m_Arg 1, has "_fish" files).
// RTTI 20BsLightHemiSphereFix @ 0x008CCAA0
// vtable 0x008F5398 (vptr 0x008F53A0), offset_to_top 0, 21 entries
class BsLightHemiSphereFix : public ::BsLightHemiSphereBase
{
public:
    BsLightHemiSphereFix()
    {
    }
    virtual ~BsLightHemiSphereFix() {} // 0x00305D2C slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x00305D04 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x0030571C slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x00305CDC slot 0x24 | slot vf_0x24 of oml::framework::Process
    const char* GetName(); // 0x00305CF0 slot 0x48
    // the direction of m_Param
    void ApplyDirection(); // 0x00305510 slot 0x4C

    static const char* s_Name;
    static const BsLightHemiSphereParam s_DefaultParam;
};
ASSERT_SIZE(BsLightHemiSphereFix, 0xC8);
