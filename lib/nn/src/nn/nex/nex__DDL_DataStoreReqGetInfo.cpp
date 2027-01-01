#include "nn/nex/nex__DDL_DataStoreReqGetInfo.h"
#include "nn/nex/nex_DataStoreReqGetInfo.h"

namespace nn {
namespace nex {
// (inline) DDLStructure::EndExtract with the flag loaded before the comparisons, as in the original. A function of its
// own for each user: ARMCC allocates the registers differently for a function with more than one call.
static inline void EndExtractReqGetInfo(Message* pMessage, u32 start, u32 size)
{
    u32 end = start + size;
    bool error = true;
    u32 position = pMessage->m_Position;
    if (position <= end && pMessage->m_pBuffer->m_ContentSize >= end) {
        pMessage->m_Position = end;
        return;
    }
    pMessage->m_IsError = error;
}

// 0x003B5A44
void nn::nex::_DDL_DataStoreReqGetInfo::Extract(nn::nex::Message* pMessage, nn::nex::_DDL_DataStoreReqGetInfo* pData)
{
    pData->m_StructureVersion = 0;
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 size = 0;
    if (!isWithoutHeader) {
        pMessage->ExtractPrimitive(&pData->m_StructureVersion);
        if (pMessage->m_IsError) {
            return;
        }
        pMessage->ExtractPrimitive(&size);
        if (pMessage->m_IsError) {
            return;
        }
    }
    u32 start = pMessage->m_Position;
    if (pMessage->m_IsError) {
        return;
    }
    _Type_string::Extract(pMessage, &pData->m_Url);
    if (pMessage->m_IsError) {
        return;
    }
    _Type_qvector<DDLClassMetaType<DataStoreKeyValue> >::Extract(pMessage, &pData->m_RequestHeaders);
    if (pMessage->m_IsError) {
        return;
    }
    pMessage->ExtractPrimitive(&pData->m_Size);
    if (pMessage->m_IsError) {
        return;
    }
    _Type_qvector<_Type_byte>::Extract(pMessage, &pData->m_RootCaCert);
    if (pMessage->m_IsError) {
        return;
    }
    pMessage->ExtractPrimitive(&pData->m_DataId);
    if (pMessage->m_IsError) {
        return;
    }
    if (!isWithoutHeader) {
        EndExtractReqGetInfo(pMessage, start, size);
    }
}

} // namespace nex
} // namespace nn
