#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"
#include "sead/hostio/seadNode.h"

// the base of the host I/O nodes of the special NPCs (only the vptr; the derived nodes hold the parameters)
// RTTI N7AcNpcSp14AcNpcSpHioNodeE @ 0x008D3EAC
class AcNpcSp::AcNpcSpHioNode : public ::sead::hostio::Node
{
public:
    AcNpcSpHioNode() {}
};
