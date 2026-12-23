// GSPGPU_FlushDataCache (file name is ours). It was a file of its own: it calls GetGpuIpc instead of inlining it
// (so it was not next to it in CTR_Api.cpp), and nngxlowFlushDataCache and nngxUpdateBuffer call it instead of
// inlining it.
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nn/gxlow/CTR/detail/detail_Api.h"
#include "nn/gxlow/CTR/gxlow_Gpu.h"

// 0x00136EF0
nn::Result GSPGPU_FlushDataCache(unsigned address, unsigned size)
{
    return nn::gxlow::CTR::detail::GetGpuIpc()->FlushDataCache(nn::PSEUDO_HANDLE_CURRENT_PROCESS, address, size);
}
