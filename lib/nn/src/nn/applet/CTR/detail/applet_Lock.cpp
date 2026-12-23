// The APT session is opened for one group of commands at a time, under a mutex (file name is ours)
#include "nn/applet/CTR/detail/detail_Api.h"
#include "nn/applet/CTR/detail/applet_APPLET.h"
#include "nn/applet/CTR/detail/applet_Timeout.h"
#include "nn/err/CTR/CTR_Api.h"
#include "nn/os/CTR/detail/detail_Api.h"

namespace nn {
namespace applet {
namespace CTR {
namespace detail {
namespace {
const bit32 RESULT_NOT_CONNECTED = 0xE0A0CFF8;      // permanent, invalid state, 1016
} // namespace

// 0x008B3330
const nn::HandleValue INVALID_SESSION = {0};
// the lock of the service across the programs (GetLockHandle)
// 0x0097E814
nn::Handle s_Mutex;

// 0x00120264 | nintendogs:bytes [tier A]
nn::Result Disconnect()
{
    nn::Result result;
    if (!s_Session.IsValid()) {
        result = nn::Result(RESULT_NOT_CONNECTED);
    } else {
        result = nn::svc::CloseHandle(s_Session);
        s_Session = INVALID_SESSION;
    }
    nn::err::CTR::ThrowFatalErrIfFailure(result);
    return result;
}

// 0x001202B0 | tier C
void InitializeMutex(nn::Handle mutex)
{
    s_Mutex = mutex;
}

// 0x0012B09C | nintendogs:callgraph [tier A]
void LockAndConnect()
{
    if (s_Mutex.IsValid()) {
        nn::Result result = nn::svc::WaitSynchronization1(s_Mutex, -1);
        if (IsFailure(result)) {
            nn::os::CTR::detail::HandleInternalError(result);
        }
    }
    Connect();
}

// 0x0012B6FC | nintendogs:bytes [tier A]
void DisconnectAndUnlock()
{
    Disconnect();
    if (s_Mutex.IsValid()) {
        nn::Result result = nn::svc::ReleaseMutex(s_Mutex);
        if (IsFailure(result)) {
            nn::os::CTR::detail::HandleInternalError(result);
        }
    }
}
} // namespace detail
} // namespace CTR
} // namespace applet
} // namespace nn
