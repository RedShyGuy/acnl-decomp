#include "nn/math/math_MTX34.h"
#include "nn/math/math_Transform.h"
#include "nn/math/math_Vector3.h"
#include "nw/ut/ut_Offset.h"
#include "nw/ut/ut_ResDicPatricia.h"

// the original calls ResSkeleton::GetBoneTransform (0x0073C924) instead of inlining it
#pragma push
#pragma no_inline
#include "nw/gfx/res/gfx_ResSkeleton.h"
#pragma pop

#include "Npc/dNpcSimpleModel.h"
#include "Npc/dNpcRakosukeModel.h"

#include "Bank/bank_Extern.h"
#include "Human/human_Extern.h"
#include "Exchange/dExchangeModelBankBase.h"
#include "Other/dToolBank.h"
#include "g3d/dSortMeshGroup.h"
#include "nw/gfx/gfx_Model.h"
#include "nw/gfx/gfx_SkeletalModel.h"
#include "nn/math/math_Vector2.h"
#include "sead/seadMathCalcCommon.h"

namespace {
// the height offset of the model while it swims
const f32 SWIM_HEIGHT_OFFSET = 4.0f;

// the animation takes no height offset
inline u8 IsNoOffsetAnim(u32 id)
{
    return id < HumanAnimName::COUNT ? Func6E6268(id)->flags >> 7 : 0;
}

// the animation swims in the water
inline bool IsSwimAnim(u32 id)
{
    return id == HumanAnimName::SWIM_ADVANCE_1 || id == HumanAnimName::SWIM_ADVANCE_2 ||
           id == HumanAnimName::SWIM_TURN_L_1 || id == HumanAnimName::SWIM_TURN_R_1 ||
           id == HumanAnimName::SWIM_UP_1 || id == HumanAnimName::SWIM_WAIT_1 ||
           id == HumanAnimName::SWIM_DIVE_1 || id == HumanAnimName::SWIM_DOWN_1;
}

// NpcModel::vf_0x14 after NpcModelBase::vf_0x14 (the original has it inline here)
inline void AddNpcItemsToScene(NpcRakosukeModel* model)
{
    ToolBank* tool = model->GetToolBank();
    if (tool != NULL) {
        tool->AddToScene(0);
    }
    if (model->m_Accessory.m_State != NpcAccessoryModel::STATE_NONE && model->m_IsAccessoryVisible) {
        model->m_Accessory.m_Model.AddToScene(0);
    }
}

// The original does not inline the constructor of this vector; armlink put its only instruction (a vstmia) in
// the place of the call, and the call returns the vector for SetScale.
struct ScaleVector : public nn::math::VEC3
{
    __declspec(noinline) ScaleVector(f32 fx, f32 fy, f32 fz)
    {
        x = fx;
        y = fy;
        z = fz;
    }
};

inline void SetTranslation(nn::math::MTX34* mtx, const nn::math::VEC3& translate)
{
    mtx->m[0][3] = translate.x;
    mtx->m[1][3] = translate.y;
    mtx->m[2][3] = translate.z;
}
} // namespace

// ctor address unknown
NpcRakosukeModel::NpcRakosukeModel()
{
}

// 0x002BB6F0 slot 0x0C | virtual slot, introduced by HumanModel
// (NpcModelBase::vf_0x0C with the swimming animations)
void NpcRakosukeModel::vf_0x0C()
{
    m_Model.EvaluateAnims();
    const s32 base = m_BoneIndices[BONE_BASE];
    m_FaceCtrl.EndFallbackB(false, true);
    const u16 cur = m_AnimIds[ANIM_SLOT_BODY];
    const u8 isNoOffset = IsNoOffsetAnim(cur);
    const bool isSwimming = IsSwimAnim(cur);
    f32 offset;
    if (isNoOffset) {
        offset = 0.0f;
    } else if (isSwimming) {
        offset = SWIM_HEIGHT_OFFSET;
    } else if (IsChairWaitAnim(cur)) {
        const nn::math::VEC2 chair(m_pChairOffset[0], m_pChairOffset[1]);
        offset = m_FootOffsetX + chair.x;
        m_Unknown34C = chair.y + s_NpcChairHeight;
    } else {
        const nn::math::Transform3& transform =
            m_Model.GetSkeletalModel()->GetSkeleton()->GetOriginalBones()->GetBoneTransform(base);
        // (the original loads all three values before the division)
        const nn::math::VEC3 height(transform.translate.y, s_NpcBaseHeightUnit,
                                    m_pBaseTransform->m_TransformMatrix.m[1][3]);
        offset = height.x / height.y;
        offset = (offset - 1.0f) * height.z;
        m_Unknown34C = 0.0f;
    }
    const f32 frames = m_BlendFrames;
    const f32 left = m_BlendFrames - 1.0f;
    m_BlendFrames = left;
    if (left > 0.0f) {
        const f32 ratio = left / frames;
        m_HeightOffset = m_HeightOffset * ratio + (1.0f - ratio) * offset;
    } else {
        m_HeightOffset = offset;
    }
    m_RootCtrl.Save(this);
}

// 0x002BB8B0 slot 0x10 | virtual slot, introduced by HumanModel
// (NpcModel::vf_0x10, then the second model)
void NpcRakosukeModel::vf_0x10()
{
    m_HeadCtrl.Update();
    m_Model.Update();
    m_HeadCtrl.Restore();
    ToolBank* tool = GetToolBank();
    if (tool != NULL) {
        tool->Func3286CC(&m_Model, m_BoneIndices[BONE_R_HAND]);
    }
    if (m_Accessory.m_State != NpcAccessoryModel::STATE_NONE) {
        m_Accessory.Update(&m_Model);
    }
    if (m_IsSubModelVisible) {
        nn::math::MTX34 mtx;
        GetBoneMatrix(&mtx, m_BoneIndices[BONE_R_HAND], false);
        nn::math::MTX34 local;
        local.m[0][0] = 1.0f;
        local.m[0][1] = 0.0f;
        local.m[0][2] = 0.0f;
        local.m[1][0] = 0.0f;
        local.m[1][1] = 1.0f;
        local.m[1][2] = 0.0f;
        local.m[2][0] = 0.0f;
        local.m[2][1] = 0.0f;
        local.m[2][2] = 1.0f;
        SetTranslation(&local, m_SubModelOffset);
        // (through a reference: the original's order of the arguments)
        nn::math::MTX34& world = mtx;
        sead::Matrix34CalcCtr<f32>::multiply(world, world, local);
        m_SubModel.SetMatrix(mtx);
        const f32 scale = m_SubModelScale;
        m_SubModel.SetScale(ScaleVector(scale, scale, scale));
        m_SubModel.Update();
    }
}

// 0x002BB5DC slot 0x14 | virtual slot, introduced by HumanModel
// (NpcModel::vf_0x14, then the second model)
void NpcRakosukeModel::vf_0x14()
{
    vf_0x4C();
    g3d::GetSortMeshGroups()->Add(static_cast<nw::gfx::Model*>(m_Model.GetNode()));
    AddNpcItemsToScene(this);
    if (m_IsSubModelVisible) {
        m_SubModel.AddToScene(0);
    }
}

// 0x002BB9FC slot 0x1C | slot vf_0x1C of HumanModel
NpcRakosukeModel::~NpcRakosukeModel()
{
}

// 0x002BB65C slot 0x30 | virtual slot, introduced by NpcModelBase
bool NpcRakosukeModel::StartLoad(const stage::NpcInfo* info, u16 modelIndex)
{
    const bool result = NpcModel::StartLoad(info, modelIndex);
    if (result && !m_IsSubModelLoaded) {
        // the second model is made from the first model of the file
        g3d::ResourceLoader* loader = &m_ResourceLoader;
        ssys::ma::Allocator* allocator = GetModelAllocator(&m_ModelHandle);
        const void* res = loader->m_GraphicsFile.GetModels(0);
        // (the pointer is the resource wrapper; the original copies it after the other arguments are set)
        if (!m_SubModel.Create(reinterpret_cast<const nw::gfx::res::ResSceneObject&>(res), allocator, allocator, 0,
                               true, 1)) {
            return false;
        }
        m_IsSubModelLoaded = 1;
    }
    return result;
}

// 0x002BB87C slot 0x34 | virtual slot, introduced by NpcModelBase
bool NpcRakosukeModel::Unload()
{
    if (m_IsSubModelLoaded == 1) {
        m_SubModel.Finalize();
        m_IsSubModelLoaded = 0;
    }
    return NpcModel::Unload();
}

// 0x002BB5D0 slot 0x50 | virtual slot, introduced by NpcRakosukeModel
void NpcRakosukeModel::vf_0x50(f32 value)
{
    m_SubModelScale = value;
}

