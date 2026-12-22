#include "nn/os/os_MemoryBlock.h"
#include <new>
#include "nn/os/CTR/detail/detail_Api.h"
#include "nn/os/detail/detail_Api.h"
#include "nn/os/CTR/CTR_Api.h"
#include "nn/os/os_ThreadLocalRegion.h"
#include "nn/os/os_ThreadLocalStorage.h"
#include "nn/os/os_StackMemoryBlock.h"
#include "nn/svc/svc_Api.h"

namespace nn {
namespace os {
namespace {
// no room in the memory block space, as in os_SharedMemoryBlock.cpp (name is ours)
const bit32 RESULT_OUT_OF_ADDRESS_SPACE = 0xD8601837;  // permanent, out of resource, 55
const size_t PAGE_SIZE = 0x1000;
} // namespace

namespace detail {
// 0x00975F80
bool s_IsMemoryBlockEnabled;
// 0x00AE1F64
AddressSpaceManager s_MemoryBlockSpace;

// the address space of the memory blocks (once; name is ours)
// 0x0011D494 (name is ours)
void InitializeMemoryBlock(uptr begin, size_t size)
{
    if (!s_IsMemoryBlockEnabled) {
        s_IsMemoryBlockEnabled = true;
        nnosAddressSpaceManagerInitialize(&s_MemoryBlockSpace, begin, size);
    }
}
} // namespace detail

// 0x0011DE60 (name is ours)
void nn::os::MemoryBlock::AllocateBlock(size_t size)
{
    if (detail::s_IsMemoryBlockEnabled && mAddress == 0) {
        uptr address = detail::s_MemoryBlockSpace.Allocate(this, (size + PAGE_SIZE - 1) / PAGE_SIZE * PAGE_SIZE, 0);
        if (address == 0) {
            CTR::detail::HandleInternalError(nn::Result(RESULT_OUT_OF_ADDRESS_SPACE));
        }
        mIsReadOnly = false;
    }
}
} // namespace os
} // namespace nn

// 0x0011F3B0
extern "C" void nnosMemoryBlockAllocate(nn::os::MemoryBlock* block, size_t size)
{
    if (block == NULL) {
        return;
    }
    new (block) nn::os::MemoryBlock;
    block->AllocateBlock(size);
}

namespace nn {
namespace os {
// 0x00136454 | fefates:bytes [tier B]
void nn::os::MemoryBlock::Finalize()
{
    if (mAddress != 0) {
        detail::FreeToMemoryBlockSpace(this);
    }
}

// 0x0034C010 (the destructor of the MemoryBlock in os_AlarmThreadPool.cpp, registered by its
// static initializer)
nn::os::MemoryBlock::~MemoryBlock()
{
    Finalize();
}

namespace detail {
// 0x0034C8F4 | tier C
bool IsMemoryBlockEnabled()
{
    return s_IsMemoryBlockEnabled;
}

// 0x0034C904 | mk7dlp:callgraph [tier A]
void FreeToMemoryBlockSpace(nn::os::MemoryBlockBase* block)
{
    s_MemoryBlockSpace.Free(block);
}

// 0x0034C950 | mk7dlp:bytes [tier A]
uptr AllocateFromMemoryBlockSpace(nn::os::MemoryBlockBase* block, size_t size)
{
    return s_MemoryBlockSpace.Allocate(block, size, 0);
}

// 0x0034C988 | tier C
void Switch(nn::os::StackMemoryBlock* to, nn::os::StackMemoryBlock* from)
{
    s_MemoryBlockSpace.Switch(to, from);
}
} // namespace detail
} // namespace os
} // namespace nn
