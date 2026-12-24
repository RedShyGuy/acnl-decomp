#include "nn/nex/nex_JobWaitForResult.h"
#include "nn/nex/nex_CallContext.h"
#include "nn/nex/nex_CallContextRegister.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {

inline void JobWaitForResult::CompleteJob(nn::nex::qResult result)
{
    CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId);
    if (pContext != NULL) {
        pContext->SetStateImpl(result.m_Code >= 0 ? CallContext::STATE_SUCCESS : CallContext::STATE_FAILURE, result, true);
    }
    SetState(STATE_COMPLETED);
}

// 0x0036D7B0 (name is ours)
void nn::nex::JobWaitForResult::WaitForResult()
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return;
    }
    qResult result(RESULT_FAILURE);
    if (!IsCompleted(&result)) {
        SetState(STATE_WAITING);
        m_WaitTime = WAIT_TIME;
        return;
    }
    CompleteJob(result);
}

} // namespace nex
} // namespace nn
