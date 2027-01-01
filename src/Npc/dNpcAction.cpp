#include "Npc/dNpcAction.h"
#include "ssys/ma/dVec3.h"
#include "Ac/dAcNpc.h"
#include "Ac/dAcPlayer.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsStrcMgr.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Ac/dAcStrc.h"
#include "Npc/dNpcModel.h"
#include "Player/dPlayerModel.h"
#include "script/dScriptExtern.h"
#include "Npc/dNpcTopsBank.h"
#include "Other/dToolBank.h"
#include "Sv/dSvFgName.h"
#include "Human/dHumanModel.h"
#include "Human/human_Extern.h"
#include "Item/item_Api.h"
#include "netgame/netgame_Api.h"
#include "Other/dSeadParticle.h"
#include "Player/dPlayerApi.h"
#include "Sound/dSoundLabel.h"
#include "Audio/dAudioObjNpc.h"
#include "field/dFdInfo.h"
#include "math/dAngle16.h"
#include "Other/dToolBankExtern.h"
#include "sead/seadMathCalcCommon.h"
#include "Exchange/dExchangeModelBankBase.h"
#include "Particle/dParticleId.h"
#include "ssys/ma/ma_Math.h"
#include <math.h>
#include <string.h>

namespace {
// the frame of the animation TRANS_CHANGE_1 in which the clothes change
const f32 CHANGE_FRAME = 12.0f;
// UpdateState24: the frames of the particle, of the shrinking of the eaten tool and of its end
const f32 EAT_PARTICLE_FRAME = 54.0f;
const f32 EAT_SHRINK_FRAME = 20.0f;
const f32 EAT_GONE_FRAME = 33.0f;
// UpdateState22: the frames of the sound and of the shot of the party popper
const f32 CRACKER_SOUND_FRAME = 17.0f;
const f32 CRACKER_SHOOT_FRAME = 19.0f;
// UpdateState28: the frame of the dance in which the model changes
const f32 DANCE_CHANGE_FRAME = 20.0f;
// BeginState18: the morph of the animations of the old tool
const f32 TOOL_MORPH_FRAMES = 9.0f;
// UpdateState18: the frames of the scale of the tool, of the sounds and of the umbrella
const f32 TOOL_SCALE_FRAMES = 9.0f;
const f32 TOOL_PUT_OUT_SOUND_FRAME = 18.0f;
const f32 UMBRELLA_FRAME = 11.0f;
// the particle of the change of the clothes
const u32 PARTICLE_CHANGE = 6;

// a unit position packed into three bytes (x in 12 bits, z in 12 bits) on the ground of the field
inline void UnpackPosition(ssys::ma::Vec3* out, const u8* packed)
{
    out->x = static_cast<f32>(static_cast<u32>(packed[0] + ((packed[1] & 0xF) << 8)));
    out->y = 0.0f;
    out->z = static_cast<f32>(static_cast<u32>((packed[1] >> 4) + (packed[2] << 4)));
    out->y = FdInfo::GetUnitOrBgHeight(*out, FIELD_NAME_CURRENT);
}

// the tool of the model: m_Item380 when it is empty, else the item of the tool bank (an inline function)
inline const SvFgName* GetShownTool(NpcModel* model)
{
    if (model->m_Item380.IsEmpty()) {
        return &model->m_Item380;
    }
    ToolBank* bank = model->GetToolBank();
    return bank != NULL ? &bank->m_Keywords[bank->GetCurrentSlot()].m_Name : &SvFgName::s_Empty;
}

// the held item of a player model (the tool is shown and animated when it is a usual item)
inline void SetPlayerTool(PlayerModel* model, const SvFgName* item)
{
    if (item->IsUsual()) {
        model->SetToolScale(1.0f);
        model->PlayToolAnim(item, false, false, 0.0f, false, false, false);
    } else {
        model->SetToolScale(0.0f);
        model->StopToolAnim(0.0f);
    }
    model->m_Outfit.heldItem = *item;
}

// the scale of the tool while the animation TOOL_PUTAWAY_1 runs (it grows/shrinks in its first frames)
inline f32 GetToolScaleAtFrame(f32 frame)
{
    return (TOOL_SCALE_FRAMES - frame) * (1.0f / TOOL_SCALE_FRAMES);
}

// the slot of the animation that moves the body: 1 when an arm animation without arms plays, else 0 (an inline function)
inline u32 GetMainAnimSlot(HumanModel* model)
{
    const u16 armAnimId = model->m_AnimIds[HumanModel::ANIM_SLOT_ARMS];
    if (armAnimId != HumanAnimName::COUNT && (Func6E6268(armAnimId)->armFlags & 3) == 0) {
        return HumanModel::ANIM_SLOT_ARMS;
    }
    return HumanModel::ANIM_SLOT_BODY;
}
// SetRequest: the smallest distance at which the NPC has arrived
const f32 MIN_ARRIVE_DISTANCE = 0.01f;
// the arrive distance of the requests without a movement
const f32 STAND_ARRIVE_DISTANCE = 0.75f;
// the frames of the morph of the requests with a movement
const f32 MOVE_MORPH_FRAMES = 6.0f;
// the change of the speed per frame of the requests with a movement (a tenth of the speed)
const f32 MOVE_ACCEL_RATE = 0.1f;
} // namespace

// 0x009547DC
s16 g_Unknown9547DC;
// 0x009547DE
s16 g_Unknown9547DE;
// (built by a static initializer of another file at 0x0078BD64: the animations 48, 49, 51, 50, 52; meaning unknown)
// 0x00A843A8
AcNpc::AnimData g_UnknownA843A8[5];
// (the same initializer: the speeds of the movement kinds of the NPCs, user data "move" of AcNpc)
// 0x00A843E4
NpcMoveSpeeds g_UnknownA843E4[4];
// 0x009547E0
s16 g_Unknown9547E0;
// 0x009547E8
NpcMove::Param NpcAction::s_RequestParam;

// 0x006E78CC (name is ours)
void NpcAction::EndState17()
{
    if (m_IsHeadPushed) {
        NpcHeadCtrl* head = &m_pNpc->m_HeadCtrl;
        if (head->m_pEnd - head->m_pBegin > 1) {
            head->m_pEnd--;
        }
        m_IsHeadPushed = false;
    }
}

// 0x006E7914 (name is ours)
void NpcAction::ApplyRequest()
{
    if (m_RequestState < STATE_NUM && (m_RequestPriority >= m_Priority || m_IsInterruptible)) {
        NpcModel* model = m_pNpc->vf_0xFC();
        if (model != NULL) {
            if (m_pPendingTops != NULL && m_RequestState != 17) {
                NpcTopsBank* bank = model->GetTopsBank();
                const SvFgName* current =
                    bank != NULL ? &bank->m_Keywords[bank->GetCurrentSlot()] : &SvFgName::s_Empty;
                if (!Func76BA20(m_pPendingTops, current)) {
                    NpcModel* npcModel = m_pNpc->vf_0xFC();
                    if (npcModel != NULL) {
                        npcModel->m_Item37C = SvFgName(*m_pPendingTops);
                    }
                }
            }
            if (m_pPendingTool != NULL && m_RequestState != 18) {
                const SvFgName* current = GetShownTool(model);
                if (!Func2FE704(m_pPendingTool, current)) {
                    SetTool(m_pPendingTool);
                }
            }
            if (m_pPendingPkn != NULL && m_RequestState != 19) {
                NpcModel* npcModel = m_pNpc->vf_0xFC();
                if (npcModel != NULL) {
                    const s8 isPkn = *m_pPendingPkn;
                    if (((npcModel->m_Flags & NpcModelBase::FLAG_PKN_MODEL) != 0) != isPkn) {
                        npcModel = m_pNpc->vf_0xFC();
                        if (npcModel != NULL) {
                            if (isPkn) {
                                npcModel->SetupPknModel(0, 0);
                            } else {
                                npcModel->SetupModelNoPkn();
                            }
                        }
                    }
                }
            }
            if (m_pPendingAccessory != NULL && m_RequestState != 21) {
                NpcModel* npcModel = m_pNpc->vf_0xFC();
                if (npcModel != NULL) {
                    const s8 hasAccessory = *m_pPendingAccessory;
                    if (npcModel->m_Accessory.HasAccessory() != hasAccessory) {
                        npcModel = m_pNpc->vf_0xFC();
                        if (npcModel != NULL) {
                            if (hasAccessory) {
                                BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
                                const u8 kind = mgr->m_LoadFlags.Test(BsNpcMgr::LOAD_ACCESSORY)
                                                     ? mgr->m_AccessoryKind
                                                     : NpcAccessoryModel::STATE_NONE;
                                if (kind != NpcAccessoryModel::STATE_NONE) {
                                    npcModel->SetupAccessory(kind, &m_pNpc->m_Info);
                                }
                            } else {
                                npcModel->FinalizeAccessory();
                            }
                        }
                    }
                }
            }
        }
        m_Args = m_RequestArgs;
        m_StartArgs = m_Args;
        ChangeState(m_RequestState, m_RequestPriority);
    }
    m_RequestState = STATE_NUM;
    m_RequestPriority = 0;
    m_RequestUnknown4A8 = m_Unknown554;
    m_RequestArgs.Clear();
}

// 0x006E7E2C (name is ours)
bool NpcAction::BeginState16()
{
    Reset();
    m_Target = m_Args.target;
    UpdateTargetAngle(m_pNpc);
    m_TurnStep = m_Args.turnStep;
    m_Param = m_Args.moveParam;
    m_ArriveDistance = m_Args.arriveDistance;
    m_IsKeepSpeed = true;
    m_pNpc->m_pModel->PlayAnim(m_Args.animId, HumanModel::PLAY_MODE_OF_ANIM, 0, 0.0f, 1.0f, m_Args.morphFrames, NULL, 0);
    m_pNpc->Func7533C4();
    m_IsInterruptible = false;
    return true;
}

// 0x006E7EE0 (name is ours)
void NpcAction::UpdateState16()
{
    g3d::MorphSkeletalAnim* anim = &m_pNpc->m_pModel->m_Anim.m_Anims[HumanModel::ANIM_SLOT_BODY];
    m_Target = m_StartArgs.target;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    UpdateTargetAngle(m_pNpc);
    if (IsArrived(m_pNpc) && (anim->m_PlayMode == g3d::FrameController::PLAY_MODE_LOOP || anim->IsFinished())) {
        m_IsKeepSpeed = false;
        m_IsInterruptible = true;
    }
}

// 0x006E7F74 (name is ours)
bool NpcAction::BeginState15()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_Args.turnStep;
    const u32 flags = m_Args.unknown2D ? (HumanModel::PLAY_FLAG_SPEED | HumanModel::PLAY_FLAG_FRAME |
                                         HumanModel::PLAY_FLAG_PLAY_MODE | HumanModel::PLAY_FLAG_RESTART)
                                      : 0;
    m_pNpc->m_pModel->PlayAnim(m_Args.animId, HumanModel::PLAY_MODE_OF_ANIM, flags, 0.0f, 1.0f, m_Args.morphFrames,
                               NULL, 0);
    m_pNpc->Func7533C4();
    m_IsInterruptible = false;
    return true;
}

// 0x006E800C (name is ours)
void NpcAction::UpdateState15()
{
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    g3d::MorphSkeletalAnim* anim = &m_pNpc->m_pModel->m_Anim.m_Anims[HumanModel::ANIM_SLOT_BODY];
    if (anim->m_PlayMode == g3d::FrameController::PLAY_MODE_ONETIME) {
        if (anim->IsFinished()) {
            m_IsInterruptible = true;
        }
    } else if (anim->m_PlayMode == g3d::FrameController::PLAY_MODE_LOOP) {
        if (anim->IsFramePassed(0.0f)) {
            m_IsInterruptible = true;
        }
    }
}

// 0x006E807C (name is ours)
bool NpcAction::BeginState17()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    m_TurnDirection = m_StartArgs.turnDirection;
    m_ArriveDistance = m_StartArgs.arriveDistance;
    if (!m_pNpc->m_pModel->PlayAnim(HumanAnimName::TRANS_CHANGE_1, HumanModel::PLAY_MODE_OF_ANIM, 0, 0.0f, 1.0f,
                                    m_StartArgs.morphFrames, NULL, 0)) {
        m_IsHeadPushed = false;
    } else {
        m_pNpc->m_pModel->StopArmAnim(m_StartArgs.morphFrames);
        m_pNpc->m_HeadCtrl.Push();
        m_pNpc->m_HeadCtrl.LookAtNothing(1);
        u32 sound = SE_ACT_CLOTHES_CMN_CHANGE;
        const s32 itemSound = Func5C5004(m_StartArgs.item);
        if (itemSound >= 0) {
            sound = itemSound;
        }
        m_pNpc->m_Audio.StartSound(sound);
        m_IsHeadPushed = true;
        HumanModel* model = m_pNpc->m_pModel;
        nn::math::MTX34 mtx;
        if (model->GetBoneMatrix(&mtx, model->m_BoneIndices[HumanModel::BONE_ROOT], false)) {
            SeadParticle::StartMatrix(PARTICLE_CHANGE, &mtx, 0);
        }
    }
    if (m_pNpc->Func7533C4() && !m_RequestUnknown4A8 && netgame::IsMultiPlayer()) {
        m_pNpc->vf_0x154();
        u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
        if (net != NULL) {
            // (the state and the item for the other players)
            net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
            net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
            net[8]++;
            m_Unknown552 = net[8];
            u32 item;
            std::memcpy(&item, &m_StartArgs.item, sizeof(item));
            net[9] = item;
            net[10] = item >> 8;
            net[11] = item >> 16;
            net[12] = item >> 24;
        }
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006E827C (name is ours)
void NpcAction::UpdateState17()
{
    HumanModel* model = m_pNpc->m_pModel;
    const u32 slot = GetMainAnimSlot(model);
    if (m_pNpc->m_pModel->m_AnimIds[GetMainAnimSlot(m_pNpc->m_pModel)] != HumanAnimName::TRANS_CHANGE_1) {
        return;
    }
    g3d::MorphSkeletalAnim* anim = &model->m_Anim.m_Anims[slot];
    if (anim->IsFinished()) {
        HumanModel* npcModel = m_pNpc->m_pModel;
        npcModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, m_StartArgs.morphFrames, NULL, 0);
        NpcHeadCtrl* head = &m_pNpc->m_HeadCtrl;
        if (head->m_pEnd - head->m_pBegin > 1) {
            head->m_pEnd--;
        }
        m_IsHeadPushed = false;
        m_IsInterruptible = true;
        return;
    }
    if (!anim->IsFramePassed(CHANGE_FRAME)) {
        return;
    }
    NpcModel* npcModel = m_pNpc->vf_0xFC();
    if (npcModel == NULL) {
        return;
    }
    const item::Kind kind = m_StartArgs.item.GetKind();
    if (kind == item::KIND_TOPS || kind == item::KIND_MY_DESIGN_TEXTURE) {
        npcModel->m_Item37C = SvFgName(m_StartArgs.item);
        m_pNpc->vf_0x140();
    }
}

// 0x006E8430 (name is ours)
bool NpcAction::MoveToPackedPosition(const u8* packed)
{
    AcNpc* npc = m_pNpc;
    const u16 waitAnimId = npc->m_Anims.waitId;
    HumanModel* model = npc->m_pModel;
    ssys::ma::Vec3 target;
    target.x = static_cast<f32>(static_cast<u32>(packed[0] + ((packed[1] & 0xF) << 8)));
    target.z = static_cast<f32>(static_cast<u32>((packed[1] >> 4) + (packed[2] << 4)));
    target.y = FdInfo::GetUnitOrBgHeight(target, FIELD_NAME_CURRENT);
    ssys::ma::Vec3 diff;
    sead::Vector3CalcCtr<f32>::sub(diff, target, *reinterpret_cast<const nn::math::VEC3*>(&npc->m_Position));
    diff.y = 0.0f;
    const f32 distanceSq = diff.x * diff.x + diff.z * diff.z;
    if (distanceSq <= 1.0f) {
        return true;
    }
    const u16 angle = math::Angle16::Atan2(diff.x, diff.z).value;
    const f32 distance = std::sqrt(distanceSq);
    m_Target = target;
    m_TargetAngle = static_cast<s16>(angle);
    m_TurnStep = g_Unknown9547DC;
    const f32 runSpeed = AcPlayer::GetStepSoundMaxSpeedEntry();
    const f32 range = FdInfo::UNIT_WORLD_SIZE_XF * 4.0f;
    const f32 walkSpeed = AcPlayer::Func651E94Entry();
    f32 rate = distance / range;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    // faster when the target is farther
    const f32 slowSpeed = walkSpeed * 0.5f;
    m_Param.speed = slowSpeed + (runSpeed - slowSpeed) * rate;
    m_Param.accel = PARAM_UNKNOWN_DC.accel;
    m_TurnDirection = 0;
    m_ArriveDistance = STAND_ARRIVE_DISTANCE;
    if (model->m_AnimIds[HumanModel::ANIM_SLOT_BODY] == waitAnimId) {
        StartMoveAnim();
    } else {
        UpdateMoveAnim();
    }
    return false;
}

// 0x006E85E0 (name is ours)
bool NpcAction::BeginState13()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_Args.turnStep;
    const u16 animId = m_Args.animId;
    const u32 flags = m_Args.unknown2D ? (HumanModel::PLAY_FLAG_SPEED | HumanModel::PLAY_FLAG_FRAME |
                                         HumanModel::PLAY_FLAG_PLAY_MODE | HumanModel::PLAY_FLAG_RESTART)
                                      : 0;
    m_pNpc->m_pModel->PlayAnim(animId, HumanModel::PLAY_MODE_OF_ANIM, flags, m_Args.frame, 1.0f, m_Args.morphFrames,
                               NULL, 0);
    if (static_cast<u32>(animId - HumanAnimName::ANIM_FD + 1) <= 19) {
        m_pNpc->m_pModel->StopArmAnim(m_Args.morphFrames);
    }
    if (m_pNpc->Func7533C4() && !m_RequestUnknown4A8) {
        u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
        if (net != NULL) {
            // (the state and the animation for the other players)
            net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
            net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
            net[8]++;
            m_Unknown552 = net[8];
            net[11] = animId;
            net[12] = (net[12] & ~3) | ((animId & 0x300) >> 8);
            net[9] = static_cast<u32>(m_Args.morphFrames);
            net[10] = static_cast<u32>(m_Args.frame);
        }
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006E8734 (name is ours)
void NpcAction::UpdateState13()
{
    HumanModel* model = m_pNpc->m_pModel;
    g3d::MorphSkeletalAnim* anim = &model->m_Anim.m_Anims[GetMainAnimSlot(model)];
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    if (anim->m_PlayMode == g3d::FrameController::PLAY_MODE_ONETIME) {
        if (anim->IsFinished()) {
            m_IsInterruptible = true;
        }
    } else if (anim->m_PlayMode == g3d::FrameController::PLAY_MODE_LOOP) {
        if (anim->IsFramePassed(0.0f)) {
            m_IsInterruptible = true;
        }
    }
}

// 0x006E87DC (name is ours)
void NpcAction::SetStartAngle(const s16* angle)
{
    m_StartArgs.angle = *angle;
    if (m_RequestState < STATE_NUM) {
        m_RequestArgs.angle = *angle;
    }
}

// 0x006E8808 (name is ours)
void NpcAction::EndState21()
{
    if (m_IsHeadPushed) {
        NpcHeadCtrl* head = &m_pNpc->m_HeadCtrl;
        if (head->m_pEnd - head->m_pBegin > 1) {
            head->m_pEnd--;
        }
        m_IsHeadPushed = false;
    }
}

// 0x006E8850 (name is ours)
void NpcAction::EndState26()
{
    m_IsKeepSpeed = false;
    m_pNpc->m_Flags.Set(AcNpc::FLAG_UNKNOWN_2, true);
    NpcModelBase* model = m_pNpc->vf_0xF4();
    if (model != NULL) {
        model->SetAmbientAndDiffuse(1.0f);
    }
    m_pNpc->m_Anims.steps[3].isEnabled = 0;
}

// 0x006E88A4 (name is ours)
void NpcAction::UpdateState6()
{
    if (m_SubState < 2) {
        (this->*s_SubStates[m_SubState])();
    }
}

// 0x006E88E8 (name is ours)
void NpcAction::SetStartTarget(const nn::math::VEC3* target)
{
    m_StartArgs.target = *target;
    if (m_RequestState < STATE_NUM) {
        m_RequestArgs.target = *target;
    }
    if (!m_pNpc->Func7533C4() || m_RequestUnknown4A8) {
        return;
    }
    u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
    if (net == NULL) {
        return;
    }
    const u8 state = m_State;
    if (state == 1 || state == 2 || state == 3 || state == 5 || state == 6 || state == 7 || state == 8 || state == 9 ||
        state == 10 || state == 11) {
        // (the state and the target packed into three bytes for the other players)
        net[7] = (net[7] & ~0x3F) | (state & 0x3F);
        net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
        u8* packed = &net[9];
        const u32 x = static_cast<u32>(m_StartArgs.target.x);
        const u32 z = static_cast<u32>(m_StartArgs.target.z);
        packed[0] = x;
        packed[1] = (packed[1] & ~0xF) | ((x & 0xF00) >> 8);
        packed[1] = (packed[1] & ~0xF0) | (z << 4);
        packed[2] = z >> 4;
    }
}

// 0x006E8A14 (name is ours)
bool NpcAction::TurnOrCall(BeginFunc func)
{
    s16 angle = 0;
    SyncNetTarget();
    if (m_pNpc->IsFacing(&angle, &m_Args.target, &g_Unknown94E7AC)) {
        (this->*func)();
        m_SubState = 1;
    } else {
        m_StartArgs.angle = angle;
        if (m_RequestState < STATE_NUM) {
            m_RequestArgs.angle = angle;
        }
        m_TargetAngle = angle;
        BeginTurn();
        m_SubState = 0;
    }
    return true;
}

// 0x006E8ACC (name is ours)
void NpcAction::TurnThenCall(BeginFunc func)
{
    const u16 turnAnimId = m_pNpc->m_Anims.moveIds[0];
    m_TargetAngle = m_StartArgs.angle;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    s16 diff = static_cast<s16>(m_TargetAngle - m_pNpc->m_Rotation.y.value);
    if (diff < 0) {
        diff = -diff;
    }
    if (g_Unknown94E7AC > diff) {
        (this->*func)();
        m_SubState = 1;
        return;
    }
    HumanModel* model = m_pNpc->m_pModel;
    if (model->m_AnimIds[HumanModel::ANIM_SLOT_BODY] != turnAnimId) {
        model->PlayAnim(turnAnimId, 1, 0, 0.0f, 1.0f, m_Args.morphFrames, NULL, 0);
        m_IsInterruptible = false;
        m_SubState = 0;
    }
}

// 0x006E8BD0 (name is ours)
void NpcAction::EndState25()
{
    m_pNpc->m_Flags.Set(AcNpc::FLAG_UNKNOWN_2, false);
    m_pNpc->m_Flags.Set(AcNpc::FLAG_DRAW, false);
    m_IsKeepSpeed = false;
    NpcModelBase* model = m_pNpc->vf_0xF4();
    if (model != NULL) {
        model->SetAmbientAndDiffuse(0.0f);
    }
    m_pNpc->m_Anims.steps[3].isEnabled = 0;
}

// 0x006E8C3C (name is ours)
bool NpcAction::BeginState21()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    m_TurnDirection = m_StartArgs.turnDirection;
    m_ArriveDistance = m_StartArgs.arriveDistance;
    if (!m_pNpc->m_pModel->PlayAnim(HumanAnimName::TRANS_CHANGE_1, HumanModel::PLAY_MODE_OF_ANIM, 0, 0.0f, 1.0f,
                                    m_StartArgs.morphFrames, NULL, 0)) {
        m_IsHeadPushed = false;
    } else {
        m_pNpc->m_pModel->StopArmAnim(m_StartArgs.morphFrames);
        m_pNpc->m_HeadCtrl.Push();
        m_pNpc->m_HeadCtrl.LookAtNothing(1);
        m_pNpc->m_Audio.StartSound(SE_ACT_CLOTHES_CMN_CHANGE);
        m_IsHeadPushed = true;
        HumanModel* model = m_pNpc->m_pModel;
        nn::math::MTX34 mtx;
        if (model->GetBoneMatrix(&mtx, model->m_BoneIndices[HumanModel::BONE_ROOT], false)) {
            SeadParticle::StartMatrix(PARTICLE_CHANGE, &mtx, 0);
        }
    }
    if (m_pNpc->Func7533C4() && !m_RequestUnknown4A8) {
        u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
        if (net != NULL) {
            net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
            net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
            net[8]++;
            m_Unknown552 = net[8];
            net[9] = (net[9] & ~1) | (m_StartArgs.hasAccessory & 1);
        }
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006E8DE4 (name is ours)
void NpcAction::UpdateState21()
{
    HumanModel* model = m_pNpc->m_pModel;
    const u32 slot = GetMainAnimSlot(model);
    if (m_pNpc->m_pModel->m_AnimIds[GetMainAnimSlot(m_pNpc->m_pModel)] != HumanAnimName::TRANS_CHANGE_1) {
        return;
    }
    if (!model->m_Anim.m_Anims[slot].IsFramePassed(CHANGE_FRAME)) {
        return;
    }
    NpcModel* npcModel = m_pNpc->vf_0xFC();
    if (npcModel == NULL) {
        return;
    }
    const s8 hasAccessory = m_StartArgs.hasAccessory;
    if (npcModel->m_Accessory.HasAccessory() == hasAccessory) {
        return;
    }
    if (hasAccessory) {
        BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
        const u8 kind =
            mgr->m_LoadFlags.Test(BsNpcMgr::LOAD_ACCESSORY) ? mgr->m_AccessoryKind : NpcAccessoryModel::STATE_NONE;
        if (kind != NpcAccessoryModel::STATE_NONE) {
            npcModel->SetupAccessory(kind, &m_pNpc->m_Info);
        }
    } else {
        npcModel->FinalizeAccessory();
    }
    // (the model is new: the animation goes on from the frame of the change)
    npcModel->PlayAnim(HumanAnimName::TRANS_CHANGE_1, HumanModel::PLAY_MODE_OF_ANIM, 0, CHANGE_FRAME, 1.0f, 0.0f, NULL, 0);
}

// 0x006E8F7C (name is ours)
void NpcAction::Update2State21()
{
    HumanModel* model = m_pNpc->m_pModel;
    const u32 slot = GetMainAnimSlot(model);
    if (m_pNpc->m_pModel->m_AnimIds[GetMainAnimSlot(m_pNpc->m_pModel)] != HumanAnimName::TRANS_CHANGE_1) {
        return;
    }
    if (!model->m_Anim.m_Anims[slot].IsFinished()) {
        return;
    }
    m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, m_StartArgs.morphFrames, NULL, 0);
    NpcHeadCtrl* head = &m_pNpc->m_HeadCtrl;
    if (head->m_pEnd - head->m_pBegin > 1) {
        head->m_pEnd--;
    }
    m_IsHeadPushed = false;
    m_IsInterruptible = true;
}

// 0x006E90B0 (name is ours)
void NpcAction::ApplyNetState(const u8* net)
{
    const u8* data = &net[9];
    if (m_Unknown552 != net[8]) {
        m_Unknown552 = net[8];
        const u8 priority = net[7] >> 6;
        switch (net[7] & 0x3F) {
        case 0: {
            const s16 angle = 0;
            const s16 turnStep = 0;
            SetRequest(0, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, g_Unknown8816A4, &angle, &turnStep, false,
                       &PARAM_STOP);
            break;
        }
        case 1:
        case 8: {
            ssys::ma::Vec3 target;
            UnpackPosition(&target, data);
            s_RequestParam.speed = m_MoveSpeeds[0];
            s_RequestParam.accel = m_MoveSpeeds[0] * MOVE_ACCEL_RATE;
            const s16 angle = 0;
            SetRequest(net[7] & 0x3F, priority, &target, ARRIVE_DISTANCES[0], MOVE_MORPH_FRAMES, &angle,
                       &g_Unknown9547DC, false, &s_RequestParam);
            break;
        }
        case 2:
        case 9: {
            ssys::ma::Vec3 target;
            UnpackPosition(&target, data);
            s_RequestParam.speed = m_MoveSpeeds[1];
            s_RequestParam.accel = m_MoveSpeeds[1] * MOVE_ACCEL_RATE;
            const s16 angle = 0;
            SetRequest(net[7] & 0x3F, priority, &target, ARRIVE_DISTANCES[1], MOVE_MORPH_FRAMES, &angle,
                       &g_Unknown9547DE, false, &s_RequestParam);
            break;
        }
        case 3: {
            ssys::ma::Vec3 target;
            UnpackPosition(&target, data);
            s_RequestParam.speed = m_MoveSpeeds[2];
            s_RequestParam.accel = m_MoveSpeeds[2] * MOVE_ACCEL_RATE;
            const s16 angle = 0;
            SetRequest(3, priority, &target, ARRIVE_DISTANCES[2], MOVE_MORPH_FRAMES, &angle, &g_Unknown9547E0, false,
                       &s_RequestParam);
            break;
        }
        case 4: {
            const s16 angle = data[0] << 8;
            s16 turnStep = data[1] << 4;
            if (turnStep & 0x800) {
                turnStep = static_cast<s16>(turnStep | 0xF000);
            }
            SetRequest(4, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, g_Unknown8816A4, &angle, &turnStep, false,
                       &PARAM_STOP);
            break;
        }
        case 10: {
            ssys::ma::Vec3 target;
            UnpackPosition(&target, data);
            const s16 angle = 0;
            SetRequest(10, priority, &target, ARRIVE_DISTANCES[2], g_Unknown8816A4, &angle, &g_Unknown9547E0, false,
                       &PARAM_STOP);
            break;
        }
        case 12: {
            const u8 value = data[0];
            const s16 angle = 0;
            const s16 turnStep = 0;
            if (SetRequest(12, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, g_Unknown8816A4, &angle, &turnStep, false,
                           &PARAM_STOP)) {
                m_RequestArgs.unknown25 = value;
            }
            break;
        }
        case 13:
        case 14: {
            const u16 animId = data[2] + ((data[3] & 3) << 8);
            const f32 frame = static_cast<f32>(static_cast<u32>(data[1]));
            const f32 morphFrames = static_cast<f32>(static_cast<u32>(data[0]));
            const s16 angle = 0;
            const s16 turnStep = 0;
            if (SetRequest(net[7] & 0x3F, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, morphFrames, &angle, &turnStep,
                           false, &PARAM_STOP)) {
                m_RequestArgs.animId = animId;
                m_RequestArgs.frame = frame;
                m_RequestArgs.unknown2C = 2;
                m_RequestArgs.unknown2D = 0;
            }
            break;
        }
        case 17:
        case 18: {
            const SvFgName item(static_cast<u32>(data[0] + (data[1] << 8) + (data[2] << 16) + (data[3] << 24)));
            const s16 angle = 0;
            const s16 turnStep = 0;
            if (SetRequest(net[7] & 0x3F, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle,
                           &turnStep, false, &PARAM_STOP)) {
                m_RequestArgs.item = item;
            }
            break;
        }
        case 19: {
            const s8 isPkn = data[0] & 1;
            const s16 angle = 0;
            const s16 turnStep = 0;
            if (SetRequest(19, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle, &turnStep, false,
                           &PARAM_STOP)) {
                m_RequestArgs.isOtherModel = isPkn;
            }
            break;
        }
        case 21: {
            const s8 hasAccessory = data[0] & 1;
            const s16 angle = 0;
            const s16 turnStep = 0;
            if (SetRequest(21, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle, &turnStep, false,
                           &PARAM_STOP)) {
                m_RequestArgs.hasAccessory = hasAccessory;
            }
            break;
        }
        case 22: {
            const s16 angle = 0;
            const s16 turnStep = 0;
            SetRequest(22, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle, &turnStep, false,
                       &PARAM_STOP);
            break;
        }
        case 27: {
            const s16 angle = 0;
            const s16 turnStep = 0;
            SetRequest(27, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, 0.0f, &angle, &turnStep, false,
                       &PARAM_UNKNOWN_CC);
            break;
        }
        default:
            break;
        }
        return;
    }
    // the same request: only the target or the angle changes
    switch (net[7] & 0x3F) {
    case 1:
    case 2:
    case 3:
    case 8:
    case 9:
    case 10: {
        ssys::ma::Vec3 target;
        UnpackPosition(&target, data);
        SetStartTarget(&target);
        break;
    }
    case 4: {
        const u8 priority = net[7] >> 6;
        const s16 angle = data[0] << 8;
        s16 turnStep = data[1] << 4;
        if (turnStep & 0x800) {
            turnStep = static_cast<s16>(turnStep | 0xF000);
        }
        SetRequest(4, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, g_Unknown8816A4, &angle, &turnStep, false,
                   &PARAM_STOP);
        break;
    }
    default:
        break;
    }
}

// 0x006E9B74 (name is ours)
bool NpcAction::BeginState26()
{
    if (BsStrcMgr::s_InitState != BsStrcMgr::INIT_STATE_READY || BsStrcMgr::s_pInstance == NULL) {
        return true;
    }
    AcStrc* strc =
        BsStrcMgr::s_pInstance->FindNearestStrc(reinterpret_cast<const nn::math::VEC3*>(&m_pNpc->m_Position));
    if (strc == NULL) {
        return true;
    }
    ssys::ma::Vec3 door = *Func150428(strc);
    f32 targetZ = door.z;
    strc->vf_0x7C(0, 4);
    door.z += FdInfo::UNIT_WORLD_SIZE_HALF_XF;
    targetZ += FdInfo::UNIT_WORLD_SIZE_XF * 1.5f;
    m_pNpc->m_Flags.Set(AcNpc::FLAG_UNKNOWN_2, false);
    m_pNpc->m_Flags.Set(AcNpc::FLAG_DRAW, true);
    math::Angle16 angle;
    angle.value = 0;
    m_pNpc->vf_0xB8(11, &door, angle);
    Reset();
    m_Target.x = door.x;
    m_Target.y = door.y;
    m_Target.z = targetZ;
    UpdateTargetAngle(m_pNpc);
    m_TurnStep = m_Args.turnStep;
    m_Param = PARAM_UNKNOWN_D4;
    m_ArriveDistance = m_Args.arriveDistance;
    m_IsKeepSpeed = true;
    const u16 animId = m_Args.animId;
    m_pNpc->m_pModel->PlayAnim(animId, HumanModel::PLAY_MODE_OF_ANIM, 0, 0.0f, 1.0f, 0.0f, NULL, 0);
    if (animId == HumanAnimName::DOOR_OUT_1) {
        m_pNpc->m_Anims.steps[3] = g_UnknownA843A8[3];
    } else if (animId == HumanAnimName::NODOOR_OUT_1) {
        m_pNpc->m_Anims.steps[3] = g_UnknownA843A8[4];
    }
    m_IsInterruptible = false;
    NpcModelBase* model = m_pNpc->vf_0xF4();
    if (model != NULL) {
        model->SetAmbientAndDiffuse(0.0f);
    }
    return true;
}

// 0x006E9DBC (name is ours)
void NpcAction::UpdateState26()
{
    m_TurnStep = m_StartArgs.turnStep;
    g3d::MorphSkeletalAnim* anim = &m_pNpc->m_pModel->m_Anim.m_Anims[HumanModel::ANIM_SLOT_BODY];
    UpdateTargetAngle(m_pNpc);
    if (IsArrived(m_pNpc) && (anim->m_PlayMode == g3d::FrameController::PLAY_MODE_LOOP || anim->IsFinished())) {
        m_IsKeepSpeed = false;
        m_pNpc->m_Flags.Set(AcNpc::FLAG_UNKNOWN_2, true);
        m_IsInterruptible = true;
    }
    NpcModelBase* model = m_pNpc->vf_0xF4();
    if (model == NULL) {
        return;
    }
    // (the NPC comes out of the dark of the door)
    const f32 frame = anim->GetFrame();
    const f32 start = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_0[0]);
    const f32 end = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_0[1]);
    f32 brightness = 1.0f;
    if (frame < start) {
        brightness = 0.0f;
    } else if (end > frame) {
        brightness = (frame - start) / (end - start);
    }
    model->SetAmbientAndDiffuse(brightness);
}

// 0x006E9EE8 (name is ours)
void NpcAction::EndState27()
{
    // empty (in the original too)
}

// 0x006EA294 (name is ours)
bool NpcAction::BeginState25()
{
    if (BsStrcMgr::s_InitState != BsStrcMgr::INIT_STATE_READY || BsStrcMgr::s_pInstance == NULL) {
        return true;
    }
    AcStrc* strc =
        BsStrcMgr::s_pInstance->FindNearestStrc(reinterpret_cast<const nn::math::VEC3*>(&m_pNpc->m_Position));
    if (strc == NULL) {
        return true;
    }
    ssys::ma::Vec3 door = *Func150428(strc);
    strc->vf_0x7C(1, 4);
    door.z += FdInfo::UNIT_WORLD_SIZE_HALF_XF;
    m_pNpc->m_Flags.Set(AcNpc::FLAG_UNKNOWN_2, false);
    Reset();
    m_Target = door;
    UpdateTargetAngle(m_pNpc);
    m_TurnStep = m_Args.turnStep;
    m_Param = PARAM_UNKNOWN_CC;
    m_ArriveDistance = m_Args.arriveDistance;
    m_IsKeepSpeed = true;
    const u16 animId = m_Args.animId;
    m_pNpc->m_pModel->PlayAnim(animId, HumanModel::PLAY_MODE_OF_ANIM, 0, 0.0f, 1.0f, m_Args.morphFrames, NULL, 0);
    if (animId == HumanAnimName::DOOR_IN_1) {
        m_pNpc->m_Anims.steps[3] = g_UnknownA843A8[0];
    } else if (animId == HumanAnimName::DOOR_IN_2) {
        m_pNpc->m_Anims.steps[3] = g_UnknownA843A8[1];
    } else if (animId == HumanAnimName::NODOOR_IN_1) {
        m_pNpc->m_Anims.steps[3] = g_UnknownA843A8[2];
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006EA484 (name is ours)
void NpcAction::UpdateState25()
{
    m_TurnStep = m_StartArgs.turnStep;
    g3d::MorphSkeletalAnim* anim = &m_pNpc->m_pModel->m_Anim.m_Anims[HumanModel::ANIM_SLOT_BODY];
    UpdateTargetAngle(m_pNpc);
    if (IsArrived(m_pNpc) && (anim->m_PlayMode == g3d::FrameController::PLAY_MODE_LOOP || anim->IsFinished())) {
        m_IsKeepSpeed = false;
        m_pNpc->m_Flags.Set(AcNpc::FLAG_UNKNOWN_2, false);
        m_pNpc->m_Flags.Set(AcNpc::FLAG_DRAW, false);
        m_IsInterruptible = true;
    }
    NpcModelBase* model = m_pNpc->vf_0xF4();
    if (model == NULL) {
        return;
    }
    // (the NPC goes into the dark of the door)
    const f32 frame = anim->GetFrame();
    const f32 start = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_0[0]);
    const f32 end = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_0[1]);
    f32 brightness = 0.0f;
    if (frame < start) {
        brightness = 1.0f;
    } else if (end > frame) {
        brightness = (end - frame) / (end - start);
    }
    model->SetAmbientAndDiffuse(brightness);
}

// 0x006E9EEC (name is ours)
void NpcAction::UpdateMoveAnim()
{
    const f32 slowSpeed = m_MoveSpeeds[0];
    f32 middleSpeed = m_MoveSpeeds[1];
    const f32 middleMax = middleSpeed;
    const u16 slowAnimId = m_pNpc->m_Anims.moveIds[0];
    HumanModel* model = m_pNpc->m_pModel;
    const u16 middleAnimId = m_pNpc->m_Anims.moveIds[1];
    u16 animId = m_pNpc->m_Anims.moveIds[2];
    const u16 current = model->m_AnimIds[HumanModel::ANIM_SLOT_BODY];
    f32 slowMax = slowSpeed;
    bool isMoving = false;
    const f32 fastSpeed = m_MoveSpeeds[2];
    const f32 speed = m_Param.speed;
    // (the speeds of a change are a bit apart, so that the animation does not change back and forth)
    if (current == slowAnimId) {
        slowMax = slowSpeed * 1.1f;
        isMoving = true;
    } else if (current == middleAnimId) {
        slowMax = slowSpeed * 0.9f;
        middleSpeed *= 1.1f;
        isMoving = true;
    } else if (current == animId) {
        middleSpeed *= 0.9f;
        isMoving = true;
    }
    if (speed < slowMax) {
        animId = slowAnimId;
    } else if (speed < middleSpeed) {
        animId = middleAnimId;
    }
    if (current != animId) {
        f32 frame = 0.0f;
        if (isMoving) {
            frame = model->GetAnimFrame(HumanModel::ANIM_SLOT_BODY);
        }
        model->PlayAnim(animId, HumanModel::PLAY_MODE_OF_ANIM, 0, frame, 1.0f, m_Args.morphFrames, NULL, 0);
    }
    f32 rate;
    if (animId == slowAnimId) {
        if (slowSpeed * 0.8f <= speed) {
            rate = 1.0f;
        } else {
            rate = speed / slowSpeed;
        }
    } else if (animId == middleAnimId) {
        if (speed >= middleMax) {
            return;
        }
        rate = m_MoveSpeeds[4] + (1.0f - m_MoveSpeeds[4]) * ((speed - slowSpeed) * 1.25f / (middleMax - slowSpeed));
    } else {
        if (!(speed > fastSpeed)) {
            return;
        }
        rate = speed / AcPlayer::GetStepSoundMaxSpeedEntry();
        if (rate > m_MoveSpeeds[3]) {
            rate = m_MoveSpeeds[3];
        }
    }
    model->SetAnimSpeed(HumanModel::ANIM_SLOT_BODY, rate);
}

// 0x006EA0AC (name is ours)
bool NpcAction::BeginState12()
{
    u8 emoticon = m_Args.unknown25;
    Reset();
    if (emoticon > EmoticonAction::EMOTICON_NUM) {
        emoticon = 0;
    }
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_Emoticon.Start(emoticon, m_pNpc->m_Anims.waitId);
    if (m_pNpc->Func7533C4() && !m_RequestUnknown4A8) {
        u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
        if (net != NULL) {
            net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
            net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
            net[8]++;
            m_Unknown552 = net[8];
            net[9] = emoticon;
        }
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006EA16C (name is ours)
void NpcAction::UpdateState12()
{
    m_Emoticon.Update();
    if (m_Emoticon.m_State == 0) {
        m_IsInterruptible = true;
    }
}

// 0x0026AB90 (name is ours; in the code of EmoticonAction, it falls into Effects::FadeAll)
void NpcAction::EndState12()
{
    m_Emoticon.m_Effects.FadeAll();
}

// 0x00269248 (name is ours; in the code of EmoticonAction, it falls into EmoticonAction::SetModel)
void NpcAction::Initialize(AcNpc* npc)
{
    m_pNpc = npc;
    Reset();
    m_RequestState = 0;
    m_RequestPriority = 0;
    m_RequestUnknown4A8 = m_Unknown554;
    m_RequestArgs.Clear();
    m_RequestArgs.angle = npc->m_PrevRotation.y.value;
    m_Args = m_RequestArgs;
    m_StartArgs = m_Args;
    ChangeState(0, 0);
    m_Emoticon.SetModel(npc->m_pModel);
}

// 0x006EA208 (name is ours)
void NpcAction::UpdateState7()
{
    if (m_SubState < 2) {
        (this->*s_SubStates[m_SubState])();
    }
}

// 0x006EA250 (name is ours)
void NpcAction::UpdateState5()
{
    if (m_SubState < 2) {
        (this->*s_SubStates[m_SubState])();
    }
}

// 0x006EA5C8 (name is ours)
bool NpcAction::BeginState27()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    if (m_pNpc->Func7533C4() && !m_RequestUnknown4A8) {
        u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
        if (net != NULL) {
            net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
            net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
            net[8]++;
            m_Unknown552 = net[8];
        }
    }
    m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, 0.0f, NULL, 0);
    m_IsInterruptible = false;
    return true;
}

// 0x006EA6A4 (name is ours)
void NpcAction::UpdateState27()
{
    if (!m_pNpc->Func7533C4()) {
        m_pNpc->ApplyNetRecord();
    }
    m_IsInterruptible = true;
}

// 0x006EA86C (name is ours)
bool NpcAction::BeginState24()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    m_TurnDirection = m_StartArgs.turnDirection;
    m_ArriveDistance = m_StartArgs.arriveDistance;
    m_pNpc->m_pModel->PlayAnim(HumanAnimName::HANDTOOL_EAT_1, HumanModel::PLAY_MODE_OF_ANIM, 0, 0.0f, 1.0f,
                               m_StartArgs.morphFrames, NULL, 0);
    m_pNpc->m_Audio.StartSound(SE_ACT_EAT_SOFT);
    if (m_pNpc->Func7533C4() && !m_RequestUnknown4A8) {
        u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
        if (net != NULL) {
            net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
            net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
            net[8]++;
            m_Unknown552 = net[8];
        }
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006EA984 (name is ours)
void NpcAction::UpdateState24()
{
    HumanModel* model = m_pNpc->m_pModel;
    const f32 frame = model->GetAnimFrame(HumanModel::ANIM_SLOT_BODY);
    if (model->IsAnimFramePassed(EAT_PARTICLE_FRAME, HumanModel::ANIM_SLOT_BODY)) {
        nn::math::MTX34 mtx;
        if (model->GetBoneMatrix(&mtx, model->m_BoneIndices[HumanModel::BONE_FEEL], false)) {
            ssys::ma::RotateY(&mtx, math::Angle16::Make(static_cast<u16>(0x8000)));
            SeadParticle::StartMatrix(PARTICLE_CGU_PLY_MENU_EAT, &mtx, 0);
        }
    }
    if (frame >= EAT_SHRINK_FRAME) {
        NpcModel* npcModel = m_pNpc->vf_0xFC();
        if (npcModel != NULL) {
            const SvFgName* tool = GetShownTool(npcModel);
            if (!tool->IsEmpty()) {
                if (frame >= EAT_GONE_FRAME) {
                    // (the tool shrinks to nothing)
                    const f32 t = (frame - EAT_GONE_FRAME) * (1.0f / 11.0f);
                    const f32 scale = (1.0f - t) * 0.8f;
                    ToolBank* bank = npcModel->GetToolBank();
                    if (bank != NULL) {
                        static_cast<ExchangeModelBankBase*>(bank)->unknown = scale;
                    }
                    if (t >= 1.0f) {
                        npcModel->m_Item380 = SvFgName(SvFgName::s_Empty);
                        if (m_pNpc->Func7533C4()) {
                            m_pNpc->vf_0x160();
                        }
                    }
                } else {
                    const f32 t = (frame - EAT_SHRINK_FRAME) * (1.0f / 13.0f);
                    const f32 scale = 0.8f + (1.0f - t) * 0.2f;
                    ToolBank* bank = npcModel->GetToolBank();
                    if (bank != NULL) {
                        static_cast<ExchangeModelBankBase*>(bank)->unknown = scale;
                    }
                }
            }
        }
    }
    if (model->m_Anim.m_Anims[HumanModel::ANIM_SLOT_BODY].IsFinished()) {
        m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, m_Args.morphFrames, NULL, 0);
        m_IsInterruptible = true;
    }
}

// 0x006EABF4 (name is ours)
bool NpcAction::BeginState11()
{
    return TurnOrCall(s_BeginWalk2);
}

// 0x006EAC04 (name is ours)
void NpcAction::UpdateState11()
{
    if (m_SubState < 2) {
        (this->*s_SubStates11[m_SubState])();
    }
    UpdateMoveAnim2();
}

// 0x006EAC58 (name is ours)
void NpcAction::SubState11Walk()
{
    s16 angle = 0;
    m_Target = m_StartArgs.target;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    UpdateTargetAngle(m_pNpc);
    if (IsArrived(m_pNpc)) {
        m_IsInterruptible = true;
        m_SubState = 2;
        return;
    }
    if (m_pNpc->IsFacing(&angle, &m_Target, &g_Unknown94E7AC)) {
        return;
    }
    // (turned away: the NPC turns again)
    m_StartArgs.angle = angle;
    if (m_RequestState < STATE_NUM) {
        m_RequestArgs.angle = angle;
    }
    m_TargetAngle = angle;
    BeginTurn();
    m_SubState = 0;
    TurnThenCall(s_BeginWalk2);
}

// 0x006EAD50 (name is ours)
void NpcAction::SubState11Turn()
{
    TurnThenCall(s_BeginWalk2);
}

// 0x006EAD60 (name is ours)
bool NpcAction::BeginWalk()
{
    m_Target = m_Args.target;
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_Args.turnStep;
    m_Param = m_Args.moveParam;
    m_TurnDirection = m_Args.turnDirection;
    m_ArriveDistance = m_Args.arriveDistance;
    StartMoveAnim();
    m_IsInterruptible = false;
    return true;
}

// 0x006EADD0 (name is ours)
void NpcAction::SubState1()
{
    UpdateWalk();
}

// 0x006EADD4 (name is ours)
void NpcAction::UpdateWalk()
{
    if (!m_pNpc->Func7533C4() && reinterpret_cast<u8*>(m_pNpc->m_pNetRecord) != NULL) {
        FollowNetPosition(reinterpret_cast<u8*>(m_pNpc->m_pNetRecord));
        return;
    }
    m_Target = m_StartArgs.target;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    UpdateMoveAnim();
    UpdateTargetAngle(m_pNpc);
    if (IsArrived(m_pNpc)) {
        m_IsInterruptible = true;
    }
}

// 0x006EAE68 (name is ours)
void NpcAction::UpdateLate()
{
    m_Emoticon.m_Effects.Update(m_Emoticon.m_pModel);
    if (m_pState != NULL && m_pState->update2 != NULL) {
        (this->*m_pState->update2)();
    }
}

// 0x006EAECC (name is ours)
bool NpcAction::RequestState16(u8 priority, u16 animId, const nn::math::VEC3* target, f32 arriveDistance, f32 frame,
                               f32 morphFrames, const Param* moveParam, u8 unknown2C)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    if (!SetRequest(16, priority, target, arriveDistance, morphFrames, &angle, &turnStep, false, moveParam)) {
        return false;
    }
    m_RequestArgs.animId = animId;
    m_RequestArgs.frame = frame;
    m_RequestArgs.unknown2C = unknown2C;
    return true;
}

// 0x006EAF44 (name is ours)
bool NpcAction::BeginTurn()
{
    Reset();
    m_TargetAngle = m_Args.angle;
    m_TurnStep = m_Args.turnStep;
    m_TurnDirection = m_Args.turnDirection;
    m_pNpc->m_PrevRotation.y = m_pNpc->m_Rotation.y;
    if (static_cast<s16>(m_pNpc->m_Rotation.y.value) != m_TargetAngle) {
        m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.moveIds[0], 1, 0, 0.0f, 1.0f, m_Args.morphFrames, NULL, 0);
        m_IsInterruptible = false;
    } else {
        m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, m_Args.morphFrames, NULL, 0);
        m_IsInterruptible = true;
    }
    return true;
}

// 0x006EB020 (name is ours)
bool NpcAction::BeginState22()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    m_TurnDirection = m_StartArgs.turnDirection;
    m_ArriveDistance = m_StartArgs.arriveDistance;
    m_pNpc->m_pModel->PlayAnim(HumanAnimName::CRACKER_SETOFF_1, HumanModel::PLAY_MODE_OF_ANIM, 0, 0.0f, 1.0f,
                               m_StartArgs.morphFrames, NULL, 0);
    if (m_pNpc->Func7533C4() && !m_RequestUnknown4A8) {
        u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
        if (net != NULL) {
            net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
            net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
            net[8]++;
            m_Unknown552 = net[8];
        }
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006EB11C (name is ours)
void NpcAction::UpdateState22()
{
    HumanModel* model = m_pNpc->m_pModel;
    if (model->IsAnimFramePassed(CRACKER_SOUND_FRAME, HumanModel::ANIM_SLOT_BODY)) {
        m_pNpc->m_Audio.StartSound(SE_ACT_CRACKER_SHOOT);
    }
    if (model->IsAnimFramePassed(CRACKER_SHOOT_FRAME, HumanModel::ANIM_SLOT_BODY)) {
        NpcModel* npcModel = m_pNpc->vf_0xFC();
        if (npcModel != NULL) {
            ToolBank* bank = npcModel->GetToolBank();
            ssys::ma::Vec3 position;
            if (bank != NULL && bank->GetBonePosition(&position, bank->m_EffectBoneIndex, true)) {
                math::Angle16Vec3 rotation;
                rotation.x.value = 0;
                rotation.z.value = 0;
                rotation.y = m_pNpc->m_Rotation.y;
                SeadParticle::Start(PARTICLE_CGU_ITM_CRACKER, &position, &rotation, &VEC3_ONE, true, 0);
            }
            // (the party popper is gone)
            npcModel->PlayToolAnim(&SvFgName::s_Empty, true, false, 0.0f, false);
            npcModel->m_Item380 = SvFgName(SvFgName::s_Empty);
            bank = npcModel->GetToolBank();
            if (bank != NULL) {
                static_cast<ExchangeModelBankBase*>(bank)->unknown = 0.0f;
            }
        }
        if (m_pNpc->Func7533C4()) {
            m_pNpc->vf_0x15C();
        }
    }
    if (model->m_Anim.m_Anims[HumanModel::ANIM_SLOT_BODY].IsFinished()) {
        m_IsInterruptible = true;
    }
}

// 0x006EB2A8 (name is ours)
bool NpcAction::BeginState9()
{
    return TurnOrCall(s_BeginWalk);
}

// 0x006EB2B8 (name is ours)
void NpcAction::UpdateState9()
{
    if (m_SubState < 2) {
        (this->*s_SubStates9[m_SubState])();
    }
}

// 0x006EB2FC (name is ours)
bool NpcAction::RequestState17(u8 priority, const SvFgName* item)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    if (!SetRequest(17, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle, &turnStep, false,
                    &PARAM_STOP)) {
        return false;
    }
    m_RequestArgs.item = *item;
    return true;
}

// 0x006EB384 (name is ours)
bool NpcAction::RequestState13(u8 priority, u16 animId, f32 frame, f32 morphFrames, u8 unknown2C, u8 unknown2D)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    if (!SetRequest(13, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, morphFrames, &angle, &turnStep, false, &PARAM_STOP)) {
        return false;
    }
    m_RequestArgs.animId = animId;
    m_RequestArgs.frame = frame;
    m_RequestArgs.unknown2C = unknown2C;
    m_RequestArgs.unknown2D = unknown2D;
    return true;
}

// 0x006EB418 (name is ours)
void NpcAction::EndState28()
{
    if (m_IsHeadPushed) {
        NpcHeadCtrl* head = &m_pNpc->m_HeadCtrl;
        if (head->m_pEnd - head->m_pBegin > 1) {
            head->m_pEnd--;
        }
        m_IsHeadPushed = false;
    }
}

// 0x006EB460 (name is ours)
bool NpcAction::BeginState10()
{
    return TurnOrCall(s_BeginWalk);
}

// 0x006EB470 (name is ours)
void NpcAction::UpdateState10()
{
    if (m_SubState < 2) {
        (this->*s_SubStates10[m_SubState])();
    }
}

// 0x006EB4B4 (name is ours)
bool NpcAction::BeginWalk2()
{
    m_Target = m_Args.target;
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_Args.turnStep;
    m_Param = m_Args.moveParam;
    m_TurnDirection = m_Args.turnDirection;
    m_ArriveDistance = m_Args.arriveDistance;
    UpdateMoveAnim2();
    m_pNpc->Func7533C4();
    m_IsInterruptible = false;
    return true;
}

// 0x006EB52C (name is ours)
void NpcAction::StartMoveAnim()
{
    const f32 speed = m_Param.speed;
    HumanModel* model = m_pNpc->m_pModel;
    const f32 slowSpeed = m_MoveSpeeds[0];
    const f32 middleSpeed = m_MoveSpeeds[1];
    const f32 fastSpeed = m_MoveSpeeds[2];
    u16 animId = m_pNpc->m_Anims.moveIds[2];
    const u16 slowAnimId = m_pNpc->m_Anims.moveIds[0];
    const u16 middleAnimId = m_pNpc->m_Anims.moveIds[1];
    if (speed <= slowSpeed) {
        animId = slowAnimId;
    } else if (speed <= middleSpeed) {
        animId = middleAnimId;
    }
    if (model->m_AnimIds[HumanModel::ANIM_SLOT_BODY] != animId) {
        model->PlayAnim(animId, HumanModel::PLAY_MODE_OF_ANIM, 0, 0.0f, 1.0f, m_Args.morphFrames, NULL, 0);
    }
    f32 rate;
    if (animId == slowAnimId) {
        if (slowSpeed * 0.8f <= speed) {
            rate = 1.0f;
        } else {
            rate = 0.5f + (speed / slowSpeed) * 0.375f;
        }
    } else if (animId == middleAnimId) {
        if (speed >= middleSpeed) {
            return;
        }
        rate = m_MoveSpeeds[4] + (1.0f - m_MoveSpeeds[4]) * ((speed - slowSpeed) * 1.25f / (middleSpeed - slowSpeed));
    } else {
        if (!(speed > fastSpeed)) {
            return;
        }
        rate = speed / AcPlayer::GetStepSoundMaxSpeedEntry();
        if (rate > m_MoveSpeeds[3]) {
            rate = m_MoveSpeeds[3];
        }
    }
    model->SetAnimSpeed(HumanModel::ANIM_SLOT_BODY, rate);
}

// 0x006EB698 (name is ours)
void NpcAction::SubState9Walk()
{
    const BeginFunc func = s_BeginWalk;
    s16 angle = 0;
    m_Target = m_StartArgs.target;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    UpdateTargetAngle(m_pNpc);
    if (IsArrived(m_pNpc)) {
        m_IsInterruptible = true;
        m_SubState = 2;
        return;
    }
    if (m_pNpc->IsFacing(&angle, &m_Target, &g_Unknown94E7AC)) {
        UpdateMoveAnim();
        return;
    }
    // (turned away: the NPC turns again)
    m_StartArgs.angle = angle;
    if (m_RequestState < STATE_NUM) {
        m_RequestArgs.angle = angle;
    }
    m_TargetAngle = angle;
    BeginTurn();
    m_SubState = 0;
    TurnThenCall(func);
}

// 0x006EB7B4 (name is ours)
void NpcAction::SubState9Turn()
{
    TurnThenCall(s_BeginWalk);
}

// 0x006EB7C4 (name is ours)
void NpcAction::FollowNetPosition(const u8* net)
{
    const nn::math::VEC3* npcPosition = reinterpret_cast<const nn::math::VEC3*>(&m_pNpc->m_Position);
    ssys::ma::Vec3 target;
    target.x = static_cast<f32>(static_cast<u32>(net[0] + ((net[1] & 0xF) << 8)));
    target.z = static_cast<f32>(static_cast<u32>((net[1] >> 4) + (net[2] << 4)));
    target.y = FdInfo::GetUnitOrBgHeight(target, FIELD_NAME_CURRENT);
    ssys::ma::Vec3 toTarget;
    sead::Vector3CalcCtr<f32>::sub(toTarget, m_StartArgs.target, target);
    toTarget.y = 0.0f;
    ssys::ma::Vec3 toNpc;
    sead::Vector3CalcCtr<f32>::sub(toNpc, m_StartArgs.target, *npcPosition);
    toNpc.y = 0.0f;
    const f32 targetDistanceSq = toTarget.x * toTarget.x + toTarget.z * toTarget.z;
    const f32 npcDistanceSq = toNpc.x * toNpc.x + toNpc.z * toNpc.z;
    const f32 range = FdInfo::UNIT_WORLD_SIZE_XF * 4.0f;
    if (npcDistanceSq - targetDistanceSq > 0.0f) {
        // (the NPC is behind: it walks on to the start target, faster when it is far behind)
        m_Target = m_StartArgs.target;
        m_TurnStep = m_StartArgs.turnStep;
        const f32 accel = m_StartArgs.moveParam.accel;
        const f32 runSpeed = AcPlayer::GetStepSoundMaxSpeedEntry();
        const f32 behind = std::sqrt(npcDistanceSq) - std::sqrt(targetDistanceSq);
        const f32 near = FdInfo::UNIT_WORLD_SIZE_XF * 0.5f;
        f32 rate;
        if (behind > range) {
            rate = 1.0f;
        } else if (near >= behind) {
            rate = 0.0f;
        } else {
            rate = (behind - near) / (range - near);
        }
        const f32 speed = m_StartArgs.moveParam.speed;
        m_Param.speed = speed + (runSpeed - speed) * rate;
        m_Param.accel = accel;
        UpdateMoveAnim();
        UpdateTargetAngle(m_pNpc);
        if (IsArrived(m_pNpc)) {
            m_IsInterruptible = true;
        }
        return;
    }
    ssys::ma::Vec3 diff;
    sead::Vector3CalcCtr<f32>::sub(diff, target, *npcPosition);
    diff.y = 0.0f;
    const f32 distanceSq = diff.x * diff.x + diff.z * diff.z;
    if (distanceSq <= 1.0f) {
        return;
    }
    const f32 distance = std::sqrt(distanceSq);
    m_Target = target;
    m_TargetAngle = static_cast<s16>(net[3] << 8);
    m_TurnStep = g_Unknown9547DC;
    const f32 runSpeed = AcPlayer::GetStepSoundMaxSpeedEntry();
    const f32 walkSpeed = AcPlayer::Func651E94Entry();
    f32 rate = distance / range;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    const f32 slowSpeed = walkSpeed * 0.5f;
    m_Param.speed = slowSpeed + (runSpeed - slowSpeed) * rate;
    m_Param.accel = PARAM_UNKNOWN_E4.accel;
    m_TurnDirection = 0;
    m_ArriveDistance = STAND_ARRIVE_DISTANCE;
    UpdateMoveAnim();
}

// 0x006EBA64 (name is ours)
bool NpcAction::BeginState23()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    m_TurnDirection = m_StartArgs.turnDirection;
    m_ArriveDistance = m_StartArgs.arriveDistance;
    m_pNpc->m_pModel->PlayAnim(HumanAnimName::HANDTOOL_MAMEMAKI_1, HumanModel::PLAY_MODE_OF_ANIM, 0, 0.0f, 1.0f,
                               m_StartArgs.morphFrames, NULL, 0);
    if (m_pNpc->Func7533C4() && !m_RequestUnknown4A8) {
        u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
        if (net != NULL) {
            net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
            net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
            net[8]++;
            m_Unknown552 = net[8];
        }
    }
    HumanModel* model = m_pNpc->m_pModel;
    ssys::ma::Vec3 position;
    if (model->GetBonePosition(&position, model->m_BoneIndices[HumanModel::BONE_L_HAND], true)) {
        math::Angle16Vec3 rotation;
        rotation.x.value = 0;
        rotation.z.value = 0;
        rotation.y = m_pNpc->m_Rotation.y;
        SeadParticleHandle* particle = &m_Particle;
        if (SeadParticle::Start(particle, PARTICLE_CGU_ITM_BEAN_THROW, &position, &rotation, &VEC3_ONE, true, 0)) {
            particle->SetTransform(&position, &rotation, true);
            particle->SetPtclCallback(AcPlayer::BeanCallback, -1);
            m_pNpc->m_Unk = 0;
            particle->SetUserData(m_pNpc);
        }
        m_pNpc->m_Audio.StartSound(SE_ACT_MAME_THROW);
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006EBC30 (name is ours)
void NpcAction::UpdateState23()
{
    if (m_pNpc->m_pModel->m_Anim.m_Anims[HumanModel::ANIM_SLOT_BODY].IsFinished()) {
        m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, m_Args.morphFrames, NULL, 0);
        m_IsInterruptible = true;
    }
}

// 0x006EBCB4 (name is ours)
s32 NpcAction::RequestState6(u8 priority, const nn::math::VEC3* target, const s16* angle, const s16* turnStep, u8 turnDirection,
                              f32 arriveDistance)
{
    const f32 speed = m_MoveSpeeds[1];
    s_RequestParam.speed = speed;
    s_RequestParam.accel = speed * MOVE_ACCEL_RATE;
    return SetRequest(6, priority, target, arriveDistance, MOVE_MORPH_FRAMES, angle, turnStep, turnDirection, &s_RequestParam);
}

// 0x006EBD1C (name is ours)
void NpcAction::UpdateMoveAnim2()
{
    if (m_pUnknown2C == NULL) {
        return;
    }
    const f32* speeds = reinterpret_cast<const f32*>(m_pUnknown2C + 0x122C);
    f32 slowMax = speeds[0];
    f32 middleMax = speeds[1];
    const f32 fastSpeed = speeds[2];
    const f32 speed = m_Param.speed;
    const f32 slowSpeed = speeds[0];
    const f32 middleSpeed = speeds[1];
    HumanModel* model = m_pNpc->m_pModel;
    const u16 slowAnimId = m_pNpc->m_Anims.moveIds[0];
    const u16 middleAnimId = m_pNpc->m_Anims.moveIds[1];
    u16 animId = m_pNpc->m_Anims.moveIds[2];
    const u16 current = model->m_AnimIds[HumanModel::ANIM_SLOT_BODY];
    bool isMoving = false;
    if (current == slowAnimId) {
        isMoving = true;
        slowMax *= 1.1f;
    } else if (current == middleAnimId) {
        middleMax *= 1.1f;
        isMoving = true;
        slowMax *= 0.9f;
    } else if (current == animId) {
        middleMax *= 0.9f;
        isMoving = true;
    }
    if (speed < slowMax) {
        animId = slowAnimId;
    } else if (speed < middleMax) {
        animId = middleAnimId;
    }
    if (current != animId) {
        f32 frame = 0.0f;
        if (isMoving) {
            frame = model->GetAnimFrame(HumanModel::ANIM_SLOT_BODY);
        }
        model->PlayAnim(animId, HumanModel::PLAY_MODE_OF_ANIM, 0, frame, 1.0f, m_Args.morphFrames, NULL, 0);
    }
    f32 rate;
    if (animId == slowAnimId) {
        if (speed >= slowSpeed) {
            return;
        }
        rate = speed / slowSpeed;
    } else if (animId == middleAnimId) {
        if (speed >= middleSpeed) {
            return;
        }
        const f32* params = reinterpret_cast<const f32*>(m_pUnknown2C + 0x122C);
        rate = params[3] + (1.0f - params[3]) * ((speed - slowSpeed) / (middleSpeed - slowSpeed));
    } else {
        if (!(speed > fastSpeed)) {
            return;
        }
        rate = speed / AcPlayer::GetStepSoundMaxSpeedEntry();
        const f32* params = reinterpret_cast<const f32*>(m_pUnknown2C + 0x122C);
        if (rate > params[4]) {
            rate = params[4];
        }
    }
    model->SetAnimSpeed(HumanModel::ANIM_SLOT_BODY, rate);
}

// 0x006EBEE4 (name is ours)
bool NpcAction::BeginState8()
{
    return TurnOrCall(s_BeginWalk);
}

// 0x006EBEF4 (name is ours)
void NpcAction::UpdateState8()
{
    if (m_SubState < 2) {
        (this->*s_SubStates8[m_SubState])();
    }
}

// 0x006EBF38 (name is ours)
void NpcAction::EndState18()
{
    // empty (in the original too)
}

// 0x006EBF3C (name is ours)
void NpcAction::EndState19()
{
    if (m_IsHeadPushed) {
        NpcHeadCtrl* head = &m_pNpc->m_HeadCtrl;
        if (head->m_pEnd - head->m_pBegin > 1) {
            head->m_pEnd--;
        }
        m_IsHeadPushed = false;
    }
}

// 0x006EBF84 (name is ours)
bool NpcAction::BeginState28()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    m_TurnDirection = m_StartArgs.turnDirection;
    m_ArriveDistance = m_StartArgs.arriveDistance;
    const bool isPlaying = m_pNpc->m_pModel->PlayAnim(HumanAnimName::MR_DANCE_1, HumanModel::PLAY_MODE_OF_ANIM, 0, 0.0f,
                                                      1.0f, m_StartArgs.morphFrames, NULL, 0);
    const math::Angle16 angle = m_pNpc->GetAngleToPlayer(4);
    m_StartArgs.angle = angle.value;
    if (m_RequestState < STATE_NUM) {
        m_RequestArgs.angle = angle.value;
    }
    m_TargetAngle = angle.value;
    if (!isPlaying) {
        m_IsHeadPushed = false;
    } else {
        SeadParticle::Start(PARTICLE_CGP_NPC_GST_CHANGE, reinterpret_cast<const nn::math::VEC3*>(&m_pNpc->m_Position),
                            &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
        m_pNpc->m_pModel->StopArmAnim(m_StartArgs.morphFrames);
        m_pNpc->m_HeadCtrl.Push();
        m_pNpc->m_HeadCtrl.LookAtNothing(1);
        m_pNpc->m_Audio.StartSound(SE_ACTOBJ_YUUTAROU_CHANGE_NPC);
        m_IsHeadPushed = true;
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006EC0D8 (name is ours)
void NpcAction::UpdateState28()
{
    HumanModel* model = m_pNpc->m_pModel;
    const u32 slot = GetMainAnimSlot(model);
    if (static_cast<s16>(m_pNpc->m_Rotation.y.value) != m_TargetAngle) {
        // (the NPC turns to the angle until the frame of the change)
        f32 frames = 1.0f;
        const f32 frame = model->m_Anim.m_Anims[slot].GetFrame();
        if (frame < DANCE_CHANGE_FRAME) {
            frames = DANCE_CHANGE_FRAME - frame;
        }
        const u16 target = m_TargetAngle;
        u32 current = m_pNpc->m_Rotation.y.value;
        if (current <= target) {
            current += 0x10000;
        }
        const u16 angle = current - static_cast<u32>(static_cast<f32>(current - target) / frames);
        m_pNpc->m_Rotation.y.value = angle;
        m_pNpc->m_PrevRotation.y.value = angle;
    }
    if (m_pNpc->m_pModel->m_AnimIds[GetMainAnimSlot(m_pNpc->m_pModel)] != HumanAnimName::MR_DANCE_1) {
        return;
    }
    if (!model->m_Anim.m_Anims[slot].IsFramePassed(DANCE_CHANGE_FRAME)) {
        return;
    }
    NpcModel* npcModel = m_pNpc->vf_0xFC();
    if (npcModel == NULL) {
        return;
    }
    const s8 isGuest = m_StartArgs.isOtherModel;
    if ((npcModel->m_Flags >> 7) == isGuest) {
        return;
    }
    if (isGuest) {
        npcModel->SetupGuestModel();
        m_pNpc->m_Audio.StartSound(SE_ACT_PKN_DISAPPEAR);
    } else {
        npcModel->SetupModelNoGuest();
    }
    // (the model is new: the animation goes on from the frame of the change)
    npcModel->PlayAnim(HumanAnimName::MR_DANCE_1, HumanModel::PLAY_MODE_OF_ANIM, 0, DANCE_CHANGE_FRAME, 1.0f, 0.0f, NULL,
                       0);
}

// 0x006EC2B8 (name is ours)
void NpcAction::Update2State28()
{
    HumanModel* model = m_pNpc->m_pModel;
    const u32 slot = GetMainAnimSlot(model);
    if (m_pNpc->m_pModel->m_AnimIds[GetMainAnimSlot(m_pNpc->m_pModel)] != HumanAnimName::MR_DANCE_1) {
        return;
    }
    if (!model->m_Anim.m_Anims[slot].IsFinished()) {
        return;
    }
    m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, m_StartArgs.morphFrames, NULL, 0);
    NpcHeadCtrl* head = &m_pNpc->m_HeadCtrl;
    if (head->m_pEnd - head->m_pBegin > 1) {
        head->m_pEnd--;
    }
    m_IsHeadPushed = false;
    m_IsInterruptible = true;
}

// 0x006EC3E8 (name is ours)
bool NpcAction::RequestState21(u8 priority, s8 hasAccessory)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    if (!SetRequest(21, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle, &turnStep, false,
                    &PARAM_STOP)) {
        return false;
    }
    m_RequestArgs.hasAccessory = hasAccessory;
    return true;
}

// 0x006EC460 (name is ours)
bool NpcAction::RequestState26(u8 priority, u16 animId)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    if (!SetRequest(26, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, 0.0f, &angle, &turnStep, false, &PARAM_UNKNOWN_CC)) {
        return false;
    }
    m_RequestArgs.animId = animId;
    return true;
}

// 0x006EC4E0 (name is ours)
bool NpcAction::RequestState12(u8 priority, u8 emoticon, f32 morphFrames)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    if (!SetRequest(12, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, morphFrames, &angle, &turnStep, false, &PARAM_STOP)) {
        return false;
    }
    m_RequestArgs.unknown25 = emoticon;
    return true;
}

// 0x006EC554 (name is ours)
s32 NpcAction::RequestState5(u8 priority, const nn::math::VEC3* target, const s16* angle, const s16* turnStep, u8 turnDirection,
                              f32 arriveDistance)
{
    const f32 speed = m_MoveSpeeds[0];
    s_RequestParam.speed = speed;
    s_RequestParam.accel = speed * MOVE_ACCEL_RATE;
    return SetRequest(5, priority, target, arriveDistance, MOVE_MORPH_FRAMES, angle, turnStep, turnDirection, &s_RequestParam);
}

// 0x006EC5BC (name is ours)
bool NpcAction::BeginState14()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_Args.turnStep;
    const u16 animId = m_Args.animId;
    const u32 flags = m_Args.unknown2D ? (HumanModel::PLAY_FLAG_SPEED | HumanModel::PLAY_FLAG_FRAME |
                                         HumanModel::PLAY_FLAG_PLAY_MODE | HumanModel::PLAY_FLAG_RESTART)
                                      : 0;
    m_pNpc->m_pModel->PlayAnim(animId, HumanModel::PLAY_MODE_OF_ANIM, flags, m_Args.frame, -1.0f, m_Args.morphFrames,
                               NULL, 0);
    if (m_pNpc->Func7533C4() && !m_RequestUnknown4A8) {
        u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
        if (net != NULL) {
            net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
            net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
            net[8]++;
            m_Unknown552 = net[8];
            net[11] = animId;
            net[12] = (net[12] & ~3) | ((animId & 0x300) >> 8);
            net[9] = static_cast<u32>(m_Args.morphFrames);
            net[10] = static_cast<u32>(m_Args.frame);
        }
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006EC6F0 (name is ours)
void NpcAction::UpdateState14()
{
    HumanModel* model = m_pNpc->m_pModel;
    g3d::MorphSkeletalAnim* anim = &model->m_Anim.m_Anims[GetMainAnimSlot(model)];
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    if (anim->m_PlayMode == g3d::FrameController::PLAY_MODE_ONETIME) {
        if (anim->IsFinished()) {
            m_IsInterruptible = true;
        }
    } else if (anim->m_PlayMode == g3d::FrameController::PLAY_MODE_LOOP) {
        if (anim->IsFramePassed(0.0f)) {
            m_IsInterruptible = true;
        }
    }
}

// 0x006EC798 (name is ours)
bool NpcAction::BeginState18()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    m_TurnDirection = m_StartArgs.turnDirection;
    m_ArriveDistance = m_StartArgs.arriveDistance;
    NpcModel* npcModel = m_pNpc->vf_0xFC();
    PlayerModel* playerModel = m_pNpc->vf_0x104();
    const u32 flags = HumanModel::PLAY_FLAG_SPEED | HumanModel::PLAY_FLAG_FRAME | HumanModel::PLAY_FLAG_PLAY_MODE |
                      HumanModel::PLAY_FLAG_RESTART;
    bool hasTool = false;
    if (npcModel != NULL) {
        npcModel->StopToolAnim(m_StartArgs.morphFrames);
        hasTool = GetShownTool(npcModel)->Func30BB68();
    } else if (playerModel != NULL) {
        playerModel->StopToolAnim(m_StartArgs.morphFrames);
        hasTool = playerModel->m_Outfit.GetHeldItem()->Func30BB68();
    }
    if (hasTool) {
        // (the old tool is put away first; an umbrella is closed)
        m_SubState = 5;
        bool isUmbrella = false;
        if (npcModel != NULL && GetShownTool(npcModel)->GetKind() == item::KIND_UMBRELLA) {
            isUmbrella = true;
        } else if (playerModel != NULL && playerModel->m_Outfit.GetHeldItem()->GetKind() == item::KIND_UMBRELLA) {
            isUmbrella = true;
        }
        if (isUmbrella) {
            m_pNpc->m_pModel->PlayAnim(HumanAnimName::UMB_OPEN_1, HumanModel::PLAY_MODE_OF_ANIM, flags, 0.0f, -1.0f,
                                       TOOL_MORPH_FRAMES, NULL, 0);
            m_pNpc->m_Audio.StartSound(SE_ACT_UMBRELLA_CLOSE);
            m_SubState = 2;
        } else {
            m_pNpc->m_pModel->PlayAnim(HumanAnimName::TOOL_PUTAWAY_1, HumanModel::PLAY_MODE_OF_ANIM, flags, 0.0f, 1.0f,
                                       TOOL_MORPH_FRAMES, NULL, 0);
            m_SubState = 0;
        }
    } else {
        // (no tool: the new one is taken at once)
        const bool isUmbrella = m_StartArgs.item.GetKind() == item::KIND_UMBRELLA;
        m_SubState = 5;
        bool isTakenOut = !isUmbrella;
        if (npcModel != NULL) {
            npcModel->m_Item380 = SvFgName(m_StartArgs.item);
            if (isUmbrella) {
                ToolBank* bank = npcModel->GetToolBank();
                if (bank != NULL) {
                    static_cast<ExchangeModelBankBase*>(bank)->unknown = 0.0f;
                }
            }
        } else if (playerModel != NULL) {
            const SvFgName* item = &m_StartArgs.item;
            if (isUmbrella) {
                playerModel->m_Outfit.heldItem = *item;
                playerModel->SetToolScale(0.0f);
            } else {
                if (item->IsUsual()) {
                    playerModel->SetToolScale(1.0f);
                    playerModel->PlayToolAnim(item, false, false, 0.0f, false, false, false);
                } else {
                    playerModel->SetToolScale(0.0f);
                    playerModel->StopToolAnim(0.0f);
                }
                playerModel->m_Outfit.heldItem = *item;
            }
        }
        if (isTakenOut) {
            m_pNpc->m_pModel->PlayAnim(HumanAnimName::TOOL_PUTAWAY_1, HumanModel::PLAY_MODE_OF_ANIM, flags, 0.0f, -1.0f,
                                       m_StartArgs.morphFrames, NULL, 0);
            m_SubState = 1;
        } else {
            m_SubState = 4;
        }
    }
    if (m_pNpc->Func7533C4() && !m_RequestUnknown4A8) {
        u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
        m_pNpc->vf_0x158();
        if (net != NULL) {
            net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
            net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
            net[8]++;
            m_Unknown552 = net[8];
            u32 item;
            std::memcpy(&item, &m_StartArgs.item, sizeof(item));
            net[9] = item;
            net[10] = item >> 8;
            net[11] = item >> 16;
            net[12] = item >> 24;
        }
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006ECC04 (name is ours)
void NpcAction::UpdateState18()
{
    g3d::GroupSkeletalAnim* group = &m_pNpc->m_pModel->m_Anim;
    NpcModel* npcModel = m_pNpc->vf_0xFC();
    PlayerModel* playerModel = m_pNpc->vf_0x104();
    const u32 slot = GetMainAnimSlot(m_pNpc->m_pModel);
    const u32 flags = HumanModel::PLAY_FLAG_SPEED | HumanModel::PLAY_FLAG_FRAME | HumanModel::PLAY_FLAG_PLAY_MODE |
                      HumanModel::PLAY_FLAG_RESTART;
    const SvFgName* item = &m_StartArgs.item;
    switch (m_SubState) {
    case 0: {
        // (the old tool is put away)
        g3d::MorphSkeletalAnim* anim = &group->m_Anims[slot];
        if (anim->IsFinished()) {
            if (item->IsEmpty()) {
                if (npcModel != NULL) {
                    npcModel->m_Item380 = SvFgName(*item);
                } else if (playerModel != NULL) {
                    SetPlayerTool(playerModel, item);
                }
                m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, m_StartArgs.morphFrames, NULL, 0);
                m_IsInterruptible = true;
                m_SubState = 5;
            } else {
                const bool isUmbrella = item->GetKind() == item::KIND_UMBRELLA;
                if (npcModel != NULL) {
                    npcModel->m_Item380 = SvFgName(*item);
                    if (isUmbrella) {
                        ToolBank* bank = npcModel->GetToolBank();
                        if (bank != NULL) {
                            static_cast<ExchangeModelBankBase*>(bank)->unknown = 0.0f;
                        }
                    }
                } else if (playerModel != NULL) {
                    SetPlayerTool(playerModel, item);
                    if (isUmbrella) {
                        playerModel->SetToolScale(0.0f);
                    }
                }
                if (isUmbrella) {
                    m_SubState = 4;
                } else {
                    m_pNpc->m_pModel->PlayAnim(HumanAnimName::TOOL_PUTAWAY_1, HumanModel::PLAY_MODE_OF_ANIM, flags, 0.0f,
                                               -1.0f, m_StartArgs.morphFrames, NULL, 0);
                    m_SubState = 1;
                }
            }
        } else if (m_pNpc->m_pModel->m_AnimIds[slot] == HumanAnimName::TOOL_PUTAWAY_1 &&
                   anim->IsFramePassed(TOOL_SCALE_FRAMES)) {
            m_pNpc->m_Audio.StartSound(SE_ACT_ITEM_CMN_PUT_IN);
        }
        break;
    }
    case 1: {
        // (the new tool is taken out)
        g3d::MorphSkeletalAnim* anim = &group->m_Anims[slot];
        if (anim->IsFinished()) {
            m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, m_StartArgs.morphFrames, NULL, 0);
            m_IsInterruptible = true;
            m_SubState = 5;
        } else if (anim->IsFramePassed(TOOL_SCALE_FRAMES)) {
            if (npcModel != NULL) {
                npcModel->PlayToolAnim(item, true, true, TOOL_SCALE_FRAMES, false);
            } else if (playerModel != NULL) {
                playerModel->PlayToolAnim(item, true, true, TOOL_SCALE_FRAMES, false, false, false);
            } else {
                return;
            }
        } else if (anim->IsFramePassed(TOOL_PUT_OUT_SOUND_FRAME)) {
            if (npcModel == NULL && playerModel == NULL) {
                return;
            }
            m_pNpc->m_Audio.StartSound(SE_ACT_ITEM_CMN_PUT_OUT);
        }
        break;
    }
    case 2: {
        // (an umbrella is closed)
        g3d::MorphSkeletalAnim* anim = &group->m_Anims[slot];
        if (anim->IsFinished()) {
            if (npcModel != NULL) {
                ToolBank* bank = npcModel->GetToolBank();
                if (bank != NULL) {
                    static_cast<ExchangeModelBankBase*>(bank)->unknown = 0.0f;
                }
            } else if (playerModel != NULL) {
                playerModel->SetToolScale(0.0f);
            }
            if (item->IsEmpty()) {
                const u16 waitAnimId = m_pNpc->m_Anims.waitId;
                if (npcModel != NULL) {
                    npcModel->m_Item380 = SvFgName(*item);
                } else if (playerModel != NULL) {
                    SetPlayerTool(playerModel, item);
                }
                m_pNpc->m_pModel->PlayAnim(waitAnimId, 1, 0, 0.0f, 1.0f, m_StartArgs.morphFrames, NULL, 0);
                m_IsInterruptible = true;
                m_SubState = 5;
                return;
            }
            const bool isUmbrella = item->GetKind() == item::KIND_UMBRELLA;
            if (npcModel != NULL) {
                npcModel->m_Item380 = SvFgName(*item);
                if (isUmbrella) {
                    ToolBank* bank = npcModel->GetToolBank();
                    if (bank != NULL) {
                        static_cast<ExchangeModelBankBase*>(bank)->unknown = 0.0f;
                    }
                }
            } else if (playerModel != NULL) {
                SetPlayerTool(playerModel, item);
                if (isUmbrella) {
                    playerModel->SetToolScale(0.0f);
                }
            }
            if (isUmbrella) {
                m_SubState = 4;
            } else {
                m_pNpc->m_pModel->PlayAnim(HumanAnimName::TOOL_PUTAWAY_1, HumanModel::PLAY_MODE_OF_ANIM, flags, 0.0f,
                                           -1.0f, m_StartArgs.morphFrames, NULL, 0);
                m_SubState = 1;
            }
        } else if (anim->IsFramePassed(UMBRELLA_FRAME)) {
            if (npcModel != NULL) {
                ToolBank* bank = npcModel->GetToolBank();
                if (bank != NULL) {
                    static_cast<ExchangeModelBankBase*>(bank)->unknown = 0.0f;
                }
            } else if (playerModel != NULL) {
                playerModel->SetToolScale(0.0f);
            }
        }
        return;
    }
    case 3: {
        // (an umbrella is opened)
        g3d::MorphSkeletalAnim* anim = &group->m_Anims[slot];
        if (anim->IsFinished()) {
            m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, m_StartArgs.morphFrames, NULL, 0);
            m_IsInterruptible = true;
            m_SubState = 5;
        } else if (anim->IsFramePassed(UMBRELLA_FRAME)) {
            if (npcModel != NULL) {
                m_pNpc->m_Audio.StartSound(SE_ACT_UMBRELLA_OPEN);
                const f32 scale = m_pNpc->m_ToolScale;
                ToolBank* bank = npcModel->GetToolBank();
                if (bank != NULL) {
                    static_cast<ExchangeModelBankBase*>(bank)->unknown = scale;
                }
            } else if (playerModel != NULL) {
                m_pNpc->m_Audio.StartSound(SE_ACT_UMBRELLA_OPEN);
                playerModel->SetToolScale(m_pNpc->m_ToolScale);
            }
        }
        return;
    }
    case 4: {
        // (the umbrella is loaded: it opens)
        if (npcModel != NULL) {
            const SvFgName* tool = GetShownTool(npcModel);
            if (tool->GetKind() != item::KIND_UMBRELLA || !Func2FE704(tool, item)) {
                return;
            }
            m_pNpc->m_pModel->PlayAnim(HumanAnimName::UMB_OPEN_1, HumanModel::PLAY_MODE_OF_ANIM, flags, 0.0f, 1.0f,
                                       m_StartArgs.morphFrames, NULL, 0);
        } else if (playerModel != NULL) {
            if (playerModel->GetToolBank() == NULL) {
                return;
            }
            const f32 morphFrames = m_StartArgs.morphFrames;
            playerModel->PlayAnimWithTool(HumanAnimName::UMB_OPEN_1, HumanModel::PLAY_MODE_OF_ANIM,
                                          HumanModel::PLAY_FLAG_SPEED, 0.0f, 1.0f, morphFrames, morphFrames, morphFrames,
                                          0);
        } else {
            return;
        }
        m_SubState = 3;
        return;
    }
    default:
        return;
    }
    // (the tool grows/shrinks in the first frames of TOOL_PUTAWAY_1)
    if (npcModel != NULL) {
        const f32 frame = npcModel->GetAnimFrame(slot);
        f32 scale = 0.0f;
        if (frame < TOOL_SCALE_FRAMES) {
            scale = GetToolScaleAtFrame(frame);
        }
        ToolBank* bank = npcModel->GetToolBank();
        if (bank != NULL) {
            static_cast<ExchangeModelBankBase*>(bank)->unknown = scale;
        }
    } else if (playerModel != NULL) {
        const f32 frame = playerModel->GetAnimFrame(slot);
        if (frame < TOOL_SCALE_FRAMES) {
            playerModel->SetToolScale(GetToolScaleAtFrame(frame));
        } else {
            playerModel->SetToolScale(0.0f);
        }
    }
}

// 0x006ED780 (name is ours)
bool NpcAction::BeginState19()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    m_TurnDirection = m_StartArgs.turnDirection;
    m_ArriveDistance = m_StartArgs.arriveDistance;
    if (!m_pNpc->m_pModel->PlayAnim(HumanAnimName::TRANS_CHANGE_1, HumanModel::PLAY_MODE_OF_ANIM, 0, 0.0f, 1.0f,
                                    m_StartArgs.morphFrames, NULL, 0)) {
        m_IsHeadPushed = false;
    } else {
        m_pNpc->m_pModel->StopArmAnim(m_StartArgs.morphFrames);
        m_pNpc->m_HeadCtrl.Push();
        m_pNpc->m_HeadCtrl.LookAtNothing(1);
        m_pNpc->m_Audio.StartSound(SE_ACT_CLOTHES_CMN_CHANGE);
        m_IsHeadPushed = true;
    }
    if (m_pNpc->Func7533C4() && !m_RequestUnknown4A8) {
        u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
        if (net != NULL) {
            net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
            net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
            net[8]++;
            m_Unknown552 = net[8];
            net[9] = (net[9] & ~1) | (m_StartArgs.isOtherModel & 1);
        }
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006ED8F8 (name is ours)
void NpcAction::UpdateState19()
{
    HumanModel* model = m_pNpc->m_pModel;
    const u32 slot = GetMainAnimSlot(model);
    if (m_pNpc->m_pModel->m_AnimIds[GetMainAnimSlot(m_pNpc->m_pModel)] != HumanAnimName::TRANS_CHANGE_1) {
        return;
    }
    if (!model->m_Anim.m_Anims[slot].IsFramePassed(CHANGE_FRAME)) {
        return;
    }
    NpcModel* npcModel = m_pNpc->vf_0xFC();
    if (npcModel == NULL) {
        return;
    }
    const s8 isPkn = m_StartArgs.isOtherModel;
    if (((npcModel->m_Flags & NpcModelBase::FLAG_PKN_MODEL) != 0) == isPkn) {
        return;
    }
    ssys::ma::Vec3 position;
    if (npcModel->GetBonePosition(&position, npcModel->m_BoneIndices[HumanModel::BONE_ROOT], true)) {
        SeadParticle::Start(PARTICLE_CGU_NPC_PKN_APPEAR, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
    }
    if (isPkn) {
        npcModel->SetupPknModel(0, 0);
    } else {
        npcModel->SetupModelNoPkn();
    }
    // (the model is new: the animation goes on from the frame of the change)
    npcModel->PlayAnim(HumanAnimName::TRANS_CHANGE_1, HumanModel::PLAY_MODE_OF_ANIM, 0, CHANGE_FRAME, 1.0f, 0.0f, NULL, 0);
}

// 0x006EDA98 (name is ours)
void NpcAction::Update2State19()
{
    HumanModel* model = m_pNpc->m_pModel;
    const u32 slot = GetMainAnimSlot(model);
    if (m_pNpc->m_pModel->m_AnimIds[GetMainAnimSlot(m_pNpc->m_pModel)] != HumanAnimName::TRANS_CHANGE_1) {
        return;
    }
    if (!model->m_Anim.m_Anims[slot].IsFinished()) {
        return;
    }
    m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, m_StartArgs.morphFrames, NULL, 0);
    NpcHeadCtrl* head = &m_pNpc->m_HeadCtrl;
    if (head->m_pEnd - head->m_pBegin > 1) {
        head->m_pEnd--;
    }
    m_IsHeadPushed = false;
    m_IsInterruptible = true;
}

// 0x006EDBCC (name is ours)
bool NpcAction::RequestState25(u8 priority, u16 animId)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    if (!SetRequest(25, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle, &turnStep, false,
                    &PARAM_UNKNOWN_CC)) {
        return false;
    }
    m_RequestArgs.animId = animId;
    return true;
}

// 0x006EDC4C (name is ours)
bool NpcAction::BeginState6()
{
    return BeginTurnOrWalk();
}

// 0x006EDC50 (name is ours)
bool NpcAction::BeginTurnOrWalk()
{
    Reset();
    m_TargetAngle = m_Args.angle;
    m_TurnStep = m_Args.turnStep;
    m_TurnDirection = m_Args.turnDirection;
    if (static_cast<s16>(m_pNpc->m_Rotation.y.value) == m_TargetAngle) {
        BeginWalk();
        m_SubState = 1;
    } else {
        m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.moveIds[0], 1, 0, 0.0f, 1.0f, m_Args.morphFrames, NULL, 0);
        m_IsInterruptible = false;
        m_SubState = 0;
    }
    return true;
}

// 0x006EA204 (name is ours)
bool NpcAction::BeginState7()
{
    return BeginTurnOrWalk();
}

// 0x006EA24C (name is ours)
bool NpcAction::BeginState5()
{
    return BeginTurnOrWalk();
}

// 0x006EDD08 (name is ours)
void NpcAction::EndState20()
{
    if (m_IsHeadPushed) {
        NpcHeadCtrl* head = &m_pNpc->m_HeadCtrl;
        if (head->m_pEnd - head->m_pBegin > 1) {
            head->m_pEnd--;
        }
        m_IsHeadPushed = false;
    }
}

// 0x006EDD50 (name is ours)
void NpcAction::SyncNetTarget()
{
    if (!m_pNpc->Func7533C4() || m_RequestUnknown4A8) {
        return;
    }
    u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
    if (net == NULL) {
        return;
    }
    net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
    net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
    net[8]++;
    m_Unknown552 = net[8];
    u8* packed = &net[9];
    const u32 x = static_cast<u32>(m_Args.target.x);
    const u32 z = static_cast<u32>(m_Args.target.z);
    packed[0] = x;
    packed[1] = (packed[1] & ~0xF) | ((x & 0xF00) >> 8);
    packed[1] = (packed[1] & ~0xF0) | (z << 4);
    packed[2] = z >> 4;
}

// 0x006EDE14 (name is ours)
bool NpcAction::RequestState24(u8 priority)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    return SetRequest(24, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle, &turnStep, false,
                      &PARAM_STOP);
}

// 0x006EDE78 (name is ours)
bool NpcAction::RequestState11(u8 priority, const u8* speedObject, const nn::math::VEC3* target, f32 arriveDistance,
                               const s16* turnStep, const Param* moveParam)
{
    const s16 angle = 0;
    if (!SetRequest(11, priority, target, arriveDistance, MOVE_MORPH_FRAMES, &angle, turnStep, false, moveParam)) {
        return false;
    }
    m_pUnknown2C = speedObject;
    return true;
}

// 0x006EDED8 (name is ours)
bool NpcAction::RequestState22(u8 priority)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    return SetRequest(22, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle, &turnStep, false,
                      &PARAM_STOP);
}

// 0x006EDF3C (name is ours)
void NpcAction::SetTool(const SvFgName* tool)
{
    NpcModel* model = m_pNpc->vf_0xFC();
    if (model == NULL) {
        return;
    }
    model->PlayToolAnim(tool, true, true, 0.0f, false);
    model->m_Item380 = SvFgName(*tool);
    if (tool->IsEmpty()) {
        ToolBank* bank = model->GetToolBank();
        if (bank != NULL) {
            static_cast<ExchangeModelBankBase*>(bank)->unknown = 0.0f;
        }
    } else if (tool->GetKind() == item::KIND_UMBRELLA) {
        const f32 scale = m_pNpc->m_ToolScale;
        ToolBank* bank = model->GetToolBank();
        if (bank != NULL) {
            static_cast<ExchangeModelBankBase*>(bank)->unknown = scale;
        }
    } else {
        ToolBank* bank = model->GetToolBank();
        if (bank != NULL) {
            static_cast<ExchangeModelBankBase*>(bank)->unknown = 1.0f;
        }
    }
    m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, 0.0f, NULL, 0);
}

// 0x006EE074 (name is ours)
bool NpcAction::BeginState20()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    m_TurnDirection = m_StartArgs.turnDirection;
    m_ArriveDistance = m_StartArgs.arriveDistance;
    const bool isPlaying = m_pNpc->m_pModel->PlayAnim(HumanAnimName::MR_DANCE_1, HumanModel::PLAY_MODE_OF_ANIM, 0, 0.0f,
                                                      1.0f, m_StartArgs.morphFrames, NULL, 0);
    const math::Angle16 angle = m_pNpc->GetAngleToPlayer(4);
    m_StartArgs.angle = angle.value;
    if (m_RequestState < STATE_NUM) {
        m_RequestArgs.angle = angle.value;
    }
    m_TargetAngle = angle.value;
    if (!isPlaying) {
        m_IsHeadPushed = false;
    } else {
        SeadParticle::Start(PARTICLE_CGU_NPC_MKA_CHANGE, reinterpret_cast<const nn::math::VEC3*>(&m_pNpc->m_Position),
                            &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
        m_pNpc->m_pModel->StopArmAnim(m_StartArgs.morphFrames);
        m_pNpc->m_HeadCtrl.Push();
        m_pNpc->m_HeadCtrl.LookAtNothing(1);
        m_pNpc->m_Audio.StartSound(SE_MR_42_DANCE);
        m_IsHeadPushed = true;
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006EE1C4 (name is ours)
void NpcAction::UpdateState20()
{
    HumanModel* model = m_pNpc->m_pModel;
    const u32 slot = GetMainAnimSlot(model);
    if (static_cast<s16>(m_pNpc->m_Rotation.y.value) != m_TargetAngle) {
        // (the NPC turns to the angle until the frame of the change)
        f32 frames = 1.0f;
        const f32 frame = model->m_Anim.m_Anims[slot].GetFrame();
        if (frame < DANCE_CHANGE_FRAME) {
            frames = DANCE_CHANGE_FRAME - frame;
        }
        const u16 target = m_TargetAngle;
        u32 current = m_pNpc->m_Rotation.y.value;
        if (current <= target) {
            current += 0x10000;
        }
        const u16 angle = current - static_cast<u32>(static_cast<f32>(current - target) / frames);
        m_pNpc->m_Rotation.y.value = angle;
        m_pNpc->m_PrevRotation.y.value = angle;
    }
    if (m_pNpc->m_pModel->m_AnimIds[GetMainAnimSlot(m_pNpc->m_pModel)] != HumanAnimName::MR_DANCE_1) {
        return;
    }
    if (!model->m_Anim.m_Anims[slot].IsFramePassed(DANCE_CHANGE_FRAME)) {
        return;
    }
    NpcModel* npcModel = m_pNpc->vf_0xFC();
    if (npcModel == NULL) {
        return;
    }
    const s8 isMka = m_StartArgs.isOtherModel;
    if (((npcModel->m_Flags & NpcModelBase::FLAG_MKA_MODEL) != 0) == isMka) {
        return;
    }
    if (isMka) {
        npcModel->SetupMkaModel();
        m_pNpc->m_Audio.StartSound(SE_ACT_PKN_DISAPPEAR);
    } else {
        npcModel->SetupModelNoMka();
    }
    // (the model is new: the animation goes on from the frame of the change)
    npcModel->PlayAnim(HumanAnimName::MR_DANCE_1, HumanModel::PLAY_MODE_OF_ANIM, 0, DANCE_CHANGE_FRAME, 1.0f, 0.0f, NULL,
                       0);
}

// 0x006EE3A8 (name is ours)
void NpcAction::Update2State20()
{
    HumanModel* model = m_pNpc->m_pModel;
    const u32 slot = GetMainAnimSlot(model);
    if (m_pNpc->m_pModel->m_AnimIds[GetMainAnimSlot(m_pNpc->m_pModel)] != HumanAnimName::MR_DANCE_1) {
        return;
    }
    if (!model->m_Anim.m_Anims[slot].IsFinished()) {
        return;
    }
    m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, m_StartArgs.morphFrames, NULL, 0);
    NpcHeadCtrl* head = &m_pNpc->m_HeadCtrl;
    if (head->m_pEnd - head->m_pBegin > 1) {
        head->m_pEnd--;
    }
    m_IsHeadPushed = false;
    m_IsInterruptible = true;
}

// 0x006EE4D8 (name is ours)
s32 NpcAction::RequestState9(u8 priority, const nn::math::VEC3* target, const s16* turnStep, u8 turnDirection,
                              f32 arriveDistance)
{
    const f32 speed = m_MoveSpeeds[1];
    s_RequestParam.speed = speed;
    s_RequestParam.accel = speed * MOVE_ACCEL_RATE;
    const s16 angle = 0;
    return SetRequest(9, priority, target, arriveDistance, MOVE_MORPH_FRAMES, &angle, turnStep, turnDirection,
                      &s_RequestParam);
}

// 0x006EE544 (name is ours)
bool NpcAction::RequestState23(u8 priority)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    return SetRequest(23, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle, &turnStep, false,
                      &PARAM_STOP);
}

// 0x006EE5A8 (name is ours)
s32 NpcAction::RequestState8(u8 priority, const nn::math::VEC3* target, const s16* turnStep, u8 turnDirection,
                              f32 arriveDistance)
{
    const f32 speed = m_MoveSpeeds[0];
    s_RequestParam.speed = speed;
    s_RequestParam.accel = speed * MOVE_ACCEL_RATE;
    const s16 angle = 0;
    return SetRequest(8, priority, target, arriveDistance, MOVE_MORPH_FRAMES, &angle, turnStep, turnDirection,
                      &s_RequestParam);
}

// 0x006EE614 (name is ours)
bool NpcAction::RequestState28(u8 priority, s8 isGuest)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    if (!SetRequest(28, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle, &turnStep, false,
                    &PARAM_STOP)) {
        return false;
    }
    m_RequestArgs.isOtherModel = isGuest;
    return true;
}

// 0x006EE68C (name is ours)
bool NpcAction::RequestState14(u8 priority, u16 animId, u8 unknown2C, f32 frame, f32 morphFrames, u8 unknown2D)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    if (!SetRequest(14, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, morphFrames, &angle, &turnStep, false,
                    &PARAM_STOP)) {
        return false;
    }
    m_RequestArgs.animId = animId;
    m_RequestArgs.frame = frame;
    m_RequestArgs.unknown2C = unknown2C;
    m_RequestArgs.unknown2D = unknown2D;
    return true;
}

// 0x006EE720 (name is ours)
void NpcAction::SubState0()
{
    m_TargetAngle = m_StartArgs.angle;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    if (static_cast<s16>(m_pNpc->m_Rotation.y.value) == m_TargetAngle) {
        BeginWalk();
        m_SubState = 1;
    }
}

// 0x006EE778 (name is ours)
bool NpcAction::RequestState18(u8 priority, const SvFgName* tool)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    if (!SetRequest(18, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle, &turnStep, false,
                    &PARAM_STOP)) {
        return false;
    }
    m_RequestArgs.item = *tool;
    return true;
}

// 0x006EE800 (name is ours)
bool NpcAction::RequestState19(u8 priority, s8 isPkn)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    if (!SetRequest(19, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle, &turnStep, false,
                    &PARAM_STOP)) {
        return false;
    }
    m_RequestArgs.isOtherModel = isPkn;
    return true;
}

// 0x006EE878 (name is ours)
bool NpcAction::RequestState20(u8 priority, s8 isMka)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    if (!SetRequest(20, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, MOVE_MORPH_FRAMES, &angle, &turnStep, false,
                    &PARAM_STOP)) {
        return false;
    }
    m_RequestArgs.isOtherModel = isMka;
    return true;
}

// 0x006EE8F0 (name is ours)
void NpcAction::Update()
{
    ApplyRequest();
    if (m_pState != NULL && m_pState->update != NULL) {
        (this->*m_pState->update)();
    }
    m_pNpc->m_PrevRotation.y.value = m_TargetAngle;
    if (m_IsKeepSpeed) {
        m_TurnDelta = 0;
    } else {
        m_TurnDelta = ChaseAngle(&m_pNpc->m_Rotation.y, m_TargetAngle, m_TurnStep, m_TurnDirection);
    }
}

// 0x006EE994 (name is ours)
bool NpcAction::BeginState2()
{
    const bool result = BeginWalk();
    SyncNetTarget();
    return result;
}

// 0x006EE9B4 (name is ours)
void NpcAction::UpdateState2()
{
    UpdateWalk();
}

// 0x006EE9B8 (name is ours)
bool NpcAction::BeginState3()
{
    const bool result = BeginWalk();
    SyncNetTarget();
    return result;
}

// 0x006EE9D8 (name is ours)
void NpcAction::UpdateState3()
{
    UpdateWalk();
}

// 0x006EE9DC (name is ours)
bool NpcAction::BeginState4()
{
    const bool result = BeginTurn();
    if (m_pNpc->Func7533C4() && !m_RequestUnknown4A8) {
        u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
        if (net != NULL) {
            net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
            net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
            net[8]++;
            m_Unknown552 = net[8];
            net[9] = static_cast<u16>(m_Args.angle) >> 8;
            net[10] = static_cast<u16>(m_Args.turnStep) >> 4;
        }
    }
    return result;
}

// 0x006EEA80 (name is ours)
void NpcAction::UpdateState4()
{
    const u16 turnAnimId = m_pNpc->m_Anims.moveIds[0];
    m_TargetAngle = m_StartArgs.angle;
    m_TurnStep = m_StartArgs.turnStep;
    m_Param = m_StartArgs.moveParam;
    if (static_cast<s16>(m_pNpc->m_Rotation.y.value) == m_TargetAngle) {
        if (!m_IsInterruptible) {
            m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, m_Args.morphFrames, NULL, 0);
            m_IsInterruptible = true;
        }
    } else if (m_IsInterruptible) {
        m_pNpc->m_pModel->PlayAnim(turnAnimId, 1, 0, 0.0f, 1.0f, m_Args.morphFrames, NULL, 0);
        m_IsInterruptible = false;
    }
}

// 0x006EEB7C (name is ours)
void NpcAction::SetStartParam(const Param* param)
{
    m_StartArgs.moveParam = *param;
    if (m_RequestState < STATE_NUM) {
        m_RequestArgs.moveParam = *param;
    }
}

// 0x006EEBA4 (name is ours)
bool NpcAction::BeginState0()
{
    Reset();
    m_TargetAngle = m_pNpc->m_Rotation.y.value;
    HumanModel* model = m_pNpc->m_pModel;
    const u16 waitAnimId = m_pNpc->m_Anims.waitId;
    if (IsChairWaitAnim(model->m_AnimIds[HumanModel::ANIM_SLOT_BODY]) &&
        model->m_AnimIds[HumanModel::ANIM_SLOT_ARMS] != HumanAnimName::COUNT) {
        // (sitting: only the arms stop)
        model->StopAnim(HumanModel::ANIM_SLOT_ARMS, MOVE_MORPH_FRAMES);
    } else {
        model->PlayAnim(waitAnimId, 1, 0, 0.0f, 1.0f, m_Args.morphFrames, NULL, 0);
    }
    if (m_pNpc->Func7533C4() && !m_RequestUnknown4A8) {
        u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
        if (net != NULL) {
            net[7] = (net[7] & ~0x3F) | (m_State & 0x3F);
            net[7] = (net[7] & ~0xC0) | (m_Priority << 6);
            net[8]++;
            m_Unknown552 = net[8];
        }
    }
    m_IsInterruptible = false;
    return true;
}

// 0x006EECC8 (name is ours)
void NpcAction::UpdateState0()
{
    m_IsInterruptible = true;
    if (m_pNpc->Func7533C4()) {
        return;
    }
    const u8* net = reinterpret_cast<u8*>(m_pNpc->m_pNetRecord);
    if (net == NULL || m_Unknown555) {
        return;
    }
    // (another player's NPC walks to the position of its owner)
    if (MoveToPackedPosition(net)) {
        const s16 angle = static_cast<s16>(net[3] << 8);
        Reset();
        m_TargetAngle = angle;
        m_pNpc->m_pModel->PlayAnim(m_pNpc->m_Anims.waitId, 1, 0, 0.0f, 1.0f, MOVE_MORPH_FRAMES, NULL, 0);
    }
}

// 0x006EED90 (name is ours)
bool NpcAction::BeginState1()
{
    const bool result = BeginWalk();
    SyncNetTarget();
    return result;
}

// 0x006EEDB0 (name is ours)
void NpcAction::UpdateState1()
{
    UpdateWalk();
}

// 0x006E7C88 (name is ours)
void NpcAction::ChangeState(u8 state, u8 priority)
{
    if (state >= STATE_NUM) {
        state = 0;
    }
    if (m_pState != NULL && m_pState->end != NULL) {
        (this->*m_pState->end)();
    }
    m_State = state;
    m_SubState = 0;
    const StateInfo* info = &s_States[state];
    m_pState = info;
    m_Priority = priority;
    if (info != NULL && info->begin != NULL) {
        (this->*info->begin)();
    }
}

// 0x006E7D54 (name is ours)
s32 NpcAction::SetRequest(u8 state, u8 priority, const nn::math::VEC3* target, f32 arriveDistance, f32 morphFrames,
                                       const s16* angle, const s16* turnStep, u8 turnDirection, const Param* moveParam)
{
    if (priority < m_RequestPriority && m_RequestState < STATE_NUM) {
        return 0;
    }
    m_RequestState = state;
    m_RequestPriority = priority;
    m_RequestUnknown4A8 = m_Unknown554;
    m_RequestArgs.Clear();
    m_RequestArgs.target = *target;
    if (arriveDistance <= 0.0f) {
        arriveDistance = MIN_ARRIVE_DISTANCE;
    }
    m_RequestArgs.moveParam = *moveParam;
    m_RequestArgs.angle = *angle;
    m_RequestArgs.turnStep = *turnStep;
    m_RequestArgs.morphFrames = morphFrames;
    m_RequestArgs.arriveDistance = arriveDistance;
    m_RequestArgs.turnDirection = turnDirection;
    return 1;
}

// 0x006EA198 (name is ours)
s32 NpcAction::RequestState2(u8 priority, const nn::math::VEC3* target, const s16* turnStep, u8 turnDirection, f32 arriveDistance)
{
    const f32 speed = m_MoveSpeeds[1];
    s_RequestParam.speed = speed;
    s_RequestParam.accel = speed * MOVE_ACCEL_RATE;
    const s16 angle = 0;
    return SetRequest(2, priority, target, arriveDistance, MOVE_MORPH_FRAMES, &angle, turnStep, turnDirection, &s_RequestParam);
}

// 0x006EA6CC (name is ours)
s32 NpcAction::RequestState3(u8 priority, const nn::math::VEC3* target, const s16* turnStep, u8 turnDirection, f32 arriveDistance)
{
    const f32 speed = m_MoveSpeeds[2];
    s_RequestParam.speed = speed;
    s_RequestParam.accel = speed * MOVE_ACCEL_RATE;
    const s16 angle = 0;
    return SetRequest(3, priority, target, arriveDistance, MOVE_MORPH_FRAMES, &angle, turnStep, turnDirection, &s_RequestParam);
}

// 0x006EA738 (name is ours)
s32 NpcAction::RequestState4(u8 priority, const s16* angle, const s16* turnStep, u8 turnDirection, f32 morphFrames)
{
    return SetRequest(4, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, morphFrames, angle, turnStep, turnDirection, &PARAM_STOP);
}

// 0x003042C8 (name is ours)
s32 NpcAction::RequestState27(u8 priority)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    return SetRequest(27, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, 0.0f, &angle, &turnStep, false, &PARAM_UNKNOWN_CC);
}

// 0x006EA77C (name is ours)
s32 NpcAction::RequestState0(u8 priority, f32 morphFrames)
{
    const s16 angle = 0;
    const s16 turnStep = 0;
    return SetRequest(0, priority, &VEC3_ZERO, STAND_ARRIVE_DISTANCE, morphFrames, &angle, &turnStep, false, &PARAM_STOP);
}

// 0x006EA7D4 (name is ours)
s32 NpcAction::RequestState1(u8 priority, const nn::math::VEC3* target, const s16* turnStep, u8 turnDirection, f32 arriveDistance)
{
    const f32 speed = m_MoveSpeeds[0];
    s_RequestParam.speed = speed;
    s_RequestParam.accel = speed * MOVE_ACCEL_RATE;
    const s16 angle = 0;
    return SetRequest(1, priority, target, arriveDistance, MOVE_MORPH_FRAMES, &angle, turnStep, turnDirection, &s_RequestParam);
}

// 0x006EA840 (name is ours)
void NpcAction::SetAngle(const s16* angle)
{
    m_StartArgs.angle = *angle;
    if (m_RequestState < STATE_NUM) {
        m_RequestArgs.turnStep = *angle;
    }
}

// 0x006EEDB4 (name is ours)
NpcAction::NpcAction(AudioObjNpc* audio)
    : m_State(STATE_NUM), m_Unknown31(STATE_NUM), m_Unknown32(STATE_NUM), m_pState(NULL), m_IsInterruptible(true),
      m_Priority(0), m_AnimId(HumanAnimName::COUNT), m_Unknown524(1), m_pPendingTops(NULL), m_pPendingTool(NULL),
      m_SubState(0), m_Unknown551(2), m_Unknown554(0), m_Unknown555(0)
{
    m_Emoticon.m_pAudio = audio;
    m_MoveSpeeds[0] = 0.82f;
    m_MoveSpeeds[1] = 1.42f;
    m_MoveSpeeds[2] = 2.0f;
    m_MoveSpeeds[3] = 1.25f;
    m_MoveSpeeds[4] = 0.8f;
    m_Args.Clear();
    m_StartArgs.Clear();
    m_RequestState = STATE_NUM;
    m_RequestPriority = 0;
    m_RequestUnknown4A8 = 0;
    m_RequestArgs.Clear();
}

// 0x006EF008 slot 0x00
// 0x006EEFC4 (deleting dtor)
NpcAction::~NpcAction()
{
    // (only the members are destroyed)
}

// 0x00770BF8 (name is ours)
bool NpcAction::IsRequested(u8 state) const
{
    return m_RequestState == state;
}

// 0x00770C0C (name is ours)
bool NpcAction::HasRequest() const
{
    return m_RequestState < STATE_NUM;
}
