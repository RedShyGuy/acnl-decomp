#include "nn/nex/nex__DDL_MatchmakeParam.h"

namespace nn {
namespace nex {
// 0x00394D18 | fefates:bytes [tier B]
void nn::nex::_DDL_MatchmakeParam::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_MatchmakeParam& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        start = DDLStructure::BeginAdd(pMessage, data.m_StructureVersion);
    }
    _Type_map<_Type_string, _Type_variant>::Add(pMessage, data.m_Params);
    if (!isWithoutHeader) {
        DDLStructure::EndAdd(pMessage, start);
    }
}

// 0x00394E64 | fefates:bytes [tier B]
void nn::nex::_DDL_MatchmakeParam::Extract(nn::nex::Message* pMessage, nn::nex::_DDL_MatchmakeParam* pData)
{
    pData->m_StructureVersion = 0;
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 size = 0;
    if (!isWithoutHeader && !DDLStructure::BeginExtract(pMessage, &pData->m_StructureVersion, &size)) {
        return;
    }
    if (pMessage->m_IsError) {
        return;
    }
    u32 start = pMessage->m_Position;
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
