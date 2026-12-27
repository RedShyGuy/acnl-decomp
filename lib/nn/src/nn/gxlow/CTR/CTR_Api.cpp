// gxlow_Management.cpp (static initializer __sti___20_gxlow_Management_cpp at 0x0079B5C4: s_Lock,
// s_Lock2 and the handles) with the request functions of the command queue
#include "nn/gxlow/CTR/CTR_Api.h"
#include <string.h>
#include "nn/gxlow/CTR/gxlow_Gpu.h"
#include "nn/gxlow/CTR/gxlow_InterruptReceiver.h"
#include "nn/os/CTR/CTR_Api.h"
#include "nn/os/CTR/MPCore/MPCore_Api.h"
#include "nn/os/os_Atomic.h"
#include "nn/pl/CTR/CTR_Api.h"
#include "nn/srv/srv_Api.h"

namespace nn {
namespace gxlow {
namespace CTR {
namespace {
// the GPU memory as the process sees it and its physical address
const uptr VRAM_ADDRESS = 0x1F000000;
const size_t VRAM_SIZE = 0x00600000;
const uptr VRAM_PHYSICAL_ADDRESS = 0x18000000;
// the shared font: mapped either at 0x18000000.. or ..0x30000000 and above
const uptr SHARED_FONT_HIGH_ADDRESS = 0x30000000;
const uptr SHARED_FONT_HIGH_OFFSET = 0x10000000;
const uptr SHARED_FONT_LOW_OFFSET = 0x0C000000;
// 0x008B3F54
const nn::HandleValue INVALID_HANDLE = {0};
// 0x00AE95D4
nn::os::CriticalSection s_Lock((nn::os::CriticalSection::InitializeTag()));
// (not used in nn::gxlow)
// 0x00AE95E0
nn::os::CriticalSection s_Lock2((nn::os::CriticalSection::InitializeTag()));
// the memory of the InterruptReceiver (constructed in Initialize)
// 0x0094CC40
u64 s_InterruptReceiverStorage[sizeof(nn::gxlow::CTR::InterruptReceiver) / sizeof(u64)];
} // namespace

namespace detail {
// 0x0097E8C0
bool s_IsInitialized = false;
// 0x0097E8C1
bool s_IsAppletMode = false;
// 0x0097E8C2
bool s_IsFatalErrMode = false;
// 0x0097E8C3
bool s_IsSrvInitialized = false;
// 0x0097E8C4
const char* s_GpuServiceName = "gsp::Gpu";
// 0x0097E8C8
const char* s_LcdServiceName = "gsp::Lcd";
// 0x0097E8CC
u32 s_NumSpeculativeRequests = 3;
// 0x0097E8D0
nn::Handle s_Session;
// 0x0097E8D4
nn::gxlow::CTR::Gpu s_Gpu;
// (not used in nn::gxlow)
// 0x0097E8D8
nn::Handle s_LcdSession;
// 0x0097E8DC
nn::gxlow::CTR::InterruptReceiver* s_pInterruptReceiver;

// 0x0012ACB4 | nintendogs:callgraph [tier A]
bool IsAppletMode()
{
    return s_IsAppletMode;
}

// 0x00131194 | nintendogs:callgraph [tier A]
bool IsInitialized()
{
    return s_IsInitialized;
}

// 0x001372BC | nintendogs:callgraph [tier C]
bool IsFatalErrMode()
{
    return s_IsFatalErrMode;
}

// 0x001372CC | nintendogs:callgraph [tier A]
nn::gxlow::CTR::InterruptReceiver* GetInterruptReceiver()
{
    return s_pInterruptReceiver;
}

// 0x001372DC | nintendogs:callgraph [tier A]
nn::gxlow::CTR::Gpu* GetGpuIpc()
{
    return &s_Gpu;
}
} // namespace detail

using namespace detail;

// 0x001200F8 | fefates:callgraph [tier C]
void SetAppletMode()
{
    s_IsAppletMode = true;
}

// 0x001247D8 | nintendogs:bytes [tier A]
void StartLcdDisplay()
{
    if (s_IsInitialized) {
        s_Gpu.SetLcdForceBlack(false);
    }
}

// 0x0012A9E0 | mk7dlp:callseq [tier A]
void Initialize()
{
    s_Lock.Enter();
    if (s_IsInitialized) {
        s_Lock.Exit();
        return;
    }
    s_IsInitialized = true;
    if (!s_IsSrvInitialized) {
        nn::srv::Initialize();
        s_IsSrvInitialized = true;
    }
    nn::srv::GetServiceHandle(&s_Session, s_GpuServiceName, strlen(s_GpuServiceName), 0);
    s_Gpu.m_Session = s_Session;
    s_Gpu.AcquireRight(PSEUDO_HANDLE_CURRENT_PROCESS, s_IsFatalErrMode);
    s_pInterruptReceiver = new (s_InterruptReceiverStorage) InterruptReceiver;
    s_pInterruptReceiver->Initialize();
    s_Lock.Exit();
}

// 0x0012AB14 (name is ours)
void YieldThread()
{
    s_pInterruptReceiver->WaitAnyHandlerDone();
}

// 0x0012AC40 (name is ours)
bool IsFirstInitialization()
{
    return s_pInterruptReceiver->m_IsFirstInitialization;
}

// 0x0012AC58 | nintendogs:bytes [tier A]
void (*RegisterInterruptHandler(void (*handler)(), nngxlowInterrupt interrupt))()
{
    InterruptReceiver* receiver = s_pInterruptReceiver;
    if (interrupt >= NN_GXLOW_INTERRUPT_MAX) {
        return 0;
    }
    nn::os::CriticalSection::ScopedLock lock(receiver->m_Lock);
    InterruptReceiver::Handler old = receiver->m_Handlers[interrupt];
    receiver->m_Handlers[interrupt] = handler;
    return old;
}

// 0x0012ACA4 (name is ours)
u32 GetNumSpeculativeRequests()
{
    return s_NumSpeculativeRequests;
}

// 0x001311A4 | fefates:bytes [tier B]
void StopLcdDisplay()
{
    if (s_IsInitialized) {
        s_Gpu.SetLcdForceBlack(true);
        return;
    }
    // without the library: a session just for this
    s_Lock.Enter();
    nn::srv::GetServiceHandle(&s_Session, s_GpuServiceName, strlen(s_GpuServiceName), 0);
    s_Gpu.m_Session = s_Session;
    s_Gpu.SetLcdForceBlack(true);
    nn::svc::CloseHandle(s_Session);
    s_Gpu.m_Session = INVALID_HANDLE;
    s_Lock.Exit();
}

// 0x00131628 (name is ours)
void Lock()
{
    s_Lock.Enter();
}

// 0x00131638 (name is ours)
void Unlock()
{
    s_Lock.Exit();
}

// 0x00140C54 | fefates:bytes [tier B]
uptr GetPhysicalAddr(unsigned int address)
{
    uptr physical = nn::os::CTR::MPCore::ConvertAddressForDevice(address, 1);
    if (physical != 0) {
        return physical;
    }
    if (address - VRAM_ADDRESS <= VRAM_SIZE) {
        return address - VRAM_ADDRESS + VRAM_PHYSICAL_ADDRESS;
    }
    if (nn::os::CTR::IsWramEnabled()) {
        physical = nn::os::CTR::MPCore::ConvertAddressForWram(address, 1);
        if (physical != 0) {
            return physical;
        }
    }
    uptr font = reinterpret_cast<uptr>(nn::pl::CTR::GetSharedFontAddress());
    uptr fontEnd = font + nn::pl::CTR::GetSharedFontSize();
    if (font != 0 && font <= address && address < fontEnd) {
        if (font >= SHARED_FONT_HIGH_ADDRESS) {
            return address - SHARED_FONT_HIGH_OFFSET;
        }
        return address + SHARED_FONT_LOW_OFFSET;
    }
    return 0;
}

} // namespace CTR
} // namespace gxlow
} // namespace nn

// ARMCC's static initializer of the file (gxlow_Management.cpp): the constructors of the globals above
// 0x0079B5C4 (static initializer)
// the requests of the command queue for gx (C interface; the names are ours, after the other
// nngxlow functions)
// 0x00135960 (name is ours)
void nngxlowRequestDma(void* pDst, const void* pSrc, unsigned size, bool isFlushed)
{
    nn::gxlow::CTR::RequestDma(pDst, pSrc, size, isFlushed, true);
}

// (the entry is a nop that falls into SetCommandlist)
// 0x00136F20 (name is ours)
nn::Result nngxlowSetCommandlist(void* buffer, unsigned size, bool isFlushed, bool updatesGasAdditiveBlend)
{
    return nn::gxlow::CTR::SetCommandlist(buffer, size, isFlushed, updatesGasAdditiveBlend);
}

// 0x00135994 (name is ours)
nn::Result nngxlowSetMemoryFill(void* start0, void* end0, unsigned value0, unsigned control0, void* start1, void* end1, unsigned value1, unsigned control1)
{
    return nn::gxlow::CTR::SetMemoryFill(start0, end0, value0, control0, start1, end1, value1, control1);
}

// 0x00135974 (name is ours)
nn::Result nngxlowSetDisplayTransfer(void* src, unsigned short srcWidth, unsigned short srcHeight, void* dst, unsigned short dstWidth, unsigned short dstHeight,
                                     unsigned flags)
{
    return nn::gxlow::CTR::SetDisplayTransfer(src, srcWidth, srcHeight, dst, dstWidth, dstHeight, flags);
}

// 0x001359B4 (name is ours)
nn::Result nngxlowSetTextureCopy(void* src, void* dst, unsigned size, unsigned short srcLineWidth, unsigned short srcGap, unsigned short dstLineWidth,
                                 unsigned short dstGap, unsigned flags)
{
    return nn::gxlow::CTR::SetTextureCopy(src, dst, size, srcLineWidth, srcGap, dstLineWidth, dstGap, flags);
}
