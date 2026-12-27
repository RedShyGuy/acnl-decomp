#pragma once

#include "decomp.h"
#include "nn/nstd/nstd_String.h"
#include "nn/gr/CTR/detail/gr_Command.h"
#include "nn/gr/CTR/gr_Types.h"
#include "nn/gx/gx_Api.h"

#include <string.h>

namespace nn {
namespace gr {
namespace CTR {
// The render target: a color and a depth/stencil buffer. The buffer classes are not named in the
// symbols (names are ours), member names are ours.
class FrameBuffer
{
public:
    // bits of the buffer masks
    static const u32 COLOR_BUFFER_BIT = 1;
    static const u32 DEPTH_BUFFER_BIT = 2;
    static const u32 STENCIL_BUFFER_BIT = 4;

    class ColorBuffer
    {
    public:
        explicit ColorBuffer(FrameBuffer* frameBuffer)
            : m_VirtualAddr(0), m_Format(static_cast<PicaDataColor>(0)), m_Unknown5(0), m_Width(240), m_Height(400),
              m_ClearColorR(0.0f), m_ClearColorG(0.0f), m_ClearColorB(0.0f), m_ClearColorA(0.0f), m_FrameBuffer(frameBuffer)
        {
        }
        // copies all but the frame buffer it belongs to (inline in sead::FrameBufferCtr)
        ColorBuffer& operator=(const ColorBuffer& other)
        {
            m_VirtualAddr = other.m_VirtualAddr;
            m_Format = other.m_Format;
            m_Unknown5 = other.m_Unknown5;
            m_Width = other.m_Width;
            m_Height = other.m_Height;
            nnnstdMemCpy(&m_ClearColorR, &other.m_ClearColorR, sizeof(f32) * 4);
            return *this;
        }

        u32 m_VirtualAddr;          // 0x00
        PicaDataColor m_Format;     // 0x04
        u8 m_Unknown5;              // 0x05
        u32 m_Width;                // 0x08
        u32 m_Height;               // 0x0C
        f32 m_ClearColorR;          // 0x10
        f32 m_ClearColorG;          // 0x14
        f32 m_ClearColorB;          // 0x18
        f32 m_ClearColorA;          // 0x1C
        FrameBuffer* m_FrameBuffer; // 0x20
    };

    class DepthStencilBuffer
    {
    public:
        explicit DepthStencilBuffer(FrameBuffer* frameBuffer)
            : m_VirtualAddr(0), m_Format(static_cast<PicaDataDepth>(3)), m_Width(240), m_Height(400), m_ClearDepth(1.0f),
              m_ClearStencil(0), m_FrameBuffer(frameBuffer)
        {
        }
        // copies all but the frame buffer it belongs to
        DepthStencilBuffer& operator=(const DepthStencilBuffer& other)
        {
            m_VirtualAddr = other.m_VirtualAddr;
            m_Format = other.m_Format;
            m_Width = other.m_Width;
            m_Height = other.m_Height;
            m_ClearDepth = other.m_ClearDepth;
            m_ClearStencil = other.m_ClearStencil;
            return *this;
        }

        u32 m_VirtualAddr;          // 0x00
        PicaDataDepth m_Format;     // 0x04
        u32 m_Width;                // 0x08
        u32 m_Height;               // 0x0C
        f32 m_ClearDepth;           // 0x10
        u8 m_ClearStencil;          // 0x14
        FrameBuffer* m_FrameBuffer; // 0x18
    };

    FrameBuffer(); // 0x00123B90 | fefates:bytes [tier B]
    FrameBuffer& operator=(const FrameBuffer& other)
    {
        m_ColorBuffer = other.m_ColorBuffer;
        m_DepthStencilBuffer = other.m_DepthStencilBuffer;
        m_Width = other.m_Width;
        m_Height = other.m_Height;
        return *this;
    }

    u32* MakeCommand(u32* command, u32 bufferMask, bool isFlush) const; // 0x00726A44 | nintendogs:callseq-callee [confirmed by fefates, mk7dlp] [tier A]
    // 0x00726BB0 | fefates:bytes [tier B]
    void MakeClearRequest(u32 bufferMask, bool isSplitDrawCmdlist) const
    {
        u32 colorSize = 0;
        u32 colorWidth = 0;
        u32 colorValue = 0;
        if (bufferMask & COLOR_BUFFER_BIT) {
            const u8 r = detail::Float32ToUnsignedByte(m_ColorBuffer.m_ClearColorR);
            const u8 g = detail::Float32ToUnsignedByte(m_ColorBuffer.m_ClearColorG);
            const u8 b = detail::Float32ToUnsignedByte(m_ColorBuffer.m_ClearColorB);
            const u32 pixelCount = m_ColorBuffer.m_Width * m_ColorBuffer.m_Height;
            switch (m_ColorBuffer.m_Format) {
            case 0: // RGBA8
                colorValue = (r << 24) | (g << 16) | (b << 8) | detail::Float32ToUnsignedByte(m_ColorBuffer.m_ClearColorA);
                colorWidth = 32;
                colorSize = pixelCount * 4;
                break;
            case 2: // RGB5A1
                colorValue = ((r >> 3) << 11) | ((g >> 3) << 6) | ((b >> 3) << 1)
                    | (detail::Float32ToUnsignedByte(m_ColorBuffer.m_ClearColorA) > 127 ? 1 : 0);
                colorWidth = 16;
                colorSize = pixelCount * 2;
                break;
            case 3: // RGB565
                colorValue = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
                colorWidth = 16;
                colorSize = pixelCount * 2;
                break;
            case 4: // RGBA4
                colorValue = ((r >> 4) << 12) | ((g >> 4) << 8) | ((b >> 4) << 4)
                    | (detail::Float32ToUnsignedByte(m_ColorBuffer.m_ClearColorA) >> 4);
                colorWidth = 16;
                colorSize = pixelCount * 2;
                break;
            }
        }

        u32 depthSize = 0;
        u32 depthWidth = 0;
        u32 depthValue = 0;
        if (bufferMask & (DEPTH_BUFFER_BIT | STENCIL_BUFFER_BIT)) {
            // the clear depth goes through an integer here (original behavior)
            f32 clearDepth = static_cast<f32>(static_cast<u32>(m_DepthStencilBuffer.m_ClearDepth));
            if (clearDepth > 1.0f) {
                clearDepth = 1.0f;
            }
            depthValue = static_cast<u32>(clearDepth);
            const u32 pixelCount = m_DepthStencilBuffer.m_Width * m_DepthStencilBuffer.m_Height;
            switch (m_DepthStencilBuffer.m_Format) {
            case 3: // D24S8
                depthSize = pixelCount * 4;
                depthValue = detail::Float32ToUnsignedFix24(static_cast<f32>(depthValue)) | (m_DepthStencilBuffer.m_ClearStencil << 24);
                depthWidth = 32;
                break;
            case 0: // D16
                depthSize = pixelCount * 2;
                depthValue = detail::Float32ToUnsignedFix16(static_cast<f32>(depthValue));
                depthWidth = 16;
                break;
            case 2: // D24
                depthSize = pixelCount * 3;
                depthValue = detail::Float32ToUnsignedFix24(static_cast<f32>(depthValue));
                depthWidth = 24;
                break;
            }
        }

        if (bufferMask & (COLOR_BUFFER_BIT | DEPTH_BUFFER_BIT)) {
            if (isSplitDrawCmdlist) {
                nngxSplitDrawCmdlist();
            }
            nngxAddMemoryFillCommand((bufferMask & COLOR_BUFFER_BIT) ? m_ColorBuffer.m_VirtualAddr : 0, colorSize, colorValue,
                                     colorWidth,
                                     (bufferMask & (DEPTH_BUFFER_BIT | STENCIL_BUFFER_BIT)) ? m_DepthStencilBuffer.m_VirtualAddr : 0,
                                     depthSize, depthValue, depthWidth);
        }
    }

    ColorBuffer m_ColorBuffer;                  // 0x00
    DepthStencilBuffer m_DepthStencilBuffer;    // 0x24
    u32 m_Width;                                // 0x40
    u32 m_Height;                               // 0x44
};
ASSERT_SIZE(FrameBuffer::ColorBuffer, 0x24);
ASSERT_SIZE(FrameBuffer::DepthStencilBuffer, 0x1C);
ASSERT_SIZE(FrameBuffer, 0x48);
} // namespace CTR
} // namespace gr
} // namespace nn
