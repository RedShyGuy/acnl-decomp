#include "nn/nex/nex_DataStoreProtocolClient.h"
#include "nn/nex/nex_ClientProtocolCall.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/nex_ProtocolRegistry.h"
#include "nn/nex/nex_RVClientCore.h"
#include "nn/nex/nex_DataStoreChangeMetaParam.h"
#include "nn/nex/nex_DataStoreChangeMetaParamV1.h"
#include "nn/nex/nex_DataStoreCompletePostParam.h"
#include "nn/nex/nex_DataStoreCompletePostParamV1.h"
#include "nn/nex/nex_DataStoreCompleteUpdateParam.h"
#include "nn/nex/nex_DataStoreDeleteParam.h"
#include "nn/nex/nex_DataStoreGetMetaParam.h"
#include "nn/nex/nex_DataStoreGetNewArrivedNotificationsParam.h"
#include "nn/nex/nex_DataStoreGetNotificationUrlParam.h"
#include "nn/nex/nex_DataStoreGetSpecificMetaParam.h"
#include "nn/nex/nex_DataStoreGetSpecificMetaParamV1.h"
#include "nn/nex/nex_DataStoreMetaInfo.h"
#include "nn/nex/nex_DataStoreNotification.h"
#include "nn/nex/nex_DataStoreNotificationV1.h"
#include "nn/nex/nex_DataStorePasswordInfo.h"
#include "nn/nex/nex_DataStorePersistenceInfo.h"
#include "nn/nex/nex_DataStorePrepareGetParam.h"
#include "nn/nex/nex_DataStorePrepareGetParamV1.h"
#include "nn/nex/nex_DataStorePreparePostParam.h"
#include "nn/nex/nex_DataStorePreparePostParamV1.h"
#include "nn/nex/nex_DataStorePrepareUpdateParam.h"
#include "nn/nex/nex_DataStoreRateObjectParam.h"
#include "nn/nex/nex_DataStoreRatingInfo.h"
#include "nn/nex/nex_DataStoreRatingInfoWithSlot.h"
#include "nn/nex/nex_DataStoreRatingLog.h"
#include "nn/nex/nex_DataStoreRatingTarget.h"
#include "nn/nex/nex_DataStoreReqGetAdditionalMeta.h"
#include "nn/nex/nex_DataStoreReqGetInfo.h"
#include "nn/nex/nex_DataStoreReqGetInfoV1.h"
#include "nn/nex/nex_DataStoreReqGetNotificationUrlInfo.h"
#include "nn/nex/nex_DataStoreReqPostInfo.h"
#include "nn/nex/nex_DataStoreReqPostInfoV1.h"
#include "nn/nex/nex_DataStoreReqUpdateInfo.h"
#include "nn/nex/nex_DataStoreSearchParam.h"
#include "nn/nex/nex_DataStoreSearchResult.h"
#include "nn/nex/nex_DataStoreSpecificMetaInfo.h"
#include "nn/nex/nex_DataStoreSpecificMetaInfoV1.h"
#include "nn/nex/nex_DataStoreTouchObjectParam.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {
// 0x00ADD940 (name is ours)
DataStoreProtocolClient::ProtoReturnFunction DataStoreProtocolClient::s_ProtoReturnFunctions[METHOD_COUNT];

namespace {

// a bool result (the name is ours)
struct BoolType
{
    typedef bool Type;
    static void Extract(Message* pMessage, bool* pValue) { *pMessage >> *pValue; }
};

// (inline) a result of the call: into its return value, or into a temporary if there is none
template <typename E>
inline void ExtractReturn(Message* pMessage, ProtocolCallContext* pContext, u32 index)
{
    typename E::Type* pValue = static_cast<typename E::Type*>(pContext->GetReturnValuePtr(index));
    if (pValue != NULL) {
        E::Extract(pMessage, pValue);
    } else {
        typename E::Type temporary[1];
        E::Extract(pMessage, temporary);
    }
}
} // namespace

using namespace ClientProtocolCall;

// 0x0039F4B4
bool nn::nex::DataStoreProtocolClient::CallGetMeta(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreGetMetaParam& param, nn::nex::DataStoreMetaInfo* pMetaInfo)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_META);
    DDLClassMetaType<DataStoreGetMetaParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pMetaInfo);
    }
    s_ProtoReturnFunctions[METHOD_GET_META - 1] = ProtoReturn_GetMeta;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x0039F614
bool nn::nex::DataStoreProtocolClient::CallGetMetas(nn::nex::ProtocolCallContext* pContext, const nn::nex::qVector<u64>& dataIds, const nn::nex::DataStoreGetMetaParam& param, nn::nex::qVector<nn::nex::DataStoreMetaInfo>* pMetaInfo, nn::nex::qVector<nn::nex::qResult>* pResults)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_METAS);
    _Type_qvector<_Type_uint64>::Add(pMessage, dataIds);
    DDLClassMetaType<DataStoreGetMetaParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pMetaInfo);
        pContext->AddReturnValuePtr(pResults);
    }
    s_ProtoReturnFunctions[METHOD_GET_METAS - 1] = ProtoReturn_GetMetas;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x0039F7D4
bool nn::nex::DataStoreProtocolClient::CallGetRating(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreRatingTarget& target, nn::nex::DataStoreRatingInfo* pRating, const u64& accessPassword)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_RATING);
    DDLClassMetaType<DataStoreRatingTarget>::Add(pMessage, target);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&accessPassword), sizeof(accessPassword));
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pRating);
    }
    s_ProtoReturnFunctions[METHOD_GET_RATING - 1] = ProtoReturn_GetRating;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x0039F950
bool nn::nex::DataStoreProtocolClient::CallChangeMeta(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreChangeMetaParam& param)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_CHANGE_META);
    DDLClassMetaType<DataStoreChangeMetaParam>::Add(pMessage, param);
    s_ProtoReturnFunctions[METHOD_CHANGE_META - 1] = ProtoReturn_ChangeMeta;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x0039FA94
bool nn::nex::DataStoreProtocolClient::CallGetRatings(nn::nex::ProtocolCallContext* pContext, const nn::nex::qVector<u64>& dataIds, nn::nex::qVector<nn::nex::qVector<nn::nex::DataStoreRatingInfoWithSlot> >* pRatings, nn::nex::qVector<nn::nex::qResult>* pResults, const u64& accessPassword)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_RATINGS);
    _Type_qvector<_Type_uint64>::Add(pMessage, dataIds);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&accessPassword), sizeof(accessPassword));
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pRatings);
        pContext->AddReturnValuePtr(pResults);
    }
    s_ProtoReturnFunctions[METHOD_GET_RATINGS - 1] = ProtoReturn_GetRatings;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x0039FC54
bool nn::nex::DataStoreProtocolClient::CallRateObject(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreRatingTarget& target, const nn::nex::DataStoreRateObjectParam& param, const bool& fetchRatings, nn::nex::DataStoreRatingInfo* pRating)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_RATE_OBJECT);
    DDLClassMetaType<DataStoreRatingTarget>::Add(pMessage, target);
    DDLClassMetaType<DataStoreRateObjectParam>::Add(pMessage, param);
    *pMessage << fetchRatings;
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pRating);
    }
    s_ProtoReturnFunctions[METHOD_RATE_OBJECT - 1] = ProtoReturn_RateObject;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x0039FDD0
bool nn::nex::DataStoreProtocolClient::CallChangeMetas(nn::nex::ProtocolCallContext* pContext, const nn::nex::qVector<u64>& dataIds, const nn::nex::qVector<nn::nex::DataStoreChangeMetaParam>& params, const bool& transactional, nn::nex::qVector<nn::nex::qResult>* pResults)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_CHANGE_METAS);
    _Type_qvector<_Type_uint64>::Add(pMessage, dataIds);
    _Type_qvector<DDLClassMetaType<DataStoreChangeMetaParam> >::Add(pMessage, params);
    *pMessage << transactional;
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pResults);
    }
    s_ProtoReturnFunctions[METHOD_CHANGE_METAS - 1] = ProtoReturn_ChangeMetas;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x0039FFDC
bool nn::nex::DataStoreProtocolClient::CallRateObjects(nn::nex::ProtocolCallContext* pContext, const nn::nex::qVector<nn::nex::DataStoreRatingTarget>& targets, const nn::nex::qVector<nn::nex::DataStoreRateObjectParam>& params, const bool& transactional, const bool& fetchRatings, nn::nex::qVector<nn::nex::DataStoreRatingInfo>* pRatings, nn::nex::qVector<nn::nex::qResult>* pResults)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_RATE_OBJECTS);
    _Type_qvector<DDLClassMetaType<DataStoreRatingTarget> >::Add(pMessage, targets);
    _Type_qvector<DDLClassMetaType<DataStoreRateObjectParam> >::Add(pMessage, params);
    *pMessage << transactional;
    *pMessage << fetchRatings;
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pRatings);
        pContext->AddReturnValuePtr(pResults);
    }
    s_ProtoReturnFunctions[METHOD_RATE_OBJECTS - 1] = ProtoReturn_RateObjects;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A0178
bool nn::nex::DataStoreProtocolClient::CallResetRating(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreRatingTarget& target, const u64& updatePassword)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_RESET_RATING);
    DDLClassMetaType<DataStoreRatingTarget>::Add(pMessage, target);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&updatePassword), sizeof(updatePassword));
    s_ProtoReturnFunctions[METHOD_RESET_RATING - 1] = ProtoReturn_ResetRating;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A02D8
bool nn::nex::DataStoreProtocolClient::CallTouchObject(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreTouchObjectParam& param)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_TOUCH_OBJECT);
    DDLClassMetaType<DataStoreTouchObjectParam>::Add(pMessage, param);
    s_ProtoReturnFunctions[METHOD_TOUCH_OBJECT - 1] = ProtoReturn_TouchObject;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A04F8
bool nn::nex::DataStoreProtocolClient::CallChangeMetaV1(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreChangeMetaParamV1& param)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_CHANGE_META_V1);
    DDLClassMetaType<DataStoreChangeMetaParamV1>::Add(pMessage, param);
    s_ProtoReturnFunctions[METHOD_CHANGE_META_V1 - 1] = ProtoReturn_ChangeMetaV1;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A0644
bool nn::nex::DataStoreProtocolClient::CallDeleteObject(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreDeleteParam& param)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_DELETE_OBJECT);
    DDLClassMetaType<DataStoreDeleteParam>::Add(pMessage, param);
    s_ProtoReturnFunctions[METHOD_DELETE_OBJECT - 1] = ProtoReturn_DeleteObject;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A0788
bool nn::nex::DataStoreProtocolClient::CallResetRatings(nn::nex::ProtocolCallContext* pContext, const nn::nex::qVector<u64>& dataIds, const bool& transactional, nn::nex::qVector<nn::nex::qResult>* pResults)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_RESET_RATINGS);
    _Type_qvector<_Type_uint64>::Add(pMessage, dataIds);
    *pMessage << transactional;
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pResults);
    }
    s_ProtoReturnFunctions[METHOD_RESET_RATINGS - 1] = ProtoReturn_ResetRatings;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A0944
bool nn::nex::DataStoreProtocolClient::CallSearchObject(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreSearchParam& param, nn::nex::DataStoreSearchResult* pSearchResult)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_SEARCH_OBJECT);
    DDLClassMetaType<DataStoreSearchParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pSearchResult);
    }
    s_ProtoReturnFunctions[METHOD_SEARCH_OBJECT - 1] = ProtoReturn_SearchObject;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A0AA4
bool nn::nex::DataStoreProtocolClient::CallChangeMetasV1(nn::nex::ProtocolCallContext* pContext, const nn::nex::qVector<u64>& dataIds, const nn::nex::qVector<nn::nex::DataStoreChangeMetaParamV1>& params, const bool& transactional, nn::nex::qVector<nn::nex::qResult>* pResults)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_CHANGE_METAS_V1);
    _Type_qvector<_Type_uint64>::Add(pMessage, dataIds);
    _Type_qvector<DDLClassMetaType<DataStoreChangeMetaParamV1> >::Add(pMessage, params);
    *pMessage << transactional;
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pResults);
    }
    s_ProtoReturnFunctions[METHOD_CHANGE_METAS_V1 - 1] = ProtoReturn_ChangeMetasV1;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A0C60
bool nn::nex::DataStoreProtocolClient::CallDeleteObjects(nn::nex::ProtocolCallContext* pContext, const nn::nex::qVector<nn::nex::DataStoreDeleteParam>& params, const bool& transactional, nn::nex::qVector<nn::nex::qResult>* pResults)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_DELETE_OBJECTS);
    _Type_qvector<DDLClassMetaType<DataStoreDeleteParam> >::Add(pMessage, params);
    *pMessage << transactional;
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pResults);
    }
    s_ProtoReturnFunctions[METHOD_DELETE_OBJECTS - 1] = ProtoReturn_DeleteObjects;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A0ECC
bool nn::nex::DataStoreProtocolClient::CallGetObjectInfos(nn::nex::ProtocolCallContext* pContext, const nn::nex::qVector<u64>& dataIds, nn::nex::qVector<nn::nex::DataStoreReqGetInfo>* pInfos, nn::nex::qVector<nn::nex::qResult>* pResults)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_OBJECT_INFOS);
    _Type_qvector<_Type_uint64>::Add(pMessage, dataIds);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pInfos);
        pContext->AddReturnValuePtr(pResults);
    }
    s_ProtoReturnFunctions[METHOD_GET_OBJECT_INFOS - 1] = ProtoReturn_GetObjectInfos;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A1088
bool nn::nex::DataStoreProtocolClient::CallPostMetaBinary(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStorePreparePostParam& param, u64* pDataId)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_POST_META_BINARY);
    DDLClassMetaType<DataStorePreparePostParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pDataId);
    }
    s_ProtoReturnFunctions[METHOD_POST_META_BINARY - 1] = ProtoReturn_PostMetaBinary;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A11E8
bool nn::nex::DataStoreProtocolClient::CallGetPasswordInfo(nn::nex::ProtocolCallContext* pContext, const u64& dataId, nn::nex::DataStorePasswordInfo* pPasswordInfo)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_PASSWORD_INFO);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&dataId), sizeof(dataId));
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pPasswordInfo);
    }
    s_ProtoReturnFunctions[METHOD_GET_PASSWORD_INFO - 1] = ProtoReturn_GetPasswordInfo;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A1354
bool nn::nex::DataStoreProtocolClient::CallGetSpecificMeta(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreGetSpecificMetaParam& param, nn::nex::qVector<nn::nex::DataStoreSpecificMetaInfo>* pMetaInfos)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_SPECIFIC_META);
    DDLClassMetaType<DataStoreGetSpecificMetaParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pMetaInfos);
    }
    s_ProtoReturnFunctions[METHOD_GET_SPECIFIC_META - 1] = ProtoReturn_GetSpecificMeta;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A1594
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetMeta(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreMetaInfo> >(pMessage, pContext, 0);
}

// 0x003A1610
bool nn::nex::DataStoreProtocolClient::CallGetPasswordInfos(nn::nex::ProtocolCallContext* pContext, const nn::nex::qVector<u64>& dataIds, nn::nex::qVector<nn::nex::DataStorePasswordInfo>* pPasswordInfos, nn::nex::qVector<nn::nex::qResult>* pResults)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_PASSWORD_INFOS);
    _Type_qvector<_Type_uint64>::Add(pMessage, dataIds);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pPasswordInfos);
        pContext->AddReturnValuePtr(pResults);
    }
    s_ProtoReturnFunctions[METHOD_GET_PASSWORD_INFOS - 1] = ProtoReturn_GetPasswordInfos;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A17C4
bool nn::nex::DataStoreProtocolClient::CallGetRatingWithLog(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreRatingTarget& target, nn::nex::DataStoreRatingInfo* pRating, nn::nex::DataStoreRatingLog* pRatingLog, const u64& accessPassword)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_RATING_WITH_LOG);
    DDLClassMetaType<DataStoreRatingTarget>::Add(pMessage, target);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&accessPassword), sizeof(accessPassword));
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pRating);
        pContext->AddReturnValuePtr(pRatingLog);
    }
    s_ProtoReturnFunctions[METHOD_GET_RATING_WITH_LOG - 1] = ProtoReturn_GetRatingWithLog;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A1948
bool nn::nex::DataStoreProtocolClient::CallPerpetuateObject(nn::nex::ProtocolCallContext* pContext, const u16& persistenceSlotId, const u64& dataId, const bool& deleteLastObject)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_PERPETUATE_OBJECT);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&persistenceSlotId), sizeof(persistenceSlotId));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&dataId), sizeof(dataId));
    *pMessage << deleteLastObject;
    s_ProtoReturnFunctions[METHOD_PERPETUATE_OBJECT - 1] = ProtoReturn_PerpetuateObject;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A1AE8
bool nn::nex::DataStoreProtocolClient::CallPrepareGetObject(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStorePrepareGetParam& param, nn::nex::DataStoreReqGetInfo* pReqGetInfo)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_PREPARE_GET_OBJECT);
    DDLClassMetaType<DataStorePrepareGetParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pReqGetInfo);
    }
    s_ProtoReturnFunctions[METHOD_PREPARE_GET_OBJECT - 1] = ProtoReturn_PrepareGetObject;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A1C48
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetMetas(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<DDLClassMetaType<DataStoreMetaInfo> > >(pMessage, pContext, 0);
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn<_Type_qvector<_Type_qresult> >(pMessage, pContext, 1);
}

// 0x003A2880
bool nn::nex::DataStoreProtocolClient::CallGetSpecificMetaV1(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreGetSpecificMetaParamV1& param, nn::nex::qVector<nn::nex::DataStoreSpecificMetaInfoV1>* pMetaInfos)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_SPECIFIC_META_V1);
    DDLClassMetaType<DataStoreGetSpecificMetaParamV1>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pMetaInfos);
    }
    s_ProtoReturnFunctions[METHOD_GET_SPECIFIC_META_V1 - 1] = ProtoReturn_GetSpecificMetaV1;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A2AF4
bool nn::nex::DataStoreProtocolClient::CallPreparePostObject(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStorePreparePostParam& param, nn::nex::DataStoreReqPostInfo* pReqPostInfo)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_PREPARE_POST_OBJECT);
    DDLClassMetaType<DataStorePreparePostParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pReqPostInfo);
    }
    s_ProtoReturnFunctions[METHOD_PREPARE_POST_OBJECT - 1] = ProtoReturn_PreparePostObject;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A2C5C
bool nn::nex::DataStoreProtocolClient::CallSearchObjectLight(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreSearchParam& param, nn::nex::DataStoreSearchResult* pSearchResult)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_SEARCH_OBJECT_LIGHT);
    DDLClassMetaType<DataStoreSearchParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pSearchResult);
    }
    s_ProtoReturnFunctions[METHOD_SEARCH_OBJECT_LIGHT - 1] = ProtoReturn_SearchObjectLight;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A2DBC
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetRating(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreRatingInfo> >(pMessage, pContext, 0);
}

// 0x003A2E40
bool nn::nex::DataStoreProtocolClient::CallCompletePostObject(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreCompletePostParam& param)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_COMPLETE_POST_OBJECT);
    DDLClassMetaType<DataStoreCompletePostParam>::Add(pMessage, param);
    s_ProtoReturnFunctions[METHOD_COMPLETE_POST_OBJECT - 1] = ProtoReturn_CompletePostObject;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A304C
bool nn::nex::DataStoreProtocolClient::CallGetNotificationUrl(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreGetNotificationUrlParam& param, nn::nex::DataStoreReqGetNotificationUrlInfo* pInfo)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_NOTIFICATION_URL);
    DDLClassMetaType<DataStoreGetNotificationUrlParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pInfo);
    }
    s_ProtoReturnFunctions[METHOD_GET_NOTIFICATION_URL - 1] = ProtoReturn_GetNotificationUrl;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A3254
bool nn::nex::DataStoreProtocolClient::CallGetPersistenceInfo(nn::nex::ProtocolCallContext* pContext, const u32& ownerId, const u16& persistenceSlotId, nn::nex::DataStorePersistenceInfo* pPersistenceInfo)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_PERSISTENCE_INFO);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&ownerId), sizeof(ownerId));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&persistenceSlotId), sizeof(persistenceSlotId));
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pPersistenceInfo);
    }
    s_ProtoReturnFunctions[METHOD_GET_PERSISTENCE_INFO - 1] = ProtoReturn_GetPersistenceInfo;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A33D4
bool nn::nex::DataStoreProtocolClient::CallPrepareGetObjectV1(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStorePrepareGetParamV1& param, nn::nex::DataStoreReqGetInfoV1* pReqGetInfo)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_PREPARE_GET_OBJECT_V1);
    DDLClassMetaType<DataStorePrepareGetParamV1>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pReqGetInfo);
    }
    s_ProtoReturnFunctions[METHOD_PREPARE_GET_OBJECT_V1 - 1] = ProtoReturn_PrepareGetObjectV1;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A35F0
bool nn::nex::DataStoreProtocolClient::CallUnperpetuateObject(nn::nex::ProtocolCallContext* pContext, const u16& persistenceSlotId, const bool& deleteLastObject)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_UNPERPETUATE_OBJECT);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&persistenceSlotId), sizeof(persistenceSlotId));
    *pMessage << deleteLastObject;
    s_ProtoReturnFunctions[METHOD_UNPERPETUATE_OBJECT - 1] = ProtoReturn_UnperpetuateObject;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A3748
void nn::nex::DataStoreProtocolClient::ProtoReturn_ChangeMeta(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003A374C
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetRatings(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<_Type_qvector<DDLClassMetaType<DataStoreRatingInfoWithSlot> > > >(pMessage, pContext, 0);
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn<_Type_qvector<_Type_qresult> >(pMessage, pContext, 1);
}

// 0x003A4668
void nn::nex::DataStoreProtocolClient::ProtoReturn_RateObject(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreRatingInfo> >(pMessage, pContext, 0);
}

// 0x003A46EC
bool nn::nex::DataStoreProtocolClient::CallCompletePostObjects(nn::nex::ProtocolCallContext* pContext, const nn::nex::qVector<u64>& dataIds)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_COMPLETE_POST_OBJECTS);
    _Type_qvector<_Type_uint64>::Add(pMessage, dataIds);
    s_ProtoReturnFunctions[METHOD_COMPLETE_POST_OBJECTS - 1] = ProtoReturn_CompletePostObjects;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A4878
bool nn::nex::DataStoreProtocolClient::CallGetPersistenceInfos(nn::nex::ProtocolCallContext* pContext, const u32& ownerId, const nn::nex::qVector<u16>& persistenceSlotIds, nn::nex::qVector<nn::nex::DataStorePersistenceInfo>* pPersistenceInfo, nn::nex::qVector<nn::nex::qResult>* pResults)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_PERSISTENCE_INFOS);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&ownerId), sizeof(ownerId));
    _Type_qvector<_Type_uint16>::Add(pMessage, persistenceSlotIds);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pPersistenceInfo);
        pContext->AddReturnValuePtr(pResults);
    }
    s_ProtoReturnFunctions[METHOD_GET_PERSISTENCE_INFOS - 1] = ProtoReturn_GetPersistenceInfos;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A4A44
bool nn::nex::DataStoreProtocolClient::CallPreparePostObjectV1(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStorePreparePostParamV1& param, nn::nex::DataStoreReqPostInfoV1* pReqPostInfo)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_PREPARE_POST_OBJECT_V1);
    DDLClassMetaType<DataStorePreparePostParamV1>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pReqPostInfo);
    }
    s_ProtoReturnFunctions[METHOD_PREPARE_POST_OBJECT_V1 - 1] = ProtoReturn_PreparePostObjectV1;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A4BD8
bool nn::nex::DataStoreProtocolClient::CallPrepareUpdateObject(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStorePrepareUpdateParam& param, nn::nex::DataStoreReqUpdateInfo* pReqUpdateInfo)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_PREPARE_UPDATE_OBJECT);
    DDLClassMetaType<DataStorePrepareUpdateParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pReqUpdateInfo);
    }
    s_ProtoReturnFunctions[METHOD_PREPARE_UPDATE_OBJECT - 1] = ProtoReturn_PrepareUpdateObject;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A4D38
void nn::nex::DataStoreProtocolClient::ProtoReturn_ChangeMetas(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<_Type_qresult> >(pMessage, pContext, 0);
}

// 0x003A530C
void nn::nex::DataStoreProtocolClient::ProtoReturn_RateObjects(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<DDLClassMetaType<DataStoreRatingInfo> > >(pMessage, pContext, 0);
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn<_Type_qvector<_Type_qresult> >(pMessage, pContext, 1);
}

// 0x003A5E88
void nn::nex::DataStoreProtocolClient::ProtoReturn_ResetRating(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003A5E8C
void nn::nex::DataStoreProtocolClient::ProtoReturn_TouchObject(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003A5E98
bool nn::nex::DataStoreProtocolClient::CallCompletePostObjectV1(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreCompletePostParamV1& param)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_COMPLETE_POST_OBJECT_V1);
    DDLClassMetaType<DataStoreCompletePostParamV1>::Add(pMessage, param);
    s_ProtoReturnFunctions[METHOD_COMPLETE_POST_OBJECT_V1 - 1] = ProtoReturn_CompletePostObjectV1;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A60A4
bool nn::nex::DataStoreProtocolClient::CallCompleteUpdateObject(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreCompleteUpdateParam& param)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_COMPLETE_UPDATE_OBJECT);
    DDLClassMetaType<DataStoreCompleteUpdateParam>::Add(pMessage, param);
    s_ProtoReturnFunctions[METHOD_COMPLETE_UPDATE_OBJECT - 1] = ProtoReturn_CompleteUpdateObject;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A62B8
void nn::nex::DataStoreProtocolClient::ProtoReturn_ChangeMetaV1(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003A62BC
void nn::nex::DataStoreProtocolClient::ProtoReturn_DeleteObject(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003A62C0
void nn::nex::DataStoreProtocolClient::ProtoReturn_ResetRatings(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<_Type_qresult> >(pMessage, pContext, 0);
}

// 0x003A6894
void nn::nex::DataStoreProtocolClient::ProtoReturn_SearchObject(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreSearchResult> >(pMessage, pContext, 0);
}

// 0x003A6910
bool nn::nex::DataStoreProtocolClient::CallGetMetasMultipleParam(nn::nex::ProtocolCallContext* pContext, const nn::nex::qVector<nn::nex::DataStoreGetMetaParam>& params, nn::nex::qVector<nn::nex::DataStoreMetaInfo>* pMetaInfo, nn::nex::qVector<nn::nex::qResult>* pResults)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_METAS_MULTIPLE_PARAM);
    _Type_qvector<DDLClassMetaType<DataStoreGetMetaParam> >::Add(pMessage, params);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pMetaInfo);
        pContext->AddReturnValuePtr(pResults);
    }
    s_ProtoReturnFunctions[METHOD_GET_METAS_MULTIPLE_PARAM - 1] = ProtoReturn_GetMetasMultipleParam;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A6AD0
bool nn::nex::DataStoreProtocolClient::CallRateObjectWithPosting(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreRatingTarget& target, const nn::nex::DataStoreRateObjectParam& rateParam, const nn::nex::DataStorePreparePostParam& postParam, const bool& fetchRatings, nn::nex::DataStoreRatingInfo* pRating)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_RATE_OBJECT_WITH_POSTING);
    DDLClassMetaType<DataStoreRatingTarget>::Add(pMessage, target);
    DDLClassMetaType<DataStoreRateObjectParam>::Add(pMessage, rateParam);
    DDLClassMetaType<DataStorePreparePostParam>::Add(pMessage, postParam);
    *pMessage << fetchRatings;
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pRating);
    }
    s_ProtoReturnFunctions[METHOD_RATE_OBJECT_WITH_POSTING - 1] = ProtoReturn_RateObjectWithPosting;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A6C5C
void nn::nex::DataStoreProtocolClient::ProtoReturn_ChangeMetasV1(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<_Type_qresult> >(pMessage, pContext, 0);
}

// 0x003A7230
void nn::nex::DataStoreProtocolClient::ProtoReturn_DeleteObjects(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<_Type_qresult> >(pMessage, pContext, 0);
}

// 0x003A7804
bool nn::nex::DataStoreProtocolClient::CallRateObjectsWithPosting(nn::nex::ProtocolCallContext* pContext, const nn::nex::qVector<nn::nex::DataStoreRatingTarget>& targets, const nn::nex::qVector<nn::nex::DataStoreRateObjectParam>& rateParams, const nn::nex::qVector<nn::nex::DataStorePreparePostParam>& postParams, const bool& transactional, const bool& fetchRatings, nn::nex::qVector<nn::nex::DataStoreRatingInfo>* pRatings, nn::nex::qVector<nn::nex::qResult>* pResults)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_RATE_OBJECTS_WITH_POSTING);
    _Type_qvector<DDLClassMetaType<DataStoreRatingTarget> >::Add(pMessage, targets);
    _Type_qvector<DDLClassMetaType<DataStoreRateObjectParam> >::Add(pMessage, rateParams);
    _Type_qvector<DDLClassMetaType<DataStorePreparePostParam> >::Add(pMessage, postParams);
    *pMessage << transactional;
    *pMessage << fetchRatings;
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pRatings);
        pContext->AddReturnValuePtr(pResults);
    }
    s_ProtoReturnFunctions[METHOD_RATE_OBJECTS_WITH_POSTING - 1] = ProtoReturn_RateObjectsWithPosting;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A7A7C
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetObjectInfos(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<DDLClassMetaType<DataStoreReqGetInfo> > >(pMessage, pContext, 0);
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn<_Type_qvector<_Type_qresult> >(pMessage, pContext, 1);
}

// 0x003A8754
void nn::nex::DataStoreProtocolClient::ProtoReturn_PostMetaBinary(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_uint64>(pMessage, pContext, 0);
}

// 0x003A8858
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetPasswordInfo(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStorePasswordInfo> >(pMessage, pContext, 0);
}

// 0x003A88D4
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetSpecificMeta(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<DDLClassMetaType<DataStoreSpecificMetaInfo> > >(pMessage, pContext, 0);
}

// 0x003A90F0
bool nn::nex::DataStoreProtocolClient::CallPostMetaBinaryWithDataId(nn::nex::ProtocolCallContext* pContext, const u64& dataId, const nn::nex::DataStorePreparePostParam& param)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_POST_META_BINARY_WITH_DATA_ID);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&dataId), sizeof(dataId));
    DDLClassMetaType<DataStorePreparePostParam>::Add(pMessage, param);
    s_ProtoReturnFunctions[METHOD_POST_META_BINARY_WITH_DATA_ID - 1] = ProtoReturn_PostMetaBinaryWithDataId;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003A9248
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetPasswordInfos(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<DDLClassMetaType<DataStorePasswordInfo> > >(pMessage, pContext, 0);
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn<_Type_qvector<_Type_qresult> >(pMessage, pContext, 1);
}

// 0x003A9DFC
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetRatingWithLog(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreRatingInfo> >(pMessage, pContext, 0);
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn<DDLClassMetaType<DataStoreRatingLog> >(pMessage, pContext, 1);
}

// 0x003A9F0C
void nn::nex::DataStoreProtocolClient::ProtoReturn_PerpetuateObject(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003A9F10
void nn::nex::DataStoreProtocolClient::ProtoReturn_PrepareGetObject(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreReqGetInfo> >(pMessage, pContext, 0);
}

// 0x003A9F8C
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetSpecificMetaV1(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<DDLClassMetaType<DataStoreSpecificMetaInfoV1> > >(pMessage, pContext, 0);
}

// 0x003AA830
void nn::nex::DataStoreProtocolClient::ProtoReturn_PreparePostObject(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreReqPostInfo> >(pMessage, pContext, 0);
}

// 0x003AAA98
void nn::nex::DataStoreProtocolClient::ProtoReturn_SearchObjectLight(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreSearchResult> >(pMessage, pContext, 0);
}

// 0x003AAB14
bool nn::nex::DataStoreProtocolClient::CallGetNewArrivedNotifications(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreGetNewArrivedNotificationsParam& param, nn::nex::qVector<nn::nex::DataStoreNotification>* pResult, bool* pHasNext)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_NEW_ARRIVED_NOTIFICATIONS);
    DDLClassMetaType<DataStoreGetNewArrivedNotificationsParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pResult);
        pContext->AddReturnValuePtr(pHasNext);
    }
    s_ProtoReturnFunctions[METHOD_GET_NEW_ARRIVED_NOTIFICATIONS - 1] = ProtoReturn_GetNewArrivedNotifications;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003AAC84
bool nn::nex::DataStoreProtocolClient::CallPostMetaBinariesWithDataId(nn::nex::ProtocolCallContext* pContext, const nn::nex::qVector<u64>& dataIds, const nn::nex::qVector<nn::nex::DataStorePreparePostParam>& params, const bool& transactional, nn::nex::qVector<nn::nex::qResult>* pResults)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_POST_META_BINARIES_WITH_DATA_ID);
    _Type_qvector<_Type_uint64>::Add(pMessage, dataIds);
    _Type_qvector<DDLClassMetaType<DataStorePreparePostParam> >::Add(pMessage, params);
    *pMessage << transactional;
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pResults);
    }
    s_ProtoReturnFunctions[METHOD_POST_META_BINARIES_WITH_DATA_ID - 1] = ProtoReturn_PostMetaBinariesWithDataId;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003AAE94
void nn::nex::DataStoreProtocolClient::ProtoReturn_CompletePostObject(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003AAE98
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetNotificationUrl(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreReqGetNotificationUrlInfo> >(pMessage, pContext, 0);
}

// 0x003AB0D0
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetPersistenceInfo(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStorePersistenceInfo> >(pMessage, pContext, 0);
}

// 0x003AB14C
void nn::nex::DataStoreProtocolClient::ProtoReturn_PrepareGetObjectV1(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreReqGetInfoV1> >(pMessage, pContext, 0);
}

// 0x003AB384
void nn::nex::DataStoreProtocolClient::ProtoReturn_UnperpetuateObject(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003AB388
void nn::nex::DataStoreProtocolClient::ProtoReturn_CompletePostObjects(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003AB38C
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetPersistenceInfos(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<DDLClassMetaType<DataStorePersistenceInfo> > >(pMessage, pContext, 0);
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn<_Type_qvector<_Type_qresult> >(pMessage, pContext, 1);
}

// 0x003ABFA8
void nn::nex::DataStoreProtocolClient::ProtoReturn_PreparePostObjectV1(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreReqPostInfoV1> >(pMessage, pContext, 0);
}

// 0x003AC210
void nn::nex::DataStoreProtocolClient::ProtoReturn_PrepareUpdateObject(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreReqUpdateInfo> >(pMessage, pContext, 0);
}

// 0x003AC478
bool nn::nex::DataStoreProtocolClient::CallGetNewArrivedNotificationsV1(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStoreGetNewArrivedNotificationsParam& param, nn::nex::qVector<nn::nex::DataStoreNotificationV1>* pResult, bool* pHasNext)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_GET_NEW_ARRIVED_NOTIFICATIONS_V1);
    DDLClassMetaType<DataStoreGetNewArrivedNotificationsParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pResult);
        pContext->AddReturnValuePtr(pHasNext);
    }
    s_ProtoReturnFunctions[METHOD_GET_NEW_ARRIVED_NOTIFICATIONS_V1 - 1] = ProtoReturn_GetNewArrivedNotificationsV1;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003AC5E8
bool nn::nex::DataStoreProtocolClient::CallPrepareGetObjectOrMetaBinary(nn::nex::ProtocolCallContext* pContext, const nn::nex::DataStorePrepareGetParam& param, nn::nex::DataStoreReqGetInfo* pReqGetInfo, nn::nex::DataStoreReqGetAdditionalMeta* pReqGetAdditionalMeta)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_PREPARE_GET_OBJECT_OR_META_BINARY);
    DDLClassMetaType<DataStorePrepareGetParam>::Add(pMessage, param);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pReqGetInfo);
        pContext->AddReturnValuePtr(pReqGetAdditionalMeta);
    }
    s_ProtoReturnFunctions[METHOD_PREPARE_GET_OBJECT_OR_META_BINARY - 1] = ProtoReturn_PrepareGetObjectOrMetaBinary;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003AC758
void nn::nex::DataStoreProtocolClient::ProtoReturn_CompletePostObjectV1(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003AC75C
void nn::nex::DataStoreProtocolClient::ProtoReturn_CompleteUpdateObject(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003AC760
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetMetasMultipleParam(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<DDLClassMetaType<DataStoreMetaInfo> > >(pMessage, pContext, 0);
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn<_Type_qvector<_Type_qresult> >(pMessage, pContext, 1);
}

// 0x003AD390
void nn::nex::DataStoreProtocolClient::ProtoReturn_RateObjectWithPosting(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreRatingInfo> >(pMessage, pContext, 0);
}

// 0x003AD40C
void nn::nex::DataStoreProtocolClient::ProtoReturn_RateObjectsWithPosting(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<DDLClassMetaType<DataStoreRatingInfo> > >(pMessage, pContext, 0);
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn<_Type_qvector<_Type_qresult> >(pMessage, pContext, 1);
}

// 0x003ADF88
void nn::nex::DataStoreProtocolClient::ProtoReturn_PostMetaBinaryWithDataId(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003ADF8C
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetNewArrivedNotifications(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<DDLClassMetaType<DataStoreNotification> > >(pMessage, pContext, 0);
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn<BoolType>(pMessage, pContext, 1);
}

// 0x003AE7C4
void nn::nex::DataStoreProtocolClient::ProtoReturn_PostMetaBinariesWithDataId(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<_Type_qresult> >(pMessage, pContext, 0);
}

// 0x003AED98
void nn::nex::DataStoreProtocolClient::ProtoReturn_GetNewArrivedNotificationsV1(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<_Type_qvector<DDLClassMetaType<DataStoreNotificationV1> > >(pMessage, pContext, 0);
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn<BoolType>(pMessage, pContext, 1);
}

// 0x003AF5B8
void nn::nex::DataStoreProtocolClient::ProtoReturn_PrepareGetObjectOrMetaBinary(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn<DDLClassMetaType<DataStoreReqGetInfo> >(pMessage, pContext, 0);
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn<DDLClassMetaType<DataStoreReqGetAdditionalMeta> >(pMessage, pContext, 1);
}

// 0x003A79F8 slot 0x50
void nn::nex::DataStoreProtocolClient::ExtractCallSpecificResults(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    u32 methodId = Protocol::ExtractMethodID(pMessage) & 0x7FFF;
    if (methodId == 0 || methodId > METHOD_COUNT) {
        SetCallError(qResult(RESULT_NOT_IMPLEMENTED));
        return;
    }
    ProtoReturnFunction pFunction = s_ProtoReturnFunctions[methodId - 1];
    if (pFunction != NULL) {
        pFunction(pMessage, pContext);
    }
}

// 0x003AF880
nn::nex::DataStoreProtocolClient::DataStoreProtocolClient(unsigned short id) : ClientProtocol(FLAG_REGISTER)
{
    if (id != 0) {
        m_ProtocolId = id;
        DataStoreProtocolClient* pResponder = new DataStoreProtocolClient(0);
        RVClientCore::GetInstance()->m_pProtocolRegistry->RegisterProtocol(id, pResponder);
    }
}

} // namespace nex
} // namespace nn
