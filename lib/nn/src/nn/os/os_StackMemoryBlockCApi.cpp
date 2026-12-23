// the C interface of nn::os::StackMemoryBlock (file name is ours). It was a file of its own: the C++ side calls
// nnosStackMemoryBlockFree, and armlink put FreeStackMemoryBlock right in front of it, so only a nop is left of that.
#include "nn/os/os_StackMemoryBlock.h"
#include "nn/os/CTR/detail/detail_Api.h"
#include "nn/os/detail/detail_Api.h"

#include <new>

namespace {

// the address space ran out (permanent, out of resource, module os, 55)
const bit32 RESULT_OUT_OF_ADDRESS_SPACE = 0xD8601837;
const size_t PAGE_SIZE = 0x1000;

} // namespace

// 0x007B2B60
extern "C" void nnosStackMemoryBlockAllocate(nn::os::StackMemoryBlock* block, size_t size)
{
    if (block == 0) {
        return;
    }
    new (block) nn::os::StackMemoryBlock;
    if (nn::os::detail::IsMemoryBlockEnabled() && block->GetAddress() == 0) {
        if (nn::os::detail::AllocateFromMemoryBlockSpace(block, (size + PAGE_SIZE - 1) / PAGE_SIZE * PAGE_SIZE) == 0) {
            nn::os::CTR::detail::HandleInternalError(nn::Result(RESULT_OUT_OF_ADDRESS_SPACE));
        }
    }
}

// 0x007B2BDC
extern "C" void nnosStackMemoryBlockFree(nn::os::StackMemoryBlock* block)
{
    if (block->GetAddress() != 0) {
        nn::os::detail::FreeToMemoryBlockSpace(block);
    }
}

// 0x007B2BF0
extern "C" uptr nnosStackMemoryBlockGetStackBottom(const nn::os::StackMemoryBlock* block)
{
    return block->GetAddress() + block->GetSize();
}

// 0x007B2C00
extern "C" void nnosStackMemoryBlockInitialize(nn::os::StackMemoryBlock* block)
{
    if (block) {
        new (block) nn::os::StackMemoryBlock;
    }
}
