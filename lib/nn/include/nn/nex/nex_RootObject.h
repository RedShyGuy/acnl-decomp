#pragma once

#include "decomp.h"
#include "nn/nex/nex_MemoryManager.h"
#include <new>

namespace nn {
namespace nex {
// RTTI N2nn3nex10RootObjectE @ 0x008CDFC8
class RootObject
{
public:
    RootObject() {} // (inline, empty)

    // (nex allocates through its MemoryManager)
    static void* operator new(unsigned int size) throw(); // 0x003551B4 | fefates:callgraph [tier C]
    // (only a nop in the original that falls into MemoryManager::Allocate)
    static void* operator new[](unsigned int size) throw(); // 0x00361F9C | fefates:callgraph [tier C]
    static void* operator new[](unsigned int size, const std::nothrow_t&) throw() { return operator new[](size); }
    static void operator delete(void* p); // 0x00355190 | fefates:callgraph [tier C]
    // (inline; arrays of objects with a destructor have a cookie of 8 bytes in front of them)
    static void operator delete[](void* p) { MemoryManager::Free(p); }
};
} // namespace nex
} // namespace nn
