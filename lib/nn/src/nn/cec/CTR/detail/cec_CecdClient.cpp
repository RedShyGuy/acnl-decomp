// The client of cecd:u
#include "nn/cec/CTR/detail/detail_Api.h"
#include "nn/cec/CTR/detail/cec_CecdCommand.h"
#include <string.h>
#include "nn/cec/CTR/detail/cec_Result.h"
#include "nn/fnd/fnd_TimeSpan.h"
#include "nn/os/os_Thread.h"
#include "nn/os/os_ThreadLocalRegion.h"
#include "nn/srv/srv_Api.h"
#include "nn/svc/svc_Api.h"

namespace nn {
namespace cec {
namespace CTR {
namespace detail {
// 0x0097FA40
nn::Handle s_CecdSession;

// 0x00144B80 | tier B
nn::Result CecdClient::Start(u32 command)
{
    return StartCommand(s_CecdSession, command);
}

// 0x0034F858 | tier B
nn::Result CecdClient::ReadMessage(u32 programId, bool isOutBox, const u8* pMessageId, u32 messageIdSize, u32* pReadSize, void* pBuffer, u32 size)
{
    return ReadMessageCommand(s_CecdSession, programId, isOutBox, pMessageId, messageIdSize, pReadSize, pBuffer, size);
}

// 0x0034F8D8 (name after the command)
nn::Result CecdClient::GetCecdState(u32* pState)
{
    return GetCecdStateCommand(s_CecdSession, pState);
}

// 0x0034F914 (name after the command)
nn::Result CecdClient::WriteMessage(u32 programId, bool isOutBox, u8* pMessageId, u32 messageIdSize, const void* pBuffer, u32 size)
{
    return WriteMessageCommand(s_CecdSession, programId, isOutBox, pMessageId, messageIdSize, pBuffer, size);
}

// 0x0034F984 | tier B
nn::Result CecdClient::OpenAndRead(void* pBuffer, u32 size, u32* pReadSize, u32 programId, u32 path, u32 flags)
{
    return OpenAndReadCommand(s_CecdSession, pBuffer, size, pReadSize, programId, path, flags);
}

// 0x0034F9F4 | tier B
nn::Result CecdClient::OpenAndWrite(const void* pBuffer, u32 size, u32 programId, u32 path, u32 flags)
{
    return OpenAndWriteCommand(s_CecdSession, pBuffer, size, programId, path, flags);
}

// 0x0034FA4C | tier B
nn::Result CecdClient::ReadMessageWithHMAC(u32 programId, bool isOutBox, const u8* pMessageId, u32 messageIdSize, u32* pReadSize, void* pBuffer, u32 size, const u8* pHmacKey)
{
    return ReadMessageWithHMACCommand(s_CecdSession, programId, isOutBox, pMessageId, messageIdSize, pReadSize, pBuffer, size, pHmacKey);
}

// 0x0034FAE0 (name after the command)
nn::Result CecdClient::WriteMessageWithHMAC(u32 programId, bool isOutBox, u8* pMessageId, u32 messageIdSize, const void* pBuffer, u32 size, const u8* pHmacKey)
{
    return WriteMessageWithHMACCommand(s_CecdSession, programId, isOutBox, pMessageId, messageIdSize, pBuffer, size, pHmacKey);
}

// 0x0034FB60 (name after the command)
nn::Result CecdClient::GetChangeStateEventHandle(nn::Handle* pEvent)
{
    return GetChangeStateEventHandleCommand(s_CecdSession, pEvent);
}

// 0x0034FB9C | tier B
nn::Result CecdClient::Open(u32 programId, u32 path, u32 flags, u32* pSize)
{
    return OpenCommand(s_CecdSession, programId, path, flags, pSize);
}

// 0x0034FBEC (name after the command)
nn::Result CecdClient::Read(u32* pReadSize, void* pBuffer, u32 size)
{
    return ReadCommand(s_CecdSession, pReadSize, pBuffer, size);
}

// 0x0034FC3C | tier B
nn::Result CecdClient::Stop(u32 command)
{
    return StopCommand(s_CecdSession, command);
}

// 0x0034FC74 | tier B
nn::Result CecdClient::Write(const void* pBuffer, u32 size)
{
    return WriteCommand(s_CecdSession, pBuffer, size);
}

// 0x0034FCBC | tier B
nn::Result CecdClient::Delete(u32 programId, u32 path, bool isOutBox, const u8* pMessageId, u32 messageIdSize)
{
    return DeleteCommand(s_CecdSession, programId, path, isOutBox, pMessageId, messageIdSize);
}

// 0x0034FD18 | tier B
nn::Result CecdClient::SetData(u32 programId, const u8* pData, u32 size, u32 option)
{
    return SetDataCommand(s_CecdSession, programId, pData, size, option);
}

// 0x0034FD60 | tier B
nn::Result CecdClient::ReadData(u8* pBuffer, u32 size, u32 option, const u8* pParameter, u32 parameterSize)
{
    return ReadDataCommand(s_CecdSession, pBuffer, size, option, pParameter, parameterSize);
}
} // namespace detail
} // namespace CTR
} // namespace cec
} // namespace nn
