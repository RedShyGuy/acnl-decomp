#pragma once

#include "decomp.h"
#include "sead/hostio/seadNode.h"

// the host I/O node of the particle draw processes (an instance in dBsSeadParticleDrawBase.cpp)
// RTTI 29BsSeadParticleDrawBaseHioNode @ 0x008CD130
// vtable 0x008F82AC (vptr 0x008F82B4), offset_to_top 0, 1 entries
class BsSeadParticleDrawBaseHioNode : public ::sead::hostio::Node
{
public:
    BsSeadParticleDrawBaseHioNode() {}
    // (the virtual slot is shared with other nodes)
};
ASSERT_SIZE(BsSeadParticleDrawBaseHioNode, 0x4);
