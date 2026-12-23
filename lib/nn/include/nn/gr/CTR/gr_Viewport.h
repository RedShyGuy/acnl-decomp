#pragma once

#include "decomp.h"
#include "nn/gr/CTR/CTR_Api.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"

namespace nn {
namespace gr {
namespace CTR {
// member names are ours
class Viewport
{
public:
    // 0x00728B2C | nintendogs:bytes [tier B]
    u32* MakeCommand(u32* command) const
    {
        *command++ = Float32ToFloat24(static_cast<f32>(m_Width) * 0.5f);
        *command++ = PICA_COMMAND_HEADER_MASK(0x41, 0x7);
        *command++ = detail::Float32ToFloat31(2.0f / static_cast<f32>(m_Width)) << 1;
        *command++ = PICA_COMMAND_HEADER(0x42);
        *command++ = Float32ToFloat24(static_cast<f32>(m_Height) * 0.5f);
        *command++ = PICA_COMMAND_HEADER_MASK(0x43, 0x7);
        *command++ = detail::Float32ToFloat31(2.0f / static_cast<f32>(m_Height)) << 1;
        *command++ = PICA_COMMAND_HEADER(0x44);
        *command++ = m_X | (m_Y << 16);
        *command++ = PICA_COMMAND_HEADER(0x68);
        return command;
    }

    s32 m_X;        // 0x00
    s32 m_Y;        // 0x04
    u32 m_Width;    // 0x08
    u32 m_Height;   // 0x0C
};
ASSERT_SIZE(Viewport, 0x10);
} // namespace CTR
} // namespace gr
} // namespace nn
