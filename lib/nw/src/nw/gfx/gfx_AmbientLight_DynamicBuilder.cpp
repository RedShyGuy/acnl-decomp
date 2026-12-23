#include <new>

#include "nw/gfx/gfx_AmbientLight_DynamicBuilder.h"
#include "nw/gfx/res/gfx_ResDynamic.h"

// 0x0048DB5C | nintendogs:bytes [tier A]
nw::gfx::AmbientLight* nw::gfx::AmbientLight::DynamicBuilder::Create(os::IAllocator* pAllocator)
{
    res::ResAmbientLightData* pResource = CreateResAmbientLight(pAllocator, NULL);
    void* pMemory = pAllocator->Alloc(sizeof(AmbientLight), 4);
    AmbientLight* pLight = NULL;
    if (pMemory != NULL) {
        // the light frees the resource
        pLight = new (pMemory) AmbientLight(pAllocator, res::ResTransformNode(pResource), m_Description, pResource, pAllocator);
        pResource = NULL;
    }
    pLight->Initialize(pAllocator);
    if (pResource != NULL) {
        res::DestroyDynamicResSceneObject(pAllocator, pResource);
    }
    return pLight;
}
