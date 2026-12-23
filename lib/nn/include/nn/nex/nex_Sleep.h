#pragma once

#include "decomp.h"
#include "nn/os/os_Api.h"

namespace nn {
namespace nex {
// (inline; name is ours) the thread sleeps for the time (ms); 0: it only yields
inline void Sleep(u32 milliseconds)
{
    if (milliseconds != 0) {
        OsSleepThread(static_cast<u64>(milliseconds) * 1000000);
    } else {
        OsYieldThread();
    }
}
} // namespace nex
} // namespace nn
