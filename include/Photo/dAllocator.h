#pragma once

#include "decomp.h"
#include "nn/fnd/fnd_IAllocator.h"

namespace photo {
// the memory of the photo library from the photo heap (HeapInit::s_pPhotoHeap; class name from the RTTI, names are
// ours)
// RTTI N5photo9AllocatorE @ 0x008D2DC4
// vtable 0x009092C4 (vptr 0x009092CC), offset_to_top 0, 4 entries
class Allocator : public ::nn::fnd::IAllocator
{
public:
    virtual void* Allocate(size_t size, s32 alignment); // 0x005B48F4 slot 0x00
    virtual void Free(void* p); // 0x005B48D0 slot 0x04
    virtual ~Allocator(); // 0x005B4910 slot 0x08
    // 0x005B490C slot 0x0C (deleting dtor)
};
} // namespace photo
