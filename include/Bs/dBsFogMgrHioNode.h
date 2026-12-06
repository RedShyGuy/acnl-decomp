#pragma once

#include "decomp.h"
#include "sead/hostio/seadNode.h"

// the host I/O node of the fog (an instance in dBsFogMgr.cpp)
// RTTI 15BsFogMgrHioNode @ 0x008CBEE4
// vtable 0x008F1278 (vptr 0x008F1280), offset_to_top 0, 1 entries
class BsFogMgrHioNode : public ::sead::hostio::Node
{
public:
    BsFogMgrHioNode() {}
    // (the virtual slot is shared with other nodes)
};
ASSERT_SIZE(BsFogMgrHioNode, 0x4);
