#include "nn/os/os_LightEvent.h"
#include "nn/os/os_Atomic.h"
#include "nn/os/os_WaitableCounter.h"

namespace nn {
namespace os {

// 0x001296A8 | nintendogs:callgraph [tier A]
void nn::os::LightEvent::Signal()
{
    if (mCounter == AUTO_NOT_SIGNALED) {
        detail::AtomicStore(&mCounter, AUTO_SIGNALED);
        detail::Arbitrate(&mCounter, ARBITRATION_TYPE_SIGNAL, 1);
    } else if (mCounter == MANUAL_NOT_SIGNALED) {
        SimpleLock::ScopedLock lock(mLock);
        detail::AtomicStore(&mCounter, MANUAL_SIGNALED);
        detail::Arbitrate(&mCounter, ARBITRATION_TYPE_SIGNAL, -1);
    }
}

// 0x00129760 | nintendogs:callgraph [tier A]
void nn::os::LightEvent::ClearSignal()
{
    if (mCounter == MANUAL_SIGNALED) {
        SimpleLock::ScopedLock lock(mLock);
        detail::AtomicStore(&mCounter, MANUAL_NOT_SIGNALED);
    } else if (mCounter == AUTO_SIGNALED) {
        detail::AtomicStore(&mCounter, AUTO_NOT_SIGNALED);
    }
}

// 0x001305D8 | nintendogs:bytes-fuzzy [tier A]
void nn::os::LightEvent::Initialize(bool isManualReset)
{
    mLock.Initialize();
    detail::AtomicStore(&mCounter, isManualReset ? MANUAL_NOT_SIGNALED : AUTO_NOT_SIGNALED);
}

// 0x0013060C | fefates:bytes [tier B]
void nn::os::LightEvent::Wait()
{
    for (;;) {
        s32 counter = mCounter;
        switch (counter) {
        case MANUAL_SIGNALED:
            return;
        case MANUAL_NOT_SIGNALED:
            detail::Arbitrate(&mCounter, ARBITRATION_TYPE_WAIT_IF_LESS_THAN, 0);
            return;
        case AUTO_SIGNALED:
            // take the signal, unless another waiter was faster
            if (detail::AtomicCompareAndSwap(&mCounter, AUTO_SIGNALED, AUTO_NOT_SIGNALED) == AUTO_SIGNALED) {
                return;
            }
            break;
        case AUTO_NOT_SIGNALED:
            break;
        }
        detail::Arbitrate(&mCounter, ARBITRATION_TYPE_WAIT_IF_LESS_THAN, 0);
    }
}

// 0x001306D4 | fefates:bytes [tier B]
bool nn::os::LightEvent::TryWait()
{
    if (mCounter == MANUAL_SIGNALED) {
        return true;
    }
    return detail::AtomicCompareAndSwap(&mCounter, AUTO_SIGNALED, AUTO_NOT_SIGNALED) == AUTO_SIGNALED;
}

// 0x0034B720 | fefates:bytes [tier B]
void nn::os::LightEvent::Pulse()
{
    switch (mCounter) {
    case MANUAL_NOT_SIGNALED:
        detail::Arbitrate(&mCounter, ARBITRATION_TYPE_SIGNAL, -1);
        break;
    case AUTO_NOT_SIGNALED:
        detail::Arbitrate(&mCounter, ARBITRATION_TYPE_SIGNAL, 1);
        break;
    case AUTO_SIGNALED:
        detail::AtomicStore(&mCounter, AUTO_NOT_SIGNALED);
        break;
    case MANUAL_SIGNALED: {
        SimpleLock::ScopedLock lock(mLock);
        detail::AtomicStore(&mCounter, MANUAL_NOT_SIGNALED);
        detail::Arbitrate(&mCounter, ARBITRATION_TYPE_SIGNAL, -1);
        break;
    }
    }
}

} // namespace os
} // namespace nn
