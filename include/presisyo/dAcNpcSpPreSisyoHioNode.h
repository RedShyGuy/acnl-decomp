#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"
#include "Ac/dAcNpcSp_AcNpcSpHioNode.h"

namespace presisyo {
// the host I/O node of Shrunk before Club LOL (AcNpcSpPreSisyo): an instance in dAcNpcSpPreSisyo.cpp (names are ours)
// RTTI N8presisyo22AcNpcSpPreSisyoHioNodeE @ 0x008D406C
// vtable 0x0090C130 (vptr 0x0090C138), offset_to_top 0, 1 entries
class AcNpcSpPreSisyoHioNode : public ::AcNpcSp::AcNpcSpHioNode
{
public:
    AcNpcSpPreSisyoHioNode() {}
    // (the code is shared with other nodes)
};
ASSERT_SIZE(AcNpcSpPreSisyoHioNode, 0x4);
} // namespace presisyo
