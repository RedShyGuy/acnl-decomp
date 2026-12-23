#pragma once

// Common header of the ACNL decompilation. Every header includes it.
//
// The project builds with the compiler of the original, ARMCC 4.1 [Build 1049], as C++03. What only this compiler
// knows is kept in a few headers: this one, nn/os/os_ThreadLocalRegion.h and nn/os/os_Atomic.h.

#include <stddef.h>
#include "types.h"

#ifdef __cplusplus
#include "forward.h"
#endif

// Layout checks for structures whose size / member offsets are known (an array of negative size is an error).
#define DECOMP_CONCAT_IMPL(a, b) a##b
#define DECOMP_CONCAT(a, b) DECOMP_CONCAT_IMPL(a, b)
#define DECOMP_STATIC_ASSERT(condition) typedef char DECOMP_CONCAT(StaticAssert, __LINE__)[(condition) ? 1 : -1]
#ifdef __INTELLISENSE__
// the C/C++ extension of VS Code lays out some packed bit fields differently
#define ASSERT_SIZE(type, size) DECOMP_STATIC_ASSERT(true)
#define ASSERT_OFFSET(type, member, offset) DECOMP_STATIC_ASSERT(true)
#else
#define ASSERT_SIZE(type, size) DECOMP_STATIC_ASSERT(sizeof(type) == (size))
#define ASSERT_OFFSET(type, member, offset) DECOMP_STATIC_ASSERT(offsetof(type, member) == (offset))
#endif

#define DECOMP_PACKED __attribute__((packed))
#define DECOMP_ALIGN(n) __attribute__((aligned(n)))
#define DECOMP_NORETURN __declspec(noreturn)

