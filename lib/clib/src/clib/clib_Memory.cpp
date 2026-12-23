// memset of the ARM C library: a call of the assembly fill (clib_MemoryAsm.s), which lies right behind it in the
// original, so armlink replaced the tail branch by a nop.

#include <stddef.h>

// (the fill with memset's argument order; returns destination; name is ours)
extern "C" void* memsetImpl(void* destination, int value, size_t size);

// (falls into memsetImpl)
// 0x00151148 | libgarden [tier A]
extern "C" void* memset(void* destination, int value, size_t size)
{
    return memsetImpl(destination, value, size);
}
