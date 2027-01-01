#pragma once

#include "decomp.h"
#include "nn/nex/nex_Time.h"

namespace nn {
namespace nex {
// The source of the time of SystemClock if set (name is ours; nothing in the binary sets it).
class TimeSource
{
public:
    virtual void vf_0x00();
    virtual void vf_0x04();
    virtual Time GetTime();

    static TimeSource* s_pInstance;
};
} // namespace nex
} // namespace nn
