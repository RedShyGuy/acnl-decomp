#include "nn/nex/nex__DDL_DataStorePrepareUpdateParam.h"
#include "nn/nex/nex_DataStorePrepareUpdateParam.h"

namespace nn {
namespace nex {
// 0x003CAC3C
void nn::nex::_DDL_DataStorePrepareUpdateParam::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStorePrepareUpdateParam& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
        start = pMessage->m_pBuffer->m_ContentSize;
        _Type_uint32::Add(pMessage, 0);
    }
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_DataId), sizeof(u64));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_Size), sizeof(u32));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_UpdatePassword), sizeof(u64));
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
