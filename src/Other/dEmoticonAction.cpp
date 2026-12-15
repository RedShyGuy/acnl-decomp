#include "Other/dEmoticonAction.h"
#include "Bs/dBsCamera.h"
#include "g3d/dCamera.h"
#include "g3d/modelEffect/dModelEffectContainer.h"
#include "Human/dHumanFaceAnimControl.h"
#include "Human/dHumanModel.h"
#include "Human/human_Extern.h"
#include "math/dAngle16.h"
#include "Npc/dNpcModelBase.h"
#include "nw/gfx/gfx_Camera.h"
#include "Other/dSeadParticle.h"
#include "sead/seadMathCalcCommon.h"
#include "sead/seadVector3.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include <cmath>

namespace {
// the bits of the part words of EffectInfo
const u32 PART_PARTICLE_ID_MASK = 0x3FF;
const u32 PART_MODEL_EFFECT_MASK = 0xFF;
const u32 PART_PLACE_MASK = 0xC00;
const u32 PART_PLACE_SHIFT = 10;
const u32 PART_SIDE_MASK = 0x3000;
const u32 PART_SIDE_SHIFT = 12;
const u32 PART_JOINT_MASK = 0x1C000;
const u32 PART_JOINT_SHIFT = 14;
const u32 PART_IS_MODEL_EFFECT = 1 << 17;

// the side of a part (and the side that the camera sees, SIDE_UNKNOWN: not looked at yet)
enum Side
{
    SIDE_ANY = 0,
    SIDE_LEFT = 1,
    SIDE_RIGHT = 2,
    SIDE_UNKNOWN = 3,
};
// the joint of s_Joints between the eyes
const u32 JOINT_BETWEEN_EYES = 3;

// the face animations of EmoticonAction::PlayAnim
enum FaceMode
{
    FACE_MODE_KEEP = 0,
    FACE_MODE_FA = 1,
    FACE_MODE_FC = 2,
};
} // namespace

// the morph of the animations (a constant of another file)
extern const f32 g_Unknown8816A4;

// 0x00952CC8
bool EmoticonAction::s_IsFaceOnly;
// 0x00952FD8
HumanModel* EmoticonAction::s_pUpdateModel;
// 0x00952FDC
const EmoticonAction::Part::PlaceFunc* EmoticonAction::s_pPlaceFuncs = EmoticonAction::s_PlaceFuncs;
// 0x00952FE0
const char* EmoticonAction::s_EyeName = "eye";

// 0x0090C7DC
const EmoticonAction::Joint EmoticonAction::s_Joints[6] = {
    {NULL, 0}, {"eye", 0}, {"eye", 3}, {NULL, 0}, {"mouth", 0}, {NULL, 1},
};

// 0x00953074
EmoticonAction::Effect::StateFunc EmoticonAction::s_StateFuncs[3] = {
    &EmoticonAction::Effect::Start,
    &EmoticonAction::Effect::Play,
    &EmoticonAction::Effect::Fade,
};

// 0x0095308C
EmoticonAction::Part::PlaceFunc EmoticonAction::s_PlaceFuncs[8] = {
    NULL,
    &EmoticonAction::Part::PlaceUpright,
    &EmoticonAction::Part::PlaceFacingCamera,
    &EmoticonAction::Part::PlaceAtRoot,
    NULL,
    &EmoticonAction::Part::PlaceScaled,
    &EmoticonAction::Part::PlaceFacingCameraScaled,
    &EmoticonAction::Part::PlaceAtRoot,
};

namespace {
// the matrix of a part by its place function (the matrix of the head without one, or when it fails)
inline void PlacePart(EmoticonAction::Part* part, nn::math::MTX34* out, const nn::math::MTX34* head)
{
    const EmoticonAction::Part::PlaceFunc place = EmoticonAction::s_pPlaceFuncs[part->m_Place];
    if (place == NULL || !(part->*place)(out, head)) {
        sead::Matrix34CalcCtr<f32>::copy(*out, *head);
    }
}

// the matrix moves to the position in its own space
inline void Translate(nn::math::MTX34* mtx, const nn::math::VEC3* position)
{
    const nn::math::MTX34 offset(1.0f, 0.0f, 0.0f, position->x, 0.0f, 1.0f, 0.0f, position->y, 0.0f, 0.0f, 1.0f,
                                 position->z);
    sead::Matrix34CalcCtr<f32>::multiply(*mtx, *mtx, offset);
}

// the axes of a matrix turned to the camera from the position of the head (false: no camera)
inline bool MakeFacingCamera(nn::math::VEC3* side, nn::math::VEC3* upward, nn::math::VEC3* direction,
                             const nn::math::VEC3& position)
{
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera == NULL) {
        return false;
    }
    const nn::math::MTX34& view = camera->m_MainG3dCamera.GetLocalTransform().m_TransformMatrix;
    *direction = nn::math::VEC3(view.m[0][3], view.m[1][3], view.m[2][3]);
    direction->x -= position.x;
    direction->y -= position.y;
    direction->z -= position.z;
    if (!ssys::ma::Normalize(direction)) {
        *direction = nn::math::VEC3(0.0f, 0.0f, 1.0f);
    }
    *upward = camera->m_MainG3dCamera.m_pViewData->upwardVector;
    sead::Vector3CalcCtr<f32>::cross(*side, *upward, *direction);
    ssys::ma::NormalizeIfPossible(side);
    sead::Vector3CalcCtr<f32>::cross(*upward, *direction, *side);
    ssys::ma::NormalizeIfPossible(upward);
    return true;
}
} // namespace

// 0x00269350 (name is ours)
void EmoticonAction::SetModel(HumanModel* model)
{
    m_pModel = model;
    m_Effects.m_ResModel = model->m_Model.GetModel()->GetResSceneObject();
}

// 0x00269370 (name is ours)
void EmoticonAction::Start(u8 emoticon, u16 animId)
{
    m_State = 1;
    m_Step = 0;
    m_IsLooped = false;
    m_IsHooked = false;
    const bool wasRunning = m_Emoticon != 0;
    m_Emoticon = emoticon;
    bool isChair = false;
    const Info* info = emoticon < EMOTICON_NUM ? &s_Infos[emoticon] : &s_Infos[0];
    const Step* step = info->steps;
    const u32 slot = m_pModel->IsArmAnimPlaying();
    u16 id = step->animId;
    f32 frame = 0.0f;
    const u8 faceMode = step->faceMode;
    const u16 armAnimId = m_pModel->m_AnimIds[HumanModel::ANIM_SLOT_ARMS];
    const u16 currentId = m_pModel->m_AnimIds[slot];
    if (s_IsFaceOnly) {
        HumanFaceAnimControl* face = m_pModel->GetFaceCtrl();
        if (face != NULL) {
            face->PlayAnimA(id, 0, false, frame, 1.0f);
            face->PlayAnimB(id, 0, false, frame, 1.0f);
        }
    } else {
        if (id == HumanAnimName::MR_NIKO_1 || id == HumanAnimName::MR_MUSU_1 || id == HumanAnimName::MR_KOMARI_1) {
            // (from the frame of the waiting animation, at most 31)
            if (currentId == HumanAnimName::NML_WAIT_1) {
                frame = m_pModel->GetAnimFrame(slot);
                if (frame < 0.0f) {
                    frame = 0.0f;
                } else if (frame > 31.0f) {
                    frame = 31.0f;
                }
            }
            if (IsChairWaitAnim(m_pModel->m_AnimIds[HumanModel::ANIM_SLOT_BODY])) {
                isChair = true;
            }
        }
        if (id == HumanAnimName::NML_WAIT_1) {
            // the waiting animation: the one that matches the arms, else animId
            if (armAnimId == HumanAnimName::TRANS_MR_HAND_1) {
                id = HumanAnimName::TRANS_RECEIVE_WAIT_1;
            } else if (armAnimId == HumanAnimName::ANIM_113) {
                id = HumanAnimName::TRANS_RECEIVE_WAIT1;
            } else {
                if (IsChairWaitAnim(m_pModel->m_AnimIds[HumanModel::ANIM_SLOT_BODY])) {
                    isChair = true;
                }
                id = animId;
            }
        }
        if (PlayAnim(id, HumanModel::PLAY_MODE_OF_ANIM, faceMode, frame, s_AnimSpeed, s_StartMorphDuration, isChair) &&
            id != HumanAnimName::BEV_ESTIMATE_1) {
            // the arms keep what they held
            if (currentId == HumanAnimName::TRANS_RECEIVE_WAIT_1) {
                m_pModel->PlayArmAnim(HumanAnimName::TRANS_MR_HAND_1, true, false, g_Unknown8816A4);
                m_pModel->vf_0x04();
            } else if (currentId == HumanAnimName::TRANS_RECEIVE_WAIT1 || currentId == HumanAnimName::BEV_ESTIMATE_1) {
                m_pModel->PlayArmAnim(HumanAnimName::ANIM_113, true, false, g_Unknown8816A4);
                m_pModel->vf_0x04();
            } else if (wasRunning &&
                       (armAnimId == HumanAnimName::TRANS_MR_HAND_1 || armAnimId == HumanAnimName::ANIM_113)) {
                m_pModel->PlayArmAnim(armAnimId, true, true, g_Unknown8816A4);
                m_pModel->vf_0x04();
            }
        }
    }
    m_Effects.Start(step->effectId, step->animId, step->isExclusive);
    if (step->hookType == Step::HOOK_START) {
        vf_0x00(step->arg);
        m_IsHooked = true;
    }
}

// 0x00269664 (name is ours)
bool EmoticonAction::PlayAnim(u16 animId, u32 playMode, u8 faceMode, f32 frame, f32 speed, f32 duration, bool isStopArms)
{
    HumanFaceAnimControl* face = m_pModel->GetFaceCtrl();
    const bool result = m_pModel->PlayAnim(animId, playMode, 0, frame, speed, duration, NULL, 0);
    if (isStopArms && m_pModel->m_AnimIds[HumanModel::ANIM_SLOT_ARMS] != HumanAnimName::COUNT) {
        m_pModel->StopAnim(HumanModel::ANIM_SLOT_ARMS, duration);
        if (face == NULL) {
            return result;
        }
        face->PlayAnimA(animId, playMode, false, frame, speed);
        face->PlayAnimB(animId, playMode, false, frame, speed);
    } else if (face == NULL) {
        return result;
    }
    if (faceMode == FACE_MODE_KEEP) {
        face->m_Unknown17 = true;
    } else if (faceMode == FACE_MODE_FA) {
        face->m_AnimId10 = HumanAnimName::ANIM_FA;
        face->m_AnimId12 = HumanAnimName::ANIM_FB;
        face->m_Unknown17 = false;
    } else if (faceMode == FACE_MODE_FC) {
        face->m_AnimId10 = HumanAnimName::ANIM_FC;
        face->m_AnimId12 = HumanAnimName::ANIM_FD;
        face->m_Unknown17 = false;
    }
    return result;
}

// 0x002697B0 (name is ours)
void EmoticonAction::SetFaceOnly(bool isFaceOnly)
{
    s_IsFaceOnly = isFaceOnly;
}

// 0x002697C0 slot 0x04 | virtual slot, introduced by EmoticonAction
void EmoticonAction::vf_0x04(u32)
{
    // empty (in the original too)
}

// 0x002697C4 (name is ours)
void EmoticonAction::Update()
{
    const Info* info = m_Emoticon < EMOTICON_NUM ? &s_Infos[m_Emoticon] : &s_Infos[0];
    const u32 slot = m_pModel->IsArmAnimPlaying();
    g3d::MorphSkeletalAnim& anim = m_pModel->m_Anim.m_Anims[slot];
    if (anim.m_PlayMode != g3d::FrameController::PLAY_MODE_ONETIME && m_Step < info->count) {
        // a looped step
        if (m_Emoticon == 0 && m_State != 0) {
            // (the emotion 0 ends at once)
            const u16 id = m_pModel->m_AnimIds[slot];
            if (id == HumanAnimName::TRANS_RECEIVE_WAIT_1 || id == HumanAnimName::TRANS_RECEIVE_WAIT1) {
                m_pModel->StopArmAnim(s_AnimSpeed);
            }
            HumanFaceAnimControl* face = m_pModel->GetFaceCtrl();
            if (face != NULL) {
                face->m_Unknown17 = false;
                face->m_AnimId10 = HumanAnimName::ANIM_FA;
                face->m_AnimId12 = HumanAnimName::ANIM_FB;
            }
            m_State = 0;
        } else if (anim.IsFramePassed(0.0f)) {
            const Step* step = &info->steps[m_Step];
            if (step->isEffectOnLoop == 1) {
                if (step->effectId != EFFECT_STOP_ALL) {
                    m_Effects.Start(step->effectId, step->animId, step->isExclusive);
                }
                if (step->hookType == Step::HOOK_START && !m_IsHooked) {
                    vf_0x00(step->arg);
                    m_IsHooked = true;
                }
            }
            m_IsLooped = true;
        }
    } else if (anim.IsFinished()) {
        // the next step
        m_Step++;
        if (m_Step >= info->count) {
            m_State = 0;
        } else {
            const Step* step = &info->steps[m_Step];
            PlayAnim(step->animId, HumanModel::PLAY_MODE_OF_ANIM, step->faceMode, 0.0f, s_AnimSpeed, g_Unknown8816A4,
                     false);
            if (step->effectId != EFFECT_STOP_ALL) {
                m_Effects.Start(step->effectId, step->animId, step->isExclusive);
                if (step->hookType == Step::HOOK_START) {
                    vf_0x00(step->arg);
                    m_IsHooked = true;
                }
            }
        }
    }
    s32 index = m_Step;
    if (index >= static_cast<s32>(info->count)) {
        index = info->count - 1;
    }
    const Step* step = &info->steps[index];
    if (step->hookType == Step::HOOK_UPDATE) {
        vf_0x04(step->arg);
    }
    m_IsHooked = false;
}

// 0x00269A30 slot 0x00 | virtual slot, introduced by EmoticonAction
void EmoticonAction::vf_0x00(u32)
{
    // empty (in the original too)
}

// 0x00269A34 (name is ours)
EmoticonAction::EmoticonAction()
    : m_pModel(NULL), m_Emoticon(0), m_Unknown401(0), m_State(0), m_Step(0), m_IsLooped(false), m_IsHooked(false)
{
}

// 0x00269A74 (name is ours)
EmoticonAction::~EmoticonAction()
{
    // (only the members are destroyed)
}

// 0x00269A90 (name is ours)
void EmoticonAction::Effect::Play(const nn::math::MTX34* head)
{
    bool isPlaying = false;
    for (Part* part = m_Parts; part != m_Parts + 4; part++) {
        if (part->Update(head)) {
            isPlaying = true;
        }
    }
    if (!isPlaying) {
        m_State = STATE_NONE;
    }
}

// 0x00269AE4 (name is ours)
void EmoticonAction::Effect::Start(const nn::math::MTX34* head)
{
    bool isPlaying = false;
    u32 cameraSide = SIDE_UNKNOWN;
    const EffectInfo* info = m_Id < EFFECT_NUM ? s_Effects[m_Id] : NULL;
    if (info != NULL) {
        const u32* parts = info->parts;
        for (s32 i = 0; i < info->count; i++) {
            const u32 word = parts[i];
            const u32 side = (word & PART_SIDE_MASK) >> PART_SIDE_SHIFT;
            if (side != SIDE_ANY) {
                // only on the side of the head that the camera sees
                if (cameraSide == SIDE_UNKNOWN && BsCamera::s_pInstance != NULL) {
                    const nw::gfx::Camera* camera =
                        nw::gfx::DynamicCast<nw::gfx::Camera>(BsCamera::s_pInstance->m_MainG3dCamera.m_pNode);
                    nn::math::VEC3 direction(0.0f, 0.0f, 1.0f);
                    math::Angle16 rotation;
                    rotation.value = m_RotationY;
                    RotateY(&direction, rotation);
                    sead::Vector3CalcCtr<f32>::rotate(direction, camera->m_ViewMatrix, direction);
                    cameraSide = direction.x > 0.0f ? SIDE_RIGHT : SIDE_LEFT;
                }
                if (side != cameraSide) {
                    continue;
                }
            }
            // the position of the joint
            const Joint& joint = s_Joints[(word & PART_JOINT_MASK) >> PART_JOINT_SHIFT];
            nn::math::VEC3* position = NULL;
            if (joint.name != NULL) {
                position = m_pNextPosition++;
                m_pEffects->GetJointPosition(position, joint.name, joint.index);
            } else if ((word & PART_JOINT_MASK) >> PART_JOINT_SHIFT == JOINT_BETWEEN_EYES) {
                position = m_pNextPosition++;
                nn::math::VEC3 left;
                nn::math::VEC3 right;
                if (m_pEffects->GetJointPosition(&left, s_EyeName, 0) &&
                    m_pEffects->GetJointPosition(&right, s_EyeName, 3)) {
                    sead::Vector3CalcCtr<f32>::add(*position, left, right);
                    sead::Vector3CalcCtr<f32>::multScalar(*position, *position, 0.5f);
                }
            }
            Part* part = &m_Parts[i];
            part->m_Place = (word & PART_PLACE_MASK) >> PART_PLACE_SHIFT;
            nn::math::MTX34 matrix;
            PlacePart(part, &matrix, head);
            if (word & PART_IS_MODEL_EFFECT) {
                part->m_pPosition = position;
                if (position != NULL) {
                    nn::math::MTX34 local;
                    sead::Matrix34CalcCtr<f32>::copy(local, matrix);
                    Translate(&local, position);
                    isPlaying = g3d::modelEffect::Create(&part->m_ModelEffect, word & PART_MODEL_EFFECT_MASK, local,
                                                         NULL, NULL);
                    part->m_ModelEffect.SetMatrix(local);
                } else {
                    isPlaying = g3d::modelEffect::Create(&part->m_ModelEffect, word & PART_MODEL_EFFECT_MASK, matrix,
                                                         NULL, NULL);
                    part->m_ModelEffect.SetMatrix(matrix);
                }
            } else {
                part->m_pPosition = position;
                if (position != NULL) {
                    nn::math::MTX34 local;
                    sead::Matrix34CalcCtr<f32>::copy(local, matrix);
                    Translate(&local, position);
                    isPlaying = SeadParticle::StartMatrix(&part->m_Particle, word & PART_PARTICLE_ID_MASK, &local, 0);
                    if (isPlaying) {
                        part->m_Particle.SetMatrix(&local);
                    }
                } else {
                    isPlaying = SeadParticle::StartMatrix(&part->m_Particle, word & PART_PARTICLE_ID_MASK, &matrix, 0);
                    if (isPlaying) {
                        part->m_Particle.SetMatrix(&matrix);
                    }
                }
            }
        }
    }
    m_State = isPlaying ? STATE_PLAY : STATE_NONE;
}

// 0x00269F54 (name is ours)
void EmoticonAction::Effect::Fade(const nn::math::MTX34* head)
{
    bool isPlaying = false;
    for (Part* part = m_Parts; part != m_Parts + 4; part++) {
        if (part->Update(head)) {
            isPlaying = true;
        }
    }
    if (!isPlaying) {
        m_State = STATE_NONE;
    }
}

// 0x00269FA8 (name is ours)
DECOMP_NOINLINE DECOMP_NOIPA EmoticonAction::Effect::Effect()
    : m_Unknown0(0), m_pPositions(m_Positions), m_pNextPosition(m_Positions), m_PositionNum(3), m_Id(0),
      m_pStateFuncs(NULL), m_State(STATE_NONE), m_Unknown240(0), m_RotationY(0), m_pEffects(NULL)
{
}

// 0x0026A004 (name is ours)
EmoticonAction::Effect::~Effect()
{
    // (only the members are destroyed)
}

// 0x0026A02C (name is ours)
EmoticonAction::Effect* EmoticonAction::Effects::FindFree()
{
    Effect* playing = NULL;
    Effect* fading = NULL;
    u32 maxUnknown240 = 0;
    for (Effect* effect = m_Effects; effect != m_Effects + 4; effect++) {
        if (effect->m_State == Effect::STATE_NONE) {
            return effect;
        }
        if (effect->m_State == Effect::STATE_FADE) {
            if (effect->m_Unknown240 >= maxUnknown240) {
                fading = effect;
                maxUnknown240 = effect->m_Unknown240;
            }
        } else {
            playing = effect;
        }
    }
    if (playing != NULL) {
        playing->StopParts();
        playing->m_State = Effect::STATE_NONE;
        return playing;
    }
    fading->StopParts();
    fading->m_State = Effect::STATE_NONE;
    return fading;
}

// 0x0026A194 (name is ours)
bool EmoticonAction::Effects::Start(u8 id, u16, s8 isExclusive)
{
    if (id == EFFECT_STOP_ALL) {
        for (Effect* effect = m_Effects; effect != m_Effects + 4; effect++) {
            if (effect->m_State == Effect::STATE_START) {
                effect->m_State = Effect::STATE_NONE;
            } else if (effect->m_State == Effect::STATE_PLAY) {
                effect->FadeParts();
                effect->m_State = Effect::STATE_FADE;
            }
        }
        return false;
    }
    if (id == EFFECT_NONE) {
        return false;
    }
    if (isExclusive) {
        for (Effect* effect = m_Effects; effect != m_Effects + 4; effect++) {
            if (effect->m_State == Effect::STATE_START) {
                effect->m_State = Effect::STATE_NONE;
            } else if (effect->m_State == Effect::STATE_PLAY) {
                effect->FadeParts();
                effect->m_State = Effect::STATE_FADE;
            }
        }
    }
    Effect* effect = FindFree();
    if (effect == NULL) {
        return false;
    }
    effect->StopParts();
    effect->m_State = Effect::STATE_NONE;
    effect->m_Id = id;
    effect->m_pEffects = this;
    effect->m_pNextPosition = effect->m_pPositions;
    effect->m_pStateFuncs = s_StateFuncs;
    effect->m_State = Effect::STATE_START;
    m_IsActive = true;
    return true;
}

// 0x0026A360 (name is ours)
bool EmoticonAction::Part::PlaceUpright(nn::math::MTX34* out, const nn::math::MTX34* head)
{
    const f32 x = head->m[0][3];
    const f32 y = head->m[1][3];
    const f32 z = head->m[2][3];
    if (stage::HasWorldCurve(stage::GetCurrent())) {
        // tilted with the curve of the world at the head
        ssys::ma::SetRotateX(out, {static_cast<u16>(math::Atan2Rad(z, y) * math::RAD_TO_ANGLE16)});
        out->m[0][3] = x;
        out->m[1][3] = y;
        out->m[2][3] = z;
    } else {
        out->m[0][3] = x;
        out->m[1][3] = y;
        out->m[2][3] = z;
        out->m[0][0] = 1.0f;
        out->m[0][1] = 0.0f;
        out->m[0][2] = 0.0f;
        out->m[1][0] = 0.0f;
        out->m[1][1] = 1.0f;
        out->m[1][2] = 0.0f;
        out->m[2][0] = 0.0f;
        out->m[2][1] = 0.0f;
        out->m[2][2] = 1.0f;
    }
    return true;
}

// 0x0026A414 (name is ours)
bool EmoticonAction::Part::PlaceFacingCamera(nn::math::MTX34* out, const nn::math::MTX34* head)
{
    const nn::math::VEC3 position(head->m[0][3], head->m[1][3], head->m[2][3]);
    nn::math::VEC3 side;
    nn::math::VEC3 upward;
    nn::math::VEC3 direction;
    if (MakeFacingCamera(&side, &upward, &direction, position)) {
        out->m[0][0] = side.x;
        out->m[1][0] = side.y;
        out->m[2][0] = side.z;
        out->m[0][1] = upward.x;
        out->m[1][1] = upward.y;
        out->m[2][1] = upward.z;
        out->m[0][2] = direction.x;
        out->m[1][2] = direction.y;
        out->m[2][2] = direction.z;
        out->m[0][3] = position.x;
        out->m[1][3] = position.y;
        out->m[2][3] = position.z;
    }
    return true;
}

// 0x0026A568 (name is ours)
bool EmoticonAction::Part::PlaceAtRoot(nn::math::MTX34* out, const nn::math::MTX34*)
{
    if (s_pUpdateModel == NULL) {
        return true;
    }
    return s_pUpdateModel->GetBoneMatrix(out, s_pUpdateModel->m_BoneIndices[HumanModel::BONE_ROOT], false);
}

// 0x0026A590 (name is ours)
bool EmoticonAction::Part::PlaceScaled(nn::math::MTX34* out, const nn::math::MTX34* head)
{
    const nn::math::VEC3 translation(head->m[0][3], head->m[1][3], head->m[2][3]);
    const f32 length =
        std::sqrt(head->m[0][1] * head->m[0][1] + head->m[1][1] * head->m[1][1] + head->m[2][1] * head->m[2][1]);
    const nn::math::VEC3 scale(length, length, length);
    sead::Matrix34CalcCtr<f32>::makeSRTIdx(*out, scale, sead::Vector3<u32>::zero, translation);
    return true;
}

// 0x0026A600 (name is ours)
bool EmoticonAction::Part::PlaceFacingCameraScaled(nn::math::MTX34* out, const nn::math::MTX34* head)
{
    const nn::math::VEC3 position(head->m[0][3], head->m[1][3], head->m[2][3]);
    if (BsCamera::s_pInstance == NULL) {
        return true;
    }
    const f32 scale =
        std::sqrt(head->m[0][1] * head->m[0][1] + head->m[1][1] * head->m[1][1] + head->m[2][1] * head->m[2][1]);
    nn::math::VEC3 side;
    nn::math::VEC3 upward;
    nn::math::VEC3 direction;
    MakeFacingCamera(&side, &upward, &direction, position);
    out->m[0][0] = side.x * scale;
    out->m[1][0] = side.y * scale;
    out->m[2][0] = side.z * scale;
    out->m[0][1] = upward.x * scale;
    out->m[1][1] = upward.y * scale;
    out->m[2][1] = upward.z * scale;
    out->m[0][2] = direction.x * scale;
    out->m[1][2] = direction.y * scale;
    out->m[2][2] = direction.z * scale;
    out->m[0][3] = position.x;
    out->m[1][3] = position.y;
    out->m[2][3] = position.z;
    return true;
}

// 0x0026A794 (name is ours)
bool EmoticonAction::Part::Update(const nn::math::MTX34* head)
{
    nn::math::MTX34 matrix;
    if (m_Particle.GetEmitterSet() != NULL) {
        PlacePart(this, &matrix, head);
        if (m_pPosition != NULL) {
            Translate(&matrix, m_pPosition);
        }
        m_Particle.SetMatrix(&matrix);
        return true;
    }
    if (m_ModelEffect.GetContainer() == NULL) {
        return false;
    }
    PlacePart(this, &matrix, head);
    g3d::modelEffect::ModelEffectContainer* container = m_ModelEffect.GetContainer();
    if (m_pPosition != NULL) {
        Translate(&matrix, m_pPosition);
    }
    if (container != NULL) {
        container->SetMatrix(matrix);
    }
    return true;
}

// 0x0026A9AC (name is ours)
EmoticonAction::Part::Part() : m_pPosition(NULL), m_Unknown28(0), m_Place(0)
{
}

// 0x0026A9D4 (name is ours)
void EmoticonAction::Effects::Update(HumanModel* model)
{
    if (!m_IsActive) {
        return;
    }
    bool isActive = false;
    nn::math::MTX34 head;
    if (model->GetBoneMatrix(&head, model->m_BoneIndices[HumanModel::BONE_FEEL], false)) {
        // (the arm animation and the frame are read without use)
        if (model->m_AnimIds[HumanModel::ANIM_SLOT_ARMS] != HumanAnimName::COUNT) {
            Func6E6268(model->m_AnimIds[HumanModel::ANIM_SLOT_ARMS]);
        }
        model->GetAnimFrame(HumanModel::ANIM_SLOT_BODY);
        const s16 rotationY = model->m_Rotation.y.value;
        s_pUpdateModel = model;
        for (Effect* effect = m_Effects; effect != m_Effects + 4; effect++) {
            if (effect->m_State == Effect::STATE_NONE) {
                continue;
            }
            if (effect->m_pStateFuncs == NULL) {
                isActive = true;
                continue;
            }
            switch (effect->m_State) {
            case Effect::STATE_START:
                effect->m_RotationY = rotationY;
                (effect->*effect->m_pStateFuncs[Effect::STATE_START])(&head);
                break;
            case Effect::STATE_PLAY:
                (effect->*effect->m_pStateFuncs[Effect::STATE_PLAY])(&head);
                break;
            case Effect::STATE_FADE:
                (effect->*effect->m_pStateFuncs[Effect::STATE_FADE])(&head);
                break;
            default:
                isActive = true;
                continue;
            }
            if (effect->m_State == Effect::STATE_NONE) {
                effect->StopParts();
                effect->m_State = Effect::STATE_NONE;
            } else {
                isActive = true;
            }
        }
        s_pUpdateModel = NULL;
    }
    m_IsActive = isActive;
}

// 0x0026AB98 (name is ours)
void EmoticonAction::Effects::FadeAll()
{
    for (Effect* effect = m_Effects; effect != m_Effects + 4; effect++) {
        if (effect->m_State == Effect::STATE_START) {
            effect->m_State = Effect::STATE_NONE;
        } else if (effect->m_State == Effect::STATE_PLAY) {
            effect->FadeParts();
            effect->m_State = Effect::STATE_FADE;
        }
    }
}

// 0x0026AC28 (name is ours)
DECOMP_NOINLINE DECOMP_NOIPA EmoticonAction::Effects::Effects() : m_IsActive(false)
{
}

// 0x0026AC50 (name is ours)
EmoticonAction::Effects::~Effects()
{
    // (only the members are destroyed)
}

// 0x007195A8 (name is ours)
bool EmoticonAction::Effects::GetJointPosition(nn::math::VEC3* out, const char* name, s32 index) const
{
    const s32 dataIndex = m_ResModel.GetUserDataIndex(name);
    if (dataIndex < 0 || dataIndex >= m_ResModel.GetUserDataCount()) {
        return false;
    }
    // the user data: its type (0: floats) at +8, the number of values at +12, the values from +16
    const s32* data = static_cast<const s32*>(m_ResModel.GetUserData(dataIndex));
    if (data[2] != 0) {
        return false;
    }
    if (index + 3 > data[3]) {
        return false;
    }
    const f32* values = reinterpret_cast<const f32*>(data + 4) + index;
    out->x = values[0];
    out->y = values[1];
    out->z = values[2];
    return true;
}
