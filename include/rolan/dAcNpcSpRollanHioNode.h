#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"
#include "Ac/dAcNpcSp_AcNpcSpHioNode.h"

namespace rolan {
// the host I/O node of Saharah (AcNpcSpRollan): an instance in dAcNpcSpRollan.cpp (names are ours)
// RTTI N5rolan20AcNpcSpRollanHioNodeE @ 0x008D2DD0
// vtable 0x009092DC (vptr 0x009092E4), offset_to_top 0, 1 entries
class AcNpcSpRollanHioNode : public ::AcNpcSp::AcNpcSpHioNode
{
public:
    AcNpcSpRollanHioNode() : m_Unknown4(0) {}
    // (the code is shared with other nodes)

    u8 m_Unknown4; // 0x04 (not read)
};
ASSERT_SIZE(AcNpcSpRollanHioNode, 0x8);
} // namespace rolan
