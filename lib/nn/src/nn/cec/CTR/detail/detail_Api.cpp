// The cecd commands and the functions that pick the session.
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
namespace {
const char SERVICE_NAME[] = "cecd:u";
const s64 SESSION_WAIT_MSEC = 10;
} // namespace

// 0x00143694 | nintendogs:callgraph [tier A]
nn::Result Start(unsigned command)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::Start(command);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::Start(command);
}

// 0x0034F4E4 (name after the command)
nn::Result ReadMessage(u32 programId, bool isOutBox, const u8* pMessageId, u32 messageIdSize, u32* pReadSize, void* pBuffer, u32 size)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::ReadMessage(programId, isOutBox, pMessageId, messageIdSize, pReadSize, pBuffer, size);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::ReadMessage(programId, isOutBox, pMessageId, messageIdSize, pReadSize, pBuffer, size);
}

// 0x0034F54C | tier C
nn::Result GetCecdState(unsigned int* pState)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::GetCecdState(pState);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::GetCecdState(pState);
}

// 0x0034F588 (name after the command)
nn::Result WriteMessage(u32 programId, bool isOutBox, u8* pMessageId, u32 messageIdSize, const void* pBuffer, u32 size)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::WriteMessage(programId, isOutBox, pMessageId, messageIdSize, pBuffer, size);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::WriteMessage(programId, isOutBox, pMessageId, messageIdSize, pBuffer, size);
}

// 0x0034F5F0 | nintendogs:callgraph [tier A]
nn::Result OpenAndReadFile(unsigned char* pBuffer, unsigned size, unsigned* pReadSize, unsigned programId, unsigned path, unsigned flags)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::OpenAndRead(pBuffer, size, pReadSize, programId, path, flags);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::OpenAndRead(pBuffer, size, pReadSize, programId, path, flags);
}

// 0x0034F658 | nintendogs:callgraph [tier A]
nn::Result OpenAndWriteFile(const unsigned char* pBuffer, unsigned size, unsigned programId, unsigned path, unsigned flags)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::OpenAndWrite(pBuffer, size, programId, path, flags);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::OpenAndWrite(pBuffer, size, programId, path, flags);
}

// 0x0034F6A4 | nintendogs:bytes [tier A]
nn::Result FinalizeCecControl()
{
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return nn::svc::CloseHandle(s_CecdSession);
}

// 0x0034F6C8 (name after the command)
nn::Result ReadMessageWithHMAC(u32 programId, bool isOutBox, const u8* pMessageId, u32 messageIdSize, u32* pReadSize, void* pBuffer, u32 size, const u8* pHmacKey)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::ReadMessageWithHMAC(programId, isOutBox, pMessageId, messageIdSize, pReadSize, pBuffer, size, pHmacKey);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::ReadMessageWithHMAC(programId, isOutBox, pMessageId, messageIdSize, pReadSize, pBuffer, size, pHmacKey);
}

// 0x0034F73C | nintendogs:bytes [tier A]
nn::Result WaitForSessionValid()
{
    while (!s_CecdSession.IsValid()) {
        nn::os::Thread::SleepImpl(nn::fnd::TimeSpan::FromMilliSeconds(SESSION_WAIT_MSEC));
    }
    return nn::Result();
}

// 0x0034F778 | nintendogs:bytes [tier A]
nn::Result InitializeCecControl()
{
    nn::Result result = nn::srv::Initialize();
    if (IsFailure(result)) {
        return result;
    }
    return nn::srv::GetServiceHandle(&s_CecdSession, SERVICE_NAME, strlen(SERVICE_NAME), 0);
}

// 0x0034F7B4 (name after the command)
nn::Result WriteMessageWithHMAC(u32 programId, bool isOutBox, u8* pMessageId, u32 messageIdSize, const void* pBuffer, u32 size, const u8* pHmacKey)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::WriteMessageWithHMAC(programId, isOutBox, pMessageId, messageIdSize, pBuffer, size, pHmacKey);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::WriteMessageWithHMAC(programId, isOutBox, pMessageId, messageIdSize, pBuffer, size, pHmacKey);
}

// 0x0034F81C | tier C
nn::Result GetChangeStateEventHandle(nn::Handle* pEvent)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::GetChangeStateEventHandle(pEvent);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::GetChangeStateEventHandle(pEvent);
}

// 0x0034FDBC | nintendogs:callgraph [tier A]
nn::Result Open(unsigned programId, unsigned path, unsigned flags, unsigned* pSize)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::Open(programId, path, flags, pSize);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::Open(programId, path, flags, pSize);
}

// 0x0034FDF8 (name after the command)
nn::Result Read(u32* pReadSize, void* pBuffer, u32 size)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::Read(pReadSize, pBuffer, size);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::Read(pReadSize, pBuffer, size);
}

// 0x0034FE34 | tier C
nn::Result Stop(unsigned int command)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::Stop(command);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::Stop(command);
}

// 0x0034FE70 (name after the command)
nn::Result Write(const void* pBuffer, u32 size)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::Write(pBuffer, size);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::Write(pBuffer, size);
}

// 0x00350410 (name after the command)
nn::Result Delete(u32 programId, u32 path, bool isOutBox, const u8* pMessageId, u32 messageIdSize)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::Delete(programId, path, isOutBox, pMessageId, messageIdSize);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::Delete(programId, path, isOutBox, pMessageId, messageIdSize);
}

// 0x0035045C | nintendogs:callgraph [tier A]
nn::Result SetData(unsigned programId, const unsigned char* pData, unsigned size, unsigned option)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::SetData(programId, pData, size, option);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::SetData(programId, pData, size, option);
}

// 0x00350498 (name after the command)
nn::Result ReadData(u8* pBuffer, u32 size, u32 option, const u8* pParameter, u32 parameterSize)
{
    if (s_CecdSession2.IsValid()) {
        return CecdClient2::ReadData(pBuffer, size, option, pParameter, parameterSize);
    }
    if (!s_CecdSession.IsValid()) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    return CecdClient::ReadData(pBuffer, size, option, pParameter, parameterSize);
}
} // namespace detail
} // namespace CTR
} // namespace cec
} // namespace nn

// ARMCC's static initializer of the file: the constructors of the globals above
// 0x007887CC (static initializer)
