#include "nn/nex/nex__DDL_NotificationEvent.h"
#include "nn/nex/nex_NotificationEvent.h"

namespace nn {
namespace nex {
// 0x0039F454 (name is ours)
nn::nex::_DDL_NotificationEvent& nn::nex::_DDL_NotificationEvent::operator=(const nn::nex::_DDL_NotificationEvent& other)
{
    m_StructureVersion = other.m_StructureVersion;
    m_pidSource = other.m_pidSource;
    m_uiType = other.m_uiType;
    m_uiParam1 = other.m_uiParam1;
    m_uiParam2 = other.m_uiParam2;
    m_strParam = other.m_strParam;
    m_uiParam3 = other.m_uiParam3;
    return *this;
}

// 0x0039F2EC
void nn::nex::_DDL_NotificationEvent::Extract(nn::nex::Message* pMessage, nn::nex::_DDL_NotificationEvent* pData)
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
    pMessage->ExtractPrimitive(&pData->m_pidSource);
    if (pMessage->m_IsError) {
        return;
    }
    pMessage->ExtractPrimitive(&pData->m_uiType);
    if (pMessage->m_IsError) {
        return;
    }
    pMessage->ExtractPrimitive(&pData->m_uiParam1);
    if (pMessage->m_IsError) {
        return;
    }
    pMessage->ExtractPrimitive(&pData->m_uiParam2);
    if (pMessage->m_IsError) {
        return;
    }
    _Type_string::Extract(pMessage, &pData->m_strParam);
    if (pMessage->m_IsError) {
        return;
    }
    pMessage->ExtractPrimitive(&pData->m_uiParam3);
    if (pMessage->m_IsError) {
        return;
    }
    if (!isWithoutHeader) {
        DDLStructure::EndExtract(pMessage, start, size);
    }
}

} // namespace nex
} // namespace nn
