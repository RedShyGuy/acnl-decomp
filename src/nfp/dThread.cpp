#include "sead/seadThread.h"
#include "nfp/dThread.h"

namespace nfp {
// 0x0051BA64 slot 0x00 | slot vf_0x00 of sead::IDisposer
// 0x0051BA38 slot 0x04 | slot vf_0x04 of sead::IDisposer (deleting dtor)
nfp::Thread::~Thread()
{
}

// 0x0051B9E8 slot 0x40 | virtual slot, introduced by sead::Thread
void nfp::Thread::calc_(sead::MessageQueue::Element message)
{
    if (m_pDisposer != NULL) {
        m_pDisposer->~IDisposer();
        setPriority(getPriority() + 2);
        m_pDisposer = NULL;
    }
}

} // namespace nfp
