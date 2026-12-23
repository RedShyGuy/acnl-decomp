#include "nn/nex/nex_RetrieveGameAuthTokenClient.h"
#include "nn/nex/nex_CallContext.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_JobRetrieveGameAuthToken.h"
#include "nn/nex/nex_Scheduler.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {
// 0x003BD2EC | fefates:bytes [tier B]
nn::nex::qResult nn::nex::RetrieveGameAuthTokenClient::RetrieveGameAuthToken(nn::nex::CallContext* pContext, unsigned int principalId, const nn::nex::String& password,
                                                                           nn::nex::String* pToken, nn::nex::String* pKey)
{
    if (!pContext->InitiateCall()) {
        return qResult(RESULT_CALL_FAILED);
    }
    JobRetrieveGameAuthToken* pJob = new JobRetrieveGameAuthToken();
    qResult result = pJob->Initialize(pContext->m_Id, principalId, password, pToken, pKey);
    if (!result) {
        pJob->ReleaseRef();
        return result;
    }
    // (the scheduler takes the reference of the job)
    Core* pCore = Core::GetInstance();
    (pCore != NULL ? pCore->m_pScheduler : NULL)->Queue(pJob, false);
    return qResult(RESULT_SUCCESS);
}

} // namespace nex
} // namespace nn
