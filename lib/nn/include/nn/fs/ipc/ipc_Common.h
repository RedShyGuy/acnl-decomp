#pragma once

// Helpers of the fs IPC classes (ipc::FileSystem, File, Directory); only for their sources.
// All names are ours. Translate descriptors after 3dbrew "IPC".

#include "decomp.h"
#include "nn/Handle.h"
#include "nn/Result.h"
#include "nn/os/os_IpcCommand.h"
#include "nn/svc/svc_Api.h"

namespace nn {
namespace fs {
namespace ipc {

// the kernel puts the process id of the caller into the next word
const bit32 IPC_PROCESS_ID = 0x20;

// the reply's result, or the error of the request
inline nn::Result Send(const nn::Handle& session, bit32* command)
{
    nn::Result result = nn::svc::SendSyncRequest(session);
    if (result.IsSuccess()) {
        result = nn::Result(command[1]);
    }
    return result;
}

} // namespace ipc
} // namespace fs
} // namespace nn
