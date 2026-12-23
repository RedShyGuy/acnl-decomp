#include "nn/os/os_LightSemaphore.h"
#include "nn/os/os_Atomic.h"
#include "nn/os/os_WaitableCounter.h"

namespace nn {
namespace os {
namespace {

struct DecrementIfPositive {
    bool operator()(s32& newCount, const s32& count) const
    {
        if (count > 0) {
            newCount = count - 1;
            return true;
        }
        return false;
    }
};

} // namespace

// 0x00143040 | fefates:bytes [tier B]
void nn::os::LightSemaphore::Acquire()
{
    while (!detail::AtomicUpdateConditional(&mCount, DecrementIfPositive())) {
        detail::AtomicAdd(&mNumWaiters, 1);
        detail::Arbitrate(&mCount, ARBITRATION_TYPE_WAIT_IF_LESS_THAN, 1);
        detail::AtomicAdd(&mNumWaiters, -1);
    }
}

// 0x001430F4 | nintendogs:callgraph [tier A]
s32 nn::os::LightSemaphore::Release(s32 count)
{
    s32 max = mMaxCount;
    detail::ExclusiveAccess<s32> access(&mCount);
    s32 old;
    s32 updated;
    do {
        old = access.Load();
        updated = (max - count < old) ? max : old + count;
    } while (!access.Store(updated));
    if (old <= 0 || mNumWaiters > 0) {
        detail::Arbitrate(&mCount, ARBITRATION_TYPE_SIGNAL, count);
    }
    return old;
}

} // namespace os
} // namespace nn
