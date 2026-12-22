// what all fnd heaps share: the head of a heap and the tree of heaps (file name is ours; the
// exp heap calls NNSi_FndInitHeapHead and NNSi_FndFinalizeHeap, so this was a file of its own)
#include "nn/fnd/detail/detail_Api.h"
#include <stddef.h>

namespace nn {
namespace fnd {
namespace detail {
namespace {
// 0x00982EBC
bool s_IsRootListInitialized = false;

// the heaps that are not inside another heap
// 0x00AF7FDC
NNSFndList s_RootList;

// the list a heap belongs into
inline NNSFndList* FindListContainHeap(ExpHeapImpl* heap)
{
    NNSFndList* list = &s_RootList;
    ExpHeapImpl* parent = FindContainHeap(&s_RootList, heap);
    if (parent != 0) {
        list = &parent->childList;
    }
    return list;
}
} // namespace

// 0x00129FD0 | nintendogs:bytes [tier A]
void NNSi_FndInitHeapHead(nn::fnd::detail::ExpHeapImpl* heap, unsigned signature, void* heapStart, void* heapEnd, unsigned short option)
{
    heap->signature = signature;
    heap->heapStart = heapStart;
    heap->heapEnd = heapEnd;
    heap->attribute = static_cast<u8>(option);
    InitList(&heap->childList, offsetof(ExpHeapImpl, link));
    if (!s_IsRootListInitialized) {
        InitList(&s_RootList, offsetof(ExpHeapImpl, link));
        s_IsRootListInitialized = true;
    }
    AppendListObject(FindListContainHeap(heap), heap);
}

// 0x0013B454 | fefates:bytes [tier B]
nn::fnd::detail::ExpHeapImpl* FindContainHeap(nn::fnd::detail::NNSFndList* list, const void* memory)
{
    ExpHeapImpl* heap = 0;
    while ((heap = static_cast<ExpHeapImpl*>(GetNextListObject(list, heap))) != 0) {
        if (heap->heapStart <= memory && memory < heap->heapEnd) {
            ExpHeapImpl* child = FindContainHeap(&heap->childList, memory);
            if (child == 0) {
                return heap;
            }
            return child;
        }
    }
    return 0;
}

// 0x0013EDE4 | nintendogs:bytes [tier A]
void NNSi_FndFinalizeHeap(nn::fnd::detail::ExpHeapImpl* heap)
{
    RemoveListObject(FindListContainHeap(heap), heap);
}

} // namespace detail
} // namespace fnd
} // namespace nn
