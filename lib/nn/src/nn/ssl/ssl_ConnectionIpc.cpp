#include "nn/ssl/ssl_ConnectionIpc.h"
#include "nn/os/os_IpcCommand.h"
#include "nn/svc/svc_Api.h"

namespace nn {
namespace ssl {

namespace {
// command headers (3dbrew "SSL Services": ssl:C 0x0001 Initialize, 0x0011 GenerateRandomData)
const bit32 COMMAND_INITIALIZE = 0x00010002;
const bit32 COMMAND_GENERATE_RANDOM_DATA = 0x00110042;
// translate descriptors (3dbrew "IPC")
} // namespace

// 0x004672D4 | fefates:bytes [tier A]
nn::Result nn::ssl::ConnectionIpc::GenerateRandomBytes(u8* buffer, size_t size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_GENERATE_RANDOM_DATA;
    command[1] = size;
    nn::os::detail::SetIpcWriteBuffer(&command[2], buffer, size);
    nn::Result result = nn::svc::SendSyncRequest(mSession);
    if (result.IsFailure()) {
        return result;
    }
    return nn::Result(command[1]);
}

// 0x00467314 | fefates:bytes [tier A]
// the process id is added by the kernel (the word after the descriptor is left out)
nn::Result nn::ssl::ConnectionIpc::InitializeGeneralSession()
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_INITIALIZE;
    nn::os::detail::SetIpcProcessId(&command[1]);
    nn::Result result = nn::svc::SendSyncRequest(mSession);
    if (result.IsFailure()) {
        return result;
    }
    return nn::Result(command[1]);
}

} // namespace ssl
} // namespace nn
