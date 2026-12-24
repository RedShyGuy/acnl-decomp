#include "Ac/dAcNpcSp.h"
#include "Player/dPlayerWork.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcPlayer.h"
#include "Bs/dBsNpcMgr.h"
#include "demo/demo_Extern.h"
#include "field/dFdInfo.h"
#include "Human/dHumanModel.h"
#include "math/dAngle16.h"
#include "Npc/dNpcModel.h"
#include "Npc/dNpcSpTalkRecept.h"
#include "Npc/npc_Extern.h"
#include "Other/dSeadParticle.h"
#include "Particle/dParticleId.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundMgr.h"
#include "Sound/sound_Extern.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"
#include "script/dScriptExtern.h"
#include <string.h>
#include "Bs/dBsNpcMgrExtern.h"
#include "g3d/dSkeletalModel.h"
#include "script/dStrSpNpcNameLabel.h"

// (the static initializer 0x00785A2C of several files sets the floats of s_Params, s_GstInfo and the melody tables;
// not annotated)
// 0x0094EAC8
AcNpcSp::Params AcNpcSp::s_Params = {
    60, 60, 60, "tail2", FdInfo::UNIT_WORLD_SIZE_HALF_XF, FdInfo::UNIT_WORLD_SIZE_XF * 4.0f,
    FdInfo::UNIT_WORLD_SIZE_XF * 1.45f,
};
// 0x0094EAE4
stage::NpcInfo AcNpcSp::s_GstInfo(stage::NpcInfo::KIND_MODEL, 0, "gst");
// 0x009863D0
AcNpcSp::MelodyEntry AcNpcSp::s_MelodyEntries[10] = {
    {"lrn", 4, "lrn0"}, {"lrc", 4, "lrc0"}, {"lrs", 4, "lrs0"}, {"lrh", 4, "lrh0"}, {"lrd", 4, "lrd0"},
    {"LRN", 4, "lrn1"}, {"LRC", 4, "lrc1"}, {"LRS", 4, "lrs1"}, {"LRH", 4, "lrh1"}, {"LRD", 4, "lrd1"},
};
// 0x00986448
AcNpcSp::MelodyTable AcNpcSp::s_MelodyTable = {s_MelodyEntries, 10, NULL};

// 0x0060537C (name is ours)
void AcNpcSp::SetPosition(const nn::math::VEC3* position)
{
    const math::Angle16 angle = {0};
    vf_0xB8(0, position, angle);
}

// 0x006053A4 (name is ours)
void AcNpcSp::SetPositionToUnit(s32 x, s32 z)
{
    nn::math::VEC3 position;
    FdInfo::ToCenterWorld(&position, x, z);
    const math::Angle16 angle = {0};
    vf_0xB8(0, &position, angle);
}

// 0x006053E4 slot 0x150
void AcNpcSp::vf_0x150()
{
    const char* name = m_Info.model;
    const MelodyTable& table = s_MelodyTable;
    const char* melody;
    const MelodyEntry* entry = table.entries;
    for (; entry != table.entries + table.num; entry++) {
        if (std::strncmp(entry->code, name, entry->length) == 0) {
            melody = entry->melody;
            goto found;
        }
    }
    melody = table.defaultMelody;
found:
    if (melody != NULL) {
        name = melody;
    }
    SoundMgr::SPlayCharacterMelody(sead::SafeStringBase<char>(name));
}

// 0x0060547C (name is ours)
void AcNpcSp::StartWander()
{
    m_WaitTimer.value = GetRandom(50) + 10;
    m_HeadTimer.value = static_cast<u32>(GetRandomF(50.0f) + 10.0f);
    m_StuckFrames.value = 0;
    m_WanderGoal = *reinterpret_cast<const nn::math::VEC3*>(&m_Position);
    m_FailCount = 0;
    m_Action.RequestState0(0, g_Unknown8816A4);
}

// 0x0060551C (name is ours)
void AcNpcSp::UpdateWander()
{
    if (m_WaitTimer.value != 0) {
        m_WaitTimer.value--;
    }
    if (m_Speed != 0.0f && m_MoveTest.IsHit(bgcheck::MoveTest::HIT_SIDES)) {
        if (m_StuckFrames.value != static_cast<u32>(-1)) {
            m_StuckFrames.value++;
        }
    } else {
        m_StuckFrames.value = 0;
    }

    const Params& params = s_Params;
    if (m_StuckFrames.value > params.maxStuckFrames ||
        static_cast<u32>(m_MoveFrames) > params.maxMoveFrames) {
        m_MoveFrames = 0;
        m_StuckFrames.value = 0;
        m_Action.RequestState0(0, g_Unknown8816A4);
        m_WaitTimer.value = 0;
        return;
    }

    if (m_Action.m_IsInterruptible && (m_Action.m_State != 0 || m_WaitTimer.value == 0)) {
        if (static_cast<s32>(GetRandom(100)) > params.waitChance) {
            nn::math::VEC3 goal(0.0f, 0.0f, 0.0f);
            goal.z = GetRandomF(params.maxDistance - params.minDistance) + params.minDistance;
            math::Angle16 angle;
            angle.value = GetRandom(0x10000);
            RotateY(&goal, angle);
            goal.x += m_Position.x;
            goal.y += m_Position.y;
            goal.z += m_Position.z;
            FdInfo::ToCenterWorldWithUnitHeight(&goal, goal);
            bool found = nnmfolw::FindStraightWayEnd(&goal, reinterpret_cast<const nn::math::VEC3*>(&m_Position), &goal);
            if (!found) {
                if (++m_FailCount >= 5) {
                    goal = *reinterpret_cast<const nn::math::VEC3*>(&m_Position);
                    goal.z += GetRandomF(params.maxDistance) + params.minDistance;
                    FdInfo::ToCenterWorldWithUnitHeight(&goal, goal);
                    found = nnmfolw::FindStraightWayEnd(&goal, reinterpret_cast<const nn::math::VEC3*>(&m_Position),
                                                        &goal);
                }
            }
            if (found) {
                m_WanderGoal = goal;
                s16 turn = 0;
                if (IsFacing(&turn, &goal, &g_Unknown94E7AC)) {
                    m_Action.RequestState1(0, &goal, &g_Unknown9547DC, 0, NpcAction::ARRIVE_DISTANCES[0]);
                } else {
                    m_Action.RequestState5(0, &goal, &turn, &g_Unknown9547E2, 0, NpcAction::ARRIVE_DISTANCES[0]);
                }
                m_FailCount = 0;
            } else if (m_FailCount > 0) {
                m_WaitTimer.value = GetRandom(50) + 10;
                if (m_Action.m_State != 0) {
                    m_Action.RequestState0(0, g_Unknown8816A4);
                }
            }
        } else {
            m_WaitTimer.value = GetRandom(50) + 10;
            if (m_Action.m_State != 0) {
                m_Action.RequestState0(0, g_Unknown8816A4);
            }
        }
    }

    const nn::math::VEC3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
    if (player == NULL ||
        !m_pModel->m_HeadCtrl.IsInView(reinterpret_cast<const nn::math::VEC3*>(&m_Position), &m_Rotation, player,
                                       g_Unknown953D68, HumanModel::s_HeadViewHeight[0],
                                       HumanModel::s_HeadViewHeight[1], g_Unknown869488)) {
        const NpcHeadCtrl::Target* top = m_HeadCtrl.GetTop();
        if (top->kind != NpcHeadCtrl::KIND_SWING) {
            if (m_HeadTimer.value == 0 || --m_HeadTimer.value == 0) {
                m_HeadCtrl.Swing(0, 2, 0x400);
            }
            return;
        }
        if (top->count != 0) {
            return;
        }
    }
    m_HeadCtrl.LookAtMyPlayer(0);
    m_HeadTimer.value = static_cast<u32>(GetRandomF(50.0f) + 10.0f);
}

// 0x006059CC (name is ours)
NpcSpTalkRecept* AcNpcSp::GetRecept() const
{
    return static_cast<NpcSpTalkRecept*>(m_pRecept);
}

// 0x006059D4 slot 0xFC
NpcModel* AcNpcSp::vf_0xFC()
{
    return m_pSpModel;
}

// 0x006059DC (name is ours)
u8 AcNpcSp::FindPlayerInView(u8 player)
{
    u8 end;
    if (player == netgame::PLAYER_NO_MY_NO) {
        player = 0;
        end = netgame::PLAYER_NO_MY_NO;
    } else {
        end = player + 1;
    }
    for (s32 i = player; i < end; i++) {
        const nn::math::VEC3* position = PlayerGetActorPosition(i, true);
        if (position != NULL &&
            m_pModel->m_HeadCtrl.IsInView(reinterpret_cast<const nn::math::VEC3*>(&m_Position), &m_Rotation, position,
                                           NpcHeadCtrl::MY_PLAYER_DISTANCE, HumanModel::s_HeadViewHeight[0],
                                           HumanModel::s_HeadViewHeight[1], NpcHeadCtrl::MY_PLAYER_VIEW_ANGLE)) {
            return i;
        }
    }
    return netgame::PLAYER_NO_MY_NO;
}

// 0x00605A8C (name is ours)
bool AcNpcSp::TurnToReturnAngle()
{
    if (!m_Action.m_IsInterruptible) {
        return false;
    }
    if (static_cast<s16>(m_Rotation.y.value) == m_ReturnAngle.value) {
        return true;
    }
    m_Action.RequestState4(0, &m_ReturnAngle.value, &g_Unknown9547E2, 0, g_Unknown8816A4);
    return false;
}

// 0x00605AF4 (name is ours)
void AcNpcSp::Func605AF4()
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL && player->playerFlags.finishedFirstDay) {
        m_IsGst = true;
    }
}

// 0x00605B30 slot 0xF4
NpcModelBase* AcNpcSp::vf_0xF4()
{
    return m_pSpModel;
}

// 0x00605B38 (name is ours)
void AcNpcSp::TurnToPlayer()
{
    s16 angle = GetAngleTo(PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false)).value;
    m_Action.RequestState4(0, &angle, &g_Unknown9547E2, 0, g_Unknown8816A4);
}

// 0x00605B94 (name is ours)
void AcNpcSp::Func605B94()
{
    const math::Angle16 angle = {
        static_cast<u16>(GetAngleTo(PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false)).value - 0x8000)};
    PlayerStartWaitNpc(&angle, true, 9, 0, 0);
}

// 0x00605BEC (name is ours)
bool AcNpcSp::SetNpcMgrState(u8 stage, const stage::NpcEntry* entry)
{
    if (BsNpcMgr::s_Unknown95115C != NULL || BsNpcMgr::s_State.unk00 != stage::NAME_MAX) {
        return false;
    }
    BsNpcMgr::s_Unknown95115C = entry;
    BsNpcMgr::s_State.unk00 = stage;
    return true;
}

// 0x00605C30 slot 0x24
oml::framework::Result AcNpcSp::Calc()
{
    if (vf_0xB4()) {
        nn::math::MTX34 mtx;
        if (m_Action.m_State != 27 &&
            m_pModel->GetBoneMatrix(&mtx, m_pModel->m_BoneIndices[HumanModel::BONE_FEEL], false)) {
            if (m_GstWaitEffect.GetEmitterSet() == NULL) {
                SeadParticle::Start(&m_GstWaitEffect, PARTICLE_CGP_NPC_GST_WAIT,
                                    reinterpret_cast<const nn::math::VEC3*>(&m_Position), &ANGLE16_VEC3_ZERO,
                                    &VEC3_ONE, true, 0);
            }
            m_GstWaitEffect.SetMatrix(&mtx);
        } else if (!m_GstWaitEffect.IsFading()) {
            m_GstWaitEffect.Release();
        }
        if (m_TailBone >= 0) {
            const u8 state = m_Action.m_State;
            if ((state == 1 || state == 2 || state == 3 || state == 4 || state == 5 || state == 6 || state == 7 ||
                 state == 8 || state == 9 || state == 10) &&
                m_pModel->GetBoneMatrix(&mtx, m_TailBone, false)) {
                if (m_GstTailEffect.GetEmitterSet() == NULL) {
                    SeadParticle::Start(&m_GstTailEffect, PARTICLE_CGP_NPC_GST_TAIL,
                                        reinterpret_cast<const nn::math::VEC3*>(&m_Position), &ANGLE16_VEC3_ZERO,
                                        &VEC3_ONE, true, 0);
                }
                m_GstTailEffect.SetMatrix(&mtx);
            } else if (!m_GstTailEffect.IsFading()) {
                m_GstTailEffect.Release();
            }
        }
    }
    return AcNpc::Calc();
}

// 0x00605E04 slot 0x118
void AcNpcSp::vf_0x118()
{
    AcNpc::vf_0x118();
    if (m_HasReturnAngle) {
        m_pRecept->m_TalkCtrl.m_pEndCheck = &m_ReturnDelegate;
    }
}

// 0x00605F00 slot 0x00
// 0x00605E38 (deleting dtor)
AcNpcSp::~AcNpcSp()
{
    // (only the members are destroyed)
}

// 0x0075E148 slot 0xB4
u32 AcNpcSp::vf_0xB4()
{
    return m_IsGst;
}

// 0x0075E154 slot 0x100
void* AcNpcSp::vf_0x100()
{
    return m_pSpModel;
}

// 0x0075E15C slot 0xF8
void* AcNpcSp::vf_0xF8()
{
    return m_pSpModel;
}

// The Thumb part of AcNpcSp (the constructor and the steps of the initialization).
#pragma thumb

extern const u16 g_AcNpcDefaultAnims[4];

// 0x00116D59
AcNpcSp::AcNpcSp(NpcTalkRecept* recept, NpcModel* model)
    : AcNpc(recept, model), m_pSpModel(model), m_Follower(this),
      m_ReturnDelegate(this, &AcNpcSp::TurnToReturnAngle), m_ReturnAngle(0), m_HasReturnAngle(false), m_IsGst(false),
      m_TailBone(-1)
{
    m_WaitTimer.value = 0;
    m_HeadTimer.value = 0;
    m_StuckFrames.value = 0;
    m_FailCount = 0;
}

// 0x00300751
bool AcNpcSp::StartInitialize()
{
    const stage::NpcInfo* info = Func10C71C(reinterpret_cast<const stage::NpcInfo*>(GetArg()), NULL);
    const bool isGst = vf_0xB4();
    if (isGst) {
        SetArg(reinterpret_cast<u32>(&s_GstInfo));
    }
    if (!AcNpc::StartInitialize()) {
        return false;
    }
    if (isGst && info != NULL) {
        const UnknownA8513C::Entry* entry = g_UnknownA8513C.Find(info->model);
        if (entry != NULL && entry->villager >= 0) {
            SetNetIndex(entry->villager + 25);
        }
    }
    return true;
}

// 0x00303F21
bool AcNpcSp::EndInitialize()
{
    if (!AcNpc::EndInitialize()) {
        return false;
    }
    m_Follower.Setup(m_pModel);
    const UnknownA8513C::Entry* entry = g_UnknownA8513C.Find(m_Info.model);
    if (entry != NULL) {
        const s32 name = GetRecept()->m_Name;
        if (vf_0xB4()) {
            static_cast<NpcSpTalkRecept*>(m_pRecept)->m_Name = STR_SPNPC_NAME_WISP;
        } else if (name == -1) {
            static_cast<NpcSpTalkRecept*>(m_pRecept)->m_Name = entry->replyNumber;
        }
        static_cast<NpcSpTalkRecept*>(m_pRecept)->m_Voice = entry->voice;
        m_Audio.SetFootstepSize(entry->footstepSize);
    }
    if (vf_0xB4()) {
        m_Anims.SetSlow(g_AcNpcDefaultAnims[0]);
        m_Anims.SetMiddle(g_AcNpcDefaultAnims[0]);
        m_Anims.SetFast(g_AcNpcDefaultAnims[0]);
        m_TailBone = m_pModel->m_Model.GetBoneIndex(s_Params.tailBone);
    }
    return true;
}

#pragma arm
