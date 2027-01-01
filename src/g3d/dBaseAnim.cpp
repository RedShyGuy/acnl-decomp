#include "g3d/dBaseAnim.h"
#include "nw/gfx/gfx_BaseAnimEvaluator.h"

namespace g3d {
// 0x004F2CA8 (name is ours)
void g3d::BaseAnim::UpdateFrame()
{
    m_pAnimObject->UpdateFrame();
}

// 0x004F2CB8 slot 0x08 (name is ours)
nw::gfx::BaseAnimEvaluator* g3d::BaseAnim::GetEvaluator()
{
    return m_pAnimObject;
}

// 0x004F2CC0 (name is ours)
void g3d::BaseAnim::UnbindMemberAnim(s32 animIdx)
{
    m_pAnimObject->m_AnimMemberIndices[animIdx] = nw::gfx::BaseAnimEvaluator::NO_MEMBER_ANIM;
}

// 0x004F2CE0 slot 0x14 (name is ours)
void g3d::BaseAnim::Finalize()
{
    nw::gfx::SafeDestroy(m_pAnimObject);
    m_HeapAllocator.DestroyHeap();
}

// 0x004F2D2C slot 0x10 (name is ours)
void g3d::BaseAnim::ChangeAnim(nw::anim::res::ResAnim anim)
{
    nw::gfx::SafeDestroy(m_pAnimObject);
    CreateAnimObject(anim, 0);
    InitPlayMode(anim);
    Bind();
}

// 0x00746D70
f32 g3d::BaseAnim::GetEndFrame()
{
    return GetAnimObject()->m_AnimFrameController.m_EndFrame;
}

// 0x00746C44
bool g3d::BaseAnim::IsFramePassed(f32 frame)
{
    const f32 prev = GetAnimObject()->m_AnimFrameController.m_Frame.m_PrevFrame;
    const f32 cur = GetAnimObject()->m_AnimFrameController.m_Frame.m_Frame;
    if (prev == cur) {
        if (GetAnimObject()->m_AnimFrameController.m_Speed == 0.0f) {
            return false;
        }
        return cur == frame;
    }
    if (0.0f > GetAnimObject()->m_AnimFrameController.m_Speed) {
        if (prev > cur) {
            return prev > frame && cur <= frame;
        }
        return prev > frame || cur <= frame;
    }
    if (prev < cur) {
        return prev < frame && cur >= frame;
    }
    return prev < frame || cur >= frame;
}

} // namespace g3d
