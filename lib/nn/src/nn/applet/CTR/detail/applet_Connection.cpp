// The connection to the APT service (file name is ours)
#include "nn/applet/CTR/detail/detail_Api.h"
#include <string.h>
#include "nn/applet/CTR/detail/applet_APPLET.h"
#include "nn/err/CTR/CTR_Api.h"
#include "nn/srv/srv_Api.h"

namespace nn {
namespace applet {
namespace CTR {
namespace detail {
namespace {
const bit32 RESULT_ALREADY_INITIALIZED = 0xE0A0CFF9; // permanent, invalid state, 1017
} // namespace

// with it Connect tries the user port when the first port fails (never set in this program)
// 0x0097E808
bool s_IsPortFallbackEnabled;
// 0x0097E80C
const char* s_DefaultPortName = "APT:A";
// 0x0097E810
const char* s_pPortName;

namespace {
// a session to the current port name (the default when none is set)
inline nn::Result ConnectToPort()
{
    if (s_pPortName == 0) {
        s_pPortName = s_DefaultPortName;
    }
    if (s_Session.IsValid()) {
        return nn::Result(RESULT_ALREADY_INITIALIZED);
    }
    return nn::srv::GetServiceHandle(&s_Session, s_pPortName, strlen(s_pPortName), 0);
}
} // namespace

// 0x00120624 | fefates:bytes [tier B]
nn::Result Connect()
{
    if (s_IsPortFallbackEnabled) {
        nn::Result result = ConnectToPort();
        if (result.IsFailure()) {
            s_pPortName = 0;
            SetUserPortName();
            result = ConnectToPort();
            nn::err::CTR::ThrowFatalErrIfFailure(result);
        }
        return result;
    }
    nn::Result result = ConnectToPort();
    nn::err::CTR::ThrowFatalErrIfFailure(result);
    return result;
}

// 0x00131694 | fefates:bytes [tier B]
void SetPortName(const char* pName)
{
    if (s_pPortName == 0) {
        s_pPortName = pName;
    }
}
} // namespace detail
} // namespace CTR
} // namespace applet
} // namespace nn
