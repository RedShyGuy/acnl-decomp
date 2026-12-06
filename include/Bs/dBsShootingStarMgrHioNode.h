#pragma once

#include "decomp.h"
#include "sead/hostio/seadNode.h"

// the host I/O node of the shooting stars (an instance in dBsShootingStarMgr.cpp)
// RTTI 24BsShootingStarMgrHioNode @ 0x008CCFDC
// vtable 0x008F785C (vptr 0x008F7864), offset_to_top 0, 1 entries
class BsShootingStarMgrHioNode : public ::sead::hostio::Node
{
public:
    BsShootingStarMgrHioNode() {}
    // (the virtual slot is shared with other nodes)
};
ASSERT_SIZE(BsShootingStarMgrHioNode, 0x4);
