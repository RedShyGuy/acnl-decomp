#include "nn/nex/nex__DDL_DataStoreSearchResult.h"
#include "nn/nex/nex_DataStoreSearchResult.h"

namespace nn {
namespace nex {
// 0x003BBE30
void nn::nex::_DDL_DataStoreSearchResult::Extract(nn::nex::Message* pMessage, nn::nex::_DDL_DataStoreSearchResult* pData)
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
    pMessage->ExtractPrimitive(&pData->m_TotalCount);
    if (pMessage->m_IsError) {
        return;
    }
    _Type_qvector<DDLClassMetaType<DataStoreMetaInfo> >::Extract(pMessage, &pData->m_Result);
    if (pMessage->m_IsError) {
        return;
    }
    pMessage->ExtractPrimitive(&pData->m_TotalCountType);
    if (pMessage->m_IsError) {
        return;
    }
    if (!isWithoutHeader) {
        DDLStructure::EndExtract(pMessage, start, size);
    }
}

} // namespace nex
} // namespace nn
