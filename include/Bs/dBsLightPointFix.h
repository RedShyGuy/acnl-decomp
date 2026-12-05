#pragma once

#include "decomp.h"
#include "Bs/dBsLightPointBase.h"

// The point light of the stages with a point light file ("Light/<stage>.bltpp", on the Camping Grounds in the season of the igloo
// "Light/Igloo.bltpp"; host I/O name "固定ポイントライト"). BsLightMgr creates it only if the file exists.
// RTTI 15BsLightPointFix @ 0x008CBEFC
// vtable 0x008F12E0 (vptr 0x008F12E8), offset_to_top 0, 20 entries
class BsLightPointFix : public ::BsLightPointBase
{
public:
    virtual ~BsLightPointFix(); // 0x00285BDC slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x00285BB0 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x00285A60 slot 0x0C | slot vf_0x0C of oml::framework::Process
    const char* GetName() override; // 0x00285BA0 slot 0x48

    static const char* s_Name;
    static const BsLightPointParam s_DefaultParam;
};
ASSERT_SIZE(BsLightPointFix, 0x248);
