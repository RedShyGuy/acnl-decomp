// The client of cecd:s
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
// 0x0097FA44
nn::Handle s_CecdSession2;

// 0x00144BB8 (name after the copy in CecdClient)
nn::Result CecdClient2::Start(u32 command)
{
    return StartCommand(s_CecdSession2, command);
}

// 0x0034FEAC | tier B
nn::Result CecdClient2::ReadMessage(u32 programId, bool isOutBox, const u8* pMessageId, u32 messageIdSize, u32* pReadSize, void* pBuffer, u32 size)
{
    return ReadMessageCommand(s_CecdSession2, programId, isOutBox, pMessageId, messageIdSize, pReadSize, pBuffer, size);
}

// 0x0034FF2C (name after the command)
nn::Result CecdClient2::GetCecdState(u32* pState)
{
    return GetCecdStateCommand(s_CecdSession2, pState);
}

// 0x0034FF68 (name after the command)
nn::Result CecdClient2::WriteMessage(u32 programId, bool isOutBox, u8* pMessageId, u32 messageIdSize, const void* pBuffer, u32 size)
{
    return WriteMessageCommand(s_CecdSession2, programId, isOutBox, pMessageId, messageIdSize, pBuffer, size);
}

// 0x0034FFD8 | tier B
nn::Result CecdClient2::OpenAndRead(void* pBuffer, u32 size, u32* pReadSize, u32 programId, u32 path, u32 flags)
{
    return OpenAndReadCommand(s_CecdSession2, pBuffer, size, pReadSize, programId, path, flags);
}

// 0x00350048 | tier B
nn::Result CecdClient2::OpenAndWrite(const void* pBuffer, u32 size, u32 programId, u32 path, u32 flags)
{
    return OpenAndWriteCommand(s_CecdSession2, pBuffer, size, programId, path, flags);
}

// 0x003500A0 | tier B
nn::Result CecdClient2::ReadMessageWithHMAC(u32 programId, bool isOutBox, const u8* pMessageId, u32 messageIdSize, u32* pReadSize, void* pBuffer, u32 size, const u8* pHmacKey)
{
    return ReadMessageWithHMACCommand(s_CecdSession2, programId, isOutBox, pMessageId, messageIdSize, pReadSize, pBuffer, size, pHmacKey);
}

// 0x00350134 (name after the command)
nn::Result CecdClient2::WriteMessageWithHMAC(u32 programId, bool isOutBox, u8* pMessageId, u32 messageIdSize, const void* pBuffer, u32 size, const u8* pHmacKey)
{
    return WriteMessageWithHMACCommand(s_CecdSession2, programId, isOutBox, pMessageId, messageIdSize, pBuffer, size, pHmacKey);
}

// 0x003501B4 (name after the command)
nn::Result CecdClient2::GetChangeStateEventHandle(nn::Handle* pEvent)
{
    return GetChangeStateEventHandleCommand(s_CecdSession2, pEvent);
}

// 0x003501F0 | tier B
nn::Result CecdClient2::Open(u32 programId, u32 path, u32 flags, u32* pSize)
{
    return OpenCommand(s_CecdSession2, programId, path, flags, pSize);
}

// 0x00350240 (name after the command)
nn::Result CecdClient2::Read(u32* pReadSize, void* pBuffer, u32 size)
{
    return ReadCommand(s_CecdSession2, pReadSize, pBuffer, size);
}

// 0x00350290 | tier B
nn::Result CecdClient2::Stop(u32 command)
{
    return StopCommand(s_CecdSession2, command);
}

// 0x003502C8 | tier B
nn::Result CecdClient2::Write(const void* pBuffer, u32 size)
{
    return WriteCommand(s_CecdSession2, pBuffer, size);
}

// 0x00350310 | tier B
nn::Result CecdClient2::Delete(u32 programId, u32 path, bool isOutBox, const u8* pMessageId, u32 messageIdSize)
{
    return DeleteCommand(s_CecdSession2, programId, path, isOutBox, pMessageId, messageIdSize);
}

// 0x0035036C | tier B
nn::Result CecdClient2::SetData(u32 programId, const u8* pData, u32 size, u32 option)
{
    return SetDataCommand(s_CecdSession2, programId, pData, size, option);
}

// 0x003503B4 | tier B
nn::Result CecdClient2::ReadData(u8* pBuffer, u32 size, u32 option, const u8* pParameter, u32 parameterSize)
{
    return ReadDataCommand(s_CecdSession2, pBuffer, size, option, pParameter, parameterSize);
}
} // namespace detail
} // namespace CTR
} // namespace cec
} // namespace nn
