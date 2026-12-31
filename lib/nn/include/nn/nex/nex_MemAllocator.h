#pragma once

#include "decomp.h"
#include "nn/nex/nex_MemoryManager.h"
#include <new>
#include <stddef.h>

namespace nn {
namespace nex {
// The allocator of the containers of nex: the memory is from the MemoryManager. The class name is from the RTTI
// (nn::nex::MemAllocator<nn::nex::URLProbe>, typeinfo 0x008CE100), the members are those of every C++ allocator.
template <typename T>
class MemAllocator
{
public:
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef T value_type;

    template <typename U>
    struct rebind
    {
        typedef MemAllocator<U> other;
    };

    MemAllocator() {}
    MemAllocator(const MemAllocator&) {}
    template <typename U>
    MemAllocator(const MemAllocator<U>&) {}

    pointer address(reference value) const { return &value; }
    const_pointer address(const_reference value) const { return &value; }

    pointer allocate(size_type num, const void* = NULL)
    {
        return static_cast<pointer>(MemoryManager::Allocate(num * sizeof(T)));
    }
    void deallocate(pointer p, size_type) { MemoryManager::Free(p); }

    size_type max_size() const { return static_cast<size_type>(-1) / sizeof(T); }

    void construct(pointer p, const T& value) { ::new (static_cast<void*>(p)) T(value); }
    void destroy(pointer p)
    {
        reference object = *p;
        object.~T();
    }
};
} // namespace nex
} // namespace nn
