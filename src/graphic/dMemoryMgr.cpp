#include "sead/seadGfxMemoryMgrCtr.h"
#include "sead/seadHeap.h"
#include "ssys/ma/dVramHeap.h"
#include "graphic/dMemoryMgr.h"

namespace graphic {
namespace {
const u32 AREA_MAIN = 0x10000;
const u32 AREA_VRAM_A = 0x20000;
const u32 AREA_VRAM_B = 0x30000;
} // namespace

// 0x00953B9C
MemoryMgr* MemoryMgr::s_pInstance = NULL;

// 0x00617A74 (name is ours)
void* graphic::MemoryMgr::GetUnknown0x08()
{
    return s_pInstance->m_pUnknown0x08;
}

// 0x00617A88 (name is ours)
ssys::ma::VramHeap* graphic::MemoryMgr::GetVramAHeap()
{
    return s_pInstance->m_pVramAHeap;
}

// 0x00617A9C (name is ours)
ssys::ma::VramHeap* graphic::MemoryMgr::GetVramBHeap()
{
    return s_pInstance->m_pVramBHeap;
}

// ctor address unknown
graphic::MemoryMgr::MemoryMgr()
{
}

// 0x00617AB0 slot 0x08 (name is ours)
void* graphic::MemoryMgr::allocate(u32 area, u32 kind, u32, s32 size)
{
    u32 bytes = size;
    s32 alignment = 128;
    switch (kind) {
    case 0x100:
        alignment = 4;
        break;
    case 0x101:
        break;
    case 0x103:
        alignment = 64;
        break;
    case 0x102:
    case 0x104:
    case 0x105:
        alignment = 16;
        break;
    }
    // (the size goes on unsigned; it is kept in a variable so that the code matches)
    void* ptr = NULL;
    switch (area) {
    case AREA_MAIN:
        ptr = reinterpret_cast<sead::Heap*>(m_pCurrentHeaps[0])->tryAlloc(bytes, alignment);
        break;
    case AREA_VRAM_A:
        ptr = reinterpret_cast<void*>(m_pCurrentHeaps[1]->Alloc(bytes, alignment));
        break;
    case AREA_VRAM_B:
        ptr = reinterpret_cast<void*>(m_pCurrentHeaps[2]->Alloc(bytes, alignment));
        break;
    }
    return ptr;
}

// 0x00617A18 slot 0x0C (name is ours)
void graphic::MemoryMgr::deallocate(u32 area, u32, u32, void* addr)
{
    switch (area) {
    case AREA_MAIN:
        reinterpret_cast<sead::Heap*>(m_pCurrentHeaps[0])->free(addr);
        break;
    case AREA_VRAM_A:
        m_pCurrentHeaps[1]->Free(reinterpret_cast<uptr>(addr));
        break;
    case AREA_VRAM_B:
        m_pCurrentHeaps[2]->Free(reinterpret_cast<uptr>(addr));
        break;
    }
}

// 0x00617B50 slot 0x10
// 0x00617B4C (deleting dtor)
graphic::MemoryMgr::~MemoryMgr()
{
    // empty (in the original too)
}

} // namespace graphic
