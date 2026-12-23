// The public functions of applet_API.cpp and applet_Wrapper.cpp (file names from the static
// initializers 0x00788744 and 0x00797D1C)
#include "nn/applet/CTR/CTR_Api.h"
#include "nn/applet/CTR/applet_SysSleepAcceptedCallbackInfo.h"
#include "nn/applet/CTR/detail/applet_APPLET.h"
#include "nn/applet/CTR/detail/detail_Api.h"
#include <string.h>
#include "nn/cfg/CTR/CTR_Api.h"
#include "nn/dbg/dbg_Api.h"
#include "nn/ndm/ndm_Api.h"
#include "nn/nwm/CTR/CTR_Api.h"
#include "nn/dsp/CTR/CTR_Api.h"
#include "nn/err/CTR/CTR_Api.h"
#include "nn/os/os_CriticalSection.h"
#include "nn/os/os_ReaderWriterLock.h"
#include "nn/srv/srv_Api.h"
#include "nn/srv/srv_NotificationHandler.h"
#include "nn/svc/svc_Api.h"
#include "nn/applet/CTR/detail/applet_Timeout.h"
#include "nn/camera/CTR/detail/detail_Api.h"
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nn/nfp/CTR/CTR_Api.h"
#include "nn/os/os_Thread.h"

namespace nn {
namespace applet {
namespace CTR {
namespace {
// the program id of an application (3dbrew "NS and APT Services", AppID)
const u32 APP_ID_APPLICATION = 0x300;
// the priority of the client thread of an application
const s32 CLIENT_THREAD_PRIORITY = 15;
// the srv: notification "terminate" (3dbrew "SRV:GetNotificationType")
const u32 NOTIFICATION_EXIT = 0x100;
// GetAppletProgramInfo flags (3dbrew "APT:GetAppletProgramInfo")
const u32 PROGRAM_INFO_FLAGS = 17;
// AppletUtility ids (3dbrew "APT:AppletUtility")
const u32 UTILITY_START_EXIT_TASK = 0x10;
// LockTransition / UnlockTransition: the HOME menu transition
const u32 TRANSITION_HOME_MENU = 1;
// the attribute bits of IsHomeMenuResident (names are ours)
const u32 ATTRIBUTE_RESIDENT = 0x20000000;
const u32 ATTRIBUTE_HOME_MENU = 0x10000000;
const u32 ATTRIBUTE_TYPE_MASK = 7;

// a handler for the exit notification of srv: (it does nothing; the class name is from the RTTI)
class ExitHandler : public nn::srv::NotificationHandler
{
public:
    virtual void HandleNotification(); // 0x004DD2DC
};

// 0x00AE0A4C
ExitHandler s_ExitHandler;

// 0x004DD2DC
void ExitHandler::HandleNotification()
{
    // nothing to do: empty in the original
}

// the internet browser (the names are ours)
const u32 APP_ID_INTERNET_BROWSER = 0x114;
// the URL is the parameter of the applet
const u32 BROWSER_PARAMETER_SIZE = 0x400;
// StartInternetBrowser (module applet)
const bit32 RESULT_INVALID_URL = 0xE0A13C01;           // usage, 1
const bit32 RESULT_BROWSER_NOT_AVAILABLE = 0xE0A13C02; // usage, 2
const bit32 RESULT_BROWSER_NOT_NOW = 0xC8A13C03;       // status, 3
// wifi states (nwm::CTR::GetWifiState) in which the browser does not start (meaning not known)
const u8 WIFI_STATE_3 = 3;
const u8 WIFI_STATE_4 = 4;
const u8 WIFI_STATE_6 = 6;
} // namespace

namespace detail {
namespace {
// results (module 51 applet; the names are ours)
const bit32 RESULT_NOT_ALLOWED = 0xC8A0CC04;     // status, invalid state, 4: not an application / system applet
const bit32 RESULT_BUSY_1 = 0xC8A0CFF0;
const bit32 RESULT_BUSY_2 = 0xE0A0CC08;
const bit32 RESULT_BUSY_3 = 0xC8A0CC02;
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

// results (module 51 applet; the names are ours)
const bit32 RESULT_NO_PARAMETER = 0xC8A0CFEF;       // status, invalid state, 1007
const bit32 RESULT_ALREADY_INITIALIZED = 0xE0A0CFF9; // permanent, invalid state, 1017
// what ReleaseGpuRight returns when the right is not held (gsp results, ignored)
const bit32 RESULT_GPU_RIGHT_NOT_HELD_1 = 0xD8A02A05;
const bit32 RESULT_GPU_RIGHT_NOT_HELD_2 = 0xD9001BF7;
const size_t JUMP_PARAMETER_SIZE_MAX = 0x300;
const size_t JUMP_HMAC_SIZE_MAX = 0x20;
} // namespace
} // namespace detail
} // namespace CTR
} // namespace applet
} // namespace nn

// ARMCC's static initializer of the file (applet_API.cpp): the constructors of the globals above
// 0x00788744 (static initializer)

namespace nn {
namespace applet {
namespace CTR {
namespace detail {
// (never used)
// 0x00975AD0
bool s_Unknown975AD0;
// 0x00975AD1
bool s_IsVramSaved;
// 0x00975AD2
bool s_IsInitialized;
// 0x00975AD3
bool s_HasGpuRight;
// 0x00975AD4
bool s_IsDspSleptByApplet;
// taken for writing by PrepareToExit (made on the first InitializeConnect)
// 0x00975AD8
nn::os::ReaderWriterLock* s_pExitLock;
} // namespace detail

// 0x00975ADC (name is ours)
const nn::Handle INVALID_HANDLE;

namespace detail {
// 0x00975AE0
u64 s_ExitLockStorage[1];
} // namespace detail

// 0x00975AE8 (name is ours)
const nn::fnd::TimeSpan WAIT_INFINITE = nn::fnd::TimeSpan::FromNanoSeconds(-1);
// 0x00975AF0 (name is ours)
const nn::fnd::TimeSpan WAIT_NONE = nn::fnd::TimeSpan::FromNanoSeconds(0);

// 0x0011CDF4 (name is ours)
nn::Result Initialize(u32 attribute)
{
    if (IsInitializedByLauncher()) {
        return nn::Result();
    }
    detail::s_HasGpuRight = true;
    attribute &= ~ATTRIBUTE_TYPE_MASK;
    nn::srv::RegisterNotificationHandler(&s_ExitHandler, NOTIFICATION_EXIT);
    nn::Result result = detail::InitializeConnect(APP_ID_APPLICATION, attribute, CLIENT_THREAD_PRIORITY);
    if (result.IsFailure()) {
        return result;
    }
    detail::LockAndConnect();
    detail::APPLET::SetScreenCapturePostPermission(0);
    detail::DisconnectAndUnlock();
    return nn::Result();
}

namespace detail {
// 0x0011E5C0 | fefates:bytes [tier B]
nn::Result InitializeConnect(unsigned int appId, unsigned int attribute, int priority)
{
    if (s_IsInitialized) {
        return nn::Result(RESULT_ALREADY_INITIALIZED);
    }
    s_IsInitialized = true;
    if (s_pExitLock == 0) {
        s_pExitLock = new (s_ExitLockStorage) nn::os::ReaderWriterLock();
        s_pExitLock->Initialize();
    }
    Connect();

    nn::Handle mutex;
    unsigned state;
    unsigned newAttribute;
    nn::Result result = APPLET::GetLockHandle(&mutex, attribute, &newAttribute, &state);
    if (result.IsFailure()) {
        Disconnect();
        return result;
    }
    InitializeMutex(mutex);
    SetPowerButtonState(static_cast<PowerButtonState>(state & 1));
    SetOrderToCloseState(static_cast<OrderToCloseState>((state & 2) >> 1));
    Disconnect();
    SetId(appId);
    SetAttribute(newAttribute);
    if (IsInfoAccess()) {
        return nn::Result();
    }

    LockAndConnect();
    SetActive();
    nn::Handle parameterEvent;
    nn::Handle notificationEvent;
    nn::err::CTR::ThrowFatalErrIfFailure(APPLET::Initialize(GetId(), GetAttribute(), &notificationEvent, &parameterEvent));
    InitializeWrapper();
    InitializeClientThread(priority, parameterEvent, notificationEvent);
    DisconnectAndUnlock();
    if (!IsApplication()) {
        nn::gxlow::CTR::SetAppletMode();
    }
    return nn::Result();
}
} // namespace detail

// 0x0011E75C (name after the command)
nn::Result SetApplicationCpuTimeLimit(u32 percent)
{
    return detail::SetApplicationCpuTimeLimit(1, percent);
}

// 0x0012016C | nintendogs:callgraph [tier A]
bool IsInitialized()
{
    return detail::s_IsInitialized;
}

// 0x0012017C | nintendogs:bytes [tier A]
void ReplySleepQuery(nn::applet::CTR::QueryReply reply)
{
    switch (reply) {
    case REPLY_REJECT:
        SetSleepNotificationState(SLEEP_NOTIFICATION_REJECTED);
        detail::ReplySleepQueryToManager(reply);
        break;
    case REPLY_ACCEPT:
        SetSleepNotificationState(SLEEP_NOTIFICATION_ACCEPTED);
        detail::ReplySleepQueryToManager(reply);
        break;
    case REPLY_LATER:
        SetSleepNotificationState(SLEEP_NOTIFICATION_LATER);
        break;
    }
}

// 0x00124868 (name is ours)
void ClearSleepCallbacks()
{
    SetSleepQueryCallback(0, 0);
    SetAwakeCallback(0, 0);
    SetSleepCanceledCallback(0, 0);
}

namespace detail {
// 0x00125188 | nintendogs:bytes [tier A]
nn::Result RestoreVramSysArea()
{
    if (!s_IsVramSaved) {
        return nn::Result();
    }
    s_IsVramSaved = false;
    return nn::gxlow::CTR::RestoreVramSysArea();
}
} // namespace detail

// 0x001251C0 | nintendogs:bytes [tier A]
void ClearHomeButtonState()
{
    SetHomeButtonState(HOME_BUTTON_NONE);
    detail::UnlockTransition(TRANSITION_HOME_MENU);
    detail::SleepIfShellClosed();
}

// 0x00125238 (name is ours)
nn::Result CloseApplication(const u8* pParameter, u32 size, nn::Handle handle)
{
    return detail::CloseApplicationCore(pParameter, size, handle);
}

namespace detail {
// waits for a parameter (or a command of the client thread) up to the timeout
// 0x0012523C | fefates:bytes [tier B]
nn::Result Receive(unsigned int* pSenderAppId, unsigned int* pCommand, unsigned char* pBuffer, unsigned int bufferSize, int* pSize, nn::Handle* pHandle, nn::fnd::TimeSpan timeout)
{
    if (timeout.GetNanoSeconds() == WAIT_INFINITE.GetNanoSeconds()) {
        return TryReceive(pSenderAppId, pCommand, pBuffer, bufferSize, pSize, pHandle, false);
    }
    s64 startTick = GetTimeoutStart(timeout);
    for (;;) {
        nn::Result result = TryReceive(pSenderAppId, pCommand, pBuffer, bufferSize, pSize, pHandle, true);
        if (result.IsSuccess()) {
            return result;
        }
        if (result == RESULT_NO_PARAMETER && IsTimedOut(timeout, startTick)) {
            return result;
        }
        WaitToRetry();
    }
}

// takes a parameter when the control event is signalled (or waits for it); a command of the
// client thread comes first
// 0x0012ADC0 | nintendogs:bytes-fuzzy [tier A]
nn::Result TryReceive(unsigned* pSenderAppId, unsigned* pCommand, unsigned char* pBuffer, unsigned bufferSize, int* pSize, nn::Handle* pHandle, bool noWait)
{
    if (noWait) {
        if (!TryWaitForControlEvent()) {
            return nn::Result(RESULT_NO_PARAMETER);
        }
    } else {
        WaitForControlEvent();
    }

    nn::Result result;
    if (GetMessageCommand() != 0) {
        *pCommand = GetMessageCommand();
        SetMessageCommand(0);
        ClearControlEvent();
        if (pSenderAppId) {
            *pSenderAppId = 0;
        }
        if (pSize) {
            *pSize = 0;
        }
        if (pHandle) {
            *pHandle = INVALID_HANDLE;
        }
        result = nn::Result();
    } else {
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
            bufferSize = 0;
            pBuffer = reinterpret_cast<unsigned char*>(&buffer);
        }
        if (pSize == 0) {
            pSize = &size;
        }
        if (pHandle == 0) {
            pHandle = &handle;
        }
        LockAndConnect();
        result = APPLET::ReceiveParameter(pSenderAppId, GetId(), pCommand, pBuffer, bufferSize, pSize, pHandle);
        DisconnectAndUnlock();
        if (handle.IsValid()) {
            nn::svc::CloseHandle(handle);
        }
    }
    ClearControlEvent();
    return result;
}

// the DSP sleeps while another program runs
// 0x0012AFD4 | nintendogs:bytes [tier A]
void AssignDspRight(bool isAssigned)
{
    if (isAssigned) {
        if (s_IsDspSleptByApplet) {
            nn::dsp::CTR::WakeUp();
            s_IsDspSleptByApplet = false;
        }
    } else if (nn::dsp::CTR::IsComponentLoaded()) {
        nn::dsp::CTR::Sleep();
        s_IsDspSleptByApplet = true;
    }
}

// 0x0012B024 | nintendogs:bytes [tier A]
void AssignGpuRight(bool isAssigned)
{
    if (isAssigned) {
        s_HasGpuRight = true;
        nn::err::CTR::ThrowFatalErrIfFailure(nn::gxlow::CTR::AcquireGpuRight());
    } else if (s_HasGpuRight) {
        s_HasGpuRight = false;
        nn::Result result = nn::gxlow::CTR::ReleaseGpuRight();
        if (result != RESULT_GPU_RIGHT_NOT_HELD_1 && result != RESULT_GPU_RIGHT_NOT_HELD_2) {
            nn::err::CTR::ThrowFatalErrIfFailure(result);
        }
    }
}

// starts another application (or this one again); does not return
// 0x0012B58C | fefates:bytes [tier B]
nn::Result DoApplicationJump(const unsigned char* pParameter, unsigned int size, const unsigned char* pHmac, unsigned int hmacSize)
{
    SetTransitionType(TRANSITION_APPLICATION_JUMP);
    nn::gxlow::CTR::StopLcdDisplay();
    AssignDspRight(false);
    AssignGpuRight(false);
    nn::camera::CTR::detail::LeaveApplication();
    if (pParameter == 0) {
        size = 0;
    } else if (size > JUMP_PARAMETER_SIZE_MAX) {
        size = JUMP_PARAMETER_SIZE_MAX;
    }
    if (pHmac == 0) {
        hmacSize = 0;
    } else if (hmacSize > JUMP_HMAC_SIZE_MAX) {
        hmacSize = JUMP_HMAC_SIZE_MAX;
    }
    nn::Result result;
    for (;;) {
        LockAndConnect();
        result = APPLET::DoApplicationJump(pParameter, size, pHmac, hmacSize);
        DisconnectAndUnlock();
        if (!IsBusy(result)) {
            break;
        }
        WaitToRetry();
    }
    nn::err::CTR::ThrowFatalErrIfFailure(result);
    SetInactive();
    CloseAppletHook(true);
    nn::svc::detail::ExitProcess();
    return result;
}
} // namespace detail

// 0x001372E8 | tier C
void PrepareToExit()
{
    detail::s_pExitLock->LockForWrite();
}

// 0x0047F9C0 | fefates:bytes [tier B]
nn::Result GetAppletVersion(unsigned int appId, unsigned short* pVersion)
{
    detail::LockAndConnect();
    nn::Result result = detail::APPLET::GetAppletProgramInfo(appId, PROGRAM_INFO_FLAGS, pVersion);
    detail::DisconnectAndUnlock();
    return result;
}

// 0x0047F9F8 | fefates:bytes [tier B]
bool IsHomeMenuResident()
{
    u32 attribute = GetAttribute();
    return IsSystemApplet() && (attribute & ATTRIBUTE_RESIDENT) && (attribute & ATTRIBUTE_HOME_MENU);
}

// 0x0047FA28 (name is ours)
bool IsInternetBrowserAvailable()
{
    return detail::IsInternetBrowserAvailable();
}

// 0x0047FA98 (name after 3dbrew)
nn::Result StartExitTask(bool flag)
{
    return detail::CallUtility(UTILITY_START_EXIT_TASK, reinterpret_cast<const u8*>(&flag), sizeof(flag), 0, 0, 0);
}

// 0x0047FD14 (name is ours)
bool IsSleepReplyPending()
{
    return GetSleepNotificationState() == SLEEP_NOTIFICATION_LATER;
}

// 0x0047FE7C | nintendogs:bytes [tier A]
bool IsExpectedToProcessHomeButton()
{
    return IsExpectedToJumpToHomeMenu() || GetHomeButtonState() != HOME_BUTTON_NONE;
}

namespace detail {
// leaves the application for the HOME menu (the program waits in WaitForStarting)
// 0x00480038 | tier C
nn::Result JumpToHomeMenu(const unsigned char* pParameter, unsigned int size, nn::Handle handle)
{
    nn::applet::CTR::AppletPos pos;
    u32 requestedAppId;
    u32 homeMenuAppId;
    u32 activeAppId;
    LockAndConnect();
    nn::err::CTR::ThrowFatalErrIfFailure(
        APPLET::GetAppletManInfo(POS_NONE, &pos, &requestedAppId, &homeMenuAppId, &activeAppId));
    DisconnectAndUnlock();
    u32 appId = homeMenuAppId;
    if (IsApplication()) {
        for (;;) {
            bool isRegistered;
            LockAndConnect();
            nn::err::CTR::ThrowFatalErrIfFailure(APPLET::IsRegistered(appId, &isRegistered));
            DisconnectAndUnlock();
            if (isRegistered) {
                break;
            }
            WaitToRetry();
        }
        s_IsVramSaved = true;
        nn::gxlow::CTR::SaveVramSysArea();
        CaptureScreenForSystemApplet(appId);
        nn::nfp::CTR::Finalize();
        FinalizeModule98();
    }
    AssignDspRight(false);
    AssignGpuRight(false);
    nn::camera::CTR::detail::LeaveApplication();
    LockAndConnect();
    nn::Result result = APPLET::JumpToHomeMenu(pParameter, size, handle);
    nn::err::CTR::ThrowFatalErrIfFailure(result);
    DisconnectAndUnlock();
    SetInactive();
    return result;
}

// 0x004804F0 | tier C (confirmed by the code)
nn::Result StartSystemApplet(unsigned int appId, const unsigned char* pParameter, unsigned int size, nn::Handle handle)
{
    if (!IsApplication() && !IsSystemApplet()) {
        return nn::Result(RESULT_NOT_ALLOWED);
    }
    if (IsSystemApplet()) {
        AssignDspRight(false);
        AssignGpuRight(false);
    } else if (IsApplication()) {
        s_IsVramSaved = true;
        nn::gxlow::CTR::SaveVramSysArea();
        nn::nfp::CTR::Finalize();
        FinalizeModule98();
        AssignDspRight(false);
        AssignGpuRight(false);
        nn::camera::CTR::detail::LeaveApplication();
    }
    bool isSleepEnabled = DisableSleepForTransition();
    nn::Result result;
    for (;;) {
        LockAndConnect();
        result = APPLET::StartSystemApplet(appId, pParameter, size, handle);
        DisconnectAndUnlock();
        if (!IsBusy(result)) {
            break;
        }
        WaitToRetry();
    }
    RestoreSleep(isSleepEnabled);
    nn::err::CTR::ThrowFatalErrAllIfFailure(result);
    SetInactive();
    if (IsApplication()) {
        result = CaptureScreenForSystemApplet(appId);
    }
    if (IsSystemApplet() && !IsHomeMenuResident()) {
        nn::svc::detail::ExitProcess();
    }
    return result;
}

// 0x00480710 | nintendogs:callgraph [tier A]
nn::Result StartLibraryApplet(unsigned appId, const unsigned char* pParameter, unsigned size, nn::Handle handle)
{
    if (!IsApplication() && !IsSystemApplet()) {
        return nn::Result(RESULT_NOT_ALLOWED);
    }
    if (IsApplication()) {
        s_IsVramSaved = true;
        nn::gxlow::CTR::SaveVramSysArea();
        nn::nfp::CTR::Finalize();
        FinalizeModule98();
    }
    CaptureScreen(appId);
    AssignGpuRight(false);
    bool isSleepEnabled = DisableSleepForTransition();
    nn::Result result;
    for (;;) {
        LockAndConnect();
        result = APPLET::StartLibraryApplet(appId, pParameter, size, handle);
        DisconnectAndUnlock();
        if (!IsBusy(result)) {
            break;
        }
        WaitToRetry();
    }
    RestoreSleep(isSleepEnabled);
    nn::err::CTR::ThrowFatalErrAllIfFailure(result);
    SetInactive();
    return result;
}
} // namespace detail

// starts the internet browser with an http or https URL and waits until it has started (name is
// ours)
// 0x0048A6F4 (name is ours)
nn::Result StartInternetBrowser(const char* url)
{
    nn::Result result;
    if (!detail::IsInternetBrowserAvailable()) {
        result = nn::Result(RESULT_BROWSER_NOT_AVAILABLE);
    } else if (strncmp(url, "http://", 7) != 0 && strncmp(url, "https://", 8) != 0) {
        result = nn::Result(RESULT_INVALID_URL);
    } else {
        u8 wifiState = nn::nwm::CTR::GetWifiState();
        nn::ndm::CTR::ExclusiveMode mode;
        if (wifiState == WIFI_STATE_3 || wifiState == WIFI_STATE_4 || wifiState == WIFI_STATE_6 ||
            (nn::ndm::QueryExclusiveMode(mode).IsSuccess() && mode == nn::ndm::CTR::EXCLUSIVE_MODE_LOCAL_COMMUNICATIONS)) {
            result = nn::Result(RESULT_BROWSER_NOT_NOW);
        } else {
            if (detail::PrepareToStartSystemApplet(APP_ID_INTERNET_BROWSER).IsFailure()) {
                nndbgPanic();
            }
            result = detail::StartSystemApplet(APP_ID_INTERNET_BROWSER, reinterpret_cast<const u8*>(url),
                                               BROWSER_PARAMETER_SIZE, INVALID_HANDLE);
            if (IsFailure(result)) {
                nndbgPanic();
            }
            detail::WaitForStarting(0, 0, 0, 0, 0, WAIT_INFINITE);
            return result;
        }
    }
    nn::err::CTR::ThrowFatalErr(result, nn::err::CTR::GetCurrentAddress());
    return result;
}

// the parental controls restrict the internet browser (name is ours)
// 0x0048A83C (name is ours)
bool IsInternetBrowserRestricted()
{
    nn::cfg::CTR::ParentalControlInfo info;
    nn::cfg::CTR::GetParentalControlInfo(&info);
    return (info.flags & nn::cfg::CTR::ParentalControlInfo::FLAG_ENABLED) &&
           (info.flags & nn::cfg::CTR::ParentalControlInfo::FLAG_RESTRICT_INTERNET_BROWSER);
}
} // namespace CTR
} // namespace applet
} // namespace nn
