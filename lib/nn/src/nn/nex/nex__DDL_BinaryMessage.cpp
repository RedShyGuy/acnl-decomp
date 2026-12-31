#include "nn/nex/nex__DDL_BinaryMessage.h"
#include "nn/nex/nex_BinaryMessage.h"

namespace nn {
namespace nex {
// 0x0072C5B8 slot 0x08
nn::nex::Data* nn::nex::_DDL_BinaryMessage::Clone() const
{
    BinaryMessage* pCopy = new BinaryMessage();
    static_cast<_DDL_BinaryMessage&>(*pCopy) = *this;
    return pCopy;
}

// 0x00390E1C slot 0x1C
void nn::nex::_DDL_BinaryMessage::StreamOut(nn::nex::Message* pMessage)
{
    Extract(pMessage, this);
}

// 0x00390E2C (name is ours)
void nn::nex::_DDL_BinaryMessage::Extract(nn::nex::Message* pMessage, nn::nex::_DDL_BinaryMessage* pData)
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
    _Type_qBuffer::Extract(pMessage, &pData->m_binaryBody);
    if (pMessage->m_IsError) {
        return;
    }
    if (!isWithoutHeader) {
        DDLStructure::EndExtract(pMessage, start, size);
    }
}

} // namespace nex
} // namespace nn
