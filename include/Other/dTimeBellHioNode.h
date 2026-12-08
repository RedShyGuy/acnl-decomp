#pragma once

#include "decomp.h"
#include "sead/hostio/seadNode.h"

// the host I/O node of BsTimeBelWindow (the one instance lies between its globals; member names are ours, nothing reads
// them)
// RTTI 15TimeBellHioNode @ 0x008CC178
// vtable 0x008F1FAC (vptr 0x008F1FB4), offset_to_top 0, 1 entries
class TimeBellHioNode : public ::sead::hostio::Node
{
public:
    TimeBellHioNode() : m_Unknown4(3), m_Unknown8(1) {}

    u32 m_Unknown4; // 0x4
    u32 m_Unknown8; // 0x8
};
ASSERT_SIZE(TimeBellHioNode, 0xC);
