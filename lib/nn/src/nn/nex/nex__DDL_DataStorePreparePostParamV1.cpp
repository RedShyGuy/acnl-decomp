#include "nn/nex/nex__DDL_DataStorePreparePostParamV1.h"
#include "nn/nex/nex_DataStorePreparePostParamV1.h"

namespace nn {
namespace nex {
// 0x003CA8DC
void nn::nex::_DDL_DataStorePreparePostParamV1::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStorePreparePostParamV1& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
        start = pMessage->m_pBuffer->m_ContentSize;
        _Type_uint32::Add(pMessage, 0);
    }
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_Size), sizeof(u32));
    _Type_string::Add(pMessage, data.m_Name);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_DataType), sizeof(u16));
    _Type_qBuffer::Add(pMessage, data.m_MetaBinary);
    DDLClassMetaType<DataStorePermission>::Add(pMessage, data.m_Permission);
    DDLClassMetaType<DataStorePermission>::Add(pMessage, data.m_DelPermission);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_Flag), sizeof(u32));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_Period), sizeof(u16));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ReferDataId), sizeof(u32));
    _Type_qvector<_Type_string>::Add(pMessage, data.m_Tags);
    _Type_qvector<DDLClassMetaType<DataStoreRatingInitParamWithSlot> >::Add(pMessage, data.m_RatingInitParams);
    if (!isWithoutHeader) {
        u32 end = pMessage->m_pBuffer->m_ContentSize;
        pMessage->SetLength(start);
        _Type_uint32::Add(pMessage, end - start - sizeof(u32));
        pMessage->SetLength(end);
    }
}

} // namespace nex
} // namespace nn
