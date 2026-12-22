// The requests for the command queue of the GSP (file name is ours)
#include <string.h>
#include "nn/gxlow/CTR/detail/detail_Api.h"
#include "nn/gxlow/CTR/gxlow_InterruptReceiver.h"

namespace nn {
namespace gxlow {
namespace CTR {
namespace {
// the GPU memory as the process sees it and its physical address
const uptr VRAM_ADDRESS = 0x1F000000;
const size_t VRAM_SIZE = 0x00600000;

inline nn::Result Enqueue(const detail::CmdReq& request)
{
    return detail::GetInterruptReceiver()->m_CmdReqQueue.TryEnqueue(&request);
}

inline bit32 MakeSize(u16 width, u16 height)
{
    return width | (height << 16);
}
} // namespace

using namespace detail;

namespace {
// (0x008B3F58 and 0x008B3F5C are copies of PSEUDO_HANDLE_CURRENT_PROCESS in other files of the original)
// the template of the requests (bytes 1 and 3 are 1)
// 0x008C23D0
const detail::CmdReq DEFAULT_CMD_REQ = {0, 1, 0, 1, {0, 0, 0, 0, 0, 0, 0}};
} // namespace

namespace detail {
// The globals of gxlow_Management.cpp (external: nothing in ACNL writes some of them, but the
// original reads them every time)
// what CmdReq::flags of the requests is (except cache flushes)
// 0x0097FA58
u8 s_CmdReqFlags = 1;
// 0x0097FA5C
const detail::CmdReq* s_pDefaultCmdReq = &DEFAULT_CMD_REQ;
} // namespace detail

// 0x00136D9C | nintendogs:bytes [tier A]
void RequestDma(void* pDst, const void* pSrc, unsigned size, bool isFlushed, bool isOnlyToVram)
{
    if (isOnlyToVram && !(reinterpret_cast<uptr>(pDst) - VRAM_ADDRESS < VRAM_SIZE)) {
        return;
    }
    detail::CmdReq request = *s_pDefaultCmdReq;
    request.id = detail::CMD_REQ_REQUEST_DMA;
    request.flags = s_CmdReqFlags;
    request.params[0] = reinterpret_cast<uptr>(pSrc);
    request.params[1] = reinterpret_cast<uptr>(pDst);
    request.params[2] = size;
    request.params[6] = isFlushed;
    Enqueue(request);
}

// 0x00136E7C | nintendogs:bytes [tier A]
nn::Result SetMemoryFill(void* start0, void* end0, unsigned value0, unsigned control0, void* start1, void* end1, unsigned value1, unsigned control1)
{
    detail::CmdReq request = *s_pDefaultCmdReq;
    request.id = detail::CMD_REQ_MEMORY_FILL;
    request.flags = s_CmdReqFlags;
    request.params[0] = reinterpret_cast<uptr>(start0);
    request.params[1] = value0;
    request.params[2] = reinterpret_cast<uptr>(end0);
    request.params[3] = reinterpret_cast<uptr>(start1);
    request.params[4] = value1;
    request.params[5] = reinterpret_cast<uptr>(end1);
    // the controls as the two halves of the last parameter
    u16 controls[2] = {static_cast<u16>(control0), static_cast<u16>(control1)};
    memcpy(&request.params[6], controls, sizeof(controls));
    return Enqueue(request);
}

// 0x00136F24 | nintendogs:bytes [tier A]
nn::Result SetCommandlist(void* buffer, unsigned size, bool isFlushed, bool updatesGasAdditiveBlend)
{
    nn::Result result;
    if (isFlushed) {
        detail::CmdReq request = *s_pDefaultCmdReq;
        request.id = detail::CMD_REQ_FLUSH_CACHE_REGIONS;
        request.flags = 0;
        request.params[0] = reinterpret_cast<uptr>(buffer);
        request.params[1] = size;
        result = Enqueue(request);
    }
    if (result.IsFailure()) {
        return result;
    }
    detail::CmdReq request = *s_pDefaultCmdReq;
    request.id = detail::CMD_REQ_SET_COMMAND_LIST;
    request.flags = s_CmdReqFlags;
    request.params[0] = reinterpret_cast<uptr>(buffer);
    request.params[1] = size;
    request.params[2] = updatesGasAdditiveBlend;
    request.params[6] = 0;
    return Enqueue(request);
}

// 0x00136FF0 | nintendogs:bytes [tier A]
nn::Result SetTextureCopy(void* src, void* dst, unsigned size, unsigned short srcLineWidth, unsigned short srcGap, unsigned short dstLineWidth,
                          unsigned short dstGap, unsigned flags)
{
    detail::CmdReq request = *s_pDefaultCmdReq;
    request.id = detail::CMD_REQ_TEXTURE_COPY;
    request.flags = s_CmdReqFlags;
    request.params[0] = reinterpret_cast<uptr>(src);
    request.params[1] = reinterpret_cast<uptr>(dst);
    request.params[2] = size;
    request.params[3] = MakeSize(srcLineWidth, srcGap);
    request.params[4] = MakeSize(dstLineWidth, dstGap);
    request.params[5] = flags;
    return Enqueue(request);
}

// 0x001371AC | nintendogs:bytes [tier A]
nn::Result SetDisplayTransfer(void* src, unsigned short srcWidth, unsigned short srcHeight, void* dst, unsigned short dstWidth, unsigned short dstHeight,
                              unsigned flags)
{
    detail::CmdReq request = *s_pDefaultCmdReq;
    request.id = detail::CMD_REQ_DISPLAY_TRANSFER;
    request.flags = s_CmdReqFlags;
    request.params[0] = reinterpret_cast<uptr>(src);
    request.params[1] = reinterpret_cast<uptr>(dst);
    request.params[2] = MakeSize(srcWidth, srcHeight);
    request.params[3] = MakeSize(dstWidth, dstHeight);
    request.params[4] = flags;
    return Enqueue(request);
}
} // namespace CTR
} // namespace gxlow
} // namespace nn
