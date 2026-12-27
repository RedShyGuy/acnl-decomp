#pragma once

#include "decomp.h"
#include "Bs/dBsLightFixBase.h"

// The fixed light with the parameters of the light file of the stage ("Light/<name>.bltpf"; host I/O name
// "フラグメントライト（固定ライトステージ用）"; the fish room has a second one, m_Arg 1, with "_fish" files).
// RTTI 15BsLightFixParam
// vtable (vptr 0x008F128C), offset_to_top 0, 21 entries
class BsLightFixParam : public ::BsLightFixBase
{
public:
    BsLightFixParam()
    {
    }
    virtual ~BsLightFixParam() {} // 0x00285A40 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x00285A1C slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x00285740 slot 0x0C | slot vf_0x0C of oml::framework::Process
    const char* GetName(); // 0x00285A0C slot 0x48

    static const char* s_Name;
};
ASSERT_SIZE(BsLightFixParam, 0x1C0);
