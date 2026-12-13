#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"
#include "Ac/dAcNpcSp_AcNpcSpHioNode.h"
#include "nn/math/math_Vector3.h"

namespace maiko {
// the host I/O node of Katie (AcNpcSpMaiko): an instance in dAcNpcSpMaiko.cpp holds her parameters (names are ours)
// RTTI N5maiko19AcNpcSpMaikoHioNodeE @ 0x008D2CEC
// vtable 0x00909168 (vptr 0x00909170), offset_to_top 0, 1 entries
class AcNpcSpMaikoHioNode : public ::AcNpcSp::AcNpcSpHioNode
{
public:
    AcNpcSpMaikoHioNode()
        : m_Unknown4(0), m_Unknown5(0), m_Unknown6(0), m_Unknown7(0), m_Unknown8(140.0f), m_UnknownC(55),
          m_TicketOffset(0.0f, 0.0f, 64.0f)
    {
    }
    // (the code is shared with other nodes)

    u8 m_Unknown4;                 // 0x04 (not read)
    u8 m_Unknown5;                 // 0x05
    u8 m_Unknown6;                 // 0x06
    u8 m_Unknown7;                 // 0x07
    f32 m_Unknown8;                // 0x08 (140; not read, UpdateStateFollow has the same value as a literal)
    u32 m_UnknownC;                // 0x0C (55; not read)
    nn::math::VEC3 m_TicketOffset; // 0x10 where the ticket falls, from the train + stage::detail::s_NpcPosition3
};
ASSERT_OFFSET(AcNpcSpMaikoHioNode, m_TicketOffset, 0x10);
ASSERT_SIZE(AcNpcSpMaikoHioNode, 0x1C);
} // namespace maiko
