#include "nn/nex/nex__DDL_DataStorePrepareGetParam.h"
#include "nn/nex/nex_DataStorePrepareGetParam.h"

namespace nn {
namespace nex {
// 0x003C180C
void nn::nex::_DDL_DataStorePrepareGetParam::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStorePrepareGetParam& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        DDLStructure::AddVersionFromHighest(pMessage, data.m_StructureVersion, 0);
        start = pMessage->m_pBuffer->m_ContentSize;
        _Type_uint32::Add(pMessage, 0);
    }
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_DataId), sizeof(u64));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_LockId), sizeof(u32));
    DDLClassMetaType<DataStorePersistenceTarget>::Add(pMessage, data.m_PersistenceTarget);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_AccessPassword), sizeof(u64));
    _Type_qvector<_Type_string>::Add(pMessage, data.m_ExtraData);
    if (!isWithoutHeader) {
        u32 end = pMessage->m_pBuffer->m_ContentSize;
        pMessage->SetLength(start);
        _Type_uint32::Add(pMessage, end - start - sizeof(u32));
        pMessage->SetLength(end);
    }
}

} // namespace nex
} // namespace nn
