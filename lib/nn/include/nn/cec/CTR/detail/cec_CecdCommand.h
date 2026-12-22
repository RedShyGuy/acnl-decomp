// The commands of the cecd service on one session (file name is ours): the clients of cecd:u and
// cecd:s are copies of the same code
#pragma once
#include "nn/Handle.h"
#include "nn/Result.h"
#include "nn/os/os_IpcCommand.h"
#include "nn/svc/svc_Api.h"

namespace nn {
namespace cec {
namespace CTR {
namespace detail {
// command headers (3dbrew "CECD Services")
const bit32 COMMAND_OPEN = 0x000100C2;
const bit32 COMMAND_READ = 0x00020042;
const bit32 COMMAND_READ_MESSAGE = 0x00030104;
const bit32 COMMAND_READ_MESSAGE_WITH_HMAC = 0x00040106;
const bit32 COMMAND_WRITE = 0x00050042;
const bit32 COMMAND_WRITE_MESSAGE = 0x00060104;
const bit32 COMMAND_WRITE_MESSAGE_WITH_HMAC = 0x00070106;
const bit32 COMMAND_DELETE = 0x00080102;
const bit32 COMMAND_SET_DATA = 0x000900C2;
const bit32 COMMAND_READ_DATA = 0x000A00C4;
const bit32 COMMAND_START = 0x000B0040;
const bit32 COMMAND_STOP = 0x000C0040;
const bit32 COMMAND_GET_CECD_STATE = 0x000E0000;
const bit32 COMMAND_GET_CHANGE_STATE_EVENT_HANDLE = 0x00100000;
const bit32 COMMAND_OPEN_AND_WRITE = 0x00110104;
const bit32 COMMAND_OPEN_AND_READ = 0x00120104;
// the HMAC key, a read buffer of 32 bytes
const bit32 HMAC_KEY_DESCRIPTOR = (32 << 4) | 0xA;

inline nn::Result Send(const nn::Handle& session, bit32* command)
{
    nn::Result result = nn::svc::SendSyncRequest(session);
    if (result.IsFailure()) {
        return result;
    }
    return nn::Result(command[1]);
}

// the commands, on one session (CecdClient and CecdClient2 are copies of the same code)
inline nn::Result OpenCommand(const nn::Handle& session, u32 programId, u32 path, u32 flags, u32* pSize)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_OPEN;
    command[1] = programId;
    command[2] = path;
    command[3] = flags;
    nn::os::detail::SetIpcProcessId(&command[4]);
    nn::Result result = nn::svc::SendSyncRequest(session);
    if (result.IsFailure()) {
        return result;
    }
    *pSize = command[2];
    return nn::Result(command[1]);
}

inline nn::Result ReadCommand(const nn::Handle& session, u32* pReadSize, void* pBuffer, u32 size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_READ;
    command[1] = size;
    nn::os::detail::SetIpcWriteBuffer(&command[2], pBuffer, size);
    nn::Result result = nn::svc::SendSyncRequest(session);
    if (result.IsFailure()) {
        return result;
    }
    *pReadSize = command[2];
    return nn::Result(command[1]);
}

inline nn::Result ReadMessageCommand(const nn::Handle& session, u32 programId, const bool& isOutBox, const u8* pMessageId, u32 messageIdSize, u32* pReadSize, void* pBuffer, u32 size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_READ_MESSAGE;
    command[1] = programId;
    nn::os::detail::SetIpcParameter(&command[2], isOutBox);
    command[3] = messageIdSize;
    command[4] = size;
    nn::os::detail::SetIpcReadBuffer(&command[5], pMessageId, messageIdSize);
    nn::os::detail::SetIpcWriteBuffer(&command[7], pBuffer, size);
    nn::Result result = nn::svc::SendSyncRequest(session);
    if (result.IsFailure()) {
        return result;
    }
    *pReadSize = command[2];
    return nn::Result(command[1]);
}

inline nn::Result ReadMessageWithHMACCommand(const nn::Handle& session, u32 programId, const bool& isOutBox, const u8* pMessageId, u32 messageIdSize, u32* pReadSize, void* pBuffer, u32 size, const u8* pHmacKey)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_READ_MESSAGE_WITH_HMAC;
    command[1] = programId;
    nn::os::detail::SetIpcParameter(&command[2], isOutBox);
    command[3] = messageIdSize;
    command[4] = size;
    nn::os::detail::SetIpcReadBuffer(&command[5], pMessageId, messageIdSize);
    command[7] = HMAC_KEY_DESCRIPTOR;
    command[8] = reinterpret_cast<uptr>(pHmacKey);
    nn::os::detail::SetIpcWriteBuffer(&command[9], pBuffer, size);
    nn::Result result = nn::svc::SendSyncRequest(session);
    if (result.IsFailure()) {
        return result;
    }
    *pReadSize = command[2];
    return nn::Result(command[1]);
}

inline nn::Result WriteCommand(const nn::Handle& session, const void* pBuffer, u32 size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_WRITE;
    command[1] = size;
    nn::os::detail::SetIpcReadBuffer(&command[2], pBuffer, size);
    return Send(session, command);
}

inline nn::Result WriteMessageCommand(const nn::Handle& session, u32 programId, const bool& isOutBox, u8* pMessageId, u32 messageIdSize, const void* pBuffer, u32 size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_WRITE_MESSAGE;
    command[1] = programId;
    nn::os::detail::SetIpcParameter(&command[2], isOutBox);
    command[3] = messageIdSize;
    command[4] = size;
    nn::os::detail::SetIpcReadBuffer(&command[5], pBuffer, size);
    command[7] = nn::os::detail::GetIpcReadWriteBufferDescriptor(messageIdSize);
    command[8] = reinterpret_cast<uptr>(pMessageId);
    return Send(session, command);
}

inline nn::Result WriteMessageWithHMACCommand(const nn::Handle& session, u32 programId, const bool& isOutBox, u8* pMessageId, u32 messageIdSize, const void* pBuffer, u32 size, const u8* pHmacKey)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_WRITE_MESSAGE_WITH_HMAC;
    command[1] = programId;
    nn::os::detail::SetIpcParameter(&command[2], isOutBox);
    command[3] = messageIdSize;
    command[4] = size;
    nn::os::detail::SetIpcReadBuffer(&command[5], pBuffer, size);
    command[7] = HMAC_KEY_DESCRIPTOR;
    command[8] = reinterpret_cast<uptr>(pHmacKey);
    command[9] = nn::os::detail::GetIpcReadWriteBufferDescriptor(messageIdSize);
    command[10] = reinterpret_cast<uptr>(pMessageId);
    return Send(session, command);
}

inline nn::Result DeleteCommand(const nn::Handle& session, u32 programId, u32 path, const bool& isOutBox, const u8* pMessageId, u32 messageIdSize)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_DELETE;
    command[1] = programId;
    command[2] = path;
    nn::os::detail::SetIpcParameter(&command[3], isOutBox);
    command[4] = messageIdSize;
    nn::os::detail::SetIpcReadBuffer(&command[5], pMessageId, messageIdSize);
    return Send(session, command);
}

inline nn::Result SetDataCommand(const nn::Handle& session, u32 programId, const u8* pData, u32 size, u32 option)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_DATA;
    command[1] = programId;
    command[2] = size;
    command[3] = option;
    nn::os::detail::SetIpcReadBuffer(&command[4], pData, size);
    return Send(session, command);
}

inline nn::Result ReadDataCommand(const nn::Handle& session, u8* pBuffer, u32 size, u32 option, const u8* pParameter, u32 parameterSize)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_READ_DATA;
    command[1] = size;
    command[2] = option;
    command[3] = parameterSize;
    nn::os::detail::SetIpcReadBuffer(&command[4], pParameter, parameterSize);
    nn::os::detail::SetIpcWriteBuffer(&command[6], pBuffer, size);
    return Send(session, command);
}

inline nn::Result StartCommand(const nn::Handle& session, u32 cecCommand)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_START;
    command[1] = cecCommand;
    return Send(session, command);
}

inline nn::Result StopCommand(const nn::Handle& session, u32 cecCommand)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_STOP;
    command[1] = cecCommand;
    return Send(session, command);
}

inline nn::Result GetCecdStateCommand(const nn::Handle& session, u32* pState)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_GET_CECD_STATE;
    nn::Result result = nn::svc::SendSyncRequest(session);
    if (result.IsFailure()) {
        return result;
    }
    *pState = command[2];
    return nn::Result(command[1]);
}

inline nn::Result GetChangeStateEventHandleCommand(const nn::Handle& session, nn::Handle* pEvent)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_GET_CHANGE_STATE_EVENT_HANDLE;
    nn::Result result = nn::svc::SendSyncRequest(session);
    if (result.IsFailure()) {
        return result;
    }
    *pEvent = nn::Handle(command[3]);
    return nn::Result(command[1]);
}

inline nn::Result OpenAndWriteCommand(const nn::Handle& session, const void* pBuffer, u32 size, u32 programId, u32 path, u32 flags)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_OPEN_AND_WRITE;
    command[1] = size;
    command[2] = programId;
    command[3] = path;
    command[4] = flags;
    nn::os::detail::SetIpcProcessId(&command[5]);
    nn::os::detail::SetIpcReadBuffer(&command[7], pBuffer, size);
    return Send(session, command);
}

inline nn::Result OpenAndReadCommand(const nn::Handle& session, void* pBuffer, u32 size, u32* pReadSize, u32 programId, u32 path, u32 flags)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_OPEN_AND_READ;
    command[1] = size;
    command[2] = programId;
    command[3] = path;
    command[4] = flags;
    nn::os::detail::SetIpcProcessId(&command[5]);
    nn::os::detail::SetIpcWriteBuffer(&command[7], pBuffer, size);
    nn::Result result = nn::svc::SendSyncRequest(session);
    if (result.IsFailure()) {
        return result;
    }
    *pReadSize = command[2];
    return nn::Result(command[1]);
}
} // namespace detail
} // namespace CTR
} // namespace cec
} // namespace nn
