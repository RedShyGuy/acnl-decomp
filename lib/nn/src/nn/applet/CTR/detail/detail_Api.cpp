// The detail functions of applet_API.cpp (file name from the static initializer 0x00788744): the
// connection to APT, the state, the transitions and the parameters
#include "nn/applet/CTR/detail/detail_Api.h"
#include "nn/applet/CTR/detail/applet_APPLET.h"
#include "nn/applet/CTR/detail/applet_Timeout.h"
#include "nn/camera/CTR/detail/detail_Api.h"
#include "nn/dbg/dbg_Api.h"
#include "nn/err/CTR/CTR_Api.h"
#include "nn/fs/fs_Types.h"
#include "nn/os/CTR/detail/detail_Api.h"
#include "nn/os/os_Thread.h"

namespace nn {
namespace applet {
namespace CTR {
namespace detail {
namespace {
const bit32 RESULT_BUSY_1 = 0xC8A0CFF0;             // status, invalid state, 1008
const bit32 RESULT_BUSY_2 = 0xE0A0CC08;             // permanent, invalid state, 8
const bit32 RESULT_BUSY_3 = 0xC8A0CC02;             // status, invalid state, 2
// the slots asked by CancelLibraryAppletIfRegistered (names are ours)
const u32 APP_ID_LIBRARY_APPLET_OF_APPLICATION = 0x400;
const u32 APP_ID_LIBRARY_APPLET_OF_SYSTEM_APPLET = 0x200;
// AppletUtility ids (3dbrew "APT:AppletUtility")
const u32 UTILITY_SLEEP_IF_SHELL_CLOSED = 4;
const u32 UTILITY_LOCK_TRANSITION = 5;
const u32 UTILITY_UNLOCK_TRANSITION = 7;
// a command with this bit ends the client thread once it is sent
const u32 COMMAND_FLAG_EXIT = 0x10000;
const size_t PARAMETER_SIZE_MAX = 0x1000;
// how long the loops wait before they try a busy service again
const s64 RETRY_WAIT_MSEC = 10;

// the service answers later
inline bool IsBusy(nn::Result result)
{
    return result == RESULT_BUSY_1 || result == RESULT_BUSY_2 || result == RESULT_BUSY_3;
}

inline void WaitToRetry()
{
    nn::os::Thread::SleepImpl(nn::fnd::TimeSpan::FromMilliSeconds(RETRY_WAIT_MSEC));
}
} // namespace

// 0x0011E59C | tier C
nn::Result GetTargetPlatform(nn::ptm::CTR::TargetPlatform* pPlatform)
{
    LockAndConnect();
    nn::Result result = APPLET::GetTargetPlatform(pPlatform);
    DisconnectAndUnlock();
    return result;
}

// 0x0011E768 (name after the command)
nn::Result SetApplicationCpuTimeLimit(u32 fixed, u32 percent)
{
    LockAndConnect();
    nn::Result result = APPLET::SetApplicationCpuTimeLimit(fixed, percent);
    DisconnectAndUnlock();
    return result;
}

// 0x0011E7D0 | nintendogs:bytes [tier A]
void Enable(bool waitForStart)
{
    if (waitForStart) {
        EnableSleep(false);
    }
    LockAndConnect();
    nn::err::CTR::ThrowFatalErrIfFailure(APPLET::Enable(GetAttribute()));
    DisconnectAndUnlock();
    if (IsApplication() && (GetAttribute() & 0x20) == 0) {
        SetTransitionType(TRANSITION_FIRST_WAKEUP);
        unsigned senderAppId;
        int size;
        WakeupState state = WaitForStarting(&senderAppId, GetInitialParamBuffer(), PARAMETER_SIZE_MAX, &size, 0, WAIT_INFINITE);
        SetInitialParamSenderId(senderAppId);
        SetInitialParamSize(size);
        SetInitialParamValid();
        SetInitialWakeupState(state);
    }
}

// 0x001250DC | nintendogs:bytes [tier A]
void LockTransition(unsigned transition, bool flag)
{
    struct
    {
        u32 transition;
        bool flag;
    } input;
    input.transition = transition;
    input.flag = flag;
    CallUtility(UTILITY_LOCK_TRANSITION, reinterpret_cast<const u8*>(&input), sizeof(input), 0, 0, 0);
}

// 0x00125110 | nintendogs:bytes [tier A]
void UnlockTransition(unsigned transition)
{
    CallUtility(UTILITY_UNLOCK_TRANSITION, reinterpret_cast<const u8*>(&transition), sizeof(transition), 0, 0, 0);
}

// 0x0012513C | fefates:bytes [tier B]
nn::Result RestartApplication(const void* pParameter, unsigned int size)
{
    nn::Result result = PrepareToJumpApplication(APP_JUMP_TYPE_RESTART, 0xFFFFFFFFFFFFFFFFULL, nn::fs::MEDIA_TYPE_NAND);
    if (result.IsFailure()) {
        return result;
    }
    return DoApplicationJump(static_cast<const unsigned char*>(pParameter), size, 0, 0);
}

// 0x001251DC | nintendogs:bytes [tier A]
void SleepIfShellClosed()
{
    CallUtility(UTILITY_SLEEP_IF_SHELL_CLOSED, 0, 0, 0, 0, 0);
}

// AppletUtility with the session; an empty input or output is one byte
// 0x0012AEF4 | nintendogs:bytes [tier A]
nn::Result CallUtility(unsigned utilityId, const unsigned char* pInput, unsigned inputSize, unsigned char* pOutput, unsigned outputSize, int* pResult)
{
    u32 input = 0;
    u32 output = 0;
    s32 utilityResult;
    LockAndConnect();
    unsigned char* pOutputBuffer = pOutput;
    unsigned outputBufferSize = outputSize;
    if (pOutput == 0 || outputSize == 0) {
        outputBufferSize = 1;
        pOutputBuffer = reinterpret_cast<unsigned char*>(&output);
    }
    if (pInput == 0 || inputSize == 0) {
        inputSize = 1;
        pInput = reinterpret_cast<const unsigned char*>(&input);
    }
    nn::Result result = APPLET::AppletUtility(utilityId, pInput, inputSize, pOutputBuffer, outputBufferSize, &utilityResult);
    nn::err::CTR::ThrowFatalErrIfFailure(result);
    if (pOutput == 0 || outputSize == 0) {
        utilityResult = 0;
    }
    if (pResult) {
        *pResult = utilityResult;
    }
    DisconnectAndUnlock();
    return result;
}

// 0x0012B0D0 | nintendogs:bytes [tier A]
bool CancelParameter(bool checkSender, unsigned senderAppId, bool checkReceiver, unsigned receiverAppId)
{
    LockAndConnect();
    bool isCanceled;
    nn::err::CTR::ThrowFatalErrIfFailure(APPLET::CancelParameter(checkSender, senderAppId, checkReceiver, receiverAppId, &isCanceled));
    DisconnectAndUnlock();
    return isCanceled;
}

// 0x0012B6D8 | nintendogs:bytes [tier A]
void NotifyToWait()
{
    LockAndConnect();
    nn::err::CTR::ThrowFatalErrIfFailure(APPLET::NotifyToWait(GetId()));
    DisconnectAndUnlock();
}

// only after the order to close (or a cancel)
// 0x0012B76C | fefates:bytes [tier B]
nn::Result CloseApplication(const unsigned char* pParameter, unsigned int size, nn::Handle handle)
{
    if (GetOrderToCloseState() == ORDER_TO_CLOSE_NONE && !IsReceivedWakeupByCancel()) {
        nndbgPanic();
    }
    return CloseApplicationCore(pParameter, size, handle);
}

// ends the application; does not return
// 0x0012B7A8 | fefates:bytes [tier B]
nn::Result CloseApplicationCore(const unsigned char* pParameter, unsigned int size, nn::Handle handle)
{
    nn::Result result;
    if (GetTransitionType() != TRANSITION_CLOSE_APPLICATION) {
        CancelLibraryAppletIfRegistered(false, 0);
        SetTransitionType(TRANSITION_CLOSE_APPLICATION);
        for (;;) {
            LockAndConnect();
            result = APPLET::PrepareToCloseApplication(true);
            DisconnectAndUnlock();
            if (!IsBusy(result)) {
                break;
            }
            WaitToRetry();
        }
        nn::err::CTR::ThrowFatalErrAllIfFailure(result);
    }
    CloseAppletHook(true);
    AssignGpuRight(false);
    for (;;) {
        LockAndConnect();
        result = APPLET::CloseApplication(pParameter, size, handle);
        DisconnectAndUnlock();
        if (!IsBusy(result)) {
            break;
        }
        WaitToRetry();
    }
    nn::err::CTR::ThrowFatalErrAllIfFailure(result);
    SetInactive();
    nn::svc::detail::ExitProcess();
    return result;
}

// 0x0012B908 | fefates:bytes [tier B]
nn::Result PrepareToJumpApplication(nn::applet::CTR::AppJumpType type, unsigned long long titleId, nn::fs::MediaType mediaType)
{
    nn::Result result;
    for (;;) {
        LockAndConnect();
        result = APPLET::PrepareToDoApplicationJump(type, titleId, mediaType);
        DisconnectAndUnlock();
        if (!IsBusy(result)) {
            break;
        }
        WaitToRetry();
    }
    return result;
}

// 0x0012B9A4 | nintendogs:bytes [tier A]
void ReplySleepQueryToManager(nn::applet::CTR::QueryReply reply)
{
    LockAndConnect();
    nn::err::CTR::ThrowFatalErrIfFailure(APPLET::ReplySleepQuery(GetId(), reply));
    DisconnectAndUnlock();
}

// 0x0012BA04 | nintendogs:bytes [tier A]
void ReplySleepNotificationCompleteToManager()
{
    LockAndConnect();
    nn::err::CTR::ThrowFatalErrIfFailure(APPLET::ReplySleepNotificationComplete(GetId()));
    DisconnectAndUnlock();
}

// sends a parameter, tries again while the receiver has not taken the last one
// 0x0012BA28 | nintendogs:callseq-callee [tier A]
nn::Result Send(unsigned destinationAppId, unsigned command, const unsigned char* pParameter, unsigned size, nn::Handle handle, nn::fnd::TimeSpan timeout)
{
    s64 startTick = GetTimeoutStart(timeout);
    bool isExit = (command & COMMAND_FLAG_EXIT) >> 16;
    for (;;) {
        const unsigned char* pData = pParameter;
        unsigned dataSize = size;
        if (size > PARAMETER_SIZE_MAX) {
            nndbgPanic();
        }
        if (pData == 0 || dataSize == 0) {
            pData = 0;
            dataSize = 0;
        }
        LockAndConnect();
        nn::Result result = APPLET::SendParameter(GetId(), destinationAppId, command, pData, dataSize, handle);
        if (result.IsSuccess() && isExit) {
            FinalizeClientThread();
        }
        DisconnectAndUnlock();
        if (result.IsSuccess() || result != RESULT_BUSY_3) {
            return result;
        }
        if (IsTimedOut(timeout, startTick)) {
            return result;
        }
        WaitToRetry();
    }
}

// looks at the next parameter without taking it
// 0x0012BCD0 | nintendogs:bytes [tier A]
nn::Result Glance(unsigned* pSenderAppId, unsigned* pCommand, unsigned char* pBuffer, unsigned bufferSize, int* pSize, nn::Handle* pHandle)
{
    LockAndConnect();
    unsigned senderAppId;
    unsigned command;
    u32 buffer;
    int size;
    nn::Handle handle;
    if (pSenderAppId == 0) {
        pSenderAppId = &senderAppId;
    }
    if (pCommand == 0) {
        pCommand = &command;
    }
    if (pBuffer == 0 || bufferSize == 0) {
        pBuffer = reinterpret_cast<unsigned char*>(&buffer);
        bufferSize = 0;
    }
    if (pSize == 0) {
        pSize = &size;
    }
    if (pHandle == 0) {
        pHandle = &handle;
    }
    nn::Result result = APPLET::GlanceParameter(pSenderAppId, GetId(), pCommand, pBuffer, bufferSize, pSize, pHandle);
    if (handle.IsValid()) {
        nn::svc::CloseHandle(handle);
    }
    DisconnectAndUnlock();
    return result;
}

// cancels the library applet this program started (if one is registered) and waits until this
// program runs again
// 0x00131770 | nintendogs:bytes [tier A]
nn::Result CancelLibraryAppletIfRegistered(bool isExiting, nn::applet::CTR::WakeupState* pWakeupState)
{
    nn::Result result;
    if (pWakeupState) {
        *pWakeupState = WAKEUP_STATE_NONE;
    }
    if (IsApplication()) {
        bool isRegistered;
        LockAndConnect();
        nn::err::CTR::ThrowFatalErrIfFailure(APPLET::IsRegistered(APP_ID_LIBRARY_APPLET_OF_APPLICATION, &isRegistered));
        DisconnectAndUnlock();
        if (!isRegistered) {
            return result;
        }
    }
    if (IsSystemApplet()) {
        bool isRegistered;
        LockAndConnect();
        nn::err::CTR::ThrowFatalErrIfFailure(APPLET::IsRegistered(APP_ID_LIBRARY_APPLET_OF_SYSTEM_APPLET, &isRegistered));
        DisconnectAndUnlock();
        if (!isRegistered) {
            return result;
        }
    }
    SetTransitionType(TRANSITION_CANCEL_LIBRARY_APPLET);
    for (;;) {
        LockAndConnect();
        result = APPLET::CancelLibraryApplet(isExiting);
        DisconnectAndUnlock();
        if (!IsBusy(result)) {
            break;
        }
        WaitToRetry();
    }
    if (result != nn::Result()) {
        return result;
    }
    WakeupState state = WaitForStarting(0, 0, 0, 0, 0, WAIT_INFINITE);
    if (pWakeupState) {
        *pWakeupState = state;
    }
    return result;
}

// 0x00131D24 | tier C
void AssignCameraRight(bool isAssigned)
{
    if (isAssigned) {
        nn::camera::CTR::detail::ArriveApplication();
    } else {
        nn::camera::CTR::detail::LeaveApplication();
    }
}

// 0x00480DBC (name is ours)
nn::Result GetApplicationRunningMode(nn::applet::CTR::ApplicationRunningMode* pMode)
{
    LockAndConnect();
    nn::Result result = APPLET::GetApplicationRunningMode(pMode);
    DisconnectAndUnlock();
    return result;
}
} // namespace detail
} // namespace CTR
} // namespace applet
} // namespace nn
