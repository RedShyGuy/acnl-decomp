#pragma once

#include "decomp.h"
#include "Bs/dBsLightMgr.h"
#include "sead/hostio/seadNode.h"

// RTTI N10BsLightMgr15LightMgrHioNodeE @ 0x008CD814
// vtable 0x008FA958 (vptr 0x008FA960), offset_to_top 0, 1 entries
class BsLightMgr::LightMgrHioNode : public ::sead::hostio::Node
{
public:
    LightMgrHioNode() {}
    // (the code is shared with other nodes)
};
ASSERT_SIZE(BsLightMgr::LightMgrHioNode, 0x4);
