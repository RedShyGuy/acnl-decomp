#include "photo/dAllocator.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"

namespace photo {
// 0x005B48F4 (name is ours)
void* Allocator::Allocate(size_t size, s32 alignment)
{
    return HeapInit::s_pPhotoHeap->tryAlloc(size, alignment);
}

// 0x005B48D0 (name is ours)
void Allocator::Free(void* p)
{
    sead::ExpHeap* heap = HeapInit::s_pPhotoHeap;
    if (p != NULL) {
        heap->free(p);
    }
}

// 0x005B4910
// 0x005B490C (deleting dtor)
Allocator::~Allocator()
{
    // empty (in the original too)
}
} // namespace photo
