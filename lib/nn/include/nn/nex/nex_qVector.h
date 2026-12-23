#pragma once

#include "decomp.h"
#include "nn/nex/nex_MemAllocator.h"
#include <vector>

namespace nn {
namespace nex {
// std::vector with the memory of nex.
template <typename T0>
class qVector : public std::vector<T0, MemAllocator<T0> >
{
public:
    typedef std::vector<T0, MemAllocator<T0> > base_type;

    qVector() {}
    explicit qVector(int num) : base_type(num) {}
    qVector(const qVector& other) : base_type(other) {}
    template <typename It>
    qVector(It first, It last) : base_type(first, last) {}
    ~qVector() {}

    qVector& operator=(const qVector& other)
    {
        base_type::operator=(other);
        return *this;
    }
};
} // namespace nex
} // namespace nn
