#include "nn/fnd/fnd_ExpHeapBase.h"
#include "nn/dbg/dbg_Api.h"

namespace nn {
namespace fnd {

// 0x00352340 slot 0x08
void nn::fnd::ExpHeapBase::FreeV(void* p)
{
    detail::FreeToHeap(&mImpl, p);
    mAllocationCount--;
}

// 0x0011FF0C | nintendogs:bytes [tier A]
void nn::fnd::ExpHeapBase::Initialize(uptr address, size_t size, bit32 option)
{
    if (detail::CreateHeap(&mImpl, reinterpret_cast<void*>(address), size, option) == 0) {
        nndbgPanic();
    }
    mAllocationCount = 0;
}

// 0x001368EC | nintendogs:bytes [tier A]
void nn::fnd::ExpHeapBase::Invalidate()
{
    mAllocationCount = 0;
    if (mImpl.signature != 0) {
        detail::DestroyHeap(&mImpl);
        mImpl.signature = 0;
    }
}

// 0x00136918 | nintendogs:bytes [tier A]
void* nn::fnd::ExpHeapBase::Allocate(size_t size, s32 alignment, u8 groupId, AllocationMode mode, bool useMargin)
{
    detail::SetGroupIDForHeap(&mImpl, groupId);
    detail::SetAllocModeForHeap(&mImpl, mode);
    detail::UseMarginOfAlignmentForHeap(&mImpl, useMargin);
    void* p = detail::AllocFromHeap(&mImpl, size, alignment);
    if (p != 0) {
        mAllocationCount++;
    }
    return p;
}

// 0x0013697C | nintendogs:bytes [tier A]
void nn::fnd::ExpHeapBase::Finalize()
{
    if (mImpl.signature != 0) {
        detail::DestroyHeap(&mImpl);
        mImpl.signature = 0;
    }
}

// 0x0013EC84 | nintendogs:callgraph [tier A]
void nn::fnd::ExpHeapBase::Free(void* p)
{
    detail::FreeToHeap(&mImpl, p);
    mAllocationCount--;
}

// 0x007296E0 | fefates:bytes
bool nn::fnd::ExpHeapBase::HasAddress(const void* p) const
{
    return mImpl.heapStart <= p && p < mImpl.heapEnd;
}

// 0x00729700 (name is ours)
size_t nn::fnd::ExpHeapBase::GetHeapSize() const
{
    return static_cast<u8*>(mImpl.heapEnd) - static_cast<u8*>(mImpl.heapStart);
}

// 0x00729710 (name is ours)
void* nn::fnd::ExpHeapBase::GetHeapStart() const
{
    return mImpl.heapStart;
}

// 0x0072971C (name is ours)
void nn::fnd::ExpHeapBase::PrintState()
{
    // empty (in the original too)
}
} // namespace fnd
} // namespace nn
