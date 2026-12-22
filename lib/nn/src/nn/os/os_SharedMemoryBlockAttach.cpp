#include "nn/os/os_SharedMemoryBlock.h"

// (file name ours) AttachAndMap calls Map, which is not visible here: the original keeps them in
// different files (Map inlines the allocation from the shared memory space of its own file)

namespace nn {
namespace os {
namespace {
const size_t PAGE_SIZE = 0x1000;
} // namespace

// 0x0013B02C | nintendogs:bytes [tier A]
nn::Result nn::os::SharedMemoryBlock::AttachAndMap(nn::Handle handle, size_t size, bool readOnly)
{
    mHandle = handle;
    return Map((size + PAGE_SIZE - 1) / PAGE_SIZE * PAGE_SIZE, readOnly);
}

} // namespace os
} // namespace nn
