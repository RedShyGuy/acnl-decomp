#include "nn/nex/nex__DDL_DataStorePermission.h"
#include "nn/nex/nex_DataStorePermission.h"

namespace nn {
namespace nex {

// 0x003B57CC
_DDL_DataStorePermission& nn::nex::_DDL_DataStorePermission::operator=(const _DDL_DataStorePermission& other)
{
    m_StructureVersion = other.m_StructureVersion;
    m_Permission = other.m_Permission;
    m_RecipientIds = other.m_RecipientIds;
    return *this;
}

// 0x007D70EC
void nn::nex::_DDL_DataStorePermission::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStorePermission& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
        start = pMessage->m_pBuffer->m_ContentSize;
        _Type_uint32::Add(pMessage, 0);
    }
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_Permission), sizeof(u8));
    _Type_qvector<_Type_uint32>::Add(pMessage, data.m_RecipientIds);
    if (!isWithoutHeader) {
        u32 end = pMessage->m_pBuffer->m_ContentSize;
        pMessage->SetLength(start);
        _Type_uint32::Add(pMessage, end - start - sizeof(u32));
        pMessage->SetLength(end);
    }
}

// 0x007D71FC
void nn::nex::_DDL_DataStorePermission::Extract(nn::nex::Message* pMessage, nn::nex::_DDL_DataStorePermission* pData)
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
    pMessage->ExtractPrimitive(&pData->m_Permission);
    if (pMessage->m_IsError) {
        return;
    }
    _Type_qvector<_Type_uint32>::Extract(pMessage, &pData->m_RecipientIds);
    if (pMessage->m_IsError) {
        return;
    }
    if (!isWithoutHeader) {
        DDLStructure::EndExtract(pMessage, start, size);
    }
}
} // namespace nex
} // namespace nn
