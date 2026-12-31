#include "nn/nex/nex__DDL_AuthenticationInfo.h"
#include "nn/nex/nex_AuthenticationInfo.h"

namespace nn {
namespace nex {
// 0x0072D31C slot 0x08 | fefates:bytes
nn::nex::Data* nn::nex::_DDL_AuthenticationInfo::Clone() const
{
    AuthenticationInfo* pCopy = new AuthenticationInfo();
    static_cast<_DDL_AuthenticationInfo&>(*pCopy) = *this;
    return pCopy;
}

// 0x003B1664 slot 0x1C
void nn::nex::_DDL_AuthenticationInfo::StreamOut(nn::nex::Message* pMessage)
{
    Extract(pMessage, this);
}

// 0x003B1674 | fefates:bytes [tier B]
void nn::nex::_DDL_AuthenticationInfo::Extract(nn::nex::Message* pMessage, nn::nex::_DDL_AuthenticationInfo* pData)
{
    _DDL_Data::Extract(pMessage, pData);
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
    _Type_string::Extract(pMessage, &pData->m_Token);
    if (pMessage->m_IsError) {
        return;
    }
    pMessage->ExtractPrimitive(&pData->m_Version);
    if (pMessage->m_IsError) {
        return;
    }
    pMessage->ExtractPrimitive(&pData->m_TokenType);
    if (pMessage->m_IsError) {
        return;
    }
    pMessage->ExtractPrimitive(&pData->m_ServerVersion);
    if (pMessage->m_IsError) {
        return;
    }
    if (!isWithoutHeader) {
        DDLStructure::EndExtract(pMessage, start, size);
    }
}

} // namespace nex
} // namespace nn
