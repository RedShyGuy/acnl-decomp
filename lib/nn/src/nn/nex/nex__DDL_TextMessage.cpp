#include "nn/nex/nex__DDL_TextMessage.h"
#include "nn/nex/nex_TextMessage.h"

namespace nn {
namespace nex {
// 0x0072B950 slot 0x08
nn::nex::Data* nn::nex::_DDL_TextMessage::Clone() const
{
    TextMessage* pCopy = new TextMessage();
    static_cast<_DDL_TextMessage&>(*pCopy) = *this;
    return pCopy;
}

// 0x00384120 slot 0x1C
void nn::nex::_DDL_TextMessage::StreamOut(nn::nex::Message* pMessage)
{
    Extract(pMessage, this);
}

// 0x00384130 (name is ours)
void nn::nex::_DDL_TextMessage::Extract(nn::nex::Message* pMessage, nn::nex::_DDL_TextMessage* pData)
{
    _DDL_UserMessage::Extract(pMessage, pData);
    if (pMessage->m_IsError) {
        return;
    }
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
    _Type_string::Extract(pMessage, &pData->m_strTextBody);
    if (pMessage->m_IsError) {
        return;
    }
    if (!isWithoutHeader) {
        DDLStructure::EndExtract(pMessage, start, size);
    }
}

} // namespace nex
} // namespace nn
