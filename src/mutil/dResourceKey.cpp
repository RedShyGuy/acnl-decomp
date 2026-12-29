#include "mutil/dBaseResourceMgr.h"

// (the key of a resource is compiled apart from the resource managers: the nodes call its constructor and
// destructor, BaseResourceMgr::Initialize calls Clear)

namespace mutil {

// 0x005B2504 (name is ours)
ResourceKey::ResourceKey() : m_Hash(0), m_Flag(false)
{
}

// 0x005B24F0 (name is ours)
ResourceKey::ResourceKey(const ResourceKey& other) : m_Hash(other.m_Hash), m_Flag(false)
{
}

// 0x005B24D0 (name is ours)
void ResourceKey::Set(u32 hash)
{
    m_Hash = hash;
    m_Flag = false;
}

// 0x005B24E0 (name is ours)
void ResourceKey::Clear()
{
    m_Hash = 0;
    m_Flag = false;
}

// 0x005B2514 (name is ours)
ResourceKey& ResourceKey::operator=(const ResourceKey& other)
{
    if (this != &other) {
        m_Hash = other.m_Hash;
        m_Flag = false;
    }
    return *this;
}

// empty: the resource nodes call it, armlink replaced the calls by nop and removed its body (no address)
ResourceKey::~ResourceKey()
{
    // empty (in the original too)
}
} // namespace mutil
