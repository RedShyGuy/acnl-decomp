#pragma once

#include "decomp.h"
#include "sead/RuntimeTypeInfo/seadDerive.h"
#include "sead/seadGfxMemoryMgrCtr.h"

namespace ssys {
namespace ma {
class VramHeap;
} // namespace ma
} // namespace ssys

namespace graphic {
// RTTI N7graphic9MemoryMgrE @ 0x008D3F20
// vtable 0x0090BCE4 (vptr 0x0090BCEC), offset_to_top 0, 6 entries
class MemoryMgr : public ::sead::GfxMemoryMgrCtr
{
public:
    MemoryMgr(); // ctor address unknown
    // whether the class is the one of typeInfo or derives from it
    virtual bool isKindOf(const ::sead::RuntimeTypeInfo::Interface* typeInfo) const // 0x0075ECE8 (name is ours)
    {
        return typeInfo == getTypeInfoStatic() ? true : ::sead::GfxMemoryMgrCtr::isKindOf(typeInfo);
    }
    virtual const ::sead::RuntimeTypeInfo::Interface* getTypeInfo() const // 0x0075EC9C (name is ours)
    {
        return getTypeInfoStatic();
    }
    // the type information of the class (inline everywhere; name is ours)
    static const ::sead::RuntimeTypeInfo::Interface* getTypeInfoStatic()
    {
        // 0x0098360C (guard 0x00983608)
        static const ::sead::RuntimeTypeInfo::Derive< ::sead::GfxMemoryMgrCtr> s_TypeInfo;
        return &s_TypeInfo;
    }
    // the memory comes from the current heaps: main memory from a sead::Heap, VRAM from a VramHeap
    virtual void* allocate(u32 area, u32 kind, u32 name, s32 size); // 0x00617AB0 slot 0x08
    virtual void deallocate(u32 area, u32 kind, u32 name, void* addr); // 0x00617A18 slot 0x0C
    virtual ~MemoryMgr(); // 0x00617B50 slot 0x10
    // 0x00617B4C slot 0x14 (deleting dtor)

    // the instance (names are ours)
    static MemoryMgr* s_pInstance;

    static void* GetUnknown0x08(); // 0x00617A74
    // the heaps of VRAM A and B of the instance (Bank::CreateHeaps keeps them in a table)
    static ssys::ma::VramHeap* GetVramAHeap(); // 0x00617A88
    static ssys::ma::VramHeap* GetVramBHeap(); // 0x00617A9C

    // (field_0x04 of GfxMemoryMgrCtr is before it)
    void* m_pUnknown0x08;                        // 0x08
    ssys::ma::VramHeap* m_pVramAHeap;            // 0x0C
    ssys::ma::VramHeap* m_pVramBHeap;            // 0x10
    ssys::ma::VramHeap* m_pCurrentHeaps[3];      // 0x14 the heaps the allocations of each kind come from (CurrentSetter)
};
} // namespace graphic
