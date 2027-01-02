#pragma once

#include "decomp.h"
#include "nw/anim/res/anim_ResMemberAnim.h"
#include "nw/gfx/res/gfx_ResGraphicsFile.h"
#include "nw/gfx/res/gfx_ResTexture.h"

namespace nw {
namespace anim {
namespace res {
// the binary resource of a texture pattern animation (the class name and Setup are from the
// reference symbols)
class ResTextureAnim : public ResMemberAnim
{
public:
    // (inline)
    explicit ResTextureAnim(const void* pData = NULL) : ResMemberAnim(pData) {}
    void Cleanup()
    {
        for (int i = 0; i < GetTextureCount(); ++i) {
            gfx::res::ResReferenceTexture texture = GetTexture(i);
            texture.ClearTarget();
        }
    }
    const ResTextureAnimData* ptr() const { return reinterpret_cast<const ResTextureAnimData*>(m_pData); }
    s32 GetTextureCount() const { return ptr()->textureCount; }
    // (inline) the referenced texture at index
    gfx::res::ResReferenceTexture GetTexture(int index) const
    {
        return gfx::res::ResReferenceTexture(ptr()->textures.To<ut::Offset>()[index].ToPtr());
    }

    // the textures resolved by name
    u32 Setup(os::IAllocator* pAllocator, gfx::res::ResGraphicsFile graphicsFile); // 0x004D547C | nintendogs:bytes [tier A]
};
ASSERT_SIZE(ResTextureAnim, 0x4);

inline u32 ResMemberAnim::Setup(os::IAllocator* pAllocator, gfx::res::ResGraphicsFile graphicsFile)
{
    switch (GetPrimitiveType()) {
    case PRIMITIVE_TEXTURE:
        return static_cast<ResTextureAnim*>(this)->Setup(pAllocator, graphicsFile);
    default:
        return gfx::RESULT_SUCCESS;
    }
}

inline void ResMemberAnim::Cleanup()
{
    switch (GetPrimitiveType()) {
    case PRIMITIVE_TEXTURE:
        static_cast<ResTextureAnim*>(this)->Cleanup();
        break;
    default:
        break;
    }
}
} // namespace res
} // namespace anim
} // namespace nw
