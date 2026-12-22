// the functions of cfg:s and cfg:i (file name is ours: their globals and code lie apart from cfg:u)
#include "nn/cfg/CTR/detail/detail_Api.h"
#include "nn/os/os_CriticalSection.h"

namespace nn {
namespace cfg {
namespace CTR {
namespace detail {
namespace {
// the ports (ARMCC loads the empty handle and the name of each from one .rodata block)
const char PORT_NAME_SYS[] = "cfg:s";
const nn::HandleValue INVALID_HANDLE = {0};
const bit32 RESULT_NOT_FOUND = 0xD92103FB; // permanent, canceled, 1019: no session of the port
} // namespace

// 0x0097FA4C
bool s_IsSysInitialized;
// 0x0097FA50
s32 s_SysInitializeCount;

// 0x001242E0 | fefates:bytes [tier B]
void FinalizeSys()
{
    nn::os::CriticalSection::ScopedLock lock(*GetCriticalSectionForInitializeFinalize());
    if (s_SysInitializeCount > 0) {
        s_SysInitializeCount--;
    }
    if (s_SysInitializeCount == 0 && s_IsSysInitialized) {
        s_IsSysInitialized = false;
        nn::Result result = FinalizeBase(&s_SysSession);
        if (result.IsSuccess()) {
            s_Session = INVALID_HANDLE;
        }
    }
}

// 0x001243D0 | nintendogs:callgraph [tier A]
nn::Result InitializeSys()
{
    nn::os::CriticalSection::ScopedLock lock(*GetCriticalSectionForInitializeFinalize());
    if (s_SysInitializeCount == 0) {
        nn::Result result = InitializeBase(&s_SysSession, PORT_NAME_SYS);
        if (result.IsSuccess()) {
            s_IsSysInitialized = true;
            s_Session = s_SysSession;
        } else if (result == RESULT_NOT_FOUND) {
            return result;
        }
    }
    s_SysInitializeCount++;
    return nn::Result();
}
} // namespace detail
} // namespace CTR
} // namespace cfg
} // namespace nn
