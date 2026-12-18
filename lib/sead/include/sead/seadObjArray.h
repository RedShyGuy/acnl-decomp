#pragma once

#include "decomp.h"
#include "sead/seadPtrArrayImpl.h"
#include <new>

namespace sead {
// A free list over a block of equally big objects (the first word links them; names are ours)
class FreeList
{
public:
    FreeList() : mFree(nullptr), mWork(nullptr) {}

    void init(void* work, s32 elementSize, s32 num)
    {
        void** element = static_cast<void**>(work);
        s32 words = elementSize / sizeof(void*);
        mFree = work;
        for (s32 i = 0; i < num - 1; i++) {
            void** next = element + words;
            *element = next;
            element = next;
        }
        *element = nullptr;
        mWork = work;
    }
    void* get()
    {
        void* element = mFree;
        if (element != nullptr) {
            mFree = *static_cast<void**>(element);
        }
        return element;
    }
    void put(void* element)
    {
        *static_cast<void**>(element) = mFree;
        mFree = element;
    }

    void* mFree; // 0x0
    void* mWork; // 0x4
};
ASSERT_SIZE(FreeList, 8);

// An array of objects with pointers into a free list (class names from the reference symbols, the rest is ours)
template <typename T>
class ObjArray : public PtrArrayImpl
{
public:
    typedef s32 (*CompareCallback)(const T* element, const void* key);

    // walks over the pointers (name is ours)
    class iterator
    {
    public:
        explicit iterator(void* const* ptr) : mPtr(ptr) {}
        T& operator*() const { return *static_cast<T*>(*mPtr); }
        T* operator->() const { return static_cast<T*>(*mPtr); }
        iterator& operator++()
        {
            ++mPtr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return mPtr != other.mPtr; }

    private:
        void* const* mPtr;
    };

    s32 size() const { return mPtrNum; }
    T* at(s32 index) const { return static_cast<T*>(mPtrs[index]); }
    iterator begin() const { return iterator(mPtrs); }
    iterator end() const { return iterator(mPtrs + mPtrNum); }

    // the first element that compares equal, -1 if there is none
    s32 search(const void* key, CompareCallback cmp) const
    {
        for (s32 i = 0; i < mPtrNum; i++) {
            if (cmp(static_cast<T*>(mPtrs[i]), key) == 0) {
                return i;
            }
        }
        return -1;
    }
    // a new element at the end (NULL if the array is full)
    T* emplaceBack()
    {
        if (mPtrNum >= mPtrNumMax) {
            return nullptr;
        }
        void* memory = mFreeList.get();
        T* element = memory != nullptr ? new (memory) T() : nullptr;
        if (mPtrNum < mPtrNumMax) {
            mPtrs[mPtrNum] = element;
            mPtrNum++;
        }
        return element;
    }
    // a copy of item at the end (nothing if the array is full)
    void pushBack(const T& item)
    {
        if (mPtrNum >= mPtrNumMax) {
            return;
        }
        void* memory = mFreeList.get();
        T* element = memory != nullptr ? new (memory) T(item) : nullptr;
        if (mPtrNum < mPtrNumMax) {
            mPtrs[mPtrNum] = element;
            mPtrNum++;
        }
    }
    // the element at index (NULL outside of the array; name is ours)
    T* get(s32 index) const { return static_cast<u32>(index) < static_cast<u32>(mPtrNum) ? at(index) : nullptr; }
    // the first element (NULL if the array is empty)
    T* front() const { return get(0); }
    void erase(s32 pos) { erase(pos, 1); }
    // takes count elements out at pos (only destroyed if they are all in the array)
    void erase(s32 pos, s32 count)
    {
        if (pos + count <= mPtrNum) {
            for (s32 i = 0; i < count; i++) {
                destroy(at(pos + i));
            }
        }
        PtrArrayImpl::erase(pos, count);
    }
    void clear()
    {
        for (s32 i = 0; i < mPtrNum; i++) {
            destroy(at(i));
        }
        mPtrNum = 0;
    }

protected:
    void destroy(T* element)
    {
        element->~T();
        mFreeList.put(element);
    }

    FreeList mFreeList; // 0xC
};

template <typename T, s32 N>
class FixedObjArray : public ObjArray<T>
{
public:
    FixedObjArray()
    {
        this->mFreeList.init(mWork, sizeof(T), N);
        this->setBuffer(N, mPtrWork);
    }

    u8 mWork[N * sizeof(T)];
    void* mPtrWork[N];
};
} // namespace sead
