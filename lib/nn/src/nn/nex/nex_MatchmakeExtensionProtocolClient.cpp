#include "nn/nex/nex_MatchmakeExtensionProtocolClient.h"
#include "nn/nex/nex_ClientProtocolCall.h"
#include "nn/nex/nex_Message.h"
#include "nn/nex/nex_ProtocolCallContext.h"
#include "nn/nex/nex_ProtocolRegistry.h"
#include "nn/nex/nex_RVClientCore.h"
#include "nn/nex/_Type_string/_Type_string_Api.h"
#include "nn/nex/nex_AnyGatheringAdapter.h"
#include "nn/nex/nex_AutoMatchmakeParam.h"
#include "nn/nex/nex_CreateMatchmakeSessionParam.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/nex_Gathering.h"
#include "nn/nex/nex_JoinMatchmakeSessionParam.h"
#include "nn/nex/nex_MatchmakeSession.h"
#include "nn/nex/nex_MatchmakeSessionSearchCriteria.h"
#include "nn/nex/nex_NotificationEvent.h"
#include "nn/nex/nex_PlayingSession.h"
#include "nn/nex/nex_ResultRange.h"
#include "nn/nex/nex_String.h"
#include "nn/nex/nex_UpdateMatchmakeSessionParam.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {
// 0x00ADDA30 (name is ours)
MatchmakeExtensionProtocolClient::ProtoReturnFunction MatchmakeExtensionProtocolClient::s_ProtoReturnFunctions[METHOD_COUNT];

using namespace ClientProtocolCall;
namespace {
typedef AnyObjectHolder<Gathering, String> GatheringHolder;

// (inline) the gatherings of a result
inline void ExtractGatherings(Message* pMessage, qList<GatheringHolder>* pList)
{
    pList->clear();
    u32 count;
    pMessage->ExtractPrimitive(&count);
    for (u32 i = 0; i < count; i++) {
        GatheringHolder holder;
        holder.StreamOut(pMessage);
        pList->push_back(holder);
    }
}

// (inline) a result into the return value or into a temporary
inline void ExtractReturnU64(Message* pMessage, u64* pValue)
{
    if (pValue != NULL) {
        pMessage->ExtractPrimitive(pValue);
    } else {
        u64 temporary;
        pMessage->ExtractPrimitive(&temporary);
    }
}
inline void ExtractReturnSession(Message* pMessage, MatchmakeSession* pSession)
{
    if (pSession != NULL) {
        _DDL_MatchmakeSession::Extract(pMessage, pSession);
    } else {
        MatchmakeSession temporary[1];
        _DDL_MatchmakeSession::Extract(pMessage, temporary);
    }
}
inline void ExtractReturnGathering(Message* pMessage, GatheringHolder* pGathering)
{
    if (pGathering != NULL) {
        pGathering->StreamOut(pMessage);
    } else {
        GatheringHolder temporary[1];
        temporary[0].StreamOut(pMessage);
    }
}
} // namespace

// 0x003C6F00 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallMethod25(nn::nex::ProtocolCallContext* pContext, const nn::nex::qList<u32>& principalIds)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_25);
    _Type_qlist<_Type_uint32>::Add(pMessage, principalIds);
    s_ProtoReturnFunctions[METHOD_25 - 1] = ProtoReturn_Method25;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C7044 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallMethod28(nn::nex::ProtocolCallContext* pContext, const unsigned int& value1, const nn::nex::String& text, const unsigned int& value2)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_28);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&value1), sizeof(value1));
    _Type_string::Add(pMessage, text);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&value2), sizeof(value2));
    s_ProtoReturnFunctions[METHOD_28 - 1] = ProtoReturn_Method28;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C71B8 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallGetPlayingSession(nn::nex::ProtocolCallContext* pContext, const nn::nex::qList<u32>& principalIds,
                                                                     nn::nex::qList<nn::nex::PlayingSession>* pSessions)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_PLAYING_SESSION);
    _Type_qlist<_Type_uint32>::Add(pMessage, principalIds);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pSessions);
    }
    s_ProtoReturnFunctions[METHOD_GET_PLAYING_SESSION - 1] = ProtoReturn_GetPlayingSession;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C7318 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallOpenParticipation(nn::nex::ProtocolCallContext* pContext, const unsigned int& gatheringId)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_OPEN_PARTICIPATION);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&gatheringId), sizeof(gatheringId));
    s_ProtoReturnFunctions[METHOD_OPEN_PARTICIPATION - 1] = ProtoReturn_OpenParticipation;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C7460 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallCloseParticipation(nn::nex::ProtocolCallContext* pContext, const unsigned int& gatheringId)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_CLOSE_PARTICIPATION);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&gatheringId), sizeof(gatheringId));
    s_ProtoReturnFunctions[METHOD_CLOSE_PARTICIPATION - 1] = ProtoReturn_CloseParticipation;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C75A8 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallMethod45(nn::nex::ProtocolCallContext* pContext, const nn::nex::AutoMatchmakeParam& param, u64* pResult)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_45);
    DDLClassMetaType<AutoMatchmakeParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pResult);
    }
    s_ProtoReturnFunctions[METHOD_45 - 1] = ProtoReturn_Method45;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C7710 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallMethod26(nn::nex::ProtocolCallContext* pContext, const nn::nex::qList<u32>& principalIds)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_26);
    _Type_qlist<_Type_uint32>::Add(pMessage, principalIds);
    s_ProtoReturnFunctions[METHOD_26 - 1] = ProtoReturn_Method26;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C7854 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallUpdateProgressScore(nn::nex::ProtocolCallContext* pContext, const unsigned int& gatheringId, const u8& score)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_UPDATE_PROGRESS_SCORE);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&gatheringId), sizeof(gatheringId));
    pMessage->AppendRaw(&score, sizeof(score));
    s_ProtoReturnFunctions[METHOD_UPDATE_PROGRESS_SCORE - 1] = ProtoReturn_UpdateProgressScore;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C79B0 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallAutoMatchmakePostpone(nn::nex::ProtocolCallContext* pContext, const GatheringHolder& gathering, GatheringHolder* pJoinedGathering,
                                                                         const nn::nex::String& message)
{
    Message request;
    CallLock lock(GetLock());
    Message* pMessage = &request;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_AUTO_MATCHMAKE_POSTPONE);
    gathering.StreamIn(pMessage);
    _Type_string::Add(pMessage, message);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pJoinedGathering);
    }
    s_ProtoReturnFunctions[METHOD_AUTO_MATCHMAKE_POSTPONE - 1] = ProtoReturn_AutoMatchmakePostpone;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &request);
    }
    bool result = SendRequest(pContext, &request);
    lock.Leave();
    return result;
}

// 0x003C7B34 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallBrowseMatchmakeSession(nn::nex::ProtocolCallContext* pContext, const nn::nex::MatchmakeSessionSearchCriteria& criteria,
                                                                          const nn::nex::ResultRange& range, nn::nex::qList<GatheringHolder>* pGatherings)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_BROWSE_MATCHMAKE_SESSION);
    DDLClassMetaType<MatchmakeSessionSearchCriteria>::Add(pMessage, criteria);
    DDLClassMetaType<ResultRange>::Add(pMessage, range);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pGatherings);
    }
    s_ProtoReturnFunctions[METHOD_BROWSE_MATCHMAKE_SESSION - 1] = ProtoReturn_BrowseMatchmakeSession;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C7CA4 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallMethod9(nn::nex::ProtocolCallContext* pContext, const unsigned int& value1, const unsigned int& value2, const unsigned int& value3,
                                                           const nn::nex::String& text)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_9);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&value1), sizeof(value1));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&value2), sizeof(value2));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&value3), sizeof(value3));
    _Type_string::Add(pMessage, text);
    s_ProtoReturnFunctions[METHOD_9 - 1] = ProtoReturn_Method9;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C7EAC (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallUpdateApplicationBuffer(nn::nex::ProtocolCallContext* pContext, const unsigned int& gatheringId, const nn::nex::qVector<u8>& buffer)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_UPDATE_APPLICATION_BUFFER);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&gatheringId), sizeof(gatheringId));
    _Type_qvector<_Type_byte>::AddInline(pMessage, buffer);
    s_ProtoReturnFunctions[METHOD_UPDATE_APPLICATION_BUFFER - 1] = ProtoReturn_UpdateApplicationBuffer;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C804C (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallMethod10(nn::nex::ProtocolCallContext* pContext, nn::nex::qList<nn::nex::NotificationEvent>* pEvents, const unsigned int& value)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_10);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&value), sizeof(value));
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pEvents);
    }
    s_ProtoReturnFunctions[METHOD_10 - 1] = ProtoReturn_Method10;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C81B0 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_GetPlayingSession(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    qList<PlayingSession>* pSessions = static_cast<qList<PlayingSession>*>(pContext->GetReturnValuePtr(0));
    if (pSessions != NULL) {
        _Type_qlist<DDLClassMetaType<PlayingSession> >::Extract(pMessage, pSessions);
    } else {
        qList<PlayingSession> temporary[1];
        _Type_qlist<DDLClassMetaType<PlayingSession> >::Extract(pMessage, temporary);
    }
}

// 0x003C88F4 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallModifyCurrentGameAttribute(nn::nex::ProtocolCallContext* pContext, const unsigned int& gatheringId, const unsigned int& index,
                                                                              const unsigned int& value)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_MODIFY_CURRENT_GAME_ATTRIBUTE);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&gatheringId), sizeof(gatheringId));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&index), sizeof(index));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&value), sizeof(value));
    s_ProtoReturnFunctions[METHOD_MODIFY_CURRENT_GAME_ATTRIBUTE - 1] = ProtoReturn_ModifyCurrentGameAttribute;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C8A6C (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallUpdateMatchmakeSession(nn::nex::ProtocolCallContext* pContext, const nn::nex::UpdateMatchmakeSessionParam& param)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_UPDATE_MATCHMAKE_SESSION);
    DDLClassMetaType<UpdateMatchmakeSessionParam>::Add(pMessage, param);
    s_ProtoReturnFunctions[METHOD_UPDATE_MATCHMAKE_SESSION - 1] = ProtoReturn_UpdateMatchmakeSession;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C8BB4 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_Method45(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturnU64(pMessage, static_cast<u64*>(pContext->GetReturnValuePtr(0)));
}

// 0x003C8CC8 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallJoinMatchmakeSession(nn::nex::ProtocolCallContext* pContext, const nn::nex::JoinMatchmakeSessionParam& param,
                                                                        nn::nex::MatchmakeSession* pSession)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_JOIN_MATCHMAKE_SESSION);
    DDLClassMetaType<JoinMatchmakeSessionParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pSession);
    }
    s_ProtoReturnFunctions[METHOD_JOIN_MATCHMAKE_SESSION - 1] = ProtoReturn_JoinMatchmakeSession;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C8E28 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_AutoMatchmakePostpone(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturnGathering(pMessage, static_cast<GatheringHolder*>(pContext->GetReturnValuePtr(0)));
}

// 0x003C8F10 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_BrowseMatchmakeSession(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    qList<GatheringHolder>* pGatherings = static_cast<qList<GatheringHolder>*>(pContext->GetReturnValuePtr(0));
    if (pGatherings != NULL) {
        ExtractGatherings(pMessage, pGatherings);
    } else {
        qList<GatheringHolder> temporary[1];
        ExtractGatherings(pMessage, temporary);
    }
}

// 0x003C94D0 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallAutoMatchmake(nn::nex::ProtocolCallContext* pContext, const nn::nex::AutoMatchmakeParam& param, nn::nex::MatchmakeSession* pSession)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_AUTO_MATCHMAKE);
    DDLClassMetaType<AutoMatchmakeParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pSession);
    }
    s_ProtoReturnFunctions[METHOD_AUTO_MATCHMAKE - 1] = ProtoReturn_AutoMatchmake;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C9638 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallCreateMatchmakeSession(nn::nex::ProtocolCallContext* pContext, const nn::nex::CreateMatchmakeSessionParam& param,
                                                                          nn::nex::MatchmakeSession* pSession)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_CREATE_MATCHMAKE_SESSION);
    DDLClassMetaType<CreateMatchmakeSessionParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pSession);
    }
    s_ProtoReturnFunctions[METHOD_CREATE_MATCHMAKE_SESSION - 1] = ProtoReturn_CreateMatchmakeSession;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C9888 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_Method10(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    qList<NotificationEvent>* pEvents = static_cast<qList<NotificationEvent>*>(pContext->GetReturnValuePtr(0));
    if (pEvents != NULL) {
        _Type_qlist<DDLClassMetaType<NotificationEvent> >::Extract(pMessage, pEvents);
    } else {
        qList<NotificationEvent> temporary[1];
        _Type_qlist<DDLClassMetaType<NotificationEvent> >::Extract(pMessage, temporary);
    }
}

// 0x003C9E78 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallClearMatchmakeSessionSystemPassword(nn::nex::ProtocolCallContext* pContext, const unsigned int& gatheringId)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_CLEAR_MATCHMAKE_SESSION_SYSTEM_PASSWORD);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&gatheringId), sizeof(gatheringId));
    s_ProtoReturnFunctions[METHOD_CLEAR_MATCHMAKE_SESSION_SYSTEM_PASSWORD - 1] = ProtoReturn_ClearMatchmakeSessionSystemPassword;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C9FC0 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_JoinMatchmakeSession(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturnSession(pMessage, static_cast<MatchmakeSession*>(pContext->GetReturnValuePtr(0)));
}

// 0x003CA03C (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallGenerateMatchmakeSessionSystemPassword(nn::nex::ProtocolCallContext* pContext, const unsigned int& gatheringId,
                                                                                          nn::nex::String* pPassword)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GENERATE_MATCHMAKE_SESSION_SYSTEM_PASSWORD);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&gatheringId), sizeof(gatheringId));
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pPassword);
    }
    s_ProtoReturnFunctions[METHOD_GENERATE_MATCHMAKE_SESSION_SYSTEM_PASSWORD - 1] = ProtoReturn_GenerateMatchmakeSessionSystemPassword;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003CA1A0 (name is ours)
bool nn::nex::MatchmakeExtensionProtocolClient::CallGetMatchmakeSession(nn::nex::ProtocolCallContext* pContext, const unsigned int& gatheringId, nn::nex::MatchmakeSession* pSession)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_MATCHMAKE_SESSION);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&gatheringId), sizeof(gatheringId));
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pSession);
    }
    s_ProtoReturnFunctions[METHOD_GET_MATCHMAKE_SESSION - 1] = ProtoReturn_GetMatchmakeSession;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003CA304 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_AutoMatchmake(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturnSession(pMessage, static_cast<MatchmakeSession*>(pContext->GetReturnValuePtr(0)));
}

// 0x003CA380 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_CreateMatchmakeSession(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturnSession(pMessage, static_cast<MatchmakeSession*>(pContext->GetReturnValuePtr(0)));
}

// 0x003CA400 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_GenerateMatchmakeSessionSystemPassword(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    String* pPassword = static_cast<String*>(pContext->GetReturnValuePtr(0));
    if (pPassword != NULL) {
        _Type_string::Extract(pMessage, pPassword);
    } else {
        String temporary[1];
        _Type_string::Extract(pMessage, temporary);
    }
}

// 0x003CA47C (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_GetMatchmakeSession(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturnSession(pMessage, static_cast<MatchmakeSession*>(pContext->GetReturnValuePtr(0)));
}

// 0x003C7EA8 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_Method25(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003C8048 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_Method28(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003C88F0 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_OpenParticipation(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003C8BB0 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_CloseParticipation(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003C8CB8 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_Method26(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003C8CBC (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_UpdateProgressScore(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003C94C4 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_Method9(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003C9884 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_UpdateApplicationBuffer(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003C9E70 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_ModifyCurrentGameAttribute(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003C9E74 (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_UpdateMatchmakeSession(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003CA3FC (name is ours)
void nn::nex::MatchmakeExtensionProtocolClient::ProtoReturn_ClearMatchmakeSessionSystemPassword(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003C7E24 slot 0x50
void nn::nex::MatchmakeExtensionProtocolClient::ExtractCallSpecificResults(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    u32 methodId = ExtractMethodID(pMessage) & 0x7FFF;
    if (methodId == 0 || methodId > METHOD_COUNT) {
        SetCallError(qResult(RESULT_NOT_IMPLEMENTED));
        return;
    }
    ProtoReturnFunction pFunction = s_ProtoReturnFunctions[methodId - 1];
    if (pFunction != NULL) {
        pFunction(pMessage, pContext);
    }
}

// 0x003CA4F8
nn::nex::MatchmakeExtensionProtocolClient::MatchmakeExtensionProtocolClient(unsigned short id) : ClientProtocol(FLAG_REGISTER)
{
    if (id != 0) {
        m_ProtocolId = id;
        MatchmakeExtensionProtocolClient* pResponder = new MatchmakeExtensionProtocolClient(0);
        RVClientCore::GetInstance()->m_pProtocolRegistry->RegisterProtocol(id, pResponder);
    }
}

} // namespace nex
} // namespace nn
