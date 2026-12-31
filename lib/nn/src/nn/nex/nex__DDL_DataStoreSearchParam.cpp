#include "nn/nex/nex__DDL_DataStoreSearchParam.h"
#include "nn/nex/nex_DataStoreSearchParam.h"

namespace nn {
namespace nex {
// 0x003B8754
void nn::nex::_DDL_DataStoreSearchParam::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStoreSearchParam& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 3);
        start = pMessage->m_pBuffer->m_ContentSize;
        _Type_uint32::Add(pMessage, 0);
    }
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_SearchTarget), sizeof(u8));
    _Type_qvector<_Type_uint32>::Add(pMessage, data.m_OwnerIds);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_OwnerType), sizeof(u8));
    _Type_qvector<_Type_uint32>::Add(pMessage, data.m_DestinationIds);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_DataType), sizeof(u16));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_CreatedAfter), sizeof(u64));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_CreatedBefore), sizeof(u64));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_UpdatedAfter), sizeof(u64));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_UpdatedBefore), sizeof(u64));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ReferDataId), sizeof(u32));
    _Type_qvector<_Type_string>::Add(pMessage, data.m_Tags);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ResultOrderColumn), sizeof(u8));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ResultOrder), sizeof(u8));
    DDLClassMetaType<ResultRange>::Add(pMessage, data.m_ResultRange);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ResultOption), sizeof(u8));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_MinimalRatingFrequency), sizeof(u32));
    if (!isWithoutHeader) {
        if (data.m_StructureVersion >= 1) {
            *pMessage << data.m_UseCache;
            if (data.m_StructureVersion >= 2) {
                *pMessage << data.m_TotalCountEnabled;
                if (data.m_StructureVersion >= 3) {
                    _Type_qvector<_Type_uint16>::Add(pMessage, data.m_DataTypes);
                }
            }
        }
        u32 end = pMessage->m_pBuffer->m_ContentSize;
        pMessage->SetLength(start);
        _Type_uint32::Add(pMessage, end - start - sizeof(u32));
        pMessage->SetLength(end);
    }
}
} // namespace nex
} // namespace nn
