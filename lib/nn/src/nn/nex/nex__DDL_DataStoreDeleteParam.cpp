#include "nn/nex/nex__DDL_DataStoreDeleteParam.h"
#include "nn/nex/nex_DataStoreDeleteParam.h"

namespace nn {
namespace nex {
// 0x003B85F8
void nn::nex::_DDL_DataStoreDeleteParam::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStoreDeleteParam& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        DDLStructure::AddVersionInTwoSteps(pMessage, data.m_StructureVersion, 0);
        start = pMessage->m_pBuffer->m_ContentSize;
        _Type_uint32::Add(pMessage, 0);
    }
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_DataId), sizeof(u64));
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
