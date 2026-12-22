#include "nn/gr/CTR/gr_FrameBuffer.h"
#include "nn/gr/CTR/detail/gr_Command.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"
#include "nn/gx/gx_Api.h"
#include "nn/gxlow/CTR/CTR_Api.h"

namespace nn {
namespace gr {
namespace CTR {

namespace {
inline u32* MakeFlushCommand(u32* command)
{
    *command++ = 1;
    *command++ = PICA_COMMAND_HEADER(0x111);
    *command++ = 1;
    *command++ = PICA_COMMAND_HEADER(0x110);
    return command;
}
} // namespace

// 0x00123B90 | fefates:bytes [tier B]
nn::gr::CTR::FrameBuffer::FrameBuffer() : m_ColorBuffer(this), m_DepthStencilBuffer(this), m_Width(240), m_Height(400)
{
}

// 0x00726A44 | nintendogs:callseq-callee [confirmed by fefates, mk7dlp] [tier A]
u32* nn::gr::CTR::FrameBuffer::MakeCommand(u32* command, u32 bufferMask, bool isFlush) const
{
    if (isFlush) {
        command = MakeFlushCommand(command);
    }
    if (bufferMask & COLOR_BUFFER_BIT) {
        // RGBA8 has 32 bit pixels, the other formats 16 bit
        *command++ = (m_ColorBuffer.m_Format == 0 ? 2 : 0) | (m_ColorBuffer.m_Format << 16);
        *command++ = PICA_COMMAND_HEADER(0x117);
        *command++ = nngxGetPhysicalAddr(m_ColorBuffer.m_VirtualAddr) >> 3;
        *command++ = PICA_COMMAND_HEADER(0x11D);
    }
    if (bufferMask & (DEPTH_BUFFER_BIT | STENCIL_BUFFER_BIT)) {
        *command++ = m_DepthStencilBuffer.m_Format;
        *command++ = PICA_COMMAND_HEADER(0x116);
        *command++ = nngxGetPhysicalAddr(m_DepthStencilBuffer.m_VirtualAddr) >> 3;
        *command++ = PICA_COMMAND_HEADER(0x11C);
    }
    *command++ = m_Width | ((m_Height - 1) << 12) | 0x01000000;
    *command++ = PICA_COMMAND_HEADER(0x11E);
    *command++ = m_Width | ((m_Height - 1) << 12) | 0x01000000;
    *command++ = PICA_COMMAND_HEADER(0x6E);
    return MakeFlushCommand(command);
}

} // namespace CTR
} // namespace gr
} // namespace nn
