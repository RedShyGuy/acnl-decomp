#pragma once

#include "decomp.h"
#include "nw/os/os_IAllocator.h"
#include "nw/ut/ut_TypeInfo.h"

namespace nw {
namespace gfx {
// The results of the gfx setup and binding functions: bit 31 marks a failure (names are ours).
const u32 RESULT_SUCCESS = 0;
const u32 RESULT_FAILURE_MASK = 0x80000000;

using ut::TypeInfo;

// RTTI N2nw3gfx9GfxObjectE @ 0x008D082C
// The base of the gfx objects: they remember the allocator of their memory. The deleting
// destructors free nothing (the memory goes back to the allocator elsewhere). Member names are ours.
class GfxObject
{
public:
    // (inline)
    explicit GfxObject(os::IAllocator* pAllocator) : m_pAllocator(pAllocator) {}
    virtual ~GfxObject() {}
    static void operator delete(void* /*p*/) {}

    os::IAllocator* GetAllocator() const { return m_pAllocator; }

    os::IAllocator* m_pAllocator; // 0x4
};
ASSERT_SIZE(GfxObject, 0x8);

// (inline) the object destroyed and given back to its allocator (name is ours)
template <typename T>
inline void DestroyObject(T* pObject)
{
    pObject->~T();
    pObject->GetAllocator()->Free(pObject);
}

// (inline) the same, the pointer set to NULL (name is ours)
template <typename T>
inline void SafeDestroy(T*& pObject)
{
    if (pObject != NULL) {
        DestroyObject(pObject);
        pObject = NULL;
    }
}

// A pointer to a gfx object that destroys the object when it owns it (the class name is from the
// reference symbols, the rest is ours). Copying moves the object; assigning swaps.
template <typename T>
class GfxPtr
{
public:
    // (inline)
    GfxPtr() : m_pObject(NULL), m_IsOwner(true) {}
    explicit GfxPtr(T* pObject, bool isOwner = true) : m_pObject(pObject), m_IsOwner(isOwner) {}
    GfxPtr(GfxPtr& other) : m_pObject(other.m_pObject), m_IsOwner(other.m_IsOwner) { other.m_pObject = NULL; }
    // A temporary hands its object on through Ref, like std::auto_ptr does through auto_ptr_ref (a
    // temporary cannot bind to the GfxPtr& of the copy constructor; name is ours).
    struct Ref
    {
        T* pObject;
        bool isOwner;
    };
    GfxPtr(Ref ref) : m_pObject(ref.pObject), m_IsOwner(ref.isOwner) {}
    operator Ref()
    {
        Ref ref = {m_pObject, m_IsOwner};
        m_pObject = NULL;
        return ref;
    }
    ~GfxPtr()
    {
        if (m_pObject != NULL && m_IsOwner) {
            DestroyObject(m_pObject);
        }
    }
    GfxPtr& operator=(GfxPtr other)
    {
        Swap(other);
        return *this;
    }
    void Swap(GfxPtr& other)
    {
        T* pObject = m_pObject;
        bool isOwner = m_IsOwner;
        m_pObject = other.m_pObject;
        m_IsOwner = other.m_IsOwner;
        other.m_pObject = pObject;
        other.m_IsOwner = isOwner;
    }

    T* Get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;   // 0x0
    bool m_IsOwner; // 0x4
};

// (inline) the memory of a resource without pointers of its own given back (name is ours)
template <typename T>
inline void FreeDynamicRes(os::IAllocator* pAllocator, T* pResource)
{
    pAllocator->Free(pResource);
}

// A resource made at runtime with the allocator of its memory: DESTROY frees it with the object that holds it (class
// and names are ours).
template <typename T, void (*DESTROY)(os::IAllocator*, T*)>
class DynamicResPtr
{
public:
    // (inline)
    DynamicResPtr(T* pResource, os::IAllocator* pAllocator) : m_pResource(pResource), m_pAllocator(pAllocator) {}
    ~DynamicResPtr()
    {
        if (m_pResource != NULL) {
            DESTROY(m_pAllocator, m_pResource);
        }
    }
    void Swap(DynamicResPtr& other)
    {
        T* pResource = m_pResource;
        os::IAllocator* pAllocator = m_pAllocator;
        m_pResource = other.m_pResource;
        m_pAllocator = other.m_pAllocator;
        other.m_pResource = pResource;
        other.m_pAllocator = pAllocator;
    }
    T* operator->() const { return m_pResource; }

    T* m_pResource;               // 0x0
    os::IAllocator* m_pAllocator; // 0x4
};
} // namespace gfx
} // namespace nw
