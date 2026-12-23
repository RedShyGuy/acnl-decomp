// the C interface of gxlow (file name is ours). It was a file of its own: the original calls the
// functions of gxlow from here and does not inline them, and armlink put each of these functions right
// in front of the one it calls, so most are only a nop that falls into it.
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nn/gxlow/CTR/detail/detail_Api.h"
#include "nn/gxlow/CTR/gxlow_Gpu.h"
#include "nn/svc/svc_Api.h"

// 0x00128424
s64 nngxlowGetSystemTick()
{
    return svcGetSystemTick();
}

// 0x0012AAE4
nn::Result GSPGPU_WriteHWRegs(unsigned regAddress, const void* data, unsigned size)
{
    return nn::gxlow::CTR::WriteHWRegs(regAddress, data, size);
}

// 0x00131168 (name is ours, after GSPGPU_WriteHWRegs)
nn::Result GSPGPU_ReadHWRegs(unsigned regAddress, void* data, unsigned size)
{
    return nn::gxlow::CTR::ReadHWRegs(regAddress, data, size);
}

// 0x0012AB10
void nngxlowYieldThread()
{
    nn::gxlow::CTR::YieldThread();
}

// 0x0012AC08
nn::Result nngxlowWriteHWRegsWithMask(unsigned regAddress, const void* data, const void* mask, unsigned size)
{
    return nn::gxlow::CTR::WriteHWRegsWithMask(regAddress, data, mask, size);
}

// 0x0012AC3C
bool nngxlowIsFirstInitialization()
{
    return nn::gxlow::CTR::IsFirstInitialization();
}

// 0x0012AC54
void (*nngxlowRegisterInterruptHandler(void (*handler)(), nngxlowInterrupt interrupt))()
{
    return nn::gxlow::CTR::RegisterInterruptHandler(handler, interrupt);
}

// 0x0012ACA0
u32 nngxlowGetNumSpeculativeRequests()
{
    return nn::gxlow::CTR::GetNumSpeculativeRequests();
}

// 0x00131624
void nngxlowLock()
{
    nn::gxlow::CTR::Lock();
}

// 0x00131634
void nngxlowUnlock()
{
    nn::gxlow::CTR::Unlock();
}

// 0x00136EEC
nn::Result nngxlowFlushDataCache(unsigned address, unsigned size)
{
    return GSPGPU_FlushDataCache(address, size);
}

// 0x0014276C (name is ours, after nngxlowFlushDataCache)
nn::Result nngxlowStoreDataCache(unsigned address, unsigned size)
{
    return nn::gxlow::CTR::StoreDataCache(address, size);
}

// 0x00140C50
uptr nngxlowGetPhysicalAddr(unsigned int address)
{
    return nn::gxlow::CTR::GetPhysicalAddr(address);
}

// 0x00143B68
uptr nngxGetPhysicalAddr(unsigned int address)
{
    return nn::gxlow::CTR::GetPhysicalAddr(address);
}

// 0x0047F6FC
bool nngxlowIsSwapPending(int screen)
{
    return nn::gxlow::CTR::IsSwapPending(screen);
}

// 0x007B2AE4
void nngxlowSetBufferSwap(int screen, int activeFramebuffer, void* left, void* right, unsigned int stride, unsigned int format, unsigned int select)
{
    nn::gxlow::CTR::SetBufferSwap(screen, activeFramebuffer, left, right, stride, format, select);
}
