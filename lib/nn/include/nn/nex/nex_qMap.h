#pragma once

#include "decomp.h"
#include "nn/nex/nex_MemAllocator.h"
#include <map>
#include <set>

namespace nn {
namespace nex {
// std::map, std::multimap and std::set with the memory of nex.
template <typename Key, typename T>
class qMap : public std::map<Key, T, std::less<Key>, MemAllocator<std::pair<const Key, T> > >
{
public:
    typedef std::map<Key, T, std::less<Key>, MemAllocator<std::pair<const Key, T> > > base_type;

    qMap() {}
    qMap(const qMap& other) : base_type(other) {}
    ~qMap() {}
};

template <typename Key, typename T>
class qMultiMap : public std::multimap<Key, T, std::less<Key>, MemAllocator<std::pair<const Key, T> > >
{
public:
    qMultiMap() {}
    ~qMultiMap() {}
};

template <typename Key>
class qSet : public std::set<Key, std::less<Key>, MemAllocator<Key> >
{
public:
    qSet() {}
    ~qSet() {}
};
} // namespace nex
} // namespace nn
