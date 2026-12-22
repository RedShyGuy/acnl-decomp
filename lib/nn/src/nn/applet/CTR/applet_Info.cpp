// The state of the applet: its id and attribute, the notifications the client thread noted and the
// transition (file name is ours; one file, because its functions share one base address)
#include "nn/applet/CTR/CTR_Api.h"

namespace nn {
namespace applet {
namespace CTR {
namespace {
const u32 ATTRIBUTE_TYPE_MASK = 7;
const u32 APPLET_TYPE_SYSTEM = 2;
const u32 APPLET_TYPE_INFO_ACCESS = 6;
} // namespace

namespace detail {
// 0x00975AF8
bool s_IsInitializedByLauncher;
// 0x00975AF9
bool s_IsActive;
// 0x00975AFA
nn::applet::CTR::HomeButtonState s_AbsoluteHomeButtonState;
// the notification of the sleep that is not handled yet (1 query, 2 accepted, 3 awake, 4 canceled)
// 0x00975AFB
u8 s_SleepSysState;
// 0x00975AFC
u8 s_ShutdownState;
// 0x00975AFD
nn::applet::CTR::PowerButtonState s_PowerButtonState;
// 0x00975AFE
nn::applet::CTR::OrderToCloseState s_OrderToCloseState;
// 0x00975AFF
bool s_IsToCallPowerButtonCallback;
// 0x00975B00
bool s_IsToCallShutdownCallback;
// 0x00975B01
bool s_IsReceivedWakeupByCancel;
// 0x00975B02
nn::applet::CTR::TransitionType s_TransitionType;
// 0x00975B03
nn::applet::CTR::SleepNotificationState s_SleepNotificationState;
// 0x00975B04
nn::applet::CTR::HomeButtonState s_HomeButtonState;
// 0x00975B05
bool s_IsExpectedToJumpToHome;
// the command the client thread made from a notification (COMMAND_HOME_BUTTON_*)
// 0x00975B08
u32 s_MessageCommand;
// 0x00975B0C
u32 s_Id;
// 0x00975B10
u32 s_Attribute;
} // namespace detail

// 0x0011E58C (name is ours)
bool IsInitializedByLauncher()
{
    return detail::s_IsInitializedByLauncher;
}

// 0x0012012C | nintendogs:callgraph [tier A]
u32 GetAttribute()
{
    return detail::s_Attribute;
}

// 0x0012013C | nintendogs:bytes [tier A]
bool IsInfoAccess()
{
    return (detail::s_Attribute & ATTRIBUTE_TYPE_MASK) == APPLET_TYPE_INFO_ACCESS;
}

// 0x0012015C | tier C
void SetAttribute(unsigned int attribute)
{
    detail::s_Attribute = attribute;
}

// 0x00120254 | tier C
void SetId(unsigned int id)
{
    detail::s_Id = id;
}

// 0x00124800 | nintendogs:callgraph [tier A]
u32 GetAppletType()
{
    return detail::s_Attribute & ATTRIBUTE_TYPE_MASK;
}

// 0x00124814 | nintendogs:bytes [tier A]
bool IsApplication()
{
    return (detail::s_Attribute & ATTRIBUTE_TYPE_MASK) == 0;
}

// 0x00124858 | tier C
bool IsReceivedWakeupByCancel()
{
    return detail::s_IsReceivedWakeupByCancel;
}

// 0x00124D60 | tier C
void SetExpectationToJumpToHome(bool isExpected)
{
    detail::s_IsExpectedToJumpToHome = isExpected;
}

// 0x00124D70 | fefates:callgraph [tier C]
void SetReceivedWakeupByCancelFlag()
{
    detail::s_IsReceivedWakeupByCancel = true;
}

namespace detail {
// 0x00125208 | tier C
void SetPowerButtonState(nn::applet::CTR::PowerButtonState state)
{
    s_PowerButtonState = state;
}

// 0x00125218 | tier C
nn::applet::CTR::OrderToCloseState GetOrderToCloseState()
{
    return s_OrderToCloseState;
}

// 0x00125228 | tier C
void SetOrderToCloseState(nn::applet::CTR::OrderToCloseState state)
{
    s_OrderToCloseState = state;
}

// 0x00125500 | nintendogs:callgraph [tier A]
bool IsActive()
{
    return s_IsActive;
}

// 0x00125510 | tier C
void SetActive()
{
    s_IsActive = true;
}
} // namespace detail

// 0x0012ACE0 | tier C
nn::applet::CTR::TransitionType GetTransitionType()
{
    return detail::s_TransitionType;
}

// 0x0012ACF0 | tier C
void SetMessageCommand(unsigned int command)
{
    detail::s_MessageCommand = command;
}

// 0x0012AD00 | nintendogs:callgraph [tier A]
void SetTransitionType(nn::applet::CTR::TransitionType type)
{
    detail::s_TransitionType = type;
}

// 0x0012AD10 | nintendogs:callgraph [tier A]
nn::applet::CTR::HomeButtonState GetHomeButtonState()
{
    return detail::s_HomeButtonState;
}

// 0x0012AD20 | nintendogs:callgraph [tier A]
void SetHomeButtonState(nn::applet::CTR::HomeButtonState state)
{
    detail::s_HomeButtonState = state;
}

// 0x0012AD30 (name is ours)
void SetShutdownCallbackFlag()
{
    detail::s_IsToCallShutdownCallback = true;
}

// 0x0012AD44 | tier C
bool IsToCallShutdownCallback()
{
    return detail::s_IsToCallShutdownCallback;
}

// 0x0012AD54 | tier C
void ClearShutdownCallbackFlag()
{
    detail::s_IsToCallShutdownCallback = false;
}

// 0x0012AD68 | nintendogs:callgraph [tier A]
void SetSleepNotificationState(nn::applet::CTR::SleepNotificationState state)
{
    detail::s_SleepNotificationState = state;
}

// 0x0012AD78 (name is ours)
void SetPowerButtonCallbackFlag()
{
    detail::s_IsToCallPowerButtonCallback = true;
}

// 0x0012AD8C | tier C
bool IsToCallPowerButtonCallback()
{
    return detail::s_IsToCallPowerButtonCallback;
}

// 0x0012AD9C | tier C
void ClearPowerButtonCallbackFlag()
{
    detail::s_IsToCallPowerButtonCallback = false;
}

// 0x0012ADB0 | nintendogs:callgraph [tier A]
u32 GetId()
{
    return detail::s_Id;
}

namespace detail {
// 0x0012AFC0 | tier C
void SetInactive()
{
    s_IsActive = false;
}

// 0x0012B55C | tier C
u8 GetSleepSysState()
{
    return s_SleepSysState;
}

// 0x0012B56C (name is ours)
void SetShutdownState(u8 state)
{
    s_ShutdownState = state;
}

// 0x0012B57C (name is ours)
void SetSleepSysState(u8 state)
{
    s_SleepSysState = state;
}

// 0x0012B6C4 | tier C
void ClearSleepSysState()
{
    s_SleepSysState = 0;
}

// 0x0012B9D0 | tier C
nn::applet::CTR::HomeButtonState GetAbsoluteHomeButtonState()
{
    return s_AbsoluteHomeButtonState;
}

// 0x0012B9E0 (name is ours)
void SetAbsoluteHomeButtonState(nn::applet::CTR::HomeButtonState state)
{
    s_AbsoluteHomeButtonState = state;
}

// 0x0012B9F0 | tier C
void ClearAbsoluteHomeButtonState()
{
    s_AbsoluteHomeButtonState = HOME_BUTTON_NONE;
}
} // namespace detail

// 0x00131684 | tier C
u32 GetMessageCommand()
{
    return detail::s_MessageCommand;
}

// 0x001372F8 | nintendogs:bytes [tier A]
bool IsSystemApplet()
{
    return (detail::s_Attribute & ATTRIBUTE_TYPE_MASK) == APPLET_TYPE_SYSTEM;
}

// 0x0047FBE0 | tier C
nn::applet::CTR::SleepNotificationState GetSleepNotificationState()
{
    return detail::s_SleepNotificationState;
}

// 0x0047FD04 | nintendogs:callgraph [tier A]
bool IsExpectedToJumpToHomeMenu()
{
    return detail::s_IsExpectedToJumpToHome;
}

namespace detail {
// 0x0048088C (name is ours)
nn::applet::CTR::PowerButtonState GetPowerButtonState()
{
    return s_PowerButtonState;
}
} // namespace detail
} // namespace CTR
} // namespace applet
} // namespace nn
