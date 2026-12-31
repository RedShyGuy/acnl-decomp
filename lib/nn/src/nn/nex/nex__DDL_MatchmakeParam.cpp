#include "nn/nex/nex__DDL_MatchmakeParam.h"

namespace nn {
namespace nex {
// 0x00394D18 | fefates:bytes [tier B]
void nn::nex::_DDL_MatchmakeParam::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_MatchmakeParam& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
        start = pMessage->m_pBuffer->m_ContentSize;
        _Type_uint32::Add(pMessage, 0);
    }
    _Type_map<_Type_string, _Type_variant>::Add(pMessage, data.m_Params);
    if (!isWithoutHeader) {
        u32 end = pMessage->m_pBuffer->m_ContentSize;
        pMessage->SetLength(start);
        _Type_uint32::Add(pMessage, end - start - sizeof(u32));
        pMessage->SetLength(end);
    }
}

// 0x00394E64 | fefates:bytes [tier B]
void nn::nex::_DDL_MatchmakeParam::Extract(nn::nex::Message* pMessage, nn::nex::_DDL_MatchmakeParam* pData)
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
    _Type_map<_Type_string, _Type_variant>::Extract(pMessage, &pData->m_Params);
    if (pMessage->m_IsError) {
        return;
    }
    if (!isWithoutHeader) {
        DDLStructure::EndExtract(pMessage, start, size);
    }
}

// 0x00395248 | fefates:bytes [tier B]
nn::nex::_DDL_MatchmakeParam& nn::nex::_DDL_MatchmakeParam::operator=(const nn::nex::_DDL_MatchmakeParam& other)
{
    m_StructureVersion = other.m_StructureVersion;
    m_Params = other.m_Params;
    return *this;
}

} // namespace nex
} // namespace nn
