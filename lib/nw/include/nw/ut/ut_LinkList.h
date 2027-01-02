#pragma once

#include "decomp.h"
#include "nw/ut/internal/ut_LinkListImpl.h"

namespace nw {
namespace ut {
// An intrusive list of T: the LinkListNode of an object is TNodeOffset bytes into it. The class
// name and the template arguments are from the reference symbols (e.g. LinkList<HeapBase, 4>).
template <typename T, long TNodeOffset>
class LinkList : public internal::LinkListImpl
{
public:
    // a position in the list: the untyped one with its comparisons (the loops over the lists in the binary show it)
    class iterator : public internal::LinkListImpl::iterator
    {
    public:
        explicit iterator(internal::LinkListImpl::iterator it) : internal::LinkListImpl::iterator(it) {}
        explicit iterator(LinkListNode* pNode) : internal::LinkListImpl::iterator(pNode) {}
        iterator& operator++()
        {
            internal::LinkListImpl::iterator::operator++();
            return *this;
        }
        T* operator->() const { return GetPointerFromNode(GetNode()); }
        T& operator*() const { return *operator->(); }
    };

    // (inline; ARMCC has copies of some types for arrays of lists)
    LinkList() {}

    // the object of a node / the node of an object
    static T* GetPointerFromNode(LinkListNode* pNode)
    {
        return reinterpret_cast<T*>(reinterpret_cast<uptr>(pNode) - TNodeOffset);
    }
    static LinkListNode* GetNodeFromPointer(T* p)
    {
        return reinterpret_cast<LinkListNode*>(reinterpret_cast<uptr>(p) + TNodeOffset);
    }

    iterator begin() { return iterator(internal::LinkListImpl::begin()); }
    iterator end() { return iterator(internal::LinkListImpl::end()); }
    iterator insert(iterator it, LinkListNode* pNode) { return iterator(internal::LinkListImpl::insert(it, pNode)); }
    iterator insert(iterator it, T* p) { return iterator(internal::LinkListImpl::insert(it, GetNodeFromPointer(p))); }
    iterator erase(LinkListNode* pNode) { return iterator(internal::LinkListImpl::erase(pNode)); }
    iterator erase(iterator it) { return iterator(internal::LinkListImpl::erase(static_cast<internal::LinkListImpl::iterator>(it))); }
    iterator erase(iterator first, iterator last) { return iterator(internal::LinkListImpl::erase(first, last)); }

    void PushFront(T* p) { insert(begin(), p); }
    void PushBack(T* p) { insert(end(), p); }
    void Erase(T* p) { erase(GetNodeFromPointer(p)); }
};
} // namespace ut
} // namespace nw
