#include "nw/ut/ut_Offset.h"
#include "nw/ut/ut_ResDicPatricia.h"

// the original calls ResSkeleton::GetBoneTransform (0x0073C924) instead of inlining it
#pragma push
#pragma no_inline
#include "nw/gfx/res/gfx_ResSkeleton.h"
#pragma pop

#define virtual __attribute__((notailcall)) virtual
#include "Npc/dNpcSimpleModel.h"
#undef virtual
#include "Npc/dNpcDcoAnimModel.h"

#include "Human/dHumanAnimName.h"
#include "Human/human_Extern.h"
#include "nn/math/math_Vector2.h"
#include "nw/gfx/gfx_Model.h"
#include "nw/gfx/gfx_SkeletalModel.h"

// The special model destructors call the NpcModel destructor directly through the inline empty base destructor.
inline NpcSimpleModel::~NpcSimpleModel()
{
}

// ctor address unknown
NpcDcoAnimModel::NpcDcoAnimModel()
{
}

// 0x0029CF4C slot 0x00 | virtual slot, introduced by HumanModel
bool NpcDcoAnimModel::PlayAnim(u16 id, u32 playMode, u32 flags, f32 frame, f32 speed, f32 duration, bool* changed, u8 morphType)
{
    if (id == 175 || id == 171 || id == 172 || id == 173) {
        m_BlendFrames = m_Unknown4D8;
    }
    return NpcModel::PlayAnim(id, playMode, flags, frame, speed, duration, changed, morphType);
}

namespace {
// the animation takes no height offset
inline u8 IsNoOffsetAnim(u32 id)
{
    return id < HumanAnimName::COUNT ? Func6E6268(id)->flags >> 7 : 0;
}

// the height offset of the base bone (y: its height in the resource, unit: the height of a model of scale 1,
// baseHeight: the one of the base transform of the model)
inline f32 GetBaseHeightOffset(f32 y, f32 unit, f32 baseHeight)
{
    const f32 ratio = y / unit;
    return (ratio - 1.0f) * baseHeight;
}

// the height offset of the animation (the sitting animations take the one of the chair)
inline f32 GetDcoHeightOffset(NpcDcoAnimModel* model, s32 base, u32 id)
{
    if (IsNoOffsetAnim(id)) {
        return 0.0f;
    }
    if (IsChairWaitAnim(id) || id == 171 || id == 172 || id == 173) {
        const nn::math::VEC2 chair(model->m_pChairOffset[0], model->m_pChairOffset[1]);
        return model->m_FootOffsetX + chair.x;
    }
    const nn::math::Transform3& transform =
        model->m_Model.GetSkeletalModel()->GetSkeleton()->GetOriginalBones()->GetBoneTransform(base);
    return GetBaseHeightOffset(transform.translate.y, s_NpcBaseHeightUnit,
                               model->m_pBaseTransform->m_TransformMatrix.m[1][3]);
}
} // namespace

// 0x0029CF90 slot 0x0C | virtual slot, introduced by HumanModel
// (NpcModelBase::vf_0x0C with more sitting animations)
void NpcDcoAnimModel::vf_0x0C()
{
    m_Model.EvaluateAnims();
    const s32 base = m_BoneIndices[BONE_BASE];
    m_FaceCtrl.EndFallbackB(false, true);
    const u16 cur = m_AnimIds[ANIM_SLOT_BODY];
    const f32 offset = GetDcoHeightOffset(this, base, cur);
    const f32 frames = m_BlendFrames;
    // (a copy that is decremented gives the original's registers)
    f32 left = frames;
    left -= 1.0f;
    m_BlendFrames = left;
    if (left > 0.0f) {
        const f32 ratio = left / frames;
        m_Unknown34C = 0.0f;
        m_HeightOffset = m_HeightOffset * ratio + (1.0f - ratio) * offset;
    } else {
        m_HeightOffset = offset;
        m_Unknown34C = 0.0f;
    }
    m_RootCtrl.Save(this);
}

// 0x0029D0D4 slot 0x1C | slot vf_0x1C of HumanModel
// 0x0029D0C4 (deleting dtor)
NpcDcoAnimModel::~NpcDcoAnimModel()
{
    // (only the base is destroyed)
}

