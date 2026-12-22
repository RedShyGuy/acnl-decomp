#include "nn/gxlow/CTR/gxlow_Gpu.h"
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nn/os/os_IpcCommand.h"
#include "nn/svc/svc_Api.h"

namespace nn {
namespace gxlow {
namespace CTR {
namespace {
// command headers (3dbrew "GSPGPU")
const bit32 COMMAND_WRITE_HW_REGS = 0x00010082;
const bit32 COMMAND_WRITE_HW_REGS_WITH_MASK = 0x00020084;
const bit32 COMMAND_READ_HW_REGS = 0x00040080;
const bit32 COMMAND_FLUSH_DATA_CACHE = 0x00080082;
const bit32 COMMAND_SET_LCD_FORCE_BLACK = 0x000B0040;
const bit32 COMMAND_TRIGGER_CMD_REQ_QUEUE = 0x000C0000;
const bit32 COMMAND_REGISTER_INTERRUPT_RELAY_QUEUE = 0x00130042;
const bit32 COMMAND_ACQUIRE_RIGHT = 0x00160042;
const bit32 COMMAND_RELEASE_RIGHT = 0x00170000;
const bit32 COMMAND_IMPORT_DISPLAY_CAPTURE_INFO = 0x00180000;
const bit32 COMMAND_SAVE_VRAM_SYS_AREA = 0x00190000;
const bit32 COMMAND_RESTORE_VRAM_SYS_AREA = 0x001A0000;
const bit32 COMMAND_STORE_DATA_CACHE = 0x001F0082;

inline nn::Result Send(const nn::Handle& session, bit32* command)
{
    nn::Result result = nn::svc::SendSyncRequest(session);
    if (result.IsFailure()) {
        return result;
    }
    return nn::Result(command[1]);
}
} // namespace

// 0x001314B0 | nintendogs:bytes [tier A]
nn::Result nn::gxlow::CTR::Gpu::WriteHWRegs(unsigned regAddress, const unsigned char* data, unsigned size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_WRITE_HW_REGS;
    command[1] = regAddress;
    command[2] = size;
    nn::os::detail::SetIpcStaticBuffer(&command[3], data, size, index.value);
    return Send(m_Session, command);
}

// 0x001314F8 | nintendogs:bytes [tier A]
nn::Result nn::gxlow::CTR::Gpu::AcquireRight(nn::Handle process, bool flags)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_ACQUIRE_RIGHT;
    nn::os::detail::SetIpcParameter(&command[1], flags);
    nn::os::detail::SetIpcCopyHandle(&command[2], process, index);
    return Send(m_Session, command);
}

// 0x0013153C | nintendogs:bytes [tier A]
nn::Result nn::gxlow::CTR::Gpu::ReleaseRight()
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_RELEASE_RIGHT;
    return Send(m_Session, command);
}

// 0x00131564 | nintendogs:bytes [tier A]
nn::Result nn::gxlow::CTR::Gpu::SetLcdForceBlack(bool isBlack)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_LCD_FORCE_BLACK;
    nn::os::detail::SetIpcParameter(&command[1], isBlack);
    return Send(m_Session, command);
}

// 0x0013159C (name after 3dbrew)
nn::Result nn::gxlow::CTR::Gpu::RestoreVramSysArea()
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_RESTORE_VRAM_SYS_AREA;
    return Send(m_Session, command);
}

// 0x001315C4 | nintendogs:bytes [tier A]
nn::Result nn::gxlow::CTR::Gpu::WriteHWRegsWithMask(unsigned regAddress, const unsigned char* data, const unsigned char* mask, unsigned size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_WRITE_HW_REGS_WITH_MASK;
    command[1] = regAddress;
    command[2] = size;
    nn::os::detail::SetIpcStaticBuffer(&command[3], data, size, index.value);
    nn::os::detail::SetIpcStaticBuffer(&command[5], mask, size, 1);
    return Send(m_Session, command);
}

// 0x00137218 | nintendogs:bytes [tier A]
nn::Result nn::gxlow::CTR::Gpu::ReadHWRegs(unsigned regAddress, unsigned char* data, unsigned size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_READ_HW_REGS;
    command[1] = regAddress;
    command[2] = size;
    nn::Result result;
    {
        nn::os::detail::IpcReceiveBuffers<1> receiveBuffers;
        receiveBuffers.Set(0, data, size, index);
        result = nn::svc::SendSyncRequest(m_Session);
    }
    if (result.IsFailure()) {
        return result;
    }
    return nn::Result(command[1]);
}

// 0x0013726C | nintendogs:bytes [tier A]
nn::Result nn::gxlow::CTR::Gpu::RegisterInterruptRelayQueue(nn::Handle event, unsigned flags, nn::Handle* pSharedMemory, int* pThreadIndex)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_REGISTER_INTERRUPT_RELAY_QUEUE;
    command[1] = flags;
    nn::os::detail::SetIpcCopyHandle(&command[2], event, index);
    nn::Result result = nn::svc::SendSyncRequest(m_Session);
    if (result.IsFailure()) {
        return result;
    }
    *pThreadIndex = command[2];
    *pSharedMemory = nn::Handle(command[4]);
    return nn::Result(command[1]);
}

// 0x0013B6B8 | nintendogs:bytes [tier A]
nn::Result nn::gxlow::CTR::Gpu::FlushDataCache(nn::Handle process, unsigned address, unsigned size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_FLUSH_DATA_CACHE;
    command[1] = address;
    command[2] = size;
    nn::os::detail::SetIpcCopyHandle(&command[3], process, index);
    return Send(m_Session, command);
}

// 0x0013EE58 | nintendogs:bytes [tier A]
nn::Result nn::gxlow::CTR::Gpu::TriggerCmdReqQueue()
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_TRIGGER_CMD_REQ_QUEUE;
    return Send(m_Session, command);
}

// 0x00144C58 | fefates:bytes [tier B]
nn::Result nn::gxlow::CTR::Gpu::StoreDataCache(nn::Handle process, unsigned int address, unsigned int size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_STORE_DATA_CACHE;
    command[1] = address;
    command[2] = size;
    nn::os::detail::SetIpcCopyHandle(&command[3], process, index);
    return Send(m_Session, command);
}

// 0x0047F84C (name after 3dbrew)
nn::Result nn::gxlow::CTR::Gpu::SaveVramSysArea()
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SAVE_VRAM_SYS_AREA;
    return Send(m_Session, command);
}

// 0x0047F874 | nintendogs:bytes [tier A]
nn::Result nn::gxlow::CTR::Gpu::ImportDisplayCaptureInfo(nn::gxlow::CTR::DisplayCaptureInfo* pInfo)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_IMPORT_DISPLAY_CAPTURE_INFO;
    nn::Result result = nn::svc::SendSyncRequest(m_Session);
    if (result.IsFailure()) {
        return result;
    }
    *pInfo = nn::os::detail::GetIpcParameter<DisplayCaptureInfo>(&command[2]);
    return nn::Result(command[1]);
}

} // namespace CTR
} // namespace gxlow
} // namespace nn
