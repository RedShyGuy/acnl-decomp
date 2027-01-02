#pragma once

#include <algorithm>
#include <new>

#include "decomp.h"
#include "nw/os/os_IAllocator.h"
#include "nw/ut/ut_MoveArray.h"

namespace nw {
namespace gfx {
class SceneContext;

// A callback of a node: Invoke in the first slot, the destructor after it (class and names are ours).
template <typename TNode, typename TArg = SceneContext*>
class NodeCallback
{
public:
    virtual void Invoke(TNode* pNode, TArg arg) = 0;
    virtual ~NodeCallback() {}

    os::IAllocator* m_pAllocator; // 0x4 (NULL: not destroyed with the list)
};

// The callbacks of a node in an array from the allocator (class and names are ours).
template <typename TNode, typename TArg = SceneContext*>
class NodeCallbackList
{
public:
    // (inline)
    NodeCallbackList(os::IAllocator* pAllocator, void* pBuffer, s32 capacity)
        : m_pAllocator(pAllocator), m_Callbacks(pBuffer, capacity, pAllocator)
    {
    }
    explicit NodeCallbackList(os::IAllocator* pAllocator) : m_pAllocator(pAllocator), m_Callbacks(pAllocator) {}

    // (inline) a list for maxCallbacks callbacks (one that grows if !isFixedSizeMemory); NULL: no memory
    static NodeCallbackList* Create(os::IAllocator* pAllocator, bool isFixedSizeMemory, s32 maxCallbacks)
    {
        if (!isFixedSizeMemory) {
            void* pMemory = pAllocator->Alloc(sizeof(NodeCallbackList), 4);
            return pMemory != NULL ? new (pMemory) NodeCallbackList(pAllocator) : NULL;
        }
        if (maxCallbacks == 0) {
            void* pMemory = pAllocator->Alloc(sizeof(NodeCallbackList), 4);
            return pMemory != NULL ? new (pMemory) NodeCallbackList(pAllocator, NULL, 0) : NULL;
        }
        void* pMemory = pAllocator->Alloc(sizeof(NodeCallbackList), 4);
        if (pMemory == NULL) {
            return NULL;
        }
        void* pBuffer = pAllocator->Alloc(maxCallbacks * sizeof(NodeCallback<TNode, TArg>*), 4);
        if (pBuffer == NULL) {
            pAllocator->Free(pMemory);
            return NULL;
        }
        return new (pMemory) NodeCallbackList(pAllocator, pBuffer, maxCallbacks);
    }

    // (the callbacks with an allocator; name is ours)
    struct DestroyCallback
    {
        void operator()(NodeCallback<TNode, TArg>* pCallback) const
        {
            os::IAllocator* pAllocator = pCallback->m_pAllocator;
            if (pAllocator != NULL) {
                pCallback->~NodeCallback();
                pAllocator->Free(pCallback);
            }
        }
    };

    ~NodeCallbackList()
    {
        std::for_each(m_Callbacks.begin(), m_Callbacks.end(), DestroyCallback());
        m_Callbacks.clear();
    }

    // (name is ours)
    os::IAllocator* GetAllocator() const { return m_pAllocator; }

    // (inline)
    void Invoke(TNode* pNode, TArg arg)
    {
        for (NodeCallback<TNode, TArg>** ppCallback = m_Callbacks.begin(); ppCallback != m_Callbacks.end(); ++ppCallback) {
            (*ppCallback)->Invoke(pNode, arg);
        }
    }

    os::IAllocator* m_pAllocator;                    // 0x0
    ut::MoveArray<NodeCallback<TNode, TArg>*> m_Callbacks; // 0x4
};
} // namespace gfx
} // namespace nw
