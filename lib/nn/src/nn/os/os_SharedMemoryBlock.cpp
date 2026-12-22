#include "nn/os/os_SharedMemoryBlock.h"
#include "nn/os/CTR/detail/detail_Api.h"
#include "nn/os/detail/detail_Api.h"
#include "nn/svc/svc_Api.h"

namespace nn {
namespace os {
namespace {

// results (module os), as in os_TransferMemoryBlock.cpp; the names are ours
const bit32 RESULT_ALREADY_INITIALIZED = 0x08A01BF9;   // info, invalid state, 1017
const bit32 RESULT_MISALIGNED_SIZE = 0xE0E01BF2;       // usage, wrong argument, 1010
const bit32 RESULT_OUT_OF_ADDRESS_SPACE = 0xD8601837;  // permanent, out of resource, 55

const size_t PAGE_SIZE = 0x1000;
// 3dbrew "MemoryPermission"
const u32 PERMISSION_R = 1;
const u32 PERMISSION_RW = 3;
const u32 PERMISSION_DONT_CARE = 0x10000000;
// the space of the shared memory blocks: 64 MB from 0x10000000
const uptr SHARED_MEMORY_SPACE_BEGIN = 0x10000000;
const size_t SHARED_MEMORY_SPACE_SIZE = 0x04000000;

} // namespace

namespace detail {

// 0x00AF6234
AddressSpaceManager s_SharedMemorySpace;

// 0x0011DF90 | tier C
void InitializeSharedMemory()
{
    nnosAddressSpaceManagerInitialize(&s_SharedMemorySpace, SHARED_MEMORY_SPACE_BEGIN, SHARED_MEMORY_SPACE_SIZE);
}

// 0x00143224 | nintendogs:callgraph [tier A]
void FreeToSharedMemorySpace(nn::os::MemoryBlockBase* block)
{
    s_SharedMemorySpace.Free(block);
}

// 0x0034C96C | nintendogs:bytes [tier A]
uptr AllocateFromSharedMemorySpace(nn::os::MemoryBlockBase* block, size_t size)
{
    // one page between two shared memory blocks
    return s_SharedMemorySpace.Allocate(block, size, PAGE_SIZE);
}

} // namespace detail

// 0x0013B054 | nintendogs:bytes [tier A]
nn::Result nn::os::SharedMemoryBlock::Map(size_t size, bool readOnly)
{
    if (mAddress != 0) {
        return nn::Result(RESULT_ALREADY_INITIALIZED);
    }
    if (size & (PAGE_SIZE - 1)) {
        return nn::Result(RESULT_MISALIGNED_SIZE);
    }
    uptr address = detail::AllocateFromSharedMemorySpace(this, size);
    if (address == 0) {
        return nn::Result(RESULT_OUT_OF_ADDRESS_SPACE);
    }
    mIsReadOnly = readOnly;
    nn::Result result = nn::svc::MapMemoryBlock(mHandle, address, readOnly ? PERMISSION_R : PERMISSION_RW,
                                                PERMISSION_DONT_CARE);
    if (IsSuccess(result)) {
        mIsMapped = true;
    }
    return result;
}

// 0x0034C190 | nintendogs:bytes [tier A]
void nn::os::SharedMemoryBlock::Finalize()
{
    if (!mHandle.IsValid()) {
        return;
    }
    if (mAddress != 0) {
        if (mIsMapped) {
            nn::Result result = nn::svc::UnmapMemoryBlock(mHandle, mAddress);
            if (IsFailure(result)) {
                CTR::detail::HandleInternalError(result);
            }
            detail::FreeToSharedMemorySpace(this);
        } else {
            mAddress = 0;
            mSize = 0;
        }
    }
    Close();
}

} // namespace os
} // namespace nn
