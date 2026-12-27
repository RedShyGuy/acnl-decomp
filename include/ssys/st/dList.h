#pragma once

#include "decomp.h"
#include "ssys/st/dListNode.h"

namespace ssys {
namespace st {
// a doubly linked list of ListNodes (first and last node; all function names are ours)
// RTTI N4ssys2st4ListE @ 0x008D253C
// vtable 0x009073DC (vptr 0x009073E4), offset_to_top 0, 2 entries
class List
{
public:
    // (defined in the .cpp: the original calls it everywhere)
    List(); // 0x0012651C
    // 0x0056BF8C (deleting dtor)
    virtual ~List() {} // 0x0056BF90 slot 0x00

    ListNode* GetFirst() const { return m_pFirst; }
    ListNode* GetLast() const { return m_pLast; }

    // appends an unlinked node
    void PushBack(ListNode* node); // 0x0013F860
    void PushFront(ListNode* node);               // 0x0056BF38
    void Insert(ListNode* before, ListNode* node); // 0x0056BEC0

    void Erase(ListNode* node); // 0x0013F72C

    // whether node is in the list
    bool Contains(const ListNode* node) const; // 0x00139764

    // unlinks all nodes
    void Clear(); // 0x00133B34

    ListNode* m_pFirst;  // 0x4 (names after libgarden)
    ListNode* m_pLast;  // 0x8
};
ASSERT_SIZE(List, 0xC);
} // namespace st
} // namespace ssys
