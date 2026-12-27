#include "Bs/dBsGrRenderer.h"
#include "nn/nstd/nstd_String.h"
#include "Bs/dBsGrRenderer_Functor.h"
#include "g3d/g3d_System.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadSafeStringBase.h"
#include <string.h>

// 0x00950360 (name is ours)
BsGrRenderer* BsGrRenderer::s_pInstance = NULL;

namespace {
// the program of the default shader
const s32 SHADER_INDEX = 2;
// the heap of the renderer (the g3d function node)
const u32 HEAP_SIZE = 0x400;

// (inline) the functors of the list draw in their order and leave it
inline void DrawList(sead::PtrArray<BsGrRenderer::Functor>* list, nw::gfx::MeshRenderer* renderer)
{
    const u32 num = list->size();
    for (u32 i = 0; i < num; i++) {
        BsGrRenderer::Functor* functor = NULL;
        if (list->mPtrNum > 0) {
            functor = static_cast<BsGrRenderer::Functor*>(list->mPtrs[0]);
            nnnstdMemMove(&list->mPtrs[0], &list->mPtrs[1], (list->mPtrNum - 1) * sizeof(void*));
            list->mPtrNum--;
        }
        if (functor != NULL) {
            functor->Draw(renderer);
        }
    }
}
} // namespace

// 0x001883D0 (name is ours)
void BsGrRenderer::DrawOpaque(nw::gfx::MeshRenderer* renderer, void* userData)
{
    BsGrRenderer* gr = static_cast<BsGrRenderer*>(userData);
    g3d::SetupRenderContext();
    g3d::SetEnvironmentDirty();
    if (gr != NULL) {
        DrawList(&gr->m_OpaqueList, renderer);
    }
}

// 0x00188458 (name is ours)
void BsGrRenderer::DrawTranslucent(nw::gfx::MeshRenderer* renderer, void* userData)
{
    BsGrRenderer* gr = static_cast<BsGrRenderer*>(userData);
    g3d::SetupRenderContext();
    g3d::SetEnvironmentDirty();
    if (gr != NULL) {
        DrawList(&gr->m_TranslucentList, renderer);
    }
}

// 0x001F9B10 slot 0x48 (name is ours)
bool BsGrRenderer::EndInitialize()
{
    m_Shader.Setup(SHADER_INDEX);
    m_Func.Initialize(&m_Allocator);
    m_Func.SetFunctions(DrawOpaque, DrawTranslucent, this);
    s_pInstance = this;
    return true;
}

// 0x001F9B60 slot 0x44 (name is ours)
oml::framework::Result BsGrRenderer::UpdateInitialize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F9B68 slot 0x40 (name is ours)
bool BsGrRenderer::StartInitialize()
{
    m_Allocator.CreateExpHeap(HEAP_SIZE, HeapInit::s_pStageHeap, sead::SafeStringBase<char>("BsGrRenderer"),
                              sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return true;
}

// 0x001F9BC8 slot 0x54 (name is ours)
bool BsGrRenderer::EndFinalize()
{
    s_pInstance = NULL;
    m_Func.Finalize();
    m_Allocator.DestroyHeap();
    return true;
}

// 0x001F9BF8 (name is ours)
void BsGrRenderer::AddOpaque(Functor* functor)
{
    m_OpaqueList.pushBack(functor);
}

// 0x001F9C1C (name is ours)
void BsGrRenderer::AddTranslucent(Functor* functor)
{
    m_TranslucentList.pushBack(functor);
}

// 0x001F9C40 (name is ours)
BsGrRenderer* BsGrRenderer::GetInstance()
{
    return s_pInstance;
}

// 0x001F9C50 slot 0x50 (name is ours)
oml::framework::Result BsGrRenderer::UpdateFinalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F9C58 slot 0x4C (name is ours)
bool BsGrRenderer::StartFinalize()
{
    return true;
}

// 0x001F9C60 (name is ours)
GrShader* BsGrRenderer::GetShader()
{
    return &m_Shader;
}

// 0x001F9C68 (name is ours)
oml::framework::Result BsGrRenderer::Draw()
{
    m_Func.AddToScene(0);
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F9C80 (name is ours)
oml::framework::Result BsGrRenderer::Calc()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F9C88 (name is ours)
BsGrRenderer::BsGrRenderer()
{
    // (only the members are constructed)
}

// 0x001F9D24 slot 0x00
// 0x001F9CF8 (deleting dtor)
BsGrRenderer::~BsGrRenderer()
{
    // (only the members are destroyed)
}
