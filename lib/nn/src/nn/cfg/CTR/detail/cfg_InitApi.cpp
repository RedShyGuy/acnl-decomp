// The initialization of cfg:i (file name is ours)
#include "nn/cfg/CTR/detail/detail_Api.h"
#include "nn/os/os_CriticalSection.h"

namespace nn {
namespace cfg {
namespace CTR {
namespace detail {
namespace {
const char PORT_NAME_INIT[] = "cfg:i";
const nn::HandleValue INVALID_HANDLE = {0};
const bit32 RESULT_NOT_FOUND = 0xD92103FB; // permanent, canceled, 1019: no session of the port
} // namespace

// the globals of cfg:i and cfg:s (names are ours)
// 0x0097FA48
s32 s_InitInitializeCount;

// 0x0012435C | fefates:bytes [tier B]
void FinalizeInit()
{
    nn::os::CriticalSection::ScopedLock lock(*GetCriticalSectionForInitializeFinalize());
    if (s_InitInitializeCount > 0) {
        s_InitInitializeCount--;
    }
    if (s_InitInitializeCount == 0) {
        nn::Result result = FinalizeBase(&s_InitSession);
        if (result.IsSuccess()) {
            s_Session = INVALID_HANDLE;
            s_SysSession = INVALID_HANDLE;
        }
    }
}

// 0x00124478 | nintendogs:callgraph [tier A]
nn::Result InitializeInit()
{
    nn::os::CriticalSection::ScopedLock lock(*GetCriticalSectionForInitializeFinalize());
    if (s_InitInitializeCount == 0) {
        nn::Result result = InitializeBase(&s_InitSession, PORT_NAME_INIT);
        if (result.IsSuccess()) {
            // cfg:i has the commands of cfg:s, too
            s_SysSession = s_InitSession;
            s_Session = s_InitSession;
        } else if (result == RESULT_NOT_FOUND) {
            return result;
        }
    }
    s_InitInitializeCount++;
    return nn::Result();
}
} // namespace detail
} // namespace CTR
} // namespace cfg
} // namespace nn
