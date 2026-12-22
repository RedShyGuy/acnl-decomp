// applet_Wrapper.cpp (file name from the static initializer 0x00797D1C: s_CaptureBufferInfo,
// s_SleepAcceptedCallbackLock): starting other applets, the HOME menu and the screen capture
#include "nn/applet/CTR/detail/applet_APPLET.h"
#include "nn/applet/CTR/detail/applet_Timeout.h"
#include "nn/applet/CTR/detail/detail_Api.h"
#include "nn/dsp/CTR/CTR_Api.h"
#include "nn/err/CTR/CTR_Api.h"
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nn/os/os_CriticalSection.h"
#include "nn/os/os_Thread.h"
#include "nn/os/os_TransferMemoryBlock.h"
#include "nn/applet/CTR/applet_SysSleepAcceptedCallbackInfo.h"

namespace nn {
namespace applet {
namespace CTR {
namespace detail {
namespace {
const bit32 RESULT_ALREADY_PREPARED = 0xC8A0CFFC; // status, invalid state, 1020
const bit32 RESULT_NO_PARAMETER = 0xC8A0CFEF;    // status, invalid state, 1007
const bit32 RESULT_BUSY_1 = 0xC8A0CFF0;
const bit32 RESULT_BUSY_2 = 0xE0A0CC08;
const bit32 RESULT_BUSY_3 = 0xC8A0CC02;
// the internet browser applet (3dbrew "NS and APT Services", AppID)
const u32 APP_ID_INTERNET_BROWSER = 0x114;
// GetAppletProgramInfo flags (3dbrew "APT:GetAppletProgramInfo")
const u32 PROGRAM_INFO_FLAGS = 17;
// the commands of parameters (3dbrew "NS and APT Services", Command)
const u32 COMMAND_REQUEST = 2;
const u32 COMMAND_RESPONSE = 3;
const u32 COMMAND_REQUEST_FOR_SYS_APPLET = 16;
// the permissions of the capture buffer of the next applet (read / write)
const u32 CAPTURE_PERMISSION = 3;
// the screens (in pixels; the capture has 240 lines, rounded to 256 in the buffer)
const u32 TOP_WIDTH = 400;
const u32 BOTTOM_WIDTH = 320;
const u32 SCREEN_HEIGHT = 240;
const u32 TILE_SIZE = 8;
const s64 RETRY_WAIT_MSEC = 10;

inline bool IsBusy(nn::Result result)
{
    return result == RESULT_BUSY_1 || result == RESULT_BUSY_2 || result == RESULT_BUSY_3;
}

inline void WaitToRetry()
{
    nn::os::Thread::SleepImpl(nn::fnd::TimeSpan::FromMilliSeconds(RETRY_WAIT_MSEC));
}

// no sleep while another applet starts; afterwards as before
inline bool DisableSleepForTransition()
{
    bool isSleepEnabled = IsEnableSleep();
    if (isSleepEnabled) {
        DisableSleep(true);
    }
    return isSleepEnabled;
}

inline void RestoreSleep(bool isSleepEnabled)
{
    if (isSleepEnabled) {
        if (!IsEnableSleep()) {
            EnableSleep(true);
        }
    } else if (IsEnableSleep()) {
        DisableSleep(true);
    }
}

// the bytes of a pixel of a framebuffer format (RGBA8, RGB8, RGB565, RGB5A1, RGBA4)
inline u32 GetBytesPerPixel(u32 format)
{
    switch (format) {
    case 0:
        return 4;
    case 1:
        return 3;
    case 2:
    case 3:
    case 4:
        return 2;
    }
    return 0;
}

// the capture has no alpha
inline u32 GetCaptureBytesPerPixel(u32 format)
{
    u32 bytes = GetBytesPerPixel(format);
    return bytes > 3 ? 3 : bytes;
}

typedef void (*ConvertFunction)(unsigned*, const unsigned*, unsigned, const OffsetTable&);
} // namespace
} // namespace detail

namespace {
// LockTransition / UnlockTransition: the HOME menu transition
const u32 TRANSITION_HOME_MENU = 1;
const u32 APPLET_TYPE_SYSTEM = 2;
// the parameter of the jump to the manual: "ASHP" and a flag (meaning unknown)
const size_t MANUAL_PARAMETER_SIZE = 5;
} // namespace

namespace detail {
namespace {
// the commands of parameters (3dbrew "NS and APT Services", Command)
const u32 COMMAND_WAKEUP = 1;
const u32 COMMAND_WAKEUP_BY_EXIT = 10;
const u32 COMMAND_WAKEUP_BY_PAUSE = 11;
const u32 COMMAND_WAKEUP_BY_CANCEL = 12;
const u32 COMMAND_WAKEUP_BY_CANCELALL = 13;
const u32 COMMAND_WAKEUP_BY_POWER_BUTTON_CLICK = 14;
const u32 COMMAND_WAKEUP_TO_JUMP_HOME = 15;
const u32 COMMAND_WAKEUP_TO_LAUNCH_APPLICATION = 17;
const u32 COMMAND_18 = 18;
const u32 COMMAND_64 = 64;
const u32 COMMAND_65 = 65;

// the transition bit of the kind of the program for UnlockTransition
inline u32 GetTransitionBit()
{
    switch (GetAppletType()) {
    case 0:
        return 0x10;
    case 1:
        return 0x20;
    case 2:
        return 0x40;
    case 3:
        return 0x80;
    }
    return 0;
}
} // namespace
} // namespace detail
} // namespace CTR
} // namespace applet
} // namespace nn

// ARMCC's static initializer of the file: the constructors of the globals above
// 0x00797D1C (static initializer)

namespace nn {
namespace applet {
namespace CTR {
namespace detail {
// 0x00975B20
bool s_IsSleepEnabled;
// 0x00975B24
nn::applet::CTR::SysSleepAcceptedCallbackInfo* s_pSleepAcceptedCallbackHead;
// 0x00975B28
nn::applet::CTR::SysSleepAcceptedCallbackInfo* s_pSleepAcceptedCallbackTail;
// the callbacks of the program with their arguments (names are ours)
// 0x00975B2C
nn::applet::CTR::HomeButtonCallback s_HomeButtonCallback = NULL;
// 0x00975B6C
uptr s_HomeButtonCallbackArgument;
// 0x00975B30
nn::applet::CTR::RequestCallback s_RequestCallback = NULL;
// 0x00975B70
uptr s_RequestCallbackArgument;
// 0x00975B34
nn::applet::CTR::MessageCallback s_MessageCallback = NULL;
// 0x00975B74
uptr s_MessageCallbackArgument;
// 0x00975B38
nn::applet::CTR::NotificationCallback s_DspSleepCallback = NULL;
// 0x00975B78
uptr s_DspSleepCallbackArgument;
// 0x00975B3C
nn::applet::CTR::NotificationCallback s_DspWakeupCallback = NULL;
// 0x00975B7C
uptr s_DspWakeupCallbackArgument;
// 0x00975B40
nn::applet::CTR::SleepQueryCallback s_SleepQueryCallback = NULL;
// 0x00975B80
uptr s_SleepQueryCallbackArgument;
// 0x00975B44
nn::applet::CTR::NotificationCallback s_SleepCanceledCallback = NULL;
// 0x00975B84
uptr s_SleepCanceledCallbackArgument;
// 0x00975B48
nn::applet::CTR::NotificationCallback s_SleepAcceptedCallback = NULL;
// 0x00975B88
uptr s_SleepAcceptedCallbackArgument;
// 0x00975B4C
nn::applet::CTR::NotificationCallback s_AwakeCallback = NULL;
// 0x00975B8C
uptr s_AwakeCallbackArgument;
// 0x00975B50
nn::applet::CTR::NotificationCallback s_ShutdownCallback = NULL;
// 0x00975B90
uptr s_ShutdownCallbackArgument;
// 0x00975B54
nn::applet::CTR::NotificationCallback s_PowerButtonCallback = NULL;
// 0x00975B94
uptr s_PowerButtonCallbackArgument;
// 0x00975B58
nn::applet::CTR::NotificationCallback s_LeaveAppletCallback = NULL;
// 0x00975B98
uptr s_LeaveAppletCallbackArgument;
// 0x00975B5C
nn::applet::CTR::NotificationCallback s_OrderToCloseCallback = NULL;
// 0x00975B9C
uptr s_OrderToCloseCallbackArgument;
// 0x00975B60
nn::applet::CTR::NotificationCallback s_CloseHook1Callback = NULL;
// 0x00975BA0
uptr s_CloseHook1CallbackArgument;
// 0x00975B64
nn::applet::CTR::NotificationCallback s_CloseHook2Callback = NULL;
// 0x00975BA4
uptr s_CloseHook2CallbackArgument;
// 0x00975B68
nn::applet::CTR::ParameterCallback s_ParameterCallback = NULL;
// 0x00975BA8
uptr s_ParameterCallbackArgument;
// the layout of the captures in the buffer of the next applet
// 0x00AE1A5C
nn::applet::CTR::CaptureBufferInfo s_CaptureBufferInfo;
// 0x00AE1A7C
nn::os::CriticalSection s_SleepAcceptedCallbackLock((nn::os::CriticalSection::InitializeTag()));
} // namespace detail

// 0x0012010C | nintendogs:bytes [tier A]
void EnableSleep(bool sleepIfShellClosed)
{
    detail::s_IsSleepEnabled = true;
    if (sleepIfShellClosed) {
        detail::SleepIfShellClosed();
    }
}

// 0x001201C0 | nintendogs:bytes [tier A]
void InitializeWrapper()
{
    detail::SetReceiveCallback(ReceiveCallbackForCommands, 0);
    detail::s_HomeButtonCallback = 0;
    detail::s_HomeButtonCallbackArgument = 0;
    detail::s_RequestCallback = 0;
    detail::s_RequestCallbackArgument = 0;
    detail::s_MessageCallback = 0;
    detail::s_MessageCallbackArgument = 0;
    detail::s_DspSleepCallback = 0;
    detail::s_DspSleepCallbackArgument = 0;
    detail::s_DspWakeupCallback = 0;
    detail::s_DspWakeupCallbackArgument = 0;
    detail::s_SleepQueryCallback = 0;
    detail::s_SleepQueryCallbackArgument = 0;
    detail::s_SleepCanceledCallback = 0;
    detail::s_SleepCanceledCallbackArgument = 0;
    detail::s_SleepAcceptedCallback = 0;
    detail::s_SleepAcceptedCallbackArgument = 0;
    detail::s_AwakeCallback = 0;
    detail::s_AwakeCallbackArgument = 0;
    detail::s_ShutdownCallback = 0;
    detail::s_ShutdownCallbackArgument = 0;
    detail::s_PowerButtonCallback = 0;
    detail::s_PowerButtonCallbackArgument = 0;
    detail::s_LeaveAppletCallback = 0;
    detail::s_LeaveAppletCallbackArgument = 0;
    detail::s_OrderToCloseCallback = 0;
    detail::s_OrderToCloseCallbackArgument = 0;
    detail::s_ParameterCallback = 0;
    detail::s_ParameterCallbackArgument = 0;
}

// 0x00124830 (name is ours)
void SetAwakeCallback(nn::applet::CTR::NotificationCallback callback, uptr argument)
{
    detail::s_AwakeCallback = callback;
    detail::s_AwakeCallbackArgument = argument;
}

// 0x00124844 (name is ours)
void SetSleepQueryCallback(nn::applet::CTR::SleepQueryCallback callback, uptr argument)
{
    detail::s_SleepQueryCallback = callback;
    detail::s_SleepQueryCallbackArgument = argument;
}

// 0x00124894 (name is ours)
void SetSleepCanceledCallback(nn::applet::CTR::NotificationCallback callback, uptr argument)
{
    detail::s_SleepCanceledCallback = callback;
    detail::s_SleepCanceledCallbackArgument = argument;
}

// the callback of the client thread: handles the notifications and parameters the program has not
// taken itself; true when the program should see the event too
// 0x001248A8 | fefates:bytes [tier B]
bool ReceiveCallbackForCommands(unsigned int)
{
    bool result = true;
    HomeButtonState absoluteState = detail::GetAbsoluteHomeButtonState();

    if (IsToCallShutdownCallback()) {
        if (detail::s_ShutdownCallback) {
            detail::s_ShutdownCallback(detail::s_ShutdownCallbackArgument);
        }
        ClearShutdownCallbackFlag();
    }

    if (detail::GetOrderToCloseState() != ORDER_TO_CLOSE_NONE) {
        if (detail::s_OrderToCloseCallback) {
            detail::s_OrderToCloseCallback(detail::s_OrderToCloseCallbackArgument);
        }
        return result;
    }

    if (absoluteState == HOME_BUTTON_SINGLE || absoluteState == HOME_BUTTON_DOUBLE) {
        bool isActive = detail::IsActive();
        HomeButtonState state = detail::GetAbsoluteHomeButtonState();
        detail::ClearAbsoluteHomeButtonState();
        if (detail::s_HomeButtonCallback == 0 ||
            detail::s_HomeButtonCallback(detail::s_HomeButtonCallbackArgument, isActive, state)) {
            if (isActive && GetHomeButtonState() == HOME_BUTTON_NONE) {
                SetHomeButtonState(state);
            }
        }
        return false;
    }

    if (detail::GetSleepSysState() != 0) {
        switch (detail::GetSleepSysState()) {
        case 1: {
            // NOTIFICATION_SLEEP_QUERY
            QueryReply reply = REPLY_REJECT;
            if (detail::GetOrderToCloseState() == ORDER_TO_CLOSE_NONE && !IsReceivedWakeupByCancel()) {
                if (detail::s_SleepQueryCallback) {
                    reply = detail::s_SleepQueryCallback(detail::s_SleepQueryCallbackArgument);
                }
                if (!detail::s_IsSleepEnabled && detail::IsActive()) {
                    reply = REPLY_REJECT;
                }
            }
            ReplySleepQuery(reply);
            break;
        }
        case 2: {
            // NOTIFICATION_SLEEP_ACCEPTED
            SetSleepNotificationState(SLEEP_NOTIFICATION_SLEEPING);
            if (detail::s_SleepAcceptedCallback && detail::GetOrderToCloseState() == ORDER_TO_CLOSE_NONE &&
                !IsReceivedWakeupByCancel()) {
                detail::s_SleepAcceptedCallback(detail::s_SleepAcceptedCallbackArgument);
            }
            {
                nn::os::CriticalSection::ScopedLock lock(detail::s_SleepAcceptedCallbackLock);
                for (SysSleepAcceptedCallbackInfo* pInfo = detail::s_pSleepAcceptedCallbackHead; pInfo != 0;
                     pInfo = pInfo->m_pNext) {
                    if (pInfo->m_Callback) {
                        pInfo->m_Callback(pInfo->m_Argument);
                    }
                }
            }
            detail::ReplySleepNotificationCompleteToManager();
            break;
        }
        case 3:
            // NOTIFICATION_SLEEP_AWAKE
            nn::dsp::CTR::Awake();
            if (detail::s_AwakeCallback && detail::GetOrderToCloseState() == ORDER_TO_CLOSE_NONE &&
                !IsReceivedWakeupByCancel()) {
                detail::s_AwakeCallback(detail::s_AwakeCallbackArgument);
            }
            SetSleepNotificationState(SLEEP_NOTIFICATION_AWAKE);
            break;
        case 4:
            // NOTIFICATION_SLEEP_CANCELED_BY_OPEN
            if (detail::s_SleepCanceledCallback && detail::GetOrderToCloseState() == ORDER_TO_CLOSE_NONE &&
                !IsReceivedWakeupByCancel()) {
                detail::s_SleepCanceledCallback(detail::s_SleepCanceledCallbackArgument);
            }
            break;
        }
        detail::ClearSleepSysState();
        return false;
    }

    if (IsToCallPowerButtonCallback()) {
        if (detail::s_PowerButtonCallback) {
            detail::s_PowerButtonCallback(detail::s_PowerButtonCallbackArgument);
        }
        ClearPowerButtonCallbackFlag();
        return result;
    }

    // a parameter
    nn::Handle handle;
    u32 senderAppId;
    u32 command;
    s32 size;
    nn::err::CTR::ThrowFatalErrIfFailure(
        detail::Glance(&senderAppId, &command, detail::s_ParameterBuffer, sizeof(detail::s_ParameterBuffer), &size, &handle));
    switch (command) {
    case 2: {
        // COMMAND_REQUEST: answered with COMMAND_RESPONSE
        nn::Handle replyHandle;
        u32 request = size >= 32 ? *reinterpret_cast<u32*>(detail::s_ParameterBuffer) : 0;
        if (detail::s_RequestCallback) {
            detail::s_RequestCallback(detail::s_RequestCallbackArgument, request, &replyHandle);
        }
        detail::CancelParameter(true, senderAppId, false, 0);
        detail::Send(senderAppId, 3, 0, 0, replyHandle, WAIT_INFINITE);
        result = false;
        break;
    }
    case 5:
        // COMMAND_MESSAGE
        detail::CancelParameter(true, senderAppId, false, 0);
        if (detail::s_MessageCallback) {
            detail::s_MessageCallback(detail::s_MessageCallbackArgument, senderAppId,
                                        detail::s_ParameterBuffer, size, handle);
        }
        result = false;
        break;
    case 8:
        // COMMAND_DSP_SLEEP
        if (detail::s_DspSleepCallback) {
            detail::s_DspSleepCallback(detail::s_DspSleepCallbackArgument);
        }
        detail::AssignDspRight(false);
        result = false;
        break;
    case 9:
        // COMMAND_DSP_WAKEUP
        detail::AssignDspRight(true);
        if (detail::s_DspWakeupCallback) {
            detail::s_DspWakeupCallback(detail::s_DspWakeupCallbackArgument);
        }
        result = false;
        break;
    }
    if (handle.IsValid()) {
        nn::svc::CloseHandle(handle);
    }
    return result;
}

namespace detail {
// waits until the program runs again (after it started another one); what woke it up
// 0x0012B124 | nintendogs:bytes-fuzzy [tier A]
nn::applet::CTR::WakeupState WaitForStarting(unsigned* pSenderAppId, unsigned char* pBuffer, unsigned bufferSize, int* pSize, nn::Handle* pHandle, nn::fnd::TimeSpan timeout)
{
    unsigned lastSenderAppId = 0;
    unsigned command = 0;
    TransitionType transition = GetTransitionType();
    SetTransitionType(TRANSITION_NONE);
    if (transition == TRANSITION_NO_WAIT) {
        if (pSenderAppId) {
            *pSenderAppId = 0;
        }
        if (pSize) {
            *pSize = 0;
        }
        if (pHandle) {
            *pHandle = INVALID_HANDLE;
        }
        return WAKEUP_STATE_NONE;
    }
    NotifyToWait();
    SetInactive();
    if (transition == TRANSITION_FIRST_WAKEUP) {
        SetTransitionType(TRANSITION_NONE);
    } else {
        SleepIfShellClosed();
    }

    nn::Result result;
    for (;;) {
        bool isDone = true;
        nn::Handle handle;
        unsigned senderAppId;
        unsigned receivedCommand;
        int size;
        result = Receive(&senderAppId, &receivedCommand, pBuffer, bufferSize, &size, &handle, timeout);
        if (result.GetDescription() != (RESULT_NO_PARAMETER & 0x3FF)) {
            if (result.IsSuccess() && s_ParameterCallback) {
                isDone = s_ParameterCallback(s_ParameterCallbackArgument, senderAppId, receivedCommand,
                                               pBuffer, bufferSize, size, handle);
            }
            lastSenderAppId = senderAppId;
            command = receivedCommand;
            if (pSize) {
                *pSize = size;
            }
            if (pHandle) {
                *pHandle = handle;
            }
        }
        if (!isDone) {
            continue;
        }
        if (pSenderAppId) {
            *pSenderAppId = lastSenderAppId;
        }
        if (result.IsFailure()) {
            break;
        }
        if (command == COMMAND_WAKEUP || command == COMMAND_WAKEUP_BY_PAUSE || command == COMMAND_WAKEUP_BY_EXIT ||
            command == COMMAND_WAKEUP_BY_CANCEL || command == COMMAND_WAKEUP_BY_CANCELALL ||
            command == COMMAND_WAKEUP_TO_JUMP_HOME || command == COMMAND_WAKEUP_BY_POWER_BUTTON_CLICK ||
            command == COMMAND_WAKEUP_TO_LAUNCH_APPLICATION || command == COMMAND_18 || command == COMMAND_64 ||
            command == COMMAND_65) {
            SetActive();
            break;
        }
    }
    if (result.GetDescription() == (RESULT_NO_PARAMETER & 0x3FF)) {
        return static_cast<WakeupState>(-1);
    }

    if (GetAppletType() == 0 && transition != TRANSITION_CANCEL_LIBRARY_APPLET && command != COMMAND_WAKEUP_BY_CANCEL &&
        command != COMMAND_WAKEUP) {
        AssignGpuRight(true);
        nn::err::CTR::ThrowFatalErrIfFailure(RestoreVramSysArea());
    }

    WakeupState state;
    switch (command) {
    case COMMAND_WAKEUP:
        state = WAKEUP_STATE_WAKEUP;
        break;
    case COMMAND_WAKEUP_BY_EXIT:
        state = WAKEUP_STATE_BY_EXIT;
        break;
    case COMMAND_WAKEUP_BY_PAUSE:
        state = WAKEUP_STATE_BY_PAUSE;
        break;
    case COMMAND_WAKEUP_BY_CANCEL:
        state = WAKEUP_STATE_BY_CANCEL;
        nn::dsp::CTR::OrderToWaitForFinalize();
        SetReceivedWakeupByCancelFlag();
        break;
    case COMMAND_WAKEUP_BY_CANCELALL:
        state = WAKEUP_STATE_BY_CANCEL_ALL;
        nn::dsp::CTR::OrderToWaitForFinalize();
        break;
    case COMMAND_WAKEUP_BY_POWER_BUTTON_CLICK:
        state = WAKEUP_STATE_BY_POWER_BUTTON_CLICK;
        break;
    case COMMAND_WAKEUP_TO_JUMP_HOME:
        state = WAKEUP_STATE_TO_JUMP_HOME;
        SetHomeButtonState(HOME_BUTTON_SINGLE);
        SetExpectationToJumpToHome(true);
        break;
    case COMMAND_WAKEUP_TO_LAUNCH_APPLICATION:
        state = WAKEUP_STATE_TO_LAUNCH_APPLICATION;
        break;
    case COMMAND_18:
        state = WAKEUP_STATE_COMMAND_18;
        break;
    case COMMAND_64:
    case COMMAND_65:
        state = static_cast<WakeupState>(command);
        break;
    default:
        state = WAKEUP_STATE_WAKEUP;
        break;
    }

    // the DSP (and the camera) come back unless the program is canceled or replaced
    if (state != WAKEUP_STATE_BY_CANCEL && state != WAKEUP_STATE_BY_CANCEL_ALL &&
        state != WAKEUP_STATE_TO_LAUNCH_APPLICATION) {
        AssignDspRight(true);
        if (GetAppletType() == 0 &&
            (transition == TRANSITION_JUMP_TO_HOME_MENU || transition == TRANSITION_START_SYSTEM_APPLET)) {
            AssignCameraRight(true);
        }
    }

    if (state == WAKEUP_STATE_WAKEUP || state == WAKEUP_STATE_BY_EXIT || state == WAKEUP_STATE_BY_PAUSE ||
        state == WAKEUP_STATE_BY_CANCEL || state == WAKEUP_STATE_BY_CANCEL_ALL ||
        state == WAKEUP_STATE_BY_POWER_BUTTON_CLICK || state == WAKEUP_STATE_TO_LAUNCH_APPLICATION ||
        state == WAKEUP_STATE_COMMAND_64 || state == WAKEUP_STATE_COMMAND_65) {
        UnlockTransition(GetTransitionBit());
        SleepIfShellClosed();
    }
    if (state == WAKEUP_STATE_TO_JUMP_HOME) {
        LockTransition(TRANSITION_HOME_MENU, true);
    }
    if (transition == TRANSITION_JUMP_TO_HOME_MENU || transition == TRANSITION_START_LIBRARY_APPLET ||
        transition == TRANSITION_START_SYSTEM_APPLET || transition == TRANSITION_APPLICATION_JUMP) {
        if (state != WAKEUP_STATE_BY_CANCEL && state != WAKEUP_STATE_BY_CANCEL_ALL &&
            state != WAKEUP_STATE_COMMAND_18) {
            AssignGpuRight(true);
        }
        if (GetAppletType() == 0 && state != WAKEUP_STATE_TO_JUMP_HOME) {
            SetHomeButtonState(HOME_BUTTON_NONE);
            UnlockTransition(TRANSITION_HOME_MENU);
            SleepIfShellClosed();
        }
    }
    return state;
}
} // namespace detail

// 0x00131644 | fefates:bytes [tier B]
void CloseAppletHook(bool prepareToExit)
{
    if (prepareToExit) {
        PrepareToExit();
    }
    if (detail::s_CloseHook1Callback) {
        detail::s_CloseHook1Callback(detail::s_CloseHook1CallbackArgument);
    }
    if (detail::s_CloseHook2Callback) {
        detail::s_CloseHook2Callback(detail::s_CloseHook2CallbackArgument);
    }
}

namespace detail {
// 0x003E2270 (name is ours)
nn::Result FinalizeModule98()
{
    return nn::Result(0xC8A18A00); // status, invalid state, module 98, 512: not supported
}
} // namespace detail

// 0x0047F8C4 | nintendogs:bytes [tier A]
void DisableSleep(bool rejectQuery)
{
    detail::s_IsSleepEnabled = false;
    if (rejectQuery) {
        SetSleepNotificationState(SLEEP_NOTIFICATION_REJECTED);
        detail::ReplySleepQueryToManager(REPLY_REJECT);
    }
}

// 0x0047F8FC | fefates:bytes [tier B]
void JumpToManual()
{
    u8 parameter[MANUAL_PARAMETER_SIZE];
    parameter[0] = 'A';
    parameter[4] = 1;
    parameter[1] = 'S';
    parameter[2] = 'H';
    parameter[3] = 'P';
    nn::Handle handle = INVALID_HANDLE;
    detail::LockTransition(TRANSITION_HOME_MENU, true);
    SetExpectationToJumpToHome(false);
    if (GetAppletType() == 0 || GetAppletType() == APPLET_TYPE_SYSTEM) {
        detail::CancelLibraryAppletIfRegistered(false, 0);
        if (detail::s_LeaveAppletCallback) {
            detail::s_LeaveAppletCallback(detail::s_LeaveAppletCallbackArgument);
        }
    }
    detail::PrepareToJumpToHomeMenu();
    detail::JumpToHomeMenu(parameter, MANUAL_PARAMETER_SIZE, handle);
}

// 0x0047F9B0 | nintendogs:callgraph [tier A]
bool IsEnableSleep()
{
    return detail::s_IsSleepEnabled;
}

namespace detail {
// 0x0047FA2C (name is ours)
bool IsInternetBrowserAvailable()
{
    u16 version;
    LockAndConnect();
    nn::Result result = APPLET::GetAppletProgramInfo(APP_ID_INTERNET_BROWSER, PROGRAM_INFO_FLAGS, &version);
    DisconnectAndUnlock();
    if (result.IsFailure()) {
        return false;
    }
    bool isStandard;
    LockAndConnect();
    result = APPLET::IsStandardMemoryLayout(&isStandard);
    DisconnectAndUnlock();
    if (result.IsFailure() || !isStandard) {
        return false;
    }
    return true;
}
} // namespace detail

// 0x0047FAC8 (name is ours)
void JumpToHomeMenuIfRequested()
{
    bool isSleepEnabled = IsEnableSleep();
    if (isSleepEnabled) {
        DisableSleep(true);
    }
    if (IsExpectedToJumpToHomeMenu() || GetHomeButtonState() != HOME_BUTTON_NONE) {
        SetExpectationToJumpToHome(false);
        if (GetAppletType() == 0 || GetAppletType() == APPLET_TYPE_SYSTEM) {
            detail::CancelLibraryAppletIfRegistered(false, 0);
            if (detail::s_LeaveAppletCallback) {
                detail::s_LeaveAppletCallback(detail::s_LeaveAppletCallbackArgument);
            }
        }
        detail::PrepareToJumpToHomeMenu();
        detail::JumpToHomeMenu(0, 0, INVALID_HANDLE);
    }
    detail::WaitForStarting(0, 0, 0, 0, 0, WAIT_INFINITE);
    if (isSleepEnabled) {
        EnableSleep(true);
    }
}

// 0x0047FBF0 (name is ours)
void JumpToRequestedSystemApplet()
{
    bool isSleepEnabled = IsEnableSleep();
    if (isSleepEnabled) {
        DisableSleep(true);
    }
    detail::CancelLibraryAppletIfRegistered(false, 0);
    if (detail::s_LeaveAppletCallback) {
        detail::s_LeaveAppletCallback(detail::s_LeaveAppletCallbackArgument);
    }
    u32 homeMenuAppId;
    u32 requestedAppId;
    detail::GetAppletManInfo(POS_SYS, 0, &requestedAppId, &homeMenuAppId, 0);
    if (requestedAppId == 0 || requestedAppId == homeMenuAppId) {
        detail::PrepareToJumpToHomeMenu();
        detail::JumpToHomeMenu(0, 0, INVALID_HANDLE);
    } else {
        detail::PrepareToStartSystemApplet(requestedAppId);
        detail::StartSystemApplet(requestedAppId, 0, 0, INVALID_HANDLE);
    }
    detail::WaitForStarting(0, 0, 0, 0, 0, WAIT_INFINITE);
    if (isSleepEnabled) {
        EnableSleep(true);
    }
}

// 0x0047FD28 | nintendogs:bytes [tier A]
void nn::applet::CTR::SysSleepAcceptedCallbackInfo::Unregister()
{
    nn::os::CriticalSection::ScopedLock lock(detail::s_SleepAcceptedCallbackLock);
    for (SysSleepAcceptedCallbackInfo* pInfo = detail::s_pSleepAcceptedCallbackHead; pInfo != 0; pInfo = pInfo->m_pNext) {
        if (pInfo == this) {
            SysSleepAcceptedCallbackInfo* pPrev = pInfo->m_pPrev;
            SysSleepAcceptedCallbackInfo* pNext = pInfo->m_pNext;
            if (pPrev == 0) {
                detail::s_pSleepAcceptedCallbackHead = pNext;
            } else {
                pPrev->m_pNext = pNext;
            }
            if (pNext == 0) {
                detail::s_pSleepAcceptedCallbackTail = pPrev;
            } else {
                pNext->m_pPrev = pPrev;
            }
            pInfo->m_pPrev = 0;
            pInfo->m_pNext = 0;
            return;
        }
    }
}

// inserts the callback before the first one with a higher priority
// 0x0047FDA8 | nintendogs:bytes [tier A]
void nn::applet::CTR::SysSleepAcceptedCallbackInfo::Register()
{
    nn::os::CriticalSection::ScopedLock lock(detail::s_SleepAcceptedCallbackLock);
    if (m_pPrev != 0 || m_pNext != 0) {
        return;
    }
    SysSleepAcceptedCallbackInfo* pInfo = detail::s_pSleepAcceptedCallbackHead;
    if (pInfo == this) {
        return;
    }
    if (pInfo == 0) {
        detail::s_pSleepAcceptedCallbackHead = this;
        detail::s_pSleepAcceptedCallbackTail = this;
        m_pPrev = 0;
        return;
    }
    for (; pInfo != 0; pInfo = pInfo->m_pNext) {
        if (pInfo->m_Priority > m_Priority) {
            m_pNext = pInfo;
            m_pPrev = pInfo->m_pPrev;
            if (pInfo->m_pPrev == 0) {
                detail::s_pSleepAcceptedCallbackHead = this;
            } else {
                pInfo->m_pPrev->m_pNext = this;
            }
            pInfo->m_pPrev = this;
            return;
        }
    }
    detail::s_pSleepAcceptedCallbackTail->m_pNext = this;
    m_pPrev = detail::s_pSleepAcceptedCallbackTail;
    m_pNext = 0;
    detail::s_pSleepAcceptedCallbackTail = this;
}

namespace detail {
// captures both screens into the transfer memory the library applet sends back
// 0x0047FEA0 | nintendogs:callseq [tier A]
nn::Result CaptureScreen(unsigned appId)
{
    nn::applet::CTR::AppletDisplayInfo displayInfo;
    GetDisplayInfo(&displayInfo);
    WaitForRegister(appId, WAIT_INFINITE);
    s_CaptureBufferInfo.screens[0].format = displayInfo.screens[0].format;
    s_CaptureBufferInfo.screens[1].format = displayInfo.screens[1].format;
    s_CaptureBufferInfo.is3D = displayInfo.screens[0].leftAddress != displayInfo.screens[0].rightAddress;
    CalcCaptureBufferInfo(&s_CaptureBufferInfo);
    nn::os::TransferMemoryBlock block;
    Send(appId, COMMAND_REQUEST, reinterpret_cast<const unsigned char*>(&s_CaptureBufferInfo), sizeof(s_CaptureBufferInfo),
         INVALID_HANDLE, WAIT_INFINITE);
    nn::Handle handle;
    WaitToCaptureScreen(appId, &handle);
    AttachTransferMemoryHandle(&block, handle, s_CaptureBufferInfo.size, CAPTURE_PERMISSION);
    CaptureDisplayBuffer(block.GetAddress(), &displayInfo, &s_CaptureBufferInfo);
    block.Finalize();
    SendCaptureBufferInfo(reinterpret_cast<const unsigned char*>(&s_CaptureBufferInfo), sizeof(s_CaptureBufferInfo));
    return nn::Result();
}

// 0x0047FFD4 | nintendogs:bytes [tier A]
void GetDisplayInfo(nn::applet::CTR::AppletDisplayInfo* pInfo)
{
    if (pInfo == 0) {
        return;
    }
    nn::gxlow::CTR::DisplayCaptureInfo info;
    nn::gxlow::CTR::ImportDisplayCaptureInfo(&info);
    pInfo->screens[0].leftAddress = reinterpret_cast<uptr>(info.top.leftFramebuffer);
    pInfo->screens[0].rightAddress = reinterpret_cast<uptr>(info.top.rightFramebuffer);
    pInfo->screens[1].leftAddress = reinterpret_cast<uptr>(info.bottom.leftFramebuffer);
    pInfo->screens[1].rightAddress = reinterpret_cast<uptr>(info.bottom.rightFramebuffer);
    pInfo->screens[0].format = info.top.format;
    pInfo->screens[1].format = info.bottom.format;
    pInfo->screens[0].stride = info.top.stride;
    pInfo->screens[1].stride = info.bottom.stride;
}

// an 8x8 tile of a 16 bit framebuffer (lines left to right) in the block order of the GPU
// 0x00480198 | nintendogs:bytes [tier A]
void ConvertL16ToB16(unsigned* pOutput, const unsigned* pInput, unsigned stride, const nn::applet::CTR::detail::OffsetTable& table)
{
    for (s32 i = 4; i > 0; i--) {
        // two 2x2 blocks below each other
        const unsigned* pLine = pInput + table.offsets[i];
        *pOutput++ = pLine[0];
        *pOutput++ = pLine[stride];
        *pOutput++ = pLine[1];
        *pOutput++ = pLine[stride + 1];
        pLine += stride * 2;
        *pOutput++ = pLine[0];
        *pOutput++ = pLine[stride];
        *pOutput++ = pLine[1];
        *pOutput++ = pLine[stride + 1];
    }
}

// the same for 24 bit pixels (two lines of four pixels in six words)
// 0x00480208 | nintendogs:bytes [tier A]
void ConvertL24ToB24(unsigned* pOutput, const unsigned* pInput, unsigned stride, const nn::applet::CTR::detail::OffsetTable& table)
{
    for (s32 i = 4; i > 0; i--) {
        // two blocks of 2x2 pixels below each other
        const unsigned* pLine = pInput + table.offsets[i];
        const unsigned* pNext = pLine + stride;
        *pOutput++ = pLine[0];
        *pOutput++ = (pLine[1] & 0xFFFF) | (pNext[0] << 16);
        *pOutput++ = (pNext[0] >> 16) | (pNext[1] << 16);
        *pOutput++ = (pLine[1] >> 16) | (pLine[2] << 16);
        *pOutput++ = (pLine[2] >> 16) | (pNext[1] & 0xFFFF0000);
        *pOutput++ = pNext[2];
        pLine += stride * 2;
        pNext = pLine + stride;
        *pOutput++ = pLine[0];
        *pOutput++ = (pLine[1] & 0xFFFF) | (pNext[0] << 16);
        *pOutput++ = (pNext[0] >> 16) | (pNext[1] << 16);
        *pOutput++ = (pLine[1] >> 16) | (pLine[2] << 16);
        *pOutput++ = (pLine[2] >> 16) | (pNext[1] & 0xFFFF0000);
        *pOutput++ = pNext[2];
    }
}

// true when the applet is registered before the timeout
// 0x004802E8 | nintendogs:callseq-callee [tier A]
bool WaitForRegister(unsigned appId, nn::fnd::TimeSpan timeout)
{
    s64 startTick = GetTimeoutStart(timeout);
    for (;;) {
        bool isRegistered;
        LockAndConnect();
        nn::err::CTR::ThrowFatalErrIfFailure(APPLET::IsRegistered(appId, &isRegistered));
        DisconnectAndUnlock();
        if (isRegistered) {
            return true;
        }
        if (IsTimedOut(timeout, startTick)) {
            return false;
        }
        WaitToRetry();
    }
}

// 0x0048046C | nintendogs:bytes [tier A]
void GetAppletManInfo(nn::applet::CTR::AppletPos pos, nn::applet::CTR::AppletPos* pPos, unsigned* pRequestedAppId, unsigned* pHomeMenuAppId, unsigned* pActiveAppId)
{
    nn::applet::CTR::AppletPos activePos;
    u32 requestedAppId;
    u32 homeMenuAppId;
    u32 activeAppId;
    LockAndConnect();
    nn::err::CTR::ThrowFatalErrIfFailure(
        APPLET::GetAppletManInfo(pos, &activePos, &requestedAppId, &homeMenuAppId, &activeAppId));
    DisconnectAndUnlock();
    if (pPos) {
        *pPos = activePos;
    }
    if (pRequestedAppId) {
        *pRequestedAppId = requestedAppId;
    }
    if (pHomeMenuAppId) {
        *pHomeMenuAppId = homeMenuAppId;
    }
    if (pActiveAppId) {
        *pActiveAppId = activeAppId;
    }
}

// waits for the answer of the applet to the capture request (with the transfer memory)
// 0x0048089C | nintendogs:callseq-callee [tier A]
nn::Result WaitToCaptureScreen(unsigned appId, nn::Handle* pHandle)
{
    for (;;) {
        bool isDone = true;
        nn::Handle handle;
        unsigned senderAppId;
        unsigned command;
        int size;
        nn::Result result = Receive(&senderAppId, &command, 0, 0, &size, &handle, WAIT_INFINITE);
        if (result.GetDescription() != (RESULT_NO_PARAMETER & 0x3FF)) {
            if (result.IsSuccess() && s_ParameterCallback) {
                isDone = s_ParameterCallback(s_ParameterCallbackArgument, senderAppId, command, 0, 0,
                                               size, handle);
            }
            if (pHandle) {
                *pHandle = handle;
            }
        }
        if (!isDone) {
            continue;
        }
        if (result.IsFailure() || (command == COMMAND_RESPONSE && senderAppId == appId)) {
            return result;
        }
    }
}

// the offsets and the size of the captures (the bottom screen first, then the top screen, the
// right eye after the left one in 3D)
// 0x00480998 | nintendogs:callseq-callee [tier A]
void CalcCaptureBufferInfo(nn::applet::CTR::CaptureBufferInfo* pInfo)
{
    u32 offset = GetCaptureBytesPerPixel(pInfo->screens[1].format) * BOTTOM_WIDTH * 256;
    pInfo->screens[1].rightOffset = 0;
    pInfo->screens[1].leftOffset = 0;
    pInfo->screens[0].rightOffset = offset;
    pInfo->screens[0].leftOffset = offset;
    offset += GetCaptureBytesPerPixel(pInfo->screens[0].format) * TOP_WIDTH * 256;
    if (pInfo->is3D) {
        pInfo->screens[0].rightOffset = offset;
        offset += GetCaptureBytesPerPixel(pInfo->screens[0].format) * TOP_WIDTH * 256;
    }
    pInfo->size = offset + GetCaptureBytesPerPixel(pInfo->screens[0].format) * (512 - TOP_WIDTH) * 256;
}

// 0x00480ACC | nintendogs:callseq [tier A]
nn::Result SendCaptureBufferInfo(const unsigned char* pInfo, unsigned size)
{
    LockAndConnect();
    nn::Result result = APPLET::SendCaptureBufferInfo(pInfo, size);
    DisconnectAndUnlock();
    return result;
}

// 0x00480AF8 | nintendogs:bytes [tier A]
nn::Result PrepareToJumpToHomeMenu()
{
    SetTransitionType(TRANSITION_JUMP_TO_HOME_MENU);
    for (;;) {
        LockAndConnect();
        nn::Result result = APPLET::PrepareToJumpToHomeMenu();
        DisconnectAndUnlock();
        if (!IsBusy(result)) {
            return result;
        }
        WaitToRetry();
    }
}

// 0x00480B84 | nintendogs:bytes [tier A]
void CaptureDisplayBuffer(unsigned address, const nn::applet::CTR::AppletDisplayInfo* pDisplayInfo, const nn::applet::CTR::CaptureBufferInfo* pBufferInfo)
{
    if (pDisplayInfo == 0 || pBufferInfo == 0) {
        return;
    }
    if (pBufferInfo->is3D) {
        CaptureDisplayBufferCore(address + pBufferInfo->screens[1].leftOffset, pDisplayInfo, true, false);
        CaptureDisplayBufferCore(address + pBufferInfo->screens[0].leftOffset, pDisplayInfo, false, false);
        CaptureDisplayBufferCore(address + pBufferInfo->screens[0].rightOffset, pDisplayInfo, false, true);
    } else {
        CaptureDisplayBufferCore(address + pBufferInfo->screens[1].leftOffset, pDisplayInfo, true, false);
        CaptureDisplayBufferCore(address + pBufferInfo->screens[0].leftOffset, pDisplayInfo, false, false);
    }
}

// copies a screen into the capture buffer, tile by tile (240 lines rounded up to 256)
// 0x00480C18 | nintendogs:callgraph [tier A]
void CaptureDisplayBufferCore(unsigned address, const nn::applet::CTR::AppletDisplayInfo* pDisplayInfo, bool isBottom, bool isRight)
{
    u32 width = isBottom ? BOTTOM_WIDTH : TOP_WIDTH;
    const nn::applet::CTR::AppletDisplayInfo::Screen& screen = pDisplayInfo->screens[isBottom];
    const unsigned* pSource = reinterpret_cast<const unsigned*>(isRight ? screen.rightAddress : screen.leftAddress);
    u32 format = screen.format;
    u32 bitsPerPixel = format == 0 ? 24 : GetBytesPerPixel(format) * 8;
    u32 strideWords = screen.stride / 4;
    u32 tileWords = bitsPerPixel * TILE_SIZE / 4;
    u32 gapWords = bitsPerPixel * 16 / 4;

    OffsetTable table;
    ConvertFunction convert;
    switch (format) {
    case 0:
    case 1:
        table.offsets[1] = 3 + strideWords * 4;
        table.offsets[2] = strideWords * 4;
        table.offsets[0] = 0;
        table.offsets[3] = 3;
        table.offsets[4] = 0;
        convert = ConvertL24ToB24;
        break;
    case 2:
    case 3:
    case 4:
        table.offsets[1] = 2 + strideWords * 4;
        table.offsets[2] = strideWords * 4;
        table.offsets[0] = 0;
        table.offsets[3] = 2;
        table.offsets[4] = 0;
        convert = ConvertL16ToB16;
        break;
    default:
        return;
    }
    if (address == 0) {
        return;
    }
    unsigned* pOutput = reinterpret_cast<unsigned*>(address);
    for (u32 x = 0; x < width; x += TILE_SIZE) {
        const unsigned* pInput = pSource;
        for (u32 y = 0; y < SCREEN_HEIGHT; y += TILE_SIZE) {
            convert(pOutput, pInput, strideWords, table);
            pInput += bitsPerPixel / 4;
            pOutput += tileWords;
        }
        pSource += strideWords * TILE_SIZE;
        pOutput += gapWords;
    }
}

// 0x00480DE0 | nintendogs:bytes [tier A]
nn::Result AttachTransferMemoryHandle(nn::os::TransferMemoryBlock* pBlock, nn::Handle handle, unsigned size, unsigned permission)
{
    return pBlock->AttachAndMap(handle, size, permission, CAPTURE_PERMISSION);
}

// 0x00480DF4 | nintendogs:bytes [tier A]
nn::Result PrepareToStartSystemApplet(unsigned appId)
{
    CancelLibraryAppletIfRegistered(false, 0);
    SetTransitionType(TRANSITION_START_SYSTEM_APPLET);
    bool isSleepEnabled = DisableSleepForTransition();
    nn::Result result;
    for (;;) {
        LockAndConnect();
        result = APPLET::PrepareToStartSystemApplet(appId);
        DisconnectAndUnlock();
        if (!IsBusy(result)) {
            break;
        }
        WaitToRetry();
    }
    RestoreSleep(isSleepEnabled);
    if (IsApplication() && result == RESULT_ALREADY_PREPARED) {
        result = nn::Result();
    }
    return result;
}

// 0x00480F00 | nintendogs:bytes [tier A]
nn::Result PrepareToStartLibraryApplet(unsigned appId)
{
    SetTransitionType(TRANSITION_START_LIBRARY_APPLET);
    bool isSleepEnabled = DisableSleepForTransition();
    nn::Result result;
    for (;;) {
        LockAndConnect();
        result = APPLET::PrepareToStartLibraryApplet(appId);
        DisconnectAndUnlock();
        if (!IsBusy(result)) {
            break;
        }
        WaitToRetry();
    }
    RestoreSleep(isSleepEnabled);
    if (result == RESULT_ALREADY_PREPARED) {
        result = nn::Result();
    }
    return result;
}

// the capture for the HOME menu / a system applet (it maps the buffer itself)
// 0x00480FEC | nintendogs:callseq [tier A]
nn::Result CaptureScreenForSystemApplet(unsigned appId)
{
    nn::applet::CTR::AppletDisplayInfo displayInfo;
    GetDisplayInfo(&displayInfo);
    WaitForRegister(appId, WAIT_INFINITE);
    s_CaptureBufferInfo.screens[0].format = displayInfo.screens[0].format;
    s_CaptureBufferInfo.screens[1].format = displayInfo.screens[1].format;
    s_CaptureBufferInfo.is3D = displayInfo.screens[0].leftAddress != displayInfo.screens[0].rightAddress;
    CalcCaptureBufferInfo(&s_CaptureBufferInfo);
    Send(appId, COMMAND_REQUEST_FOR_SYS_APPLET, reinterpret_cast<const unsigned char*>(&s_CaptureBufferInfo),
         sizeof(s_CaptureBufferInfo), INVALID_HANDLE, WAIT_INFINITE);
    WaitToCaptureScreen(appId, 0);
    SendCaptureBufferInfo(reinterpret_cast<const unsigned char*>(&s_CaptureBufferInfo), sizeof(s_CaptureBufferInfo));
    return nn::Result();
}

// 0x004810B8 (name after the command)
nn::Result SetScreenCapturePostPermission(u8 permission)
{
    LockAndConnect();
    nn::Result result = APPLET::SetScreenCapturePostPermission(permission);
    DisconnectAndUnlock();
    return result;
}

// encrypts with the console key: the output has a 16 byte MAC more
// 0x004810DC | tier C
nn::Result Wrap(void* pOutput, const void* pInput, unsigned size, int nonceOffset, unsigned nonceSize)
{
    LockAndConnect();
    nn::Result result = APPLET::Wrap(pOutput, pInput, size + 16, size, nonceOffset, nonceSize);
    DisconnectAndUnlock();
    return result;
}

// 0x00481128 (name after the command)
nn::Result Wrap1(void* pOutput, const void* pInput, unsigned size, int nonceOffset, unsigned nonceSize)
{
    LockAndConnect();
    nn::Result result = APPLET::Wrap1(pOutput, pInput, size + 16, size, nonceOffset, nonceSize);
    DisconnectAndUnlock();
    return result;
}

// 0x00481614 | tier C
nn::Result Unwrap(void* pOutput, const void* pInput, unsigned size, int nonceOffset, unsigned nonceSize)
{
    LockAndConnect();
    nn::Result result = APPLET::Unwrap(pOutput, pInput, size - 16, size, nonceOffset, nonceSize);
    DisconnectAndUnlock();
    return result;
}

// 0x00481660 (name after the command)
nn::Result Unwrap1(void* pOutput, const void* pInput, unsigned size, int nonceOffset, unsigned nonceSize)
{
    LockAndConnect();
    nn::Result result = APPLET::Unwrap1(pOutput, pInput, size - 16, size, nonceOffset, nonceSize);
    DisconnectAndUnlock();
    return result;
}
} // namespace detail
} // namespace CTR
} // namespace applet
} // namespace nn
