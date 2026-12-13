#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"
#include "Ac/dAcNpcSp_AcNpcSpHioNode.h"

namespace honma {
// the host I/O node of Lyle (AcNpcSpHonma): an instance in dAcNpcSpHonma.cpp (names are ours)
// RTTI N5honma19AcNpcSpHonmaHioNodeE @ 0x008D2A5C
// vtable 0x00908E7C (vptr 0x00908E84), offset_to_top 0, 1 entries
class AcNpcSpHonmaHioNode : public ::AcNpcSp::AcNpcSpHioNode
{
public:
    AcNpcSpHonmaHioNode() : m_Unknown4(0), m_Unknown5(0), m_Unknown8(0) {}
    // (the code is shared with other nodes)

    u8 m_Unknown4;  // 0x04 (not read)
    u8 m_Unknown5;  // 0x05 (not read)
    u32 m_Unknown8; // 0x08 (not read)
};
ASSERT_SIZE(AcNpcSpHonmaHioNode, 0xC);
} // namespace honma
