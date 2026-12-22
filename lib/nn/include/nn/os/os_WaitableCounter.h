#pragma once

#include "decomp.h"
#include "nn/Handle.h"
#include "nn/fnd/fnd_TimeSpan.h"
#include "nn/os/os_Types.h"
#include "nn/svc/svc_Api.h"

namespace nn {
namespace os {
class WaitableCounter
{
public:
    // creates the address arbiter once
    static void Initialize(); // 0x0011DEC8 | nintendogs:bytes [tier A]

    // the process wide address arbiter that all counter based waits use
    // (SimpleLock, LightEvent, ...); name is ours
    static nn::Handle s_ArbitrationObject; // 0x0097F018
};

namespace detail {

// asks an address arbiter about the counter at addr (the names here are ours)
inline void Arbitrate(nn::Handle arbiter, uptr addr, ArbitrationType type, s32 value, nn::fnd::TimeSpan timeout)
{
    nn::svc::ArbitrateAddress(arbiter, addr, type, value, timeout.GetNanoSeconds());
}

// all counter based waits: sleeps while *counter < value (ARBITRATION_TYPE_WAIT_IF_LESS_THAN) or wakes value threads
// sleeping on counter (ARBITRATION_TYPE_SIGNAL, -1: all)
inline void Arbitrate(volatile s32* counter, ArbitrationType type, s32 value)
{
    Arbitrate(WaitableCounter::s_ArbitrationObject, reinterpret_cast<uptr>(counter), type, value, nn::fnd::TimeSpan(0));
}

} // namespace detail
} // namespace os
} // namespace nn
