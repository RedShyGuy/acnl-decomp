#include "nn/os/os_Thread.h"
#include "nn/os/os_AutoStackManager.h"
#include "nn/os/CTR/detail/detail_Api.h"
#include "nn/os/detail/detail_Api.h"
#include "nn/svc/svc_Api.h"
#include "nn/os/CTR/CTR_Api.h"
#include "nn/os/os_ThreadLocalRegion.h"
#include "nn/os/os_ThreadLocalStorage.h"
#include "nn/os/os_StackMemoryBlock.h"

namespace nn {
namespace os {
// (inline in the static initializer)
inline nn::os::Thread::Thread(CurrentThreadTag)
{
    nn::Handle handle;
    nn::Result result = nn::svc::DuplicateHandle(&handle, PSEUDO_HANDLE_CURRENT_THREAD);
    if (IsFailure(result)) {
        CTR::detail::HandleInternalError(result);
    }
    mHandle = handle;
    mIsJoined = false;
    mUsingAutoStack = false;
}
} // namespace os

// the TypeInfo functions of the threads with a uptr parameter (gxlow, nex, nw, sead) and the copy of
// the 0 that snd passes to its uptr
// 0x0013A314 (name is ours)
template void nn::os::Thread::TypeInfoOf<unsigned int>::Copy<unsigned int>(const void* src, void* dst);
// 0x0013A324 (name is ours)
template void nn::os::Thread::TypeInfoOf<unsigned int>::Invoke(void (*f)(uptr), const void* param);
// 0x0013A330 (name is ours)
template void nn::os::Thread::TypeInfoOf<unsigned int>::Destroy(void* param);
} // namespace nn

// ARMCC's static initializer of the file: the constructor of the main thread above
// 0x0078859C (static initializer)

namespace nn {
// 0x007D3698 (name is ours)
template void nn::os::Thread::TypeInfoOf<unsigned int>::Copy<int>(const void* src, void* dst);

namespace os {
// 0x00975F84
AutoStackManager* Thread::s_pAutoStackManager;

namespace detail {
// 0x00975F88
uptr s_MainThreadLocalRegion;
} // namespace detail

// 0x00975F8C
Thread Thread::s_MainThread((Thread::CurrentThreadTag()));

namespace detail {
// 0x0011DFA4 | tier C
void SaveThreadLocalRegionAddress()
{
    s_MainThreadLocalRegion = reinterpret_cast<uptr>(GetThreadLocalRegion());
}
} // namespace detail

// 0x00128390 | nintendogs:bytes [tier B]
// last act of a thread with an automatic stack: the thread frees its own stack
void nn::os::Thread::CallDestructorAndExit(void* stackBottom)
{
    s_pAutoStackManager->Destruct(stackBottom, false);
    nn::svc::ExitThread();
}

// 0x001299D4 | nintendogs:callgraph [tier A]
nn::Result nn::os::Thread::TryInitializeAndStartImpl(const nn::os::Thread::TypeInfo& typeInfo, void (*f)(uptr), const void* param, uptr stackBottom, s32 priority, s32 coreNo, bool isAutoStack)
{
    uptr autoStack = isAutoStack ? stackBottom : 0;

    // the stack of the new thread: [copy of param][StartParam][stack ...]
    void* paramCopy = reinterpret_cast<void*>((stackBottom - typeInfo.size) & ~7u);
    typeInfo.copy(param, paramCopy);
    StartParam* start = reinterpret_cast<StartParam*>((reinterpret_cast<uptr>(paramCopy) - sizeof(StartParam)) & ~7u);
    start->destroy = typeInfo.destroy;
    start->invoke = typeInfo.invoke;
    start->f = f;
    start->param = paramCopy;
    start->autoStack = autoStack;

    nn::Handle handle;
    nn::Result result = nn::svc::CreateThread(&handle, ThreadStart, reinterpret_cast<uptr>(start),
                                              reinterpret_cast<uptr>(start),
                                              detail::ConvertLibraryToSvcPriority(priority), coreNo);
    if (IsFailure(result)) {
        return result;
    }
    mHandle = handle;
    mIsJoined = false;
    mUsingAutoStack = false;
    return nn::Result();
}

// 0x0012F38C | fefates:bytes [tier B]
// entry point of every thread
void nn::os::Thread::ThreadStart(uptr startParam)
{
    StartParam* start = reinterpret_cast<StartParam*>(startParam);
    detail::InitializeThreadEnvrionment();
    start->invoke(start->f, start->param);
    start->destroy(start->param);
    detail::InvokeAllTlsDestructors();
    if (start->autoStack) {
        CallDestructorAndExit(reinterpret_cast<void*>(start->autoStack));
    }
    nn::svc::ExitThread();
}

// 0x00130960 | nintendogs:callgraph [tier A]
void nn::os::Thread::SleepImpl(nn::fnd::TimeSpan span)
{
    svcSleepThread(span.GetNanoSeconds());
}

// 0x001365BC | nintendogs:callgraph [tier A]
// waits for the end of the thread (once)
void nn::os::Thread::FinalizeImpl()
{
    if (!mIsJoined) {
        nn::Result result = nn::svc::WaitSynchronization1(mHandle, -1);
        if (IsFailure(result)) {
            CTR::detail::HandleInternalError(result);
        }
        mIsJoined = true;
    }
}

// 0x0034C82C | fefates:bytes [tier B]
nn::Result nn::os::Thread::TryInitializeAndStartImplUsingAutoStack(const nn::os::Thread::TypeInfo& typeInfo, void (*f)(uptr), const void* param, size_t stackSize, s32 priority, s32 coreNo)
{
    void* stack = s_pAutoStackManager->Construct(stackSize);
    nn::Result result = TryInitializeAndStartImpl(typeInfo, f, param, reinterpret_cast<uptr>(stack), priority, coreNo, true);
    if (result.IsSuccess()) {
        mUsingAutoStack = true;
        return nn::Result();
    }
    s_pAutoStackManager->Destruct(stack, true);
    return result;
}
} // namespace os
} // namespace nn
