#pragma once

#include "decomp.h"
#include "nn/pia/common/common_RootObject.h"

namespace nn {
namespace pia {
namespace common {
// A node of an intrusive doubly linked list. The class name is from the signatures of ListBase,
// the members are ours. It derives RootObject like the other pia classes: that is why the node
// in ListBase starts at 4 (two RootObject subobjects cannot share an address).
class ListNode : public RootObject
{
public:
    ListNode() : m_pPrev(NULL), m_pNext(NULL) {}

    ListNode* m_pPrev; // 0x0
    ListNode* m_pNext; // 0x4
};
ASSERT_SIZE(ListNode, 0x8);

// RTTI N2nn3pia6common8ListBaseE @ 0x008CFF18
//
// A ring of ListNodes around m_StartEnd (prev = back, next = front). Layout from Init; the member
// names are ours.
class ListBase : public RootObject
{
public:
    ListBase() { Init(); }

    ListNode* PopBackNode(); // 0x0042955C | fefates:bytes [tier B]
    ListNode* PopFrontNode(); // 0x0042959C | fefates:bytes [tier B]
    void InsertAfterNode(nn::pia::common::ListNode* pos, nn::pia::common::ListNode* node); // 0x004295F0 | fefates:bytes [tier B]
    void InsertBeforeNode(nn::pia::common::ListNode* pos, nn::pia::common::ListNode* node); // 0x004296B4 | fefates:bytes [tier B]
    void Init(); // 0x00429740 | fefates:bytes [tier B]
    void EraseNode(nn::pia::common::ListNode* node); // 0x00429758 | fefates:bytes [tier B]
    bool IsIncludeNode(const nn::pia::common::ListNode* node) const; // 0x007333D8 | fefates:bytes [tier B]

    s32 GetCount() const { return m_Count; }
    ListNode* GetBackNode() const { return m_Count != 0 ? m_StartEnd.m_pPrev : NULL; }
    ListNode* GetFrontNode() const { return m_Count != 0 ? m_StartEnd.m_pNext : NULL; }

    ListNode m_StartEnd; // 0x4
    s32 m_Count;         // 0xC
};
ASSERT_SIZE(ListBase, 0x10);

// A list of objects that hold their ListNode at m_Offset (the inline functions of the Scheduler
// lists; the template name and its members are ours)
template <typename T>
class OffsetList : public ListBase
{
public:
    // goes over the objects
    class Iterator
    {
    public:
        Iterator(const OffsetList* list, T* obj) : m_pList(list), m_pObj(obj) {}

        T& operator*() const { return *m_pObj; }
        T* operator->() const { return m_pObj; }
        Iterator& operator++()
        {
            m_pObj = m_pList->ToObj(m_pList->ToNode(m_pObj)->m_pNext);
            return *this;
        }
        bool operator==(const Iterator& other) const { return m_pObj == other.m_pObj; }
        bool operator!=(const Iterator& other) const { return m_pObj != other.m_pObj; }

    private:
        const OffsetList* m_pList;
        T* m_pObj;
    };

    OffsetList() : m_Offset(-1) {}

    void SetOffset(s32 offset) { m_Offset = offset; }

    ListNode* ToNode(T* obj) const
    {
        return reinterpret_cast<ListNode*>(reinterpret_cast<u8*>(obj) + m_Offset);
    }
    T* ToObj(ListNode* node) const
    {
        return reinterpret_cast<T*>(reinterpret_cast<u8*>(node) - m_Offset);
    }

    // the first / last object, null if empty
    T* Front() const
    {
        ListNode* node = GetFrontNode();
        return node != NULL ? ToObj(node) : NULL;
    }
    T* Back() const
    {
        ListNode* node = GetBackNode();
        return node != NULL ? ToObj(node) : NULL;
    }
    // the end is the start / end node as an object
    Iterator Begin() const { return Iterator(this, ToObj(m_StartEnd.m_pNext)); }
    Iterator End() const { return Iterator(this, ToObj(const_cast<ListNode*>(&m_StartEnd))); }

    // the object after obj, null at the end
    T* Next(T* obj) const
    {
        ListNode* node = ToNode(obj)->m_pNext;
        return node != &m_StartEnd ? ToObj(node) : NULL;
    }

    void PushFront(T* obj) { InsertAfterNode(&m_StartEnd, ToNode(obj)); }
    void PushBack(T* obj) { InsertBeforeNode(&m_StartEnd, ToNode(obj)); }
    void InsertBefore(T* pos, T* obj) { InsertBeforeNode(ToNode(pos), ToNode(obj)); }
    T* PopFront()
    {
        ListNode* node = PopFrontNode();
        return node != NULL ? ToObj(node) : NULL;
    }
    T* PopBack()
    {
        ListNode* node = PopBackNode();
        return node != NULL ? ToObj(node) : NULL;
    }
    bool IsInclude(T* obj) const { return IsIncludeNode(ToNode(obj)); }
    void Erase(T* obj) { EraseNode(ToNode(obj)); }

    s32 m_Offset; // 0x10, offset of the ListNode in T
};
} // namespace common
} // namespace pia
} // namespace nn
