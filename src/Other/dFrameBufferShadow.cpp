#include "Other/dFrameBufferShadow.h"
#include "nn/gr/CTR/detail/gr_Command.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"
#include "nn/gr/CTR/gr_Registers.h"
#include "Other/dGrShader.h"
#include "sead/seadCommandBufferCtr.h"
#include <string.h>


namespace {
// the frame buffer access of the map: color read and written (all four components), no depth
const u32 COLOR_ACCESS_ALL = 0xF;
const u32 DEPTH_ACCESS_NONE = 0;
// the color buffer of the frame buffer
const u32 COLOR_BUFFER = 1;
} // namespace

// 0x002CDDAC (name is ours)
FrameBufferShadow::FrameBufferShadow(const nn::gr::CTR::FrameBuffer& frameBuffer,
                                     const nn::gr::CTR::BindSymbolVSFloat& colorSymbol,
                                     const nn::gr::CTR::RenderState& renderState, f32 width, f32 height)
    : FrameBufferCtr(frameBuffer, sead::Vector2<f32>(width, height), 0.0f, 0.0f, width, height)
{
    memcpy(&m_ColorSymbol, &colorSymbol, sizeof(m_ColorSymbol));
    memcpy(&m_RenderState, &renderState, sizeof(m_RenderState));
    // the first stage takes the primary color
    m_Combiner.m_Stages[0].m_Rgb.m_Source[0] = 0;
    m_Combiner.m_Stages[0].m_Alpha.m_Source[0] = 0;
}

// 0x002CDF34 slot 0x08
// 0x002CDF18 (deleting dtor)
FrameBufferShadow::~FrameBufferShadow()
{
    // (only the members and the bases are destroyed)
}

// 0x0071FC04 slot 0x1C | slot vf_0x1C of sead::FrameBuffer
void FrameBufferShadow::bindImpl_() const
{
    // 0x009C8990 (guard 0x009539D4)
    static const f32 s_White[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    const nn::gr::CTR::FrameBuffer& bound = s_BoundGrFrameBuffer;
    if (bound.m_ColorBuffer.m_VirtualAddr == mGrFrameBuffer.m_ColorBuffer.m_VirtualAddr &&
        bound.m_ColorBuffer.m_Format == mGrFrameBuffer.m_ColorBuffer.m_Format &&
        bound.m_ColorBuffer.m_Unknown5 == mGrFrameBuffer.m_ColorBuffer.m_Unknown5 &&
        bound.m_ColorBuffer.m_Width == mGrFrameBuffer.m_ColorBuffer.m_Width &&
        bound.m_ColorBuffer.m_Height == mGrFrameBuffer.m_ColorBuffer.m_Height &&
        bound.m_DepthStencilBuffer.m_VirtualAddr == mGrFrameBuffer.m_DepthStencilBuffer.m_VirtualAddr &&
        bound.m_DepthStencilBuffer.m_Format == mGrFrameBuffer.m_DepthStencilBuffer.m_Format &&
        bound.m_DepthStencilBuffer.m_Width == mGrFrameBuffer.m_DepthStencilBuffer.m_Width &&
        bound.m_DepthStencilBuffer.m_Height == mGrFrameBuffer.m_DepthStencilBuffer.m_Height &&
        bound.m_Width == mGrFrameBuffer.m_Width && bound.m_Height == mGrFrameBuffer.m_Height) {
        return;
    }
    u32* command = sead::getCurrentCommand();
    u32* start = command;
    command = mGrFrameBuffer.MakeCommand(command, COLOR_BUFFER, true);
    command = GrShader::PutVectorUniform(command, &m_ColorSymbol, s_White);
    command = m_RenderState.MakeCommand(command, true);
    *command++ = COLOR_ACCESS_ALL;
    *command++ = PICA_COMMAND_HEADER(REG_COLORBUFFER_READING);
    *command++ = COLOR_ACCESS_ALL;
    *command++ = PICA_COMMAND_HEADER(REG_COLORBUFFER_WRITING);
    *command++ = DEPTH_ACCESS_NONE;
    *command++ = PICA_COMMAND_HEADER(REG_DEPTHBUFFER_READING);
    *command++ = DEPTH_ACCESS_NONE;
    *command++ = PICA_COMMAND_HEADER(REG_DEPTHBUFFER_WRITING);
    command = m_Combiner.MakeCommand(command);
    sead::moveCommandBufferPointer(start, command);
    s_BoundGrFrameBuffer = mGrFrameBuffer;
}
