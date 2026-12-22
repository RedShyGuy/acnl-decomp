#pragma once

#include "decomp.h"
#include "nn/nex/nex_MemAllocator.h"
#include "nn/nex/nex_RootObject.h"
#include <list>

namespace nn {
namespace nex {
// std::list with the memory of nex (nex also creates lists with new: RootObject).
// RTTI: nn::nex::qList<nn::nex::URLProbe>, typeinfo 0x008CF550
template <typename T0>
class qList : public std::list<T0, MemAllocator<T0> >, public RootObject
{
public:
    typedef std::list<T0, MemAllocator<T0> > base_type;

    qList() {}
    qList(const qList& other) : base_type(other) {}
    ~qList() {}

    qList& operator=(const qList& other)
    {
        base_type::operator=(other);
        return *this;
    }
};
} // namespace nex
} // namespace nn
