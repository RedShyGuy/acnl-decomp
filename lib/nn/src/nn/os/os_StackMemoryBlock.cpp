// nn::os::StackMemoryBlock (its C interface is in os_StackMemoryBlockCApi.cpp).
#include "nn/os/os_StackMemoryBlock.h"

namespace nn {
namespace os {
namespace detail {

// 0x007B2BD8
void FreeStackMemoryBlock(StackMemoryBlock* block)
{
    nnosStackMemoryBlockFree(block);
}

// 0x00151A24 | copied from the binary
__asm void CallOnStack(uptr stackTop, void (*f)(StackMemoryBlock*), StackMemoryBlock* arg,
                                        uptr returnAddress)
{
    mov sp, r0
    mov r0, r2
    mov lr, r3
    bx r1
}

} // namespace detail
} // namespace os
} // namespace nn
