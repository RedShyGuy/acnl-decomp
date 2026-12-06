#pragma once

#include "decomp.h"
#include "sead/hostio/seadNode.h"

// the host I/O node of the thunder (an instance in dBsThunderMgr.cpp)
// RTTI 19BsThunderMgrHioNode @ 0x008CC9B8
// vtable 0x008F4F4C (vptr 0x008F4F54), offset_to_top 0, 1 entries
class BsThunderMgrHioNode : public ::sead::hostio::Node
{
public:
    BsThunderMgrHioNode() {}
    // (the virtual slot is shared with other nodes)
};
ASSERT_SIZE(BsThunderMgrHioNode, 0x4);
