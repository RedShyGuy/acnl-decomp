#include "nn/nex/nex_Scheduler_SchedulerWorkerThread.h"
#include "nn/nex/nex_PseudoSingleton.h"
#include "nn/nex/nex_Sleep.h"
#include "nn/os/os_Api.h"

namespace nn {
namespace nex {
namespace {
// the time between two dispatches of the worker thread (ms)
const u32 DISPATCH_TIMEOUT = 100;
} // namespace

// 0x0096C98C (name is ours)
u32 Scheduler::s_WorkerThreadSleepTime = 8;

// 0x0036FA3C
// 0x003D879C (deleting dtor)
nn::nex::Scheduler::SchedulerWorkerThread::~SchedulerWorkerThread()
{
    // nothing to do: the members and bases are destroyed / constructed by the compiler
}

// 0x003D8734
void nn::nex::Scheduler::SchedulerWorkerThread::OnThreadStart()
{
    u32 context = m_pScheduler->m_Context;
    if (PseudoSingleton::s_IsContextUsed) {
        PseudoSingleton::SetContext(context);
    }
}

// 0x003D8758
void nn::nex::Scheduler::SchedulerWorkerThread::DoWork()
{
    m_pScheduler->Dispatch(DISPATCH_TIMEOUT, 0);
    Sleep(s_WorkerThreadSleepTime);
}

} // namespace nex
} // namespace nn
