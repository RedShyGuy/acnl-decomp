// errno of the ARM C library: one variable for the whole program; the math functions set it through
// __set_errno (EDOM 1, ERANGE 2), which is Thumb code (at the end of the file).

#include "decomp.h"
#include "types.h"
#include "clib/clib_Thumb.h"

namespace {
// 0x00AF87E8
int s_Errno;
} // namespace

extern "C" {

// 0x002F7A48 (name is ours, after the ARM run-time ABI)
int* __aeabi_errno_addr()
{
    return &s_Errno;
}

} // extern "C"

// The errno accessors of the ARM C library (Thumb code in the original); the variable is in clib_Errno.cpp.
#pragma thumb

extern "C" {

int* __aeabi_errno_addr();

// 0x00101A04 (name is ours)
int __read_errno()
{
    return *__aeabi_errno_addr();
}

// 0x00101A0E (name is ours)
void __set_errno(int value)
{
    *__aeabi_errno_addr() = value;
}

} // extern "C"

#pragma arm
