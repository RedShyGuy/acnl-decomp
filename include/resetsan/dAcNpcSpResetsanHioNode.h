#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"
#include "Ac/dAcNpcSp_AcNpcSpHioNode.h"

namespace resetsan {
// the host I/O node of Resetti (AcNpcSpResetsan): an instance in dAcNpcSpResetsan.cpp (names are ours)
// RTTI N8resetsan22AcNpcSpResetsanHioNodeE @ 0x008D4090
// vtable 0x0090C1F4 (vptr 0x0090C1FC), offset_to_top 0, 1 entries
class AcNpcSpResetsanHioNode : public ::AcNpcSp::AcNpcSpHioNode
{
public:
    AcNpcSpResetsanHioNode() {}
    // (the code is shared with other nodes)
};
ASSERT_SIZE(AcNpcSpResetsanHioNode, 0x4);
} // namespace resetsan
