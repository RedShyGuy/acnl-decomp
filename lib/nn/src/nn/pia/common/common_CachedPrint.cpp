#include "nn/pia/common/common_CachedPrint.h"
#include "pead/peadHeapMgr.h"
#include "pead/peadPrintConfig.h"

namespace nn {
namespace pia {
namespace common {
// 0x00975A34
CachedPrint* CachedPrint::s_pInstance;

// 0x004266E0 | fefates:bytes [tier B]
void nn::pia::common::CachedPrint::DestroyInstance()
{
    if (s_pInstance == NULL) {
        return;
    }
    char* pBuffer = s_pInstance->m_pBuffer;
    if (pBuffer != NULL) {
        pead::GetMemoryBlockInfo(pBuffer);
        pead::FreeMemory(pBuffer);
    }
    delete s_pInstance;
    s_pInstance = NULL;
}

// 0x00426734 (name is ours)
void nn::pia::common::CachedPrint::Clear()
{
    common::CriticalSection::ScopedLock lock(m_CriticalSection);
    m_ReadOffset = 0;
    m_WrapOffset = 0;
    m_WriteOffset = 0;
}

// 0x00426764 (name is ours)
void nn::pia::common::CachedPrint::Flush()
{
    common::CriticalSection::ScopedLock lock(m_CriticalSection);
    if (m_WriteOffset != m_ReadOffset) {
        pead::PrintConfig::Print(m_pBuffer + m_ReadOffset, m_WriteOffset - m_ReadOffset);
    }
    if (m_WriteOffset != m_WrapOffset && m_WrapOffset != 0) {
        pead::PrintConfig::Print(m_pBuffer, m_WrapOffset);
    }
    Clear();
}

} // namespace common
} // namespace pia
} // namespace nn
