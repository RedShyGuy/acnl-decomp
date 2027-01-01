#include "nn/nex/nex_MemoryManager.h"

namespace nn {
namespace nex {
// 0x0096C94C
MemoryManager::AllocateFunction MemoryManager::s_AllocateFunction = NULL;
// 0x0096C950
MemoryManager::FreeFunction MemoryManager::s_FreeFunction = NULL;
// 0x0096C910 (name is ours)
bool MemoryManager::s_Unknown0x96C910 = false;
// 0x0096C944 (name is ours)
u32 MemoryManager::s_Unknown0x96C944 = 0;
// 0x0096C948 (name is ours)
u32 MemoryManager::s_Unknown0x96C948 = 0;

// (the original has more statics that only functions use that the linker removed; name is ours)
void nn::nex::MemoryManager::ResetUnknownStatics()
{
    s_Unknown0x96C910 = false;
    s_Unknown0x96C944 = 0;
    s_Unknown0x96C948 = 0;
}

// 0x00361F78 (name is ours)
void nn::nex::MemoryManager::Free(void* p)
{
    if (p == NULL) {
        return;
    }
    u8* pBlock = static_cast<u8*>(p) - HEADER_SIZE;
    void** pHeader = reinterpret_cast<void**>(pBlock);
    FreeFunction function = reinterpret_cast<FreeFunction>(pHeader[0]);
    if (function != NULL) {
        function(pHeader);
    } else {
        free(pHeader);
    }
}

// (inline; the name is ours) notes the free function in the header; the memory behind it
inline void* nn::nex::MemoryManager::SetHeader(void** pHeader)
{
    pHeader[0] = reinterpret_cast<void*>(s_FreeFunction);
    return reinterpret_cast<u8*>(pHeader) + HEADER_SIZE;
}

// 0x00361FA0 | mk7dlp:callgraph [tier A]
__attribute__((noinline)) void* nn::nex::MemoryManager::Allocate(u32 size)
{
    size = ((size + 3) & ~3) + HEADER_SIZE;
    void** pHeader;
    if (s_AllocateFunction != NULL) {
        pHeader = static_cast<void**>(s_AllocateFunction(size));
    } else {
        pHeader = static_cast<void**>(malloc(size));
    }
    return SetHeader(pHeader);
}

} // namespace nex
} // namespace nn
