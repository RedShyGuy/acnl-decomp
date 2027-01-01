#include "nn/nex/nex__DDL_DataStoreChangeMetaParamV1.h"
#include "nn/nex/nex_DataStoreChangeMetaParamV1.h"

namespace nn {
namespace nex {
// 0x003C6B3C
void nn::nex::_DDL_DataStoreChangeMetaParamV1::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStoreChangeMetaParamV1& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
        start = pMessage->m_pBuffer->m_ContentSize;
        _Type_uint32::Add(pMessage, 0);
    }
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_DataId), sizeof(u64));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ModifiesFlag), sizeof(u32));
    _Type_string::Add(pMessage, data.m_Name);
    DDLClassMetaType<DataStorePermission>::Add(pMessage, data.m_Permission);
    DDLClassMetaType<DataStorePermission>::Add(pMessage, data.m_DelPermission);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_Period), sizeof(u16));
    _Type_qBuffer::Add(pMessage, data.m_MetaBinary);
    _Type_qvector<_Type_string>::AddThroughReference(pMessage, data.m_Tags);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_UpdatePassword), sizeof(u64));
    if (!isWithoutHeader) {
        u32 end = pMessage->m_pBuffer->m_ContentSize;
        pMessage->SetLength(start);
        _Type_uint32::Add(pMessage, end - start - sizeof(u32));
        pMessage->SetLength(end);
    }
}
} // namespace nex
} // namespace nn
