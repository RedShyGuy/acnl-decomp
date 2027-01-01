#pragma once

#include "decomp.h"

namespace sead {
class Heap;
} // namespace sead

namespace script {
// The heaps of the scripts (names after the heap names "ScriptHeap<Name>"; the class name is ours: their data lies behind
// the singletons of all managers, so they do not belong to Mgr).
class Heaps
{
public:
    // the five heaps in parent (the script heap of HeapInit; name is ours)
    static void Create(sead::Heap* parent); // 0x00120E2C
    // the five heaps are destroyed (name is ours)
    static void Destroy(); // 0x0013987C
    // the size of the script heap of HeapInit (name is ours)
    static u32 GetSize(); // 0x00120F7C

    static sead::Heap* s_pLibms;  // the memory of libms
    static sead::Heap* s_pStatic; // the message project and the string lists of StrMgr
    static sead::Heap* s_pMsg;    // the message files of the talk
    static sead::Heap* s_pMail;   // the letter files
    static sead::Heap* s_pFlow;   // the flow files
};
} // namespace script
