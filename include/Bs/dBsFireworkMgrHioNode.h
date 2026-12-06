#pragma once

#include "decomp.h"
#include "sead/hostio/seadNode.h"

// the host I/O node of the fireworks (an instance in dBsFireworkMgr.cpp)
// RTTI 20BsFireworkMgrHioNode @ 0x008CCA94
// vtable 0x008F538C (vptr 0x008F5394), offset_to_top 0, 1 entries
class BsFireworkMgrHioNode : public ::sead::hostio::Node
{
public:
    BsFireworkMgrHioNode() {}
    // (the virtual slot is shared with other nodes)
};
ASSERT_SIZE(BsFireworkMgrHioNode, 0x4);
