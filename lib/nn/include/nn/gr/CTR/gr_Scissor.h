#pragma once

#include "decomp.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"

namespace nn {
namespace gr {
namespace CTR {
// member names are ours
class Scissor
{
public:
    // 0x00728118 | nintendogs:bytes [tier B]
    u32* MakeCommand(u32* command) const
    {
        const s32 right = m_X + m_Width - 1;
        const s32 bottom = m_Y + m_Height - 1;
        *command++ = m_IsEnable ? 3 : 0;
        *command++ = PICA_COMMAND_HEADER_SEQUENCE(0x65, 0xF, 2);

        s32 x = m_X;
        if (x < 0) {
            x = 0;
        } else if (x >= m_BufferWidth) {
            x = m_BufferWidth - 1;
        }
        s32 y = m_Y;
        if (y < 0) {
            y = 0;
        } else if (y >= m_BufferHeight) {
            y = m_BufferHeight - 1;
        }
        *command++ = x | (y << 16);
        // (only the left/top corner is clamped to the buffer)
        *command++ = (right < 0) ? 0 : (right | ((bottom < 0 ? 0 : bottom) << 16));
        return command;
    }

    bool m_IsEnable;    // 0x00
    s32 m_X;            // 0x04
    s32 m_Y;            // 0x08
    u32 m_Width;        // 0x0C
    u32 m_Height;       // 0x10
    s32 m_BufferWidth;  // 0x14
    s32 m_BufferHeight; // 0x18
};
ASSERT_SIZE(Scissor, 0x1C);
} // namespace CTR
} // namespace gr
} // namespace nn
