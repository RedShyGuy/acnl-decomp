#include "script/dHeaps.h"
#include "sead/seadExpHeap.h"

namespace script {
// 0x0095EEF4
sead::Heap* Heaps::s_pLibms = NULL;
// 0x0095EEF8
sead::Heap* Heaps::s_pStatic = NULL;
// 0x0095EEFC
sead::Heap* Heaps::s_pMsg = NULL;
// 0x0095EF00
sead::Heap* Heaps::s_pMail = NULL;
// 0x0095EF04
sead::Heap* Heaps::s_pFlow = NULL;

// 0x00120F7C
u32 Heaps::GetSize()
{
    return 0x1A3200;
}

// 0x00120E2C (name is ours)
void Heaps::Create(sead::Heap* parent)
{
    s_pLibms = sead::ExpHeap::create(0x400, "ScriptHeapLibms", parent, sead::Heap::HEAP_DIRECTION_FORWARD, true);
    s_pStatic =
        sead::ExpHeap::create(0x107C00, "ScriptHeapStatic", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    s_pMsg = sead::ExpHeap::create(0x6B800, "ScriptHeapMsg", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    s_pMail = sead::ExpHeap::create(0x25800, "ScriptHeapMail", parent, sead::Heap::HEAP_DIRECTION_FORWARD, true);
    s_pFlow = sead::ExpHeap::create(0xA000, "ScriptHeapFlow", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
}

// 0x0013987C (name is ours)
void Heaps::Destroy()
{
    s_pLibms->destroy();
    s_pLibms = NULL;
    s_pStatic->destroy();
    s_pStatic = NULL;
    s_pMsg->destroy();
    s_pMsg = NULL;
    s_pMail->destroy();
    s_pMail = NULL;
    s_pFlow->destroy();
    s_pFlow = NULL;
}
} // namespace script
