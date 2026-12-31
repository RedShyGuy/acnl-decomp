#include "nn/nex/nex__DDL_RVConnectionData.h"
#include "nn/nex/nex_RVConnectionData.h"

namespace nn {
namespace nex {
// 0x0039BD24
void nn::nex::_DDL_RVConnectionData::Extract(nn::nex::Message* pMessage, nn::nex::_DDL_RVConnectionData* pData)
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
    _Type_stationurl::Extract(pMessage, &pData->m_urlRegularProtocols);
    if (pMessage->m_IsError) {
        return;
    }
    _Type_std_list<_Type_byte>::Extract(pMessage, &pData->m_lstSpecialProtocols);
    if (pMessage->m_IsError) {
        return;
    }
    _Type_stationurl::Extract(pMessage, &pData->m_urlSpecialProtocols);
    if (pMessage->m_IsError) {
        return;
    }
    if (pData->m_StructureVersion >= 1) {
        {
            u64 value;
            pMessage->ExtractPrimitive(&value);
            pData->m_currentUTCTime = DateTime(value);
        }
        if (pMessage->m_IsError) {
            return;
        }
    }
    if (!isWithoutHeader) {
        DDLStructure::EndExtract(pMessage, start, size);
    }
}

} // namespace nex
} // namespace nn
