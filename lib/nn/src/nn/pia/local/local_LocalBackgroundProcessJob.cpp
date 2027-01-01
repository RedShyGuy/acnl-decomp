#include "nn/pia/local/local_LocalBackgroundProcessJob.h"
#include "nn/pia/common/common_Result.h"

namespace nn {
namespace pia {
namespace local {
// 0x0042005C | fefates:bytes [tier B]
nn::Result nn::pia::local::LocalBackgroundProcessJob::PrepareDestroyNetwork()
{
    if (m_IsDestroyPrepared) {
        return nn::Result();
    }
    if (IsRunning()) {
        if (IsBackground()) {
            // it stops in the background thread
            m_IsCancelRequested = true;
            if (m_pCallContext != NULL) {
                m_pCallContext->SignalFailure(common::RESULT_CANCELED);
            }
            return common::RESULT_INVALID_STATE;
        }
        if (m_pCallContext != NULL) {
            m_pCallContext->Cancel();
        }
    }
    Reset(false);
    m_IsDestroyPrepared = true;
    return nn::Result();
}

// 0x004200E4 | fefates:bytes [tier B]
nn::Result nn::pia::local::LocalBackgroundProcessJob::PrepareDisconnectNetwork()
{
    if (m_IsDisconnectPrepared) {
        return nn::Result();
    }
    if (IsRunning()) {
        if (IsBackground()) {
            m_IsCancelRequested = true;
            if (m_pCallContext != NULL) {
                m_pCallContext->SignalFailure(common::RESULT_CANCELED);
            }
            return common::RESULT_INVALID_STATE;
        }
        if (m_pCallContext != NULL) {
            m_pCallContext->Cancel();
        }
    }
    Reset(false);
    m_IsDisconnectPrepared = true;
    return nn::Result();
}

// 0x0042016C | fefates:bytes [tier B]
void nn::pia::local::LocalBackgroundProcessJob::Cleanup()
{
    if (m_pCallContext != NULL) {
        if (m_pCallContext->GetState() == common::CallContext::STATE_CALL_IN_PROGRESS) {
            m_pCallContext->SignalFailure(common::RESULT_CANCELED);
        }
        m_pCallContext = NULL;
    }
    m_JobPriority = JOB_PRIORITY_NONE;
    m_IsDestroyPrepared = false;
    m_IsDisconnectPrepared = false;
}

// 0x004201B0 | fefates:bytes [tier B]
nn::Result nn::pia::local::LocalBackgroundProcessJob::Startup(nn::pia::common::CallContext* pCallContext, nn::pia::local::LocalBackgroundProcessJob::JobPriority priority)
{
    if (!IsRunning()) {
        // after a Prepare...Network only that request (or one before it) may start
        if (m_IsDestroyPrepared && priority > JOB_PRIORITY_DESTROY_NETWORK) {
            return common::RESULT_INVALID_STATE;
        }
        if (m_IsDisconnectPrepared && priority > JOB_PRIORITY_DISCONNECT_NETWORK) {
            return common::RESULT_INVALID_STATE;
        }
        Reset(false);
        m_pCallContext = pCallContext;
        pCallContext->Reset();
        m_pCallContext->InitiateCall();
        m_JobPriority = priority;
        return nn::Result();
    }
    return common::RESULT_INVALID_STATE;
}

// 0x00420228 | fefates:bytes [tier B]
nn::pia::local::LocalBackgroundProcessJob::LocalBackgroundProcessJob()
    : m_pCallContext(NULL), m_JobPriority(JOB_PRIORITY_NONE), m_IsDestroyPrepared(false), m_IsDisconnectPrepared(false)
{
}

// 0x0042026C
// 0x00420258 (deleting dtor)
nn::pia::local::LocalBackgroundProcessJob::~LocalBackgroundProcessJob()
{
    // empty (in the original too)
}

} // namespace local
} // namespace pia
} // namespace nn
