#include <new>

#include "nw/gfx/gfx_Fog_DynamicBuilder.h"

// 0x004A4BE4 | nintendogs:bytes [tier A]
nw::gfx::Fog* nw::gfx::Fog::DynamicBuilder::Create(os::IAllocator* pAllocator)
{
    res::ResFogData* pResource = CreateResFog(pAllocator, NULL);
    void* pMemory = pAllocator->Alloc(sizeof(Fog), 4);
    Fog* pFog = NULL;
    if (pMemory != NULL) {
        // the fog frees the resource
        pFog = new (pMemory) Fog(pAllocator, res::ResTransformNode(pResource), m_Description, pResource, pAllocator);
        pResource = NULL;
    }
    pFog->Initialize(pAllocator);
    if (pResource != NULL) {
        DestroyResFog(pAllocator, pResource);
    }
    return pFog;
}
