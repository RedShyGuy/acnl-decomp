#include "nn/nex/nex_CallContext.h"
#include "nn/nex/nex_CallContextRegister.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_Scheduler.h"
#include "nn/nex/nex_SpinTest.h"
#include "nn/nex/nex_SystemError.h"
#include "nn/nex/nex_ResultCodes.h"
#include "nn/nex/nex_SourceFile.h"

namespace nn {
namespace nex {
namespace {

bool IsCompleted(u8 state)
{
    return state == CallContext::STATE_SUCCESS || state == CallContext::STATE_FAILURE || state == CallContext::STATE_CANCELLED;
}
} // namespace

// 0x00356988 | fefates:bytes-fuzzy [tier B]
__attribute__((noinline)) bool nn::nex::CallContext::CancelImpl(nn::nex::CallContext::State state)
{
    u8 currentState = m_State;
    if (IsCompleted(currentState)) {
        return true;
    }
    if (currentState != STATE_CALL_IN_PROGRESS) {
        return false;
    }
    if (!IsCompleted(state)) {
        return false;
    }
    AcquireRef();
    SetStateImpl(state, qResult(RESULT_FAILURE), false);
    if (m_pCancelHandler != NULL) {
        CancelHandler* pHandler = m_pCancelHandler;
        pHandler->OnCancel();
    }
    ReleaseRef();
    return true;
}

// 0x00356A84 | fefates:callgraph [tier C]
bool nn::nex::CallContext::InitiateCall()
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    if (!SetCallInProgressState()) {
        return false;
    }
    m_Id = Core::GetInstance()->GetCallContextRegister()->Register(this);
    return true;
}

// 0x00356B00 | fefates:callgraph [tier C]
void nn::nex::CallContext::SetStateImpl(nn::nex::CallContext::State state, nn::nex::qResult result, bool isSignaled)
{
    {
        ScopedCS lock(Scheduler::GetInstance()->m_Lock);
        if (state != STATE_CALL_IN_PROGRESS && state == STATE_AVAILABLE) {
            m_Result = qResult(RESULT_FAILURE);
        }
        if (m_State == STATE_CALL_IN_PROGRESS && m_Id != 0) {
            Core::GetInstance()->GetCallContextRegister()->Unregister(m_Id);
            m_Id = 0;
        }
        BeginTransition(state, result, isSignaled);
        m_State = state;
        if (isSignaled) {
            m_Result = result;
        }
    }
    if (!IsCompleted(state)) {
        return;
    }
    for (qList<CompletionCallback>::iterator it = m_Callbacks.begin(); it != m_Callbacks.end(); ++it) {
        CompletionCallback callback = *it;
        callback.m_pFunction(this, &callback.m_Context);
    }
    ProcessCallCompletion();
    if (m_Flags & FLAG_RELEASE_ON_COMPLETION) {
        ReleaseRef();
    }
}

// 0x00356CB8 | fefates:bytes [tier B]
void nn::nex::CallContext::SignalFailure(nn::nex::qResult result)
{
    SetStateImpl(STATE_FAILURE, result, true);
}

// 0x00356CE8 | fefates:bytes [tier B]
void nn::nex::CallContext::SignalSuccess(nn::nex::qResult result)
{
    SetStateImpl(STATE_SUCCESS, result, true);
}

// 0x00356D18
void nn::nex::CallContext::BeginTransition(nn::nex::CallContext::State state, nn::nex::qResult result, bool isSignaled)
{
    // nothing to do in this build
}

// 0x00356D1C
void nn::nex::CallContext::ProcessCallCompletion()
{
    // nothing to do in this build
}

// 0x00356D24 | fefates:callgraph [tier C]
__attribute__((noinline)) bool nn::nex::CallContext::SetCallInProgressState()
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    if (m_State == STATE_CALL_IN_PROGRESS) {
        return false;
    }
    if (IsCompleted(m_State)) {
        Reset();
    }
    SetStateImpl(STATE_CALL_IN_PROGRESS, qResult(RESULT_FAILURE), false);
    return true;
}

// 0x00356DD8 (name is ours)
void nn::nex::CallContext::SetOwner(void* pOwner, u32 ownerId)
{
    m_pOwner = pOwner;
    m_OwnerId = ownerId;
}

// 0x00356DE4 | fefates:bytes [tier B]
void nn::nex::CallContext::RegisterCompletionCallback(CompletionFunction pFunction, const nn::nex::UserContext& context, bool isAppended)
{
    if (isAppended) {
        m_Callbacks.push_back(CompletionCallback(pFunction, context));
    } else {
        m_Callbacks.push_front(CompletionCallback(pFunction, context));
    }
}

// 0x00356F54 (name is ours)
bool nn::nex::CallContext::WaitCallback(nn::nex::RootObject* pObject, unsigned int timeout)
{
    return static_cast<CallContext*>(pObject)->Wait(timeout);
}

// 0x00356F58 | fefates:bytes-fuzzy [tier B]
bool nn::nex::CallContext::Wait(unsigned int timeout)
{
    if (m_State == STATE_CALL_IN_PROGRESS) {
        bool isCompleted = false;
        if (Scheduler::PreventBlockCall(timeout != 0, timeout, false, WaitCallback, this, &isCompleted)) {
            return isCompleted;
        }
        SpinTest spinTest(SPIN_SLEEP_TIME, timeout);
        spinTest.m_Mode = SpinTest::MODE_STOP;
        while (m_State == STATE_CALL_IN_PROGRESS) {
            Scheduler::GlobalSingleThreadDispatch(spinTest.GetRemainingTime());
            if (!spinTest.SpinOnce(const_cast<wchar_t*>(NEX_SOURCE_FILE("Core/CallContext.cpp")), 420, const_cast<wchar_t*>(L"GetState()==CallContext::CallInProgress"))) {
                break;
            }
        }
    }
    return IsCompleted(m_State);
}

// 0x00357078 | fefates:bytes-fuzzy [tier B]
bool nn::nex::CallContext::Reset()
{
    if (m_State == STATE_CALL_IN_PROGRESS) {
        SystemError::SignalError(const_cast<wchar_t*>(NEX_SOURCE_FILE("Core/CallContext.cpp")), 219, SystemError::ERROR_INVALID_STATE, 0);
        return false;
    }
    if (m_State == STATE_AVAILABLE) {
        return true;
    }
    SetStateImpl(STATE_AVAILABLE, qResult(RESULT_FAILURE), false);
    m_Deadline = Time();
    m_Callbacks.clear();
    if (m_pCancelHandler != NULL) {
        delete m_pCancelHandler;
        m_pCancelHandler = NULL;
    }
    m_pOwner = NULL;
    m_OwnerId = 0;
    return true;
}

// 0x00357188 | fefates:callgraph [tier C]
bool nn::nex::CallContext::Cancel(nn::nex::CallContext::State state)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    qVector<u32> ids;
    Core::GetInstance()->GetCallContextRegister()->GetAssociatedId(m_Id, &ids);
    bool isCancelled = CancelImpl(state);
    for (u32* pId = ids.begin(); pId != ids.end(); pId++) {
        CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(*pId);
        if (pContext != NULL) {
            pContext->Cancel(STATE_CANCELLED);
        }
    }
    return isCancelled;
}

// 0x00357274 (name is ours)
void nn::nex::CallContext::SetFlag(u32 flag)
{
    m_Flags |= flag;
}

// 0x00357284 | mk7dlp:callseq-callee [tier A]
nn::nex::CallContext::CallContext()
    : m_State(STATE_AVAILABLE), m_Result(), m_Id(0), m_pOwner(NULL), m_pCancelHandler(NULL), m_Deadline()
{
    m_Result = qResult(RESULT_FAILURE);
    m_Flags = 0;
    m_Deadline = Time();
}

// 0x003573B0 | fefates:callgraph [tier C]
// 0x00357380 (deleting dtor)
nn::nex::CallContext::~CallContext()
{
    Core* pCore = Core::GetInstance();
    if (pCore != NULL && pCore->m_pScheduler != NULL) {
        ScopedCS lock(Scheduler::GetInstance()->m_Lock);
        if (m_State == STATE_CALL_IN_PROGRESS) {
            Cancel(STATE_CANCELLED);
        }
        if (m_Id != 0) {
            Core::GetInstance()->GetCallContextRegister()->Unregister(m_Id);
            m_Id = 0;
        }
    }
    if (m_pCancelHandler != NULL) {
        delete m_pCancelHandler;
        m_pCancelHandler = NULL;
    }
    m_Deadline = Time();
}

} // namespace nex
} // namespace nn
