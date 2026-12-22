#include "nn/nex/nex_qResult.h"

namespace nn {
namespace nex {

// 0x003D3FDC | fefates:callgraph [tier C]
nn::nex::qResult::qResult(const bool& isSuccess)
{
    m_Line = 127;
    m_pFile = NEX_RESULT_FILE_NAME;
    m_Code = isSuccess ? SUCCESS : FAILURE;
}

// 0x003D4010 | mk7dlp:callgraph [tier A]
nn::nex::qResult::qResult(const int& code)
{
    m_Code = code;
    m_Line = 113;
    m_pFile = NEX_RESULT_FILE_NAME;
}

// 0x003D4030 | mk7dlp:callseq-callee [tier A]
nn::nex::qResult::qResult()
{
    m_Code = FAILURE;
    m_Line = 106;
    m_pFile = NEX_RESULT_FILE_NAME;
}

// 0x003D4054 | mk7dlp:callgraph [tier A]
nn::nex::qResult& nn::nex::qResult::operator=(const nn::nex::qResult& other)
{
    m_Code = other.m_Code;
    m_pFile = other.m_pFile;
    m_Line = other.m_Line;
    return *this;
}

// 0x0072E5EC (name is ours)
u32 nn::nex::qResult::GetModule() const
{
    return (static_cast<u32>(m_Code) << 8) >> 24;
}

// 0x0072E5FC | mk7dlp:bytes [tier A]
bool nn::nex::qResult::Equals(const bool& isSuccess) const
{
    return static_cast<bool>(*this) == isSuccess;
}

// 0x0072E61C (name is ours)
bool nn::nex::qResult::Equals(const int& code) const
{
    return m_Code == code;
}

// 0x0072E634
nn::nex::qResult::operator bool() const
{
    return m_Code >= 0;
}

} // namespace nex
} // namespace nn
