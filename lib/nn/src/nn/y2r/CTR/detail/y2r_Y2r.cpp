#include "nn/y2r/CTR/detail/y2r_Y2r.h"
#include "nn/os/os_IpcCommand.h"
#include "nn/svc/svc_Api.h"
#include "nn/y2r/CTR/detail/detail_Api.h"
#include "nn/dbg/dbg_Api.h"
#include "nn/os/CTR/CTR_Api.h"
#include "nn/os/os_Api.h"
#include "nn/os/os_EventBase.h"
#include "nn/srv/srv_Api.h"
#include <string.h>

namespace nn {
namespace y2r {
namespace CTR {
namespace detail {
namespace {
// command headers (id << 16 | parameter counts), 3dbrew "Y2R Services"
const bit32 COMMAND_START_CONVERSION = 0x00260000;
const bit32 COMMAND_STOP_CONVERSION = 0x00270000;
const bit32 COMMAND_IS_BUSY_CONVERSION = 0x00280000;
const bit32 COMMAND_DRIVER_INITIALIZE = 0x002B0000;
const bit32 COMMAND_DRIVER_FINALIZE = 0x002C0000;

// command headers of the setters
const bit32 COMMAND_SET_INPUT_FORMAT = 0x00010040;
const bit32 COMMAND_SET_OUTPUT_FORMAT = 0x00030040;
const bit32 COMMAND_SET_ROTATION = 0x00050040;
const bit32 COMMAND_SET_BLOCK_ALIGNMENT = 0x00070040;
const bit32 COMMAND_SET_TRANSFER_END_INTERRUPT = 0x000D0040;
const bit32 COMMAND_GET_TRANSFER_END_EVENT = 0x000F0000;
const bit32 COMMAND_SET_SENDING_YUV = 0x00130102;
const bit32 COMMAND_SET_RECEIVING = 0x00180102;
const bit32 COMMAND_SET_INPUT_LINE_WIDTH = 0x001A0040;
const bit32 COMMAND_SET_INPUT_LINES = 0x001C0040;
const bit32 COMMAND_SET_STANDARD_COEFFICIENT = 0x00200040;
const bit32 COMMAND_SET_PACKAGE_PARAMETER = 0x002901C0;
// translate descriptor: copy one handle

// the result of the request, else the result of the service
inline nn::Result Send(bit32* command)
{
    nn::Result result = nn::svc::SendSyncRequest(nn::y2r::CTR::detail::s_Session);
    if (result.IsSuccess()) {
        result = nn::Result(command[1]);
    }
    return result;
}

} // namespace

// 0x00975FD4
nn::Handle s_Session;

// 0x0013B524 | nintendogs:bytes [tier A]
nn::Result nn::y2r::CTR::detail::Y2r::DriverFinalize()
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_DRIVER_FINALIZE;
    return Send(command);
}

// 0x0013B554 | nintendogs:bytes [tier A]
nn::Result nn::y2r::CTR::detail::Y2r::StopConversion()
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_STOP_CONVERSION;
    return Send(command);
}

// 0x0013B584 | nintendogs:bytes [tier A]
nn::Result nn::y2r::CTR::detail::Y2r::IsBusyConversion(bool* isBusy)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_IS_BUSY_CONVERSION;
    nn::Result result = nn::svc::SendSyncRequest(s_Session);
    if (result.IsFailure()) {
        return result;
    }
    *isBusy = *reinterpret_cast<bool*>(&command[2]);
    return nn::Result(command[1]);
}

// 0x0046A3A8 (name after 3dbrew "Y2R Services")
nn::Result nn::y2r::CTR::detail::Y2r::SetRotation(nn::y2r::CTR::Rotation rotation)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_ROTATION;
    nn::os::detail::SetIpcParameter(&command[1], rotation);
    return Send(command);
}

// 0x0046A3E4 (name after 3dbrew "Y2R Services")
nn::Result nn::y2r::CTR::detail::Y2r::SetReceiving(nn::Handle process, uptr buffer, size_t size, s16 transferUnit, s16 transferGap)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_SET_RECEIVING;
    command[1] = buffer;
    command[2] = size;
    nn::os::detail::SetIpcParameter(&command[3], transferUnit);
    nn::os::detail::SetIpcParameter(&command[4], transferGap);
    nn::os::detail::SetIpcCopyHandle(&command[5], process, index);
    return Send(command);
}

// 0x0046A440 (name after 3dbrew "Y2R Services")
nn::Result nn::y2r::CTR::detail::Y2r::SetInputLines(s16 lines)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_INPUT_LINES;
    nn::os::detail::SetIpcParameter(&command[1], lines);
    return Send(command);
}

// 0x0046A47C (name after 3dbrew "Y2R Services")
nn::Result nn::y2r::CTR::detail::Y2r::SetSendingYuv(nn::Handle process, uptr buffer, size_t size, s16 transferUnit, s16 transferGap)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_SET_SENDING_YUV;
    command[1] = buffer;
    command[2] = size;
    nn::os::detail::SetIpcParameter(&command[3], transferUnit);
    nn::os::detail::SetIpcParameter(&command[4], transferGap);
    nn::os::detail::SetIpcCopyHandle(&command[5], process, index);
    return Send(command);
}

// 0x0046A4D8 (name after 3dbrew "Y2R Services")
nn::Result nn::y2r::CTR::detail::Y2r::SetInputFormat(nn::y2r::CTR::InputFormat format)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_INPUT_FORMAT;
    nn::os::detail::SetIpcParameter(&command[1], format);
    return Send(command);
}

// 0x0046A514 (name after 3dbrew "Y2R Services")
nn::Result nn::y2r::CTR::detail::Y2r::SetOutputFormat(nn::y2r::CTR::OutputFormat format)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_OUTPUT_FORMAT;
    nn::os::detail::SetIpcParameter(&command[1], format);
    return Send(command);
}

// 0x0046A550 | nintendogs:bytes [tier A]
nn::Result nn::y2r::CTR::detail::Y2r::StartConversion()
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_START_CONVERSION;
    return Send(command);
}

// 0x0046A580 | nintendogs:callgraph [tier A]
nn::Result nn::y2r::CTR::detail::Y2r::DriverInitialize()
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_DRIVER_INITIALIZE;
    return Send(command);
}

// 0x0046A5B0 (name after 3dbrew "Y2R Services")
nn::Result nn::y2r::CTR::detail::Y2r::SetBlockAlignment(nn::y2r::CTR::BlockAlignment alignment)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_BLOCK_ALIGNMENT;
    nn::os::detail::SetIpcParameter(&command[1], alignment);
    return Send(command);
}

// 0x0046A5EC (name after 3dbrew "Y2R Services")
nn::Result nn::y2r::CTR::detail::Y2r::SetInputLineWidth(s16 width)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_INPUT_LINE_WIDTH;
    nn::os::detail::SetIpcParameter(&command[1], width);
    return Send(command);
}

// 0x0046A628 (name after 3dbrew "Y2R Services")
nn::Result nn::y2r::CTR::detail::Y2r::GetTransferEndEvent(nn::Handle* event)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_GET_TRANSFER_END_EVENT;
    nn::Result result = nn::svc::SendSyncRequest(nn::y2r::CTR::detail::s_Session);
    if (result.IsFailure()) {
        return result;
    }
    *event = nn::Handle(command[3]);
    return nn::Result(command[1]);
}

// 0x0046A664 (name after 3dbrew "Y2R Services")
nn::Result nn::y2r::CTR::detail::Y2r::SetPackageParameter(const nn::y2r::CTR::PackageParameter& parameter)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_PACKAGE_PARAMETER;
    *reinterpret_cast<nn::y2r::CTR::PackageParameter*>(&command[1]) = parameter;
    return Send(command);
}

// 0x0046A6AC (name after 3dbrew "Y2R Services")
nn::Result nn::y2r::CTR::detail::Y2r::SetStandardCoefficient(nn::y2r::CTR::StandardCoefficient coefficient)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_STANDARD_COEFFICIENT;
    nn::os::detail::SetIpcParameter(&command[1], coefficient);
    return Send(command);
}

// 0x0046A6E8 (name after 3dbrew "Y2R Services")
nn::Result nn::y2r::CTR::detail::Y2r::SetTransferEndInterrupt(bool enable)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_TRANSFER_END_INTERRUPT;
    nn::os::detail::SetIpcParameter(&command[1], enable);
    return Send(command);
}
} // namespace detail
} // namespace CTR
} // namespace y2r
} // namespace nn
