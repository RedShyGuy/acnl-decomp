#include "nn/nex/nex_MemoryManager.h"

namespace nn {
namespace nex {
// 0x0096C94C
MemoryManager::AllocateFunction MemoryManager::s_AllocateFunction = NULL;
// 0x0096C950
MemoryManager::FreeFunction MemoryManager::s_FreeFunction = NULL;

// 0x00361F78 (name is ours)
void nn::nex::MemoryManager::Free(void* p)
{
    if (p == NULL) {
        return;
    }
    void** pHeader = reinterpret_cast<void**>(static_cast<u8*>(p) - HEADER_SIZE);
    FreeFunction function = reinterpret_cast<FreeFunction>(pHeader[0]);
    if (function != NULL) {
        function(pHeader);
    } else {
        free(pHeader);
    }
}

// 0x00361FA0 | mk7dlp:callgraph [tier A]
void* nn::nex::MemoryManager::Allocate(u32 size)
{
    size = ((size + 3) & ~3) + HEADER_SIZE;
    void** pHeader;
    if (s_AllocateFunction != NULL) {
        pHeader = static_cast<void**>(s_AllocateFunction(size));
    } else {
        pHeader = static_cast<void**>(malloc(size));
    }
    pHeader[0] = reinterpret_cast<void*>(s_FreeFunction);
    return reinterpret_cast<u8*>(pHeader) + HEADER_SIZE;
}

} // namespace nex
} // namespace nn
