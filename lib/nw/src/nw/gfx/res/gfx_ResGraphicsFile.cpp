#include "nw/gfx/res/gfx_ResGraphicsFile.h"

#include "nw/anim/res/anim_ResAnim.h"
#include "nw/gfx/res/gfx_ResFog.h"
#include "nw/gfx/res/gfx_ResLight.h"
#include "nw/gfx/res/gfx_ResLookupTableSet.h"
#include "nw/gfx/res/gfx_ResModel.h"
#include "nw/gfx/res/gfx_ResShader.h"
#include "nw/gfx/res/gfx_ResTexture.h"

namespace nw {
namespace gfx {
namespace res {
namespace {
// (inline) the animations of a dictionary
inline void CleanupAnims(const ResDicInfo& anims)
{
    for (int i = 0; i < anims.count; ++i) {
        anim::res::ResAnim anim(anims.dic.GetData(i));
        if (anim.IsValid()) {
            anim.Cleanup();
        }
    }
}
} // namespace

// 0x00131E5C | nintendogs:bytes [tier A]
void nw::gfx::res::ResGraphicsFile::Cleanup()
{
    // the reverse order of Setup
    for (int i = 0; i < m_pData->models.count; ++i) {
        ResModel model(m_pData->models.dic.GetData(i));
        if (model.IsValid()) {
            model.Cleanup();
        }
    }
    CleanupAnims(m_pData->lightAnims);
    CleanupAnims(m_pData->cameraAnims);
    CleanupAnims(m_pData->visibilityAnims);
    CleanupAnims(m_pData->textureAnims);
    CleanupAnims(m_pData->skeletalAnims);
    for (int i = 0; i < m_pData->textures.count; ++i) {
        ResTexture texture(m_pData->textures.dic.GetData(i));
        if (texture.IsValid()) {
            texture.Cleanup();
        }
    }
    for (int i = 0; i < m_pData->shaders.count; ++i) {
        ResShader shader(m_pData->shaders.dic.GetData(i));
        if (shader.IsValid()) {
            shader.Cleanup();
        }
    }
    for (int i = 0; i < m_pData->fogs.count; ++i) {
        ResFog fog(m_pData->fogs.dic.GetData(i));
        if (fog.IsValid()) {
            fog.Cleanup();
        }
    }
    for (int i = 0; i < m_pData->lights.count; ++i) {
        ResLight light(m_pData->lights.dic.GetData(i));
        if (light.IsValid()) {
            light.Cleanup();
        }
    }
    for (int i = 0; i < m_pData->luts.count; ++i) {
        ResLookupTableSet luts(m_pData->luts.dic.GetData(i));
        if (luts.IsValid()) {
            luts.Cleanup();
        }
    }
}

// 0x004A6D94 | nintendogs:callseq [tier A]
u32 nw::gfx::res::ResGraphicsFile::Setup(os::IAllocator* pAllocator, ResGraphicsFile graphicsFile)
{
    u32 result = RESULT_SUCCESS;
    for (int i = 0, count = m_pData->luts.count; i < count; ++i) {
        ResLookupTableSet luts(m_pData->luts.dic.GetData(i));
        result |= luts.Setup(pAllocator, graphicsFile);
    }
    for (int i = 0, count = m_pData->lights.count; i < count; ++i) {
        ResLight light(m_pData->lights.dic.GetData(i));
        result |= light.Setup(pAllocator, graphicsFile);
    }
    for (int i = 0, count = m_pData->fogs.count; i < count; ++i) {
        ResFog fog(m_pData->fogs.dic.GetData(i));
        result |= fog.Setup(pAllocator, graphicsFile);
    }
    for (int i = 0, count = m_pData->shaders.count; i < count; ++i) {
        ResShader shader(m_pData->shaders.dic.GetData(i));
        result |= shader.Setup(pAllocator, graphicsFile);
    }
    for (int i = 0, count = m_pData->textures.count; i < count; ++i) {
        ResTexture texture(m_pData->textures.dic.GetData(i));
        result |= texture.Setup(pAllocator, graphicsFile);
    }
    for (int i = 0, count = m_pData->skeletalAnims.count; i < count; ++i) {
        anim::res::ResAnim anim(m_pData->skeletalAnims.dic.GetData(i));
        result |= anim.Setup(pAllocator, graphicsFile);
    }
    for (int i = 0, count = m_pData->textureAnims.count; i < count; ++i) {
        anim::res::ResAnim anim(m_pData->textureAnims.dic.GetData(i));
        result |= anim.Setup(pAllocator, graphicsFile);
    }
    for (int i = 0, count = m_pData->visibilityAnims.count; i < count; ++i) {
        anim::res::ResAnim anim(m_pData->visibilityAnims.dic.GetData(i));
        result |= anim.Setup(pAllocator, graphicsFile);
    }
    for (int i = 0, count = m_pData->cameraAnims.count; i < count; ++i) {
        anim::res::ResAnim anim(m_pData->cameraAnims.dic.GetData(i));
        result |= anim.Setup(pAllocator, graphicsFile);
    }
    for (int i = 0, count = m_pData->lightAnims.count; i < count; ++i) {
        anim::res::ResAnim anim(m_pData->lightAnims.dic.GetData(i));
        result |= anim.Setup(pAllocator, graphicsFile);
    }
    for (int i = 0, count = m_pData->models.count; i < count; ++i) {
        ResModel model(m_pData->models.dic.GetData(i));
        result |= model.Setup(pAllocator, graphicsFile);
    }
    return result;
}

// 0x004A6CEC (name is ours)
void* nw::gfx::res::ResGraphicsFile::GetTextures(int index) const
{
    return ptr()->textures.dic.GetData(index);
}

// 0x004A6D24 (name is ours)
void* nw::gfx::res::ResGraphicsFile::GetSkeletalAnims(const char* name) const
{
    return ptr()->skeletalAnims.dic.GetData(name);
}

} // namespace res
} // namespace gfx
} // namespace nw
