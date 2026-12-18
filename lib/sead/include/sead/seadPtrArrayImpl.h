#pragma once

#include "decomp.h"
#include "nn/nstd/nstd_String.h"

namespace sead {
class Heap;
class Random;

// An array of pointers with a fixed capacity (as pead::PtrArrayImpl). The class name and
// freeBuffer/shuffle are from the reference symbols; the members, the templates and setBuffer are
// ours (named as in pead).
class PtrArrayImpl
{
public:
    PtrArrayImpl() : mPtrNum(0), mPtrNumMax(0), mPtrs(nullptr) {}

    // the memory of the pointers (name is ours)
    void setBuffer(s32 ptrNumMax, void* buffer); // 0x005412B4
    // the memory of the pointers from heap (nothing if it fails; name is ours)
    void allocBuffer(s32 ptrNumMax, Heap* heap, s32 alignment); // 0x001257D0
    // frees the memory of the pointers (allocated with new[])
    void freeBuffer(); // 0x00541110 | nintendogs:bytes [tier A]
    // puts the pointers into a random order
    void shuffle(Random* random); // 0x00541268 | mk7dlp:bytes [tier B]
    // the order of cmp (a bubble sort in both directions; name is ours)
    typedef s32 (*CompareCallback)(const void* a, const void* b);
    void sort(CompareCallback cmp); // 0x0054113C
    // ptr at pos, the pointers behind it move back (nothing if the array is full or pos is outside; name is
    // ours)
    void insert(s32 pos, void* ptr); // 0x00541204
    // takes count pointers out at pos (name is ours)
    void erase(s32 pos, s32 count); // 0x00138C60

    s32 mPtrNum;    // 0x0
    s32 mPtrNumMax; // 0x4
    void** mPtrs;   // 0x8
};
ASSERT_SIZE(PtrArrayImpl, 0xC);

template <typename T>
class PtrArray : public PtrArrayImpl
{
public:
    s32 size() const { return mPtrNum; }
    T* at(s32 index) const { return static_cast<T*>(mPtrs[index]); }
    T** begin() const { return reinterpret_cast<T**>(mPtrs); }
    T** end() const { return reinterpret_cast<T**>(mPtrs) + mPtrNum; }

    // false if the array is full
    bool pushBack(T* ptr)
    {
        if (mPtrNum >= mPtrNumMax) {
            return false;
        }
        mPtrs[mPtrNum] = ptr;
        mPtrNum++;
        return true;
    }
    // takes the first pointer out (NULL if the array is empty; name is ours)
    T* popFront()
    {
        if (mPtrNum <= 0) {
            return nullptr;
        }
        T* ptr = at(0);
        nnnstdMemMove(mPtrs, mPtrs + 1, mPtrNum * sizeof(void*) - sizeof(void*));
        mPtrNum--;
        return ptr;
    }
};

// a PtrArray with the memory for N pointers in it (name is ours)
template <typename T, int N>
class FixedPtrArray : public PtrArray<T>
{
public:
    FixedPtrArray() { this->setBuffer(N, mWork); }

    T* mWork[N];
};
} // namespace sead
