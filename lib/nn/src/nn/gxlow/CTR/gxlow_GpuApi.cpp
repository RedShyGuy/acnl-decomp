// The functions of the public API that reach the state of gxlow_Management.cpp (CTR_Api.cpp) only
// through the detail accessors: the original calls GetGpuIpc / GetInterruptReceiver / IsInitialized /
// IsAppletMode here instead of inlining them, so they were in another file (the file name is ours).
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nn/gxlow/CTR/detail/detail_Api.h"
#include "nn/gxlow/CTR/gxlow_Gpu.h"
#include "nn/gxlow/CTR/gxlow_InterruptReceiver.h"
#include "nn/os/os_Atomic.h"

namespace nn {
namespace gxlow {
namespace CTR {
namespace {
// results (module 10; the names are ours)
const bit32 RESULT_NOT_INITIALIZED = 0x00202BF8; // success, nothing happened, 1016
// DisplayCaptureInfoScreen::format: the pixel format, stereo, and the bits of an active screen
const u32 CAPTURE_FORMAT_MASK = 0x07;
const u32 CAPTURE_FORMAT_STEREO = 0x20;
const u32 CAPTURE_FORMAT_ACTIVE_MASK = 0x70;
const s32 CAPTURE_FORMAT_NONE = -1;
const s32 SCREEN_COUNT = 2;
} // namespace

// 0x0013116C (name is ours, after WriteHWRegs)
nn::Result ReadHWRegs(unsigned regAddress, void* data, unsigned size)
{
    return detail::GetGpuIpc()->ReadHWRegs(regAddress, static_cast<u8*>(data), size);
}

// 0x0012AAE8 (name is ours, after GSPGPU_WriteHWRegs)
nn::Result WriteHWRegs(unsigned regAddress, const void* data, unsigned size)
{
    return detail::GetGpuIpc()->WriteHWRegs(regAddress, static_cast<const u8*>(data), size);
}

// 0x0012AB24 | nintendogs:bytes [tier A]
nn::Result AcquireGpuRight()
{
    if (!detail::IsInitialized()) {
        return RESULT_NOT_INITIALIZED;
    }
    nn::Result result = detail::GetGpuIpc()->AcquireRight(PSEUDO_HANDLE_CURRENT_PROCESS, false);
    if (result.IsSuccess() && detail::IsAppletMode()) {
        detail::GetInterruptReceiver()->m_InterruptQueue.SuppressPdcEvents(false);
    }
    return result;
}

// 0x0012AB8C | nintendogs:bytes [tier A]
nn::Result ReleaseGpuRight()
{
    if (!detail::IsInitialized()) {
        return RESULT_NOT_INITIALIZED;
    }
    nn::Result result = detail::GetGpuIpc()->ReleaseRight();
    if (result.IsSuccess() && detail::IsAppletMode()) {
        detail::GetInterruptReceiver()->m_InterruptQueue.SuppressPdcEvents(true);
    }
    return result;
}

// 0x0012ABE0 | nintendogs:callgraph [tier A]
nn::Result RestoreVramSysArea()
{
    if (!detail::IsInitialized()) {
        return RESULT_NOT_INITIALIZED;
    }
    return detail::GetGpuIpc()->RestoreVramSysArea();
}

// 0x0012AC0C | nintendogs:bytes [tier A]
nn::Result WriteHWRegsWithMask(unsigned regAddress, const void* data, const void* mask, unsigned size)
{
    return detail::GetGpuIpc()->WriteHWRegsWithMask(regAddress, static_cast<const u8*>(data), static_cast<const u8*>(mask), size);
}

// 0x0014372C (name is ours, after the command)
nn::Result StoreDataCache(unsigned address, unsigned size)
{
    return detail::GetGpuIpc()->StoreDataCache(PSEUDO_HANDLE_CURRENT_PROCESS, address, size);
}

// 0x0047F700 | fefates:bytes [tier B]
bool IsSwapPending(int screen)
{
    FramebufferInfoQueue** infos = detail::GetInterruptReceiver()->m_pFramebufferInfo;
    return infos[screen]->header.fields.isUpdated;
}

// 0x0047F71C | fefates:bytes [tier B]
void SetBufferSwap(int screen, int activeFramebuffer, void* left, void* right, unsigned int stride, unsigned int format, unsigned int select)
{
    InterruptReceiver* receiver = detail::GetInterruptReceiver();
    if (static_cast<u32>(screen) >= SCREEN_COUNT) {
        return;
    }
    FramebufferInfoQueue** infos = receiver->m_pFramebufferInfo;
    u8 index = 1 - infos[screen]->header.fields.index;
    FramebufferInfo& entry = infos[screen]->entries[index];
    entry.activeFramebuffer = activeFramebuffer;
    entry.attribute = 0;
    entry.leftAddress = left;
    entry.rightAddress = right;
    entry.stride = stride;
    entry.format = format;
    entry.select = select;
    nn::os::detail::DataSynchronizationBarrier();
    // the new entry, marked as updated
    FramebufferInfoHeader header;
    do {
        header.value = nn::os::detail::LoadExclusive(&infos[screen]->header.value);
        header.fields.index = index;
        header.fields.isUpdated = true;
    } while (nn::os::detail::StoreExclusive(&infos[screen]->header.value, header.value));
}

// 0x0047F7B0 (name is ours, after the command)
nn::Result SaveVramSysArea()
{
    if (!detail::IsInitialized()) {
        return RESULT_NOT_INITIALIZED;
    }
    return detail::GetGpuIpc()->SaveVramSysArea();
}

// 0x0047F7D8 | nintendogs:bytes [tier A]
void ImportDisplayCaptureInfo(nn::gxlow::CTR::DisplayCaptureInfo* pInfo)
{
    detail::GetGpuIpc()->ImportDisplayCaptureInfo(pInfo);
    s32 format = pInfo->top.format;
    if ((format & CAPTURE_FORMAT_ACTIVE_MASK) == 0) {
        pInfo->top.format = CAPTURE_FORMAT_NONE;
    } else {
        // without stereo both eyes show the left framebuffer
        if ((format & CAPTURE_FORMAT_STEREO) == 0) {
            pInfo->top.rightFramebuffer = pInfo->top.leftFramebuffer;
        }
        pInfo->top.format = format & CAPTURE_FORMAT_MASK;
    }
    pInfo->bottom.format &= CAPTURE_FORMAT_MASK;
    if (pInfo->top.leftFramebuffer == 0) {
        pInfo->top.format = CAPTURE_FORMAT_NONE;
    }
    if (pInfo->top.rightFramebuffer == 0) {
        pInfo->top.format = CAPTURE_FORMAT_NONE;
    }
    if (pInfo->bottom.leftFramebuffer == 0) {
        pInfo->bottom.format = CAPTURE_FORMAT_NONE;
    }
    pInfo->bottom.rightFramebuffer = pInfo->bottom.leftFramebuffer;
}

} // namespace CTR
} // namespace gxlow
} // namespace nn
