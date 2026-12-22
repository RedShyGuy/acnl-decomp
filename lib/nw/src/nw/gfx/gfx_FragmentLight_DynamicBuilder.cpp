#include <new>

#include "nw/gfx/gfx_FragmentLight_DynamicBuilder.h"

// 0x00492AD8 | nintendogs:bytes [tier A]
nw::gfx::FragmentLight* nw::gfx::FragmentLight::DynamicBuilder::Create(os::IAllocator* pAllocator)
{
    res::ResFragmentLightData* pResource = CreateResFragmentLight(pAllocator, NULL);
    void* pMemory = pAllocator->Alloc(sizeof(FragmentLight), 4);
    FragmentLight* pLight = NULL;
    if (pMemory != NULL) {
        // the light frees the resource
        pLight = new (pMemory) FragmentLight(pAllocator, res::ResTransformNode(pResource), m_Description, pResource, pAllocator);
        pResource = NULL;
    }
    pLight->Initialize(pAllocator);
    if (pResource != NULL) {
        DestroyResFragmentLight(pAllocator, pResource);
    }
    return pLight;
}
