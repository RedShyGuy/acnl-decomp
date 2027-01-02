#include "Bs/dBsGeneralObj.h"
#include "ssys/ma/dVec3.h"
#include "Ac/dAcNpc.h"
#include "g3d/g3d_System.h"
#include "Human/dHumanModel.h"
#include "math/dAngle16.h"
#include "nw/gfx/res/gfx_ResGraphicsFile.h"
#include "Other/dProcMgr.h"
#include "Other/dSeadParticle.h"
#include "Other/dWorldCurve.h"
#include "sead/seadMatrix.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"

// 0x00950354
BsGeneralObj::CreateArg BsGeneralObj::s_CreateArg;

namespace {

// the size of the heap of an object
const u32 HEAP_SIZE = 0xC800;

// the material of a model (NULL: none)
inline nw::gfx::res::ResMaterialData* GetMaterial(const g3d::SkeletalModel& model, u32 index)
{
    nw::gfx::Model* gfxModel = model.GetModel();
    const nw::gfx::res::ResModelData* res = gfxModel != NULL ? gfxModel->GetResModel().ptr() : NULL;
    return static_cast<nw::gfx::res::ResMaterialData*>(res->materials.dic.GetData(index));
}

} // namespace

// 0x001F91DC
bool BsGeneralObj::EndInitialize()
{
    if (m_Param.sharedLoader != NULL) {
        m_Resource.InitializeCgfx(&m_Alloc, m_Param.sharedLoader, true);
    }
    m_Resource.InitializeCgfx(&m_Alloc, NULL, true);
    void* model = m_Resource.GetGraphicsFile().GetModels(0);
    if (!m_Model.Create(nw::gfx::res::ResSceneObject(model), &m_Alloc, &m_Alloc, m_Param.bufferOption, true, 1)) {
        return false;
    }
    // (the last skeletal animation of the file)
    const s32 animNum = m_Resource.GetGraphicsFile().GetSkeletalAnimsCount();
    if (animNum != 0) {
        void* anim = m_Resource.GetGraphicsFile().GetSkeletalAnims(animNum - 1);
        if (!m_Anim.Build(&m_Model, nw::anim::res::ResAnim(anim), &m_Alloc, 0)) {
            return false;
        }
        m_HasAnim = true;
    }
    return true;
}

// 0x001F92E8
oml::framework::Result BsGeneralObj::UpdateInitialize()
{
    if (m_IsLoaded) {
        return oml::framework::RESULT_SUCCESS;
    }
    if (m_Resource.LoadAsync(sead::SafeStringBase<char>(m_Param.path), m_Alloc.m_pHeap,
                             g3d::ResourceLoader::CGFX_ALIGNMENT) == true) {
        m_IsLoaded = true;
        return oml::framework::RESULT_SUCCESS;
    }
    return oml::framework::RESULT_RETRY;
}

// 0x001F9350
bool BsGeneralObj::StartInitialize()
{
    if (m_Alloc.m_pHeap != NULL) {
        return true;
    }
    return m_Alloc.CreateExpHeap(HEAP_SIZE, m_Param.parent, sead::SafeStringBase<char>("BsGeneralObj"),
                                 sead::Heap::HEAP_DIRECTION_FORWARD, false);
}

// 0x001F93BC
bool BsGeneralObj::EndFinalize()
{
    m_Model.Finalize();
    if (m_HasAnim) {
        m_Anim.Finalize();
    }
    m_Resource.Unload();
    m_Alloc.DestroyHeap();
    return true;
}

// 0x001F93F4
oml::framework::Result BsGeneralObj::UpdateFinalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F93FC
bool BsGeneralObj::StartFinalize()
{
    ClearGeneralObjId(GetArg());
    return true;
}

// 0x001F9410
oml::framework::Result BsGeneralObj::Draw()
{
    if (m_IsVisible) {
        m_Model.AddToScene(0);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F9434
oml::framework::Result BsGeneralObj::Calc()
{
    // (on a bone of an NPC)
    if (m_FollowedBone != -1 && m_pFollowed != NULL) {
        m_pFollowed->m_pModel->GetBoneMatrix(&m_Matrix, m_FollowedBone, false);
        m_Matrix.m[0][3] += m_FollowOffset.x;
        m_Matrix.m[1][3] += m_FollowOffset.y;
        m_Matrix.m[2][3] += m_FollowOffset.z;
        sead::Matrix34CalcCtr<f32>::copy(m_BoneMatrix, m_Matrix);
        m_IsMatrixFromPosition = false;
    }
    if (m_IsMatrixFromPosition) {
        MakeWorldCurveMatrix(&m_Matrix, &m_Position, &m_Rotation);
    }
    if (m_IsAnimating) {
        m_Model.UpdateAnims();
    }
    m_Model.SetMatrix(m_Matrix);
    m_Model.SetScale(ssys::ma::Vec3(m_Scale, m_Scale, m_Scale));
    m_Model.Update();
    if (m_IsEffect && m_Effect.GetEmitterSet() != NULL) {
        nn::math::MTX34 matrix;
        GetBoneMatrix(&matrix, m_EffectBone, false);
        ssys::ma::Vec3 position(matrix.m[0][3], matrix.m[1][3], matrix.m[2][3]);
        m_Effect.SetTransform(&position, &ANGLE16_VEC3_ZERO, true);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F957C
void BsGeneralObj::PlayAnim(void* anim, u32 playMode, f32 speed, f32 startFrame, f32 endFrame)
{
    if (playMode > PLAY_MODE_FROM_ANIM) {
        return;
    }
    const nw::anim::res::ResAnimData* data = static_cast<const nw::anim::res::ResAnimData*>(anim);
    m_Anim.ChangeAnim(nw::anim::res::ResAnim(anim));
    if (playMode == PLAY_MODE_FROM_ANIM) {
        if (data->loopMode == nw::anim::res::ResAnimData::LOOP_MODE_ONETIME) {
            playMode = 0;
        } else if (data->loopMode == nw::anim::res::ResAnimData::LOOP_MODE_LOOP) {
            playMode = 1;
        }
    }
    m_Anim.SetPlayMode(playMode);
    m_Anim.SetSpeed(speed);
    if (endFrame == 0.0f) {
        endFrame = data->frameSize;
    }
    m_Anim.SetFrameRange(startFrame, endFrame);
    m_Model.SetSkeletalAnim(&m_Anim);
    m_IsAnimating = true;
}

// 0x001F9628
void BsGeneralObj::PlayAnim(const char* name, u32 playMode, f32 speed, f32 startFrame, f32 endFrame)
{
    void* anim = NULL;
    g3d::ResourceLoader* resource = &m_Resource;
    if (resource != NULL) {
        anim = resource->GetGraphicsFile().ptr()->skeletalAnims.dic.GetData(name);
    }
    PlayAnim(anim, playMode, speed, startFrame, endFrame);
}

// 0x001F96E4
void BsGeneralObj::PlayAnim(u32 index, u32 playMode, f32 speed, f32 startFrame, f32 endFrame)
{
    void* anim = NULL;
    g3d::ResourceLoader* resource = &m_Resource;
    if (resource != NULL && index < static_cast<u32>(resource->GetGraphicsFile().GetSkeletalAnimsCount())) {
        anim = resource->GetGraphicsFile().GetSkeletalAnims(index);
    }
    PlayAnim(anim, playMode, speed, startFrame, endFrame);
}

// 0x001F9744
bool BsGeneralObj::SetMaterialColor(u32 material, u32 color)
{
    return g3d::SetConstantColor(GetMaterial(m_Model, material), 0, color >> 24, (color << 8) >> 24,
                                 (color << 16) >> 24, color & 0xFF);
}

// 0x001F97C8
bool BsGeneralObj::SetMaterialColor(u32 material, s32 r, s32 g, s32 b, s32 a)
{
    return g3d::SetConstantColor(GetMaterial(m_Model, material), 0, r, g, b, a);
}

// 0x001F984C
oml::framework::Process* BsGeneralObj::Create(oml::framework::Process* parent, const Param* param,
                                              const ssys::ma::Vec3* position, const math::Angle16Vec3* rotation)
{
    s_CreateArg.pPosition = position;
    s_CreateArg.pRotation = rotation;
    s_CreateArg.pParam = param;
    oml::framework::Process* process = ProcMgr::Create(PROC_BS_GENERAL_OBJ, parent, param->id, PROC_TYPE_BASE);
    if (process != NULL) {
        SetGeneralObjId(param->id);
    }
    return process;
}

// 0x001F9890
void BsGeneralObj::StopEffect()
{
    if (m_Effect.GetEmitterSet() != NULL) {
        m_IsEffect = false;
        m_Effect.Release();
        m_EffectBone = -1;
    }
}

// 0x001F98D0
void BsGeneralObj::StartEffect(u32 effectId, s32 bone)
{
    if (m_Effect.GetEmitterSet() != NULL) {
        return;
    }
    nn::math::MTX34 matrix;
    GetBoneMatrix(&matrix, bone, false);
    SeadParticle::StartMatrix(&m_Effect, effectId, &matrix, 0);
    m_EffectBone = bone;
    m_IsEffect = true;
}

// 0x001F9938
BsGeneralObj::BsGeneralObj()
    : m_HasAnim(false), m_Scale(1.0f), m_IsEffect(false), m_EffectBone(-1), m_IsAnimating(false),
      m_IsMatrixFromPosition(false), m_IsVisible(true), m_IsLoaded(false), m_FollowedBone(-1), m_pFollowed(NULL)
{
    m_Rotation.x.value = 0;
    m_Rotation.y.value = 0;
    m_Rotation.z.value = 0;
    m_Param.parent = NULL;
    m_Param.path = NULL;
    m_Param.id = 0;
    m_Param.sharedLoader = NULL;
    m_Param.bufferOption = 0;
    if (s_CreateArg.pPosition != NULL) {
        m_Position = *s_CreateArg.pPosition;
        m_IsMatrixFromPosition = true;
    } else {
        m_Position = ssys::ma::Vec3(0.0f, 0.0f, 0.0f);
    }
    if (s_CreateArg.pRotation != NULL) {
        m_Rotation = *s_CreateArg.pRotation;
    } else {
        m_Rotation.x.value = 0;
        m_Rotation.y.value = 0;
        m_Rotation.z.value = 0;
    }
    if (s_CreateArg.pParam != NULL) {
        m_Param = *s_CreateArg.pParam;
    }
    m_FollowOffset = ssys::ma::Vec3(0.0f, 0.0f, 0.0f);
}

// 0x001F9AD0
// 0x001F9A8C (deleting dtor)
BsGeneralObj::~BsGeneralObj()
{
    // (only the members are destroyed)
}

// 0x00712900
bool BsGeneralObj::GetBoneMatrix(nn::math::MTX34* out, s32 bone, bool isCurved) const
{
    if (bone < 0) {
        return false;
    }
    const nw::gfx::CalculatedTransform* transform = m_Model.GetBoneWorldTransform(bone);
    if (transform == NULL) {
        return false;
    }
    if (stage::HasWorldCurve(stage::GetCurrent()) & isCurved) {
        *out = nn::math::MTX34(1.0f, 0.0f, 0.0f, m_Position.x, 0.0f, 1.0f, 0.0f, m_Position.y, 0.0f, 0.0f, 1.0f,
                               m_Position.z);
        ssys::ma::RotateYXZ(out, m_Rotation.x.value, m_Rotation.y.value, m_Rotation.z.value);
        const nn::math::MTX34 boneMatrix = transform->m_TransformMatrix;
        sead::Matrix34CalcCtr<f32>::multiply(*out, *out, boneMatrix);
        return true;
    }
    return m_Model.GetBoneWorldMatrix(out, bone);
}
