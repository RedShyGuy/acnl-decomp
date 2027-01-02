#include "Ac/dAcNpc.h"
#include "ssys/ma/dVec3.h"
#include "ftr/dFtrApi.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcNpcHandle.h"
#include "Ac/dAcPlayer.h"
#include "applet/dErrEulaMgr.h"
#include "Bs/dBsBalloonChat.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSnowBallMgr.h"
#include "Bs/dBsStrcMgr.h"
#include "demo/demo_Api.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "g3d/dModel.h"
#include "Human/dHumanAnimName.h"
#include "Human/dHumanModel.h"
#include "math/dAngle16.h"
#include "net/dNet.h"
#include "netgame/netgame_Api.h"
#include "Npc/dNpcBuildStrcEscapeForeachCB.h"
#include "Npc/dNpcBuildStrEscapeSetupCandCB.h"
#include "Npc/dNpcLockPlayerPermitBit.h"
#include "Npc/dNpcTalkRecept.h"
#include "Npc/npc_Extern.h"
#include "graphic/dShadow.h"
#include "nw/gfx/res/gfx_ResModel.h"
#include "fgobj/dPlace.h"
#include "Other/dSeadParticle.h"
#include "Particle/dParticleId.h"
#include "Road/dRoadSearchCand.h"
#include "sound/dSoundMgr.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "demo/demo_Extern.h"
#include "sound/sound_Extern.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Other/dToolBankExtern.h"
#include "Other/dProcMgr.h"
#include "Human/dHumanFaceAnimControl.h"
#include "Npc/dNpcModelBase.h"
#include <float.h>
#include <math.h>
#include <string.h>

// the animations of a NPC before its derived class sets them (wait, slow, middle, fast)
// 0x008409D4
extern const u16 g_AcNpcDefaultAnims[4] = {AcNpc::Anims::ANIM_WAIT, AcNpc::Anims::ANIM_SLOW, AcNpc::Anims::ANIM_MIDDLE,
                                          AcNpc::Anims::ANIM_FAST};
// the frames of the steps of the movement animations
// 0x00840A14
extern const f32 g_AcNpcStepFrames0[2] = {0.0f, 8.0f};
// 0x00840A1C
extern const f32 g_AcNpcStepFrames1[2] = {0.0f, 12.0f};
// 0x00840A24
extern const f32 g_AcNpcStepFrames2[2] = {25.0f, 11.0f};
// where a NPC holds an item without user data ("hitem": y and z)
// 0x00840A2C
extern const f32 g_AcNpcHandItemOffset[2] = {0.0f, 2.0f};
// where a NPC holds a fish without user data ("fhitm")
// 0x00840A3C
extern const f32 g_AcNpcHandFishOffset[3] = {0.0f, 0.0f, 0.0f};


// the frames of the steps of the movement animations (the static initializer 0x0078458C builds them with the corners
// of the default NpcViewBox; meanings of the animations other than 13..16 unknown)
// 0x0098561C
AcNpc::AnimData g_AcNpcSteps[8] = {
    AcNpc::AnimData(13, g_AcNpcStepFrames0, 2, true),
    AcNpc::AnimData(14, g_AcNpcStepFrames0, 2, true),
    AcNpc::AnimData(15, g_AcNpcStepFrames0, 2, true),
    AcNpc::AnimData(16, g_AcNpcStepFrames0, 2, true),
    AcNpc::AnimData(0x19F, g_AcNpcStepFrames1, 2, true),
    AcNpc::AnimData(0x1A1, g_AcNpcStepFrames1, 2, true),
    AcNpc::AnimData(0x1A3, g_AcNpcStepFrames1, 2, true),
    AcNpc::AnimData(0x1A5, g_AcNpcStepFrames2, 2, true),
};
// the corners of the default NpcViewBox
// 0x0098567C
ssys::ma::Vec3 g_AcNpcViewBoxMin(FdInfo::UNIT_WORLD_SIZE_XF * -13.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_XF * -20.0f);
// 0x00985688
ssys::ma::Vec3 g_AcNpcViewBoxMax(FdInfo::UNIT_WORLD_SIZE_XF * 13.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_XF * 7.0f);
// (the static initializer also writes two globals of NpcAction: an angle and a distance)
// 0x0094E7AC
math::Angle16 g_Unknown94E7AC(0x4000);
// 0x0094E7B4
f32 g_Unknown94E7B4 = static_cast<f32>(static_cast<u16>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f));

// (the static initializer of the file: the step frames, the box and the two globals above)
// 0x0078458C (static initializer)


namespace {
// the user data of a resource (the fields the game reads; names are ours)
struct ResUserData
{
    u32 _0[2];      // 0x00
    s32 type;       // 0x08 (0: floats, 1: integers)
    u32 _C;         // 0x0C
    union {
        f32 floats[2];
        s32 ints[1];
    };              // 0x10
};

// the user data of name of a scene object (NULL: none)
inline const ResUserData* FindUserData(const nw::gfx::res::ResSceneObject& object, const char* name)
{
    const s32 index = object.GetUserDataIndex(name);
    if (index < 0 || object.GetUserDataCount() <= index) {
        return NULL;
    }
    return static_cast<const ResUserData*>(object.GetUserData(index));
}

// the record gets the position, the angle and the stage of npc
inline void WriteNetRecord(NpcNetPacketMgr::Record* record, const AcNpc* npc)
{
    const u32 x = static_cast<u32>(npc->m_Position.x);
    const u32 z = static_cast<u32>(npc->m_Position.z);
    record->xLow = x;
    record->xHigh = (x & 0xF00) >> 8;
    record->zLow = z;
    record->zHigh = z >> 4;
    record->angle = static_cast<u16>(npc->m_Rotation.y.value) >> 8;
    record->stage = stage::GetCurrent();
}

// the record of index (NULL: none)
inline NpcNetPacketMgr::Record* GetNetRecord(NpcNetPacketMgr* mgr, u8 index)
{
    if (index < NpcNetPacketMgr::RECORD_NUM && mgr != NULL) {
        return &mgr->m_Records[index];
    }
    return NULL;
}

// the unit x, z is no candidate of search
template <typename T>
inline void RemoveCandidate(T* search, s32 x, s32 z)
{
    RoadSearchPos pos;
    pos.x = x;
    pos.z = z;
    if (search->IsInRange(pos, search->m_Width, search->m_Height)) {
        search->m_pCandidates->Remove(search->GetIndex(x, z, search->m_pCandidates->m_Width));
    }
}
} // namespace

// 0x00578480 slot 0x90
void AcNpc::vf_0x90(u8 /* message */)
{
    // empty (in the original too)
}

// 0x00578484 slot 0x13C
void AcNpc::vf_0x13C(AcStrc* /* structure */, u8 /* message */)
{
    // empty (in the original too)
}

// 0x0057848C slot 0x120
void AcNpc::vf_0x120()
{
    if (IsFlag(FLAG_UNKNOWN_9)) {
        m_Flags.Set(FLAG_UNKNOWN_9, false);
        vf_0x150();
    }
    NpcNetPacketMgr::Record* record = m_pNetRecord;
    if (netgame::IsMultiplePlayer() && record != NULL) {
        record->player = netgame::GetMyPlayerNo();
        vf_0xE0();
    }
}

// 0x0057850C slot 0x144
bool AcNpc::vf_0x144()
{
    return true;
}

// 0x00578514 (name is ours)
void AcNpc::AddHandle(AcNpcHandle* handle)
{
    if (handle != NULL) {
        handle->m_pNext = m_Handles.m_pFirst;
        m_Handles.m_pFirst = handle;
        handle->m_pNpc = m_Handles.m_pNpc;
    }
}

// 0x00578534 slot 0xBC
bool AcNpc::OnBuild(s32 x0, s32 z0, s32 x1, s32 z1, u8 /* flag */)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, m_Position);
    if (x0 > x || x > x1 || z0 > z || z > z1) {
        return true;
    }

    RoadSearchCand<11, 11, IRootLocateRelative> search;
    search.SetRoot(x - 5, z - 5);
    search.Initialize();
    NpcBuildStrcEscapeForeachCB foreachCB(&search);
    search.ForEachNode(&foreachCB);
    NpcBuildStrEscapeSetupCandCB setupCB(x0, z0, x1, z1);
    search.SetupCandidates(x, z, &setupCB);

    // not at the own player
    s32 otherX;
    s32 otherZ;
    const ssys::ma::Vec3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, false);
    if (player != NULL) {
        FdInfo::ToUnit(otherX, otherZ, *player);
        RemoveCandidate(&search, otherX, otherZ);
        RemoveCandidate(&search, otherX + 1, otherZ);
        RemoveCandidate(&search, otherX - 1, otherZ);
    }
    // nor at the NPCs before this one
    if (BsNpcMgr::s_pInstance != NULL) {
        for (AcNpc** it = BsNpcMgr::s_pInstance->m_Npcs.first; it != BsNpcMgr::s_pInstance->m_Npcs.last; it++) {
            AcNpc* npc = *it;
            if (npc == this) {
                break;
            }
            if (npc != NULL) {
                FdInfo::ToUnit(otherX, otherZ, npc->m_Position);
                RemoveCandidate(&search, otherX, otherZ);
            }
        }
    }

    const s32 index = search.m_pCandidates->Pick();
    if (index < 0) {
        return false;
    }
    x = index % search.m_pCandidates->m_Width;
    z = index / search.m_pCandidates->m_Width;
    x += search.GetRootX();
    z += search.GetRootZ();
    ssys::ma::Vec3 position;
    FdInfo::ToCenterWorldWithUnitHeight(&position, x, z);
    vf_0xB8(7, &position, m_Rotation.y);
    return true;
}

// 0x00578A1C slot 0x94
void AcNpc::vf_0x94()
{
    // empty (in the original too)
}

// 0x00578A20 (name is ours)
void AcNpc::Func578A20()
{
    if (netgame::IsMultiplePlayer() && IsFlag(FLAG_NET) && m_pNetRecord != NULL) {
        m_Unknown938 = 0xFFFFFFFF;
        m_Flags.On(FLAG_NET_WAIT);
        AskTime(m_NetIndex);
    }
}

// 0x00578A78 slot 0x68
bool AcNpc::vf_0x68(u32 /* value */)
{
    NpcTalkRecept* recept = m_pRecept;
    if (!recept->m_Unknown20D && !recept->m_TalkCtrl.IsActive()) {
        return true;
    }
    return false;
}

// 0x00578AA8 (name is ours)
bool AcNpc::IsFacing(math::Angle16* angle, const ssys::ma::Vec3* target, const math::Angle16& threshold)
{
    const math::Angle16 toTarget = Actor::CalcAngleY(&m_Position, target);
    *angle = toTarget;
    s32 diff = static_cast<s16>(toTarget.value - m_Rotation.y.value);
    if (diff < 0) {
        diff = -diff;
    }
    s32 limit = static_cast<s16>(threshold.value);
    if (limit < 0) {
        limit = -limit;
    }
    return diff < limit;
}

// 0x00578B00 (name is ours)
void AcNpc::RemoveHandle(AcNpcHandle* handle)
{
    AcNpcHandle** link = &m_Handles.m_pFirst;
    while (*link != handle) {
        link = &(*link)->m_pNext;
    }
    *link = handle->m_pNext;
    handle->m_pNpc = NULL;
    handle->m_pNext = NULL;
}

// 0x00578B3C (name is ours)
bool AcNpc::OrderTalk()
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (Func7533C4() || vf_0x70(player)) {
        return demo::MakeOrderDefaultTalk(this);
    }
    return false;
}

// 0x00578B90 slot 0xE0
void AcNpc::vf_0xE0()
{
    NpcNetPacketMgr::Record* record = m_pNetRecord;
    if (record == NULL || record->state == NpcNetPacketMgr::STATE_2) {
        return;
    }
    WriteNetRecord(record, this);
    SendRecord(record, m_NetIndex, true);
}

// 0x00578C24 slot 0x6C
bool AcNpc::vf_0x6C()
{
    return m_pRecept->m_TalkCtrl.m_pStartCheck != NULL;
}

// 0x00578C38 slot 0x15C
void AcNpc::vf_0x15C()
{
    // empty (in the original too)
}

// 0x00578C3C slot 0x160
void AcNpc::vf_0x160()
{
    // empty (in the original too)
}

// 0x00578C40 slot 0x124
void AcNpc::vf_0x124()
{
    m_HeadCtrl.Push();
    if (!m_HeadCtrl.m_Unknown8C) {
        m_HeadCtrl.LookAtPlayer(1);
    }
    m_BodyUnknownBackup = m_BodyUnknown;
    m_BodyGrowFrames = 10;
    m_BodyRadius = m_Cylinder.m_Radius;
}

// 0x00578D40 slot 0xEC
bool AcNpc::vf_0xEC(const void* arg)
{
    const u8* message = static_cast<const u8*>(arg);
    if (message != NULL && (message[1] & 0xF) == 1) {
        m_Flags.Set(FLAG_UNKNOWN_20, true);
        m_Flags.Set(FLAG_UNKNOWN_23, true);
        if (netgame::IsMultiplePlayer()) {
            NpcNetPacketMgr::Record* record = m_pNetRecord;
            Func29D4C8(record, m_NetIndex);
        }
    }
    return true;
}

// 0x00578DA8 slot 0x140
void AcNpc::vf_0x140()
{
    // empty (in the original too)
}

// 0x00578DAC slot 0xC0
bool AcNpc::OnPreview(s32 /* x0 */, s32 /* z0 */, s32 /* x1 */, s32 /* z1 */, u8 /* flag */)
{
    m_Flags.Set(FLAG_PREVIEW_HIDDEN, true);
    m_Flags.Set(FLAG_PREVIEW, true);
    return true;
}

// 0x00578DE0 slot 0xE4
void AcNpc::vf_0xE4()
{
    NpcNetPacketMgr::Record* record;
    if (!netgame::IsMultiPlayer() || (record = m_pNetRecord) == NULL) {
        return;
    }
    ReceiveRecord(record, m_NetIndex);
    if (record->state == NpcNetPacketMgr::STATE_3 && netgame::IsStageControl()) {
        record->state = NpcNetPacketMgr::STATE_0;
        record->counter++;
    }
    if (record->state == NpcNetPacketMgr::STATE_2) {
        Func579F50();
        return;
    }
    if (netgame::IsMultiPlayer() && IsFlag(FLAG_UNKNOWN_19) && !m_pRecept->m_Unknown20D &&
        !m_pRecept->m_TalkCtrl.IsActive()) {
        SetIndex(m_DemoIndex);
        m_Flags.Set(FLAG_UNKNOWN_19, false);
        SetFlag2();
    }
}

// 0x00578EDC slot 0x11C
void AcNpc::vf_0x11C()
{
    NpcTalkRecept* recept = m_pRecept;
    if (recept->m_Unknown20E) {
        recept->m_Unknown20E = false;
        demo::EndTalk3(this);
    } else {
        demo::EndTalk(this);
    }
    Func57965C();
    m_Flags.Set(FLAG_UNKNOWN_23, false);
}

// 0x00578F64 (name is ours)
void AcNpc::LoadUserData(nw::gfx::res::ResModel res)
{
    const ResUserData* data = FindUserData(res, "hitem");
    if (data != NULL && data->type == 0) {
        m_pHandItemOffset = data->floats;
    }
    data = FindUserData(res, "fhitm");
    if (data != NULL && data->type == 0) {
        m_pHandFishOffset = data->floats;
    }
    data = FindUserData(res, "heady");
    if (data != NULL) {
        if (data->type == 0) {
            m_TopOffsetY = data->floats[0];
        }
    } else {
        m_TopOffsetY = 0.0f;
    }
    data = FindUserData(res, "looky");
    if (data != NULL) {
        if (data->type == 0) {
            m_HeadOffsetY = data->floats[0];
        }
    } else {
        m_HeadOffsetY = 0.0f;
    }
    data = FindUserData(res, "colh");
    if (data != NULL && data->type == 0) {
        m_Cylinder.m_Height = data->floats[0];
        m_BodyHeight = data->floats[0];
    }
    data = FindUserData(res, "shr");
    if (data != NULL && data->type == 0) {
        m_ShadowRadiusZ = data->floats[0];
        m_ShadowRadiusX = data->floats[0];
    }
    data = FindUserData(res, "umbs");
    if (data != NULL && data->type == 0) {
        m_ToolScale = data->floats[0];
    }
    data = FindUserData(res, "footp");
    if (data != NULL) {
        if (data->type == 1) {
            m_FootMarkKind = data->ints[0];
            if (m_FootMarkKind < FootMark::KIND_S00) {
                m_FootMarkKind = FootMark::KIND_S00;
            }
        }
    } else {
        m_FootMarkKind = FootMark::KIND_S00;
    }
    data = FindUserData(res, "foots");
    if (data != NULL) {
        if (data->type == 0) {
            m_FootMarkScaleX = data->floats[0];
            m_FootMarkScaleZ = data->floats[1];
        }
    } else {
        m_FootMarkScaleX = 1.0f;
        m_FootMarkScaleZ = 1.0f;
    }
    data = FindUserData(res, "move");
    if (data != NULL) {
        if (data->type == 1) {
            m_Action.m_Unknown524 = data->ints[0];
            if (m_Action.m_Unknown524 < 4) {
                const NpcMoveSpeeds& speeds = g_UnknownA843E4[m_Action.m_Unknown524];
                m_Action.m_MoveSpeeds[0] = speeds.speeds[0];
                m_Action.m_MoveSpeeds[1] = speeds.speeds[1];
                m_Action.m_MoveSpeeds[2] = speeds.speeds[2];
                m_Action.m_MoveSpeeds[3] = g_Unknown881B40;
                m_Action.m_MoveSpeeds[4] = g_Unknown881B44;
            }
        }
    } else {
        m_Action.m_Unknown524 = 1;
        const NpcMoveSpeeds& speeds = g_UnknownA843E4[1];
        m_Action.m_MoveSpeeds[0] = speeds.speeds[0];
        m_Action.m_MoveSpeeds[1] = speeds.speeds[1];
        m_Action.m_MoveSpeeds[2] = speeds.speeds[2];
        m_Action.m_MoveSpeeds[3] = g_Unknown881B40;
        m_Action.m_MoveSpeeds[4] = g_Unknown881B44;
    }
}

// 0x00579334 slot 0x138
void AcNpc::vf_0x138(AcStrc* /* structure */)
{
    // empty (in the original too)
}

// 0x00579338 slot 0xC8
s32 AcNpc::SetFollowGoal(const ssys::ma::Vec3* /* goal */, u32 /* doorKind */)
{
    return 0;
}

// 0x00579340 slot 0x150
void AcNpc::vf_0x150()
{
    // empty (in the original too)
}

// 0x00579344 (name is ours)
bool AcNpc::ApplyNetRecord()
{
    NpcNetPacketMgr::Record* record = m_pNetRecord;
    if (record == NULL || stage::GetCurrent() != record->stage) {
        return false;
    }
    ssys::ma::Vec3 position(static_cast<f32>(record->xLow + (record->xHigh << 8)), 0.0f,
                            static_cast<f32>(record->zLow + (record->zHigh << 4)));
    if (IsFlag(FLAG_FIXED_HEIGHT)) {
        position.y = m_Position.y;
    } else {
        position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    }
    m_Position = position;
    m_BackupPosition = position;
    const s16 angle = record->angle << 8;
    m_Rotation.y.value = angle;
    m_PrevRotation.y.value = angle;
    return true;
}

// 0x00579430 slot 0x128
void AcNpc::vf_0x128()
{
    m_BodyGrowFrames = -1;
    m_BodyUnknown = m_BodyUnknownBackup;
    if (m_HeadCtrl.GetNum() > 1) {
        m_HeadCtrl.Pop();
    }
}

// 0x00579470 (name is ours)
bool AcNpc::UpdateTalkPlayer()
{
    if (IsFlag(FLAG_NET) && m_pNetRecord != NULL) {
        const u8 player = m_pNetRecord->player;
        if (player != netgame::PLAYER_NO_INVALID && netgame::GetMyPlayerNo() != player) {
            m_TalkPlayer = player;
            return true;
        }
    }
    m_TalkPlayer = netgame::PLAYER_NO_INVALID;
    return false;
}

// 0x005794C8 (name is ours)
void AcNpc::AddUnit()
{
    if (BsNpcMgr::s_pInstance != NULL && BsNpcMgr::s_pInstance->AddActorUnit(this)) {
        m_Flags.On(FLAG_UNIT);
    }
}

// 0x00579504 (name is ours)
bool AcNpc::OrderTalk3()
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (Func7533C4() || vf_0x70(player)) {
        return demo::MakeOrderDefaultTalk3(this);
    }
    return false;
}

// 0x00579558 (name is ours)
void AcNpc::Func579558(DemoActor* actor)
{
    if (actor != NULL) {
        demo::AddRequest(GetId(), actor->GetId());
    }
}

// 0x00579588 (name is ours)
bool AcNpc::OrderTalk1()
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (Func7533C4() || vf_0x70(player)) {
        return demo::MakeOrderDefaultTalk1(this);
    }
    return false;
}

// 0x005795DC (name is ours)
void AcNpc::Func5795DC()
{
    m_UnknownAFE = 95;
}

// 0x005795EC slot 0xC4
bool AcNpc::OnPreviewEnd()
{
    m_Flags.Set(FLAG_PREVIEW_HIDDEN, false);
    m_Flags.Set(FLAG_PREVIEW, false);
    return true;
}

// 0x00579620 (name is ours)
void AcNpc::Func579620()
{
    if (Func7533C4() && netgame::IsMultiPlayer() && m_pNetRecord != NULL) {
        SendRecord(m_pNetRecord, m_NetIndex, false);
    }
}

// 0x0057965C (name is ours)
bool AcNpc::Func57965C()
{
    if (IsFlag(FLAG_UNKNOWN_20)) {
        NpcLockPlayerPermitBit* lock = NpcLockPlayerPermitBit::s_pInstance;
        if (lock != NULL && netgame::GetMyPlayerNo() == lock->m_Player) {
            NpcLockPlayerPermitBit::Release(m_NetIndex);
            return true;
        }
    }
    return false;
}

// 0x005796B0 (name is ours)
void AcNpc::RemoveUnit()
{
    if (IsFlag(FLAG_UNIT) && BsNpcMgr::s_pInstance != NULL && BsNpcMgr::s_pInstance->RemoveActorUnit(this)) {
        m_Flags.Clear(FLAG_UNIT);
    }
}

// 0x00579700 (name is ours)
bool AcNpc::OrderTalk4()
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (Func7533C4() || vf_0x70(player)) {
        return demo::MakeOrderDefaultTalk4(this);
    }
    return false;
}

// 0x00579754 slot 0x148
bool AcNpc::vf_0x148()
{
    if (m_pNetRecord != NULL) {
        m_Action.ApplyNetState(reinterpret_cast<const u8*>(m_pNetRecord));
    }
    return true;
}

// 0x00579770 (name is ours)
bool AcNpc::Func579770()
{
    if (m_UnknownAFE != 0) {
        m_UnknownAFE--;
        return false;
    }
    if (IsFlag(FLAG_NET_WAIT)) {
        if (m_Unknown938 <= static_cast<u32>(net::Net::s_Instance.GetSessionTime())) {
            m_Flags.Clear(FLAG_NET_WAIT);
        }
        return !IsFlag(FLAG_NET_WAIT);
    }
    if (IsFlag(FLAG_UNKNOWN_35)) {
        if (netgame::IsMultiplePlayer()) {
            m_Unknown938 = 0xFFFFFFFF;
            m_Flags.On(FLAG_NET_WAIT);
            AskTime(m_NetIndex);
        }
        return false;
    }
    if (netgame::IsMultiplePlayer() && IsFlag(FLAG_NET) && m_pNetRecord != NULL) {
        m_Unknown938 = 0xFFFFFFFF;
        m_Flags.On(FLAG_NET_WAIT);
        AskTime(m_NetIndex);
    }
    return false;
}

// 0x00579854 (name is ours)
void AcNpc::UpdateTalkEffects()
{
    if (IsFlag(FLAG_TALK_PLAYER) && IsFlag(FLAG_DRAWN) && !IsFlag(FLAG_UNKNOWN_39)) {
        const nw::gfx::Camera* camera =
            nw::gfx::DynamicCast<nw::gfx::Camera>(BsCamera::s_pInstance->m_MainG3dCamera.m_pNode);
        // the effects face the camera
        nn::math::MTX34 mtx(camera->m_ViewMatrix);
        f32 tmp = mtx.m[0][1];
        mtx.m[0][1] = mtx.m[1][0];
        mtx.m[1][0] = tmp;
        tmp = mtx.m[0][2];
        mtx.m[0][2] = mtx.m[2][0];
        mtx.m[2][0] = tmp;
        tmp = mtx.m[1][2];
        mtx.m[1][2] = mtx.m[2][1];
        mtx.m[2][1] = tmp;
        ssys::ma::Vec3 hand;
        if (m_pModel->GetBonePosition(&hand, m_pModel->m_BoneIndices[HumanModel::BONE_FEEL], false)) {
            mtx.m[0][3] = hand.x;
            mtx.m[1][3] = hand.y;
            mtx.m[2][3] = hand.z;
            if (m_TalkEffect.GetEmitterSet() != NULL) {
                m_TalkEffect.SetMatrix(&mtx);
            } else {
                SeadParticle::StartMatrix(&m_TalkEffect, PARTICLE_CGU_MP_TALK, &mtx, 0);
            }
        }
        HumanModel* player = PlayerGetHumanModel(m_TalkPlayer);
        if (player != NULL) {
            ssys::ma::Vec3 playerHand;
            if (player->GetBonePosition(&playerHand, player->m_BoneIndices[HumanModel::BONE_FEEL], false)) {
                mtx.m[0][3] = playerHand.x;
                mtx.m[1][3] = playerHand.y;
                mtx.m[2][3] = playerHand.z;
                if (m_PlayerTalkEffect.GetEmitterSet() != NULL) {
                    m_PlayerTalkEffect.SetMatrix(&mtx);
                } else {
                    SeadParticle::StartMatrix(&m_PlayerTalkEffect, PARTICLE_CGU_MP_TALK, &mtx, 0);
                }
            }
        }
    } else {
        if (m_PlayerTalkEffect.GetEmitterSet() != NULL) {
            m_PlayerTalkEffect.Release();
        }
        if (m_TalkEffect.GetEmitterSet() != NULL) {
            m_TalkEffect.Release();
        }
    }

    // the NPC turns to the angle of its record
    if (m_Action.m_State != 4 && m_pNetRecord != NULL) {
        const math::Angle16 angle(m_pNetRecord->angle << 8);
        if (ssys::ma::GetAngleDistance(angle.value, m_Rotation.y.value) > 0x100) {
            const math::Angle16 step(0x800);
            m_Action.SetStartAngle(angle);
            m_Action.SetAngle(step);
            m_Action.m_TargetAngle = angle;
            m_Action.m_TurnStep = step;
        }
    }
}

// 0x00579B0C (name is ours)
math::Angle16 AcNpc::GetAngleToPlayer(u32 player)
{
    AcPlayer* actor = PlayerGetActorEntry(static_cast<netgame::PlayerNo>(player), false);
    if (actor == NULL) {
        return m_Rotation.y;
    }
    return Actor::CalcAngleY(&m_Position, &actor->m_Position);
}

// 0x00579B54 slot 0x9C
s32 AcNpc::vf_0x9C()
{
    if (IsFlag(FLAG_UNKNOWN_25)) {
        if (IsFlag(FLAG_DRAWN)) {
            m_UnknownAF8 = 1;
            m_Flags.Set(FLAG_UNKNOWN_26, true);
            OrderTalk();
            return -1;
        }
        if (m_Info.kind == stage::NpcInfo::KIND_MODEL && m_Action.m_State != 27) {
            BsBalloonChat::s_pInstance->ShowSpecialNpc(m_Info.model);
            return -1;
        }
    }
    return 71;
}

// 0x00579C28 slot 0x154
void AcNpc::vf_0x154()
{
    // empty (in the original too)
}

// 0x00579C2C (name is ours)
void AcNpc::Func579C2C()
{
    if (demo::FindHolder(GetId()) != 0) {
        demo::RemoveHolder(GetId());
    }
}

// 0x00579C58 slot 0xFC
NpcModel* AcNpc::vf_0xFC()
{
    return NULL;
}

// 0x00579CA0 slot 0x12C
void AcNpc::vf_0x12C()
{
    // empty (in the original too)
}

// 0x00579CA4 slot 0x114
void AcNpc::vf_0x114()
{
    // empty (in the original too)
}

// 0x00579CA8 slot 0x130
void AcNpc::vf_0x130()
{
    // empty (in the original too)
}

// 0x00579CAC (name is ours)
void AcNpc::Func579CAC()
{
    if (netgame::IsMultiplePlayer()) {
        m_Unknown938 = 0xFFFFFFFF;
        OnFlag(FLAG_NET_WAIT);
        AskTime(m_NetIndex);
    }
}

// 0x00579CE4 slot 0x14C
bool AcNpc::vf_0x14C()
{
    sead::IDelegateR<bool>* check = m_pTalkCheck;
    if (check == NULL) {
        return true;
    }
    return check->invoke();
}

// 0x00579D04 slot 0x104
PlayerModel* AcNpc::vf_0x104()
{
    return NULL;
}

// 0x00579D0C slot 0xCC
void AcNpc::OnFallToPitfall()
{
    if (!IsFlag(FLAG_UNKNOWN_28) || !IsFlag(FLAG_DRAWN)) {
        return;
    }
    const ssys::ma::Vec3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return;
    }
    if (m_pModel->m_HeadCtrl.IsInView(static_cast<const ssys::ma::Vec3*>(&m_Position), &m_Rotation, player,
                                      FdInfo::UNIT_WORLD_SIZE_XF * 3.0f,
                                      HumanModel::s_HeadViewHeight[0], HumanModel::s_HeadViewHeight[1], 0x4000)) {
        m_SequenceTimer = 0;
        m_SequenceState = 0;
        OnFlag(FLAG_PITFALL);
        m_SequenceDelegate.mObject = this;
        m_SequenceDelegate.mMethod = &AcNpc::Func57A784;
        m_pSequence = &m_SequenceDelegate;
    }
}

// 0x00579DE4 (name is ours)
void AcNpc::Func579DE4(u8 a, u8 b)
{
    m_Flags.Set(FLAG_UNKNOWN_15, true);
    u8 kind;
    switch (a) {
    case 0:
        kind = 0;
        break;
    case 1:
        kind = 1;
        break;
    case 2:
        kind = 2;
        break;
    case 3:
        kind = 3;
        break;
    default:
        kind = 2;
        break;
    }
    PlayerStartAtchPose(kind);
    u16 animId;
    switch (b) {
    case 0:
        animId = HumanAnimName::ATCH_RIGHT;
        break;
    case 1:
        animId = HumanAnimName::ATCH_LEFT;
        break;
    case 2:
        animId = HumanAnimName::ATCH_UP;
        break;
    case 3:
        animId = HumanAnimName::ATCH_DOWN;
        break;
    default:
        animId = HumanAnimName::ATCH_POSE_2;
        break;
    }
    PlayerStartAtchPose(kind);
    m_Action.RequestState13(0, animId, 0.0f, g_Unknown8816A4, 2, 0);
}

// 0x00579EB0 slot 0xF4
NpcModelBase* AcNpc::vf_0xF4()
{
    return NULL;
}

// 0x00579EB8 slot 0xA4
void AcNpc::vf_0xA4()
{
    m_Audio.SetIsIgnoreMaster(false);
}

// 0x00579EC8 slot 0xD4
void AcNpc::OnMoveOutPitfall()
{
    if (IsFlag(FLAG_PITFALL)) {
        m_SequenceState = 5;
        m_SequenceTimer = 22;
    }
}

// 0x00579EF0 (name is ours)
void AcNpc::Func579EF0()
{
    if (netgame::IsMultiplePlayer() && m_pNetRecord->state == NpcNetPacketMgr::STATE_2) {
        AskReset(m_pNetRecord, m_NetIndex);
    }
}

// 0x00579F28 (name is ours)
bool AcNpc::Func579F28()
{
    if (netgame::IsMultiplePlayer()) {
        Func29D4C8(m_pNetRecord, m_NetIndex);
    }
    return false;
}

// 0x00579F50 (name is ours)
void AcNpc::Func579F50()
{
    if (!netgame::IsMultiPlayer() || IsFlag(FLAG_UNKNOWN_19) || m_State == 0) {
        return;
    }
    SetIndex(m_DemoIndex | static_cast<u16>(0x8000 | (netgame::GetMyPlayerNo() << 13)));
    m_Flags.Set(FLAG_UNKNOWN_19, true);
    ClearFlag2();
    if (IsFlag(FLAG_UNKNOWN_20)) {
        vf_0x94();
        demo::MakeOrderDefaultTalk2(this);
    }
}

// 0x00579FFC (name is ours)
void AcNpc::Func579FFC()
{
    m_Action.RequestState0(0, g_Unknown8816A4);
    PlayerStartTalk(true);
    m_Flags.Set(FLAG_UNKNOWN_15, false);
}

// 0x0057A03C slot 0xD0
void AcNpc::OnStrugglePitfall()
{
    if (IsFlag(FLAG_PITFALL)) {
        m_SequenceState = 2;
        m_SequenceTimer = 0;
    }
}

// 0x0057A064 slot 0xF0
bool AcNpc::vf_0xF0()
{
    if (IsFlag(FLAG_UNKNOWN_20)) {
        if (netgame::IsMultiplePlayer() && m_pNetRecord->state == NpcNetPacketMgr::STATE_2) {
            AskReset(m_pNetRecord, m_NetIndex);
        }
        m_Flags.Set(FLAG_UNKNOWN_20, false);
    }
    return true;
}

// 0x0057A0C0 (name is ours)
bool AcNpc::Func57A0C0()
{
    bool isDone = false;
    bool isInView = false;
    const ssys::ma::Vec3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, false);
    ssys::ma::Vec3 target = VEC3_ZERO;
    if (player != NULL) {
        target = *player;
    }
    if (m_pModel->m_HeadCtrl.IsInView(static_cast<const ssys::ma::Vec3*>(&m_Position), &m_Rotation, &target, FLT_MAX,
                                      HumanModel::s_HeadViewHeight[0],
                                      HumanModel::s_HeadViewHeight[1], 0x4000)) {
        isInView = true;
    }
    switch (m_TalkState) {
    case 0:
        vf_0xA0();
        m_Action.RequestState12(0, 15, g_Unknown8816A4);
        m_TalkState = 1;
        m_UnknownAF8 = 30;
        m_HeadCtrl.Push();
        if (!isInView) {
            m_HeadCtrl.LookAtNothing(1);
        }
        break;
    case 1:
        if (--m_UnknownAF8 != 0) {
            break;
        }
        if (isInView) {
            goto look;
        }
        if (IsFlag(FLAG_UNKNOWN_27)) {
            const math::Angle16 angle = GetAngleToPlayer(netgame::PLAYER_NO_MY_NO);
            m_Action.RequestState4(0, angle, g_Unknown9547E2, 0, g_Unknown8816A4);
            m_UnknownAF8 = 120;
            m_TalkState = 3;
        } else {
            m_HeadCtrl.Swing(1, 2, 0xC00);
            m_TalkState = 2;
        }
        break;
    case 2: {
        const NpcHeadCtrl::Target* top = m_HeadCtrl.GetTop();
        if (top->kind == NpcHeadCtrl::KIND_SWING && top->count == 0) {
            goto wait;
        }
        if (isInView) {
            goto look;
        }
        break;
    }
    case 3:
        if (m_Action.m_IsInterruptible) {
            goto look;
        }
        if (--m_UnknownAF8 != 0) {
            break;
        }
        goto look;
    case 4:
        if (--m_UnknownAF8 == 0) {
            goto wait;
        }
        break;
    case 5:
        if (m_HeadCtrl.GetNum() > 1) {
            m_HeadCtrl.Pop();
        }
        vf_0xA4();
        isDone = true;
        break;
    }
    return isDone;

look:
    m_HeadCtrl.LookAtPlayerNo(1, netgame::PLAYER_NO_MY_NO, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[0]);
    m_Action.RequestState12(0, 32, g_Unknown8816A4);
    m_UnknownAF8 = 30;
    m_TalkState = 4;
    return isDone;

wait:
    m_Action.RequestState0(0, g_Unknown8816A4);
    m_TalkState = 5;
    return isDone;
}

// 0x0057A4BC slot 0x134
bool AcNpc::vf_0x134()
{
    if (IsFlag(FLAG_UNKNOWN_5)) {
        return m_pRecept->m_TalkCtrl.Prepare(true);
    }
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    return m_pRecept->m_TalkCtrl.PrepareTurn(player, g_Unknown9547E2.value);
}

// 0x0057A514 slot 0xA0
void AcNpc::vf_0xA0()
{
    m_Audio.SetIsIgnoreMaster(true);
}

// 0x0057A524 (name is ours)
void AcNpc::Func57A524()
{
    if (!netgame::IsMultiplePlayer()) {
        return;
    }
    NpcNetPacketMgr::Record* record = m_pNetRecord;
    record->state = NpcNetPacketMgr::STATE_2;
    record->counter++;
    record = m_pNetRecord;
    if (record != NULL && record->state == NpcNetPacketMgr::STATE_2) {
        WriteNetRecord(record, this);
        netgame::UpdateState(m_NetIndex + NpcNetPacketMgr::STATE_ID_FIRST, record, false);
    }
    Func579F50();
}

// 0x0057A5F4 slot 0x10C
void* AcNpc::vf_0x10C()
{
    return NULL;
}

// 0x0057A5FC slot 0x158
void AcNpc::vf_0x158()
{
    // empty (in the original too)
}

// 0x0057A600 (name is ours)
bool AcNpc::Func57A600(const void* arg)
{
    const u8* message = static_cast<const u8*>(arg);
    if (message != NULL && (message[1] & 0xF) == 1) {
        m_Flags.Set(FLAG_UNKNOWN_20, true);
        m_Flags.Set(FLAG_UNKNOWN_23, true);
    }
    return true;
}

// 0x0057A64C slot 0xDC
void AcNpc::OnPlayerEndEmoticon(u8 /* emoticon */)
{
    if (IsFlag(FLAG_EMOTICON)) {
        if (m_SequenceState == 5) {
            m_SequenceState = 6;
        } else if (m_SequenceState == 2) {
            m_SequenceState = 3;
        }
    }
}

// 0x0057A680 slot 0xD8
void AcNpc::OnPlayerStartEmoticon(u8 emoticon)
{
    if (!IsFlag(FLAG_UNKNOWN_30) || !IsFlag(FLAG_DRAWN)) {
        return;
    }
    const ssys::ma::Vec3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return;
    }
    if (!m_pModel->m_HeadCtrl.IsInView(static_cast<const ssys::ma::Vec3*>(&m_Position), &m_Rotation, player,
                                       FdInfo::UNIT_WORLD_SIZE_XF * 3.0f,
                                       HumanModel::s_HeadViewHeight[0], HumanModel::s_HeadViewHeight[1], 0x4000)) {
        return;
    }
    const s32 reaction = Func2F95C0(&m_EmoticonKind, emoticon);
    if (reaction == 0) {
        m_SequenceState = 1;
    } else if (reaction == 1) {
        m_SequenceState = 4;
    } else {
        return;
    }
    m_SequenceTimer = 0;
    OnFlag(FLAG_EMOTICON);
    m_SequenceDelegate.mObject = this;
    m_SequenceDelegate.mMethod = &AcNpc::Func57ABC8;
    m_pSequence = &m_SequenceDelegate;
}

// 0x0057A784 (name is ours)
bool AcNpc::Func57A784()
{
    switch (m_SequenceState) {
    case 0: {
        const math::Angle16 angle = GetAngleToPlayer(netgame::PLAYER_NO_MY_NO);
        m_Action.RequestState4(0, angle, g_Unknown9547E2, 0, g_Unknown8816A4);
        break;
    }
    case 2:
        m_Action.RequestState12(0, 18, g_Unknown8816A4);
        m_SequenceState++;
        m_SequenceTimer = 20;
        break;
    case 3:
        if (--m_SequenceTimer == 0) {
            m_Action.RequestState12(0, 13, g_Unknown8816A4);
            m_SequenceState++;
        }
        break;
    case 5:
        if (m_SequenceTimer != 0) {
            m_SequenceTimer--;
        } else {
            OffFlag(FLAG_PITFALL);
        }
        break;
    }
    if (IsFlag(FLAG_PITFALL)) {
        return false;
    }
    m_Action.RequestState0(0, g_Unknown8816A4);
    return true;
}

// 0x0057A8FC (name is ours)
bool AcNpc::Func57A8FC()
{
    if (IsFlag(FLAG_UNKNOWN_20)) {
        m_Flags.Set(FLAG_UNKNOWN_20, false);
    }
    return true;
}

// 0x0057A92C (name is ours)
void AcNpc::Anims::SetFast(u16 animId)
{
    moveIds[2] = animId;
    if (animId == HumanAnimName::NML_DASH_1) {
        steps[2] = g_AcNpcSteps[2];
    } else if (animId == 0) {
        steps[0].isEnabled = false; // (steps[0] in the original too)
    } else {
        steps[2] = g_AcNpcSteps[3];
    }
}

// 0x0057A99C (name is ours)
void AcNpc::Anims::SetSlow(u16 animId)
{
    moveIds[0] = animId;
    if (animId == HumanAnimName::NML_WALK_1) {
        steps[0] = g_AcNpcSteps[0];
    } else if (animId == HumanAnimName::NPC_ANGRY_WALK_1) {
        steps[0] = g_AcNpcSteps[4];
    } else if (animId == HumanAnimName::NPC_HAPPY_WALK_1) {
        steps[0] = g_AcNpcSteps[5];
    } else if (animId == HumanAnimName::NPC_SAD_WALK_1) {
        steps[0] = g_AcNpcSteps[6];
    } else if (animId == HumanAnimName::NPC_WORRY_WALK_1) {
        steps[0] = g_AcNpcSteps[7];
    } else {
        steps[0].isEnabled = false;
    }
}

// 0x0057AAB8 (name is ours)
void AcNpc::Anims::Set(u16 wait, u16 slow, u16 middle, u16 fast)
{
    waitId = wait;
    SetSlow(slow);
    SetMiddle(middle);
    SetFast(fast);
}

// 0x0057AB88 (name is ours)
void AcNpc::Anims::SetMiddle(u16 animId)
{
    moveIds[1] = animId;
    if (animId == HumanAnimName::NML_RUN_1) {
        steps[1] = g_AcNpcSteps[1];
    } else {
        steps[0].isEnabled = false; // (steps[0] in the original too)
    }
}

// 0x0057ABC8 (name is ours)
bool AcNpc::Func57ABC8()
{
    bool isRequested = false;
    switch (m_SequenceState) {
    case 1:
        m_HeadCtrl.Push();
        m_HeadCtrl.LookAtPlayerNo(1, netgame::PLAYER_NO_MY_NO, HumanModel::s_HeadDivisors[0],
                                  HumanModel::s_HeadDivisors[0]);
        m_Action.RequestState0(0, g_Unknown8816A4);
        m_SequenceState++;
        isRequested = true;
        break;
    case 3:
        if (m_HeadCtrl.GetNum() > 1) {
            m_HeadCtrl.Pop();
        }
        OffFlag(FLAG_EMOTICON);
        break;
    case 4:
        m_Action.RequestState12(0, static_cast<u8>(m_Emoticon), g_Unknown8816A4);
        m_SequenceState++;
        break;
    case 6:
        m_SequenceState = 0;
        OffFlag(FLAG_EMOTICON);
        break;
    }
    if (IsFlag(FLAG_EMOTICON)) {
        return false;
    }
    if (!isRequested) {
        m_Action.RequestState0(0, g_Unknown8816A4);
    }
    m_SequenceState = 0;
    return true;
}

// 0x0057ADCC slot 0x30
oml::framework::Result AcNpc::Draw()
{
    if (IsFlag(FLAG_DRAW) && !IsFlag(FLAG_PREVIEW_HIDDEN) && m_Action.m_State != 27 && Func7536D8()) {
        if (IsFlag(FLAG_UNKNOWN_6)) {
            m_pModel->vf_0x14();
            if (IsFlag(FLAG_UNKNOWN_4)) {
                ssys::ma::Vec3 position;
                if (m_pModel->GetBonePosition(&position, m_pModel->m_BoneIndices[HumanModel::BONE_BASE], true)) {
                    position.y = m_Position.y;
                    graphic::PutShadowLengthFirst(&position, 0, true, 0, g_Unknown887D20, m_ShadowRadiusX, 0.0f, -1.0f, 1.0f);
                }
            }
        }
        m_Flags.Set(FLAG_DRAWN, true);
        return oml::framework::RESULT_SUCCESS;
    }
    m_Flags.Set(FLAG_DRAWN, false);
    return oml::framework::RESULT_SUCCESS;
}

// 0x0057AEE0 (name is ours)
NpcViewBox::NpcViewBox(const ssys::ma::Vec3* min, const ssys::ma::Vec3* max) : m_Min(*min), m_Max(*max)
{
}

// 0x0057AF14 (name is ours)
NpcViewBox::NpcViewBox() : m_Min(g_AcNpcViewBoxMin), m_Max(g_AcNpcViewBoxMax)
{
}

// 0x0057AF58 (name is ours)
NpcViewBox::~NpcViewBox()
{
    // empty (in the original too)
}

// 0x0057AF5C slot 0x24
oml::framework::Result AcNpc::Calc()
{
    if (IsFlag(FLAG_PREVIEW)) {
        return oml::framework::RESULT_SUCCESS;
    }
    vf_0xE4();
    const bool is7533C4 = Func7533C4();
    if (is7533C4 && !IsFlag(FLAG_UNKNOWN_33) && m_pIsTalkable != NULL) {
        if ((this->*m_pIsTalkable)()) {
            ApplyNetRecord();
        }
    }

    // the movement by the bodies of the collision world
    const bool isState27 = m_Action.m_State == 27;
    if (IsFlag(FLAG_UNKNOWN_1) && !isState27) {
        m_Move = m_Body.GetPush();
        const f32 length = m_Move.x * m_Move.x + m_Move.y * m_Move.y + m_Move.z * m_Move.z;
        if (std::fabs(length) <= FLT_EPSILON) {
            m_IsMoving = false;
            m_MoveFrames = 0;
        } else {
            m_IsMoving = true;
            m_MoveAngle = math::Angle16::Atan2(m_Move.x, m_Move.z);
            if (m_MoveFrames != -1) {
                m_MoveFrames++;
            }
        }
        const ssys::ma::Vec3 push = m_Body.GetPush();
        m_Position.x += push.x;
        m_Position.y += push.y;
        m_Position.z += push.z;
    } else {
        m_IsMoving = false;
        m_MoveFrames = 0;
    }

    // the talk animation of the face
    if (m_pRecept->m_Flags.Test(NpcTalkRecept::FLAG_FACE_TALK)) {
        HumanFaceAnimControl* face = m_pModel->GetFaceCtrl();
        if (face != NULL && !face->m_Unknown17) {
            face->m_Unknown16 = true;
        }
        m_pRecept->m_Flags.m_Bits[0].m_Value &= ~1;
    }
    const bool isFalling = is7533C4 && IsFlag(FLAG_UNKNOWN_2) && !isState27;
    m_Action.NpcMove::Update(isFalling);

    // the unit
    const s32 oldX = m_UnitX;
    const s32 oldZ = m_UnitZ;
    FdInfo::ToUnit(m_UnitX, m_UnitZ, m_Position);
    if (m_UnitX != oldX || m_UnitZ != oldZ) {
        fgobj::SwayFgAt(m_UnitX, m_UnitZ);
        m_Flags.Set(FLAG_MATRIX_DIRTY, true);
    }
    if (isFalling) {
        m_MoveTest.Test(static_cast<ssys::ma::Vec3*>(&m_Position),
                        static_cast<const ssys::ma::Vec3*>(&m_BackupPosition), this, 15.5f, 2,
                        bgcheck::MoveTest::GetDefaultMask(), 0);
    } else {
        if (!IsFlag(FLAG_FIXED_HEIGHT)) {
            m_Position.y = FdInfo::GetHeightOrBgHeight(m_Position, FIELD_NAME_CURRENT);
        }
        m_MoveTest.Reset();
    }

    NpcTalkRecept* recept = m_pRecept;
    if (recept->m_Unknown20D || recept->m_TalkCtrl.IsActive()) {
        if (m_pNetRecord == NULL || IsRecordControlledHere(m_pNetRecord)) {
            m_pRecept->m_TalkCtrl.Update();
        }
    } else {
        // another player talks to the NPC
        const bool otherTalks = UpdateTalkPlayer();
        if (IsFlag(FLAG_TALK_PLAYER) != otherTalks) {
            if (otherTalks) {
                vf_0x12C();
                AcNpc::vf_0x124();
            } else {
                if (m_Action.m_State == 12 && !m_Action.m_IsInterruptible) {
                    m_Action.RequestState12(0, 0, g_Unknown8816A4);
                }
                AcNpc::vf_0x128();
                vf_0x130();
            }
        }
        m_Flags.Set(FLAG_TALK_PLAYER, otherTalks);
        UpdateTalkEffects();
        if (!is7533C4) {
            m_Flags.Set(FLAG_UNKNOWN_21, true);
            vf_0x148();
        } else if (IsFlag(FLAG_UNKNOWN_14)) {
            if (vf_0x14C()) {
                demo::EndTalk(this);
            }
        } else if (IsFlag(FLAG_UNKNOWN_13)) {
            sead::IDelegateR<bool>* check = m_pRecept->m_TalkCtrl.m_pStartCheck;
            if (check != NULL && check->invoke()) {
                m_pRecept->m_TalkCtrl.m_pStartCheck = NULL;
                m_pRecept->m_TalkCtrl.m_IsStartWaiting = false;
            }
        } else if (m_pSequence != NULL) {
            if (m_pSequence->invoke()) {
                m_pSequence = NULL;
            }
        } else {
            vf_0x144();
            m_Flags.Set(FLAG_UNKNOWN_21, false);
        }
    }

    m_Action.Update();
    m_HeadCtrl.Update();
    m_pModel->vf_0x08();
    if (IsFlag(FLAG_DRAWN)) {
        m_pModel->vf_0x0C();
        if (IsFlag(FLAG_UNKNOWN_37)) {
            m_UnknownAE4 = Func1ABA38(static_cast<const ssys::ma::Vec3*>(&m_Position));
        } else {
            m_UnknownAE4 = 1.0f;
        }
        m_pModel->SetTransform(static_cast<const ssys::ma::Vec3*>(&m_Position), &m_Rotation, m_UnknownAE4);
        m_pModel->vf_0x10();
        m_TopPosition = m_pModel->m_HeadCtrl.m_HeadPosition;
        m_TopPosition.y += m_TopOffsetY;
        m_Flags.Set(FLAG_UNKNOWN_6, true);
    } else if (IsFlag(FLAG_MATRIX_DIRTY)) {
        m_pModel->SetTransform(static_cast<const ssys::ma::Vec3*>(&m_Position), &m_Rotation, m_UnknownAE4);
        m_pModel->vf_0x0C();
        m_pModel->vf_0x10();
        m_TopPosition = m_pModel->m_HeadCtrl.m_HeadPosition;
        m_TopPosition.y += m_TopOffsetY;
        m_Flags.Set(FLAG_UNKNOWN_6, true);
    } else {
        m_pModel->SetTransform(static_cast<const ssys::ma::Vec3*>(&m_Position), &m_Rotation, m_UnknownAE4);
        m_Flags.Set(FLAG_UNKNOWN_6, false);
    }
    m_Flags.Set(FLAG_MATRIX_DIRTY, false);
    m_Audio.SetPosition(static_cast<const ssys::ma::Vec3*>(&m_Position));

    // the steps of the movement animation (bit 0: left, bit 1: right)
    HumanModel* model = m_pModel;
    u32 steps = 0;
    if (!model->IsAnimMorphing(0)) {
        const u16 animId = model->m_AnimIds[0];
        for (s32 i = 0; i < 4; i++) {
            const AnimData& data = m_Anims.steps[i];
            if (data.isEnabled && data.animId == animId) {
                bool isLeft = true;
                for (const f32* frame = data.pFrames; frame != data.pFrames + data.frameNum; frame++) {
                    if (model->IsAnimFramePassed(*frame, 0)) {
                        steps |= isLeft ? 1 : 2;
                        break;
                    }
                    isLeft = !isLeft;
                }
                break;
            }
        }
    }
    FootMark* footMark = &m_FootMark;
    if (steps != 0) {
        const u8 kind = m_FootMarkKind;
        const f32 scaleX = m_FootMarkScaleX;
        const f32 scaleZ = m_FootMarkScaleZ;
        if (m_pStepCheck != NULL) {
            m_pStepCheck->invoke();
        } else {
            const u32 ground = Func6C92FC(m_UnitX, m_UnitZ);
            m_Audio.Walk(m_Speed, Func6C7B38(&m_Position), ground);
        }
        if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
            ssys::ma::Vec3 position;
            if (steps & 1) {
                position.x = 2.5f;
                position.y = 0.0f;
                position.z = 0.0f;
                ssys::ma::RotateY(&position, m_Rotation.y);
                position.x += m_Position.x;
                position.y += m_Position.y;
                position.z += m_Position.z;
                const ssys::ma::Vec3 scale(scaleX, 1.0f, scaleZ);
                footMark->PutLeft(&position, &m_Rotation, &scale, kind);
            } else {
                position.x = -2.5f;
                position.y = 0.0f;
                position.z = 0.0f;
                ssys::ma::RotateY(&position, m_Rotation.y);
                position.x += m_Position.x;
                position.y += m_Position.y;
                position.z += m_Position.z;
                const ssys::ma::Vec3 scale(scaleX, 1.0f, scaleZ);
                footMark->PutRight(&position, &m_Rotation, &scale, kind);
            }
        }
    }
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        // (armlink removed a call on the foot marks here: an empty function)
    }
    m_Action.UpdateLate();

    // the body of the collision world
    if (IsFlag(FLAG_UNKNOWN_1) && !isState27) {
        if (m_BodyGrowFrames > 0) {
            m_BodyGrowFrames--;
            m_Cylinder.m_Radius = m_BodyRadius + static_cast<f32>(10 - m_BodyGrowFrames) * 0.25f;
        }
        if (is7533C4 && m_BodyGrowFrames != 0) {
            m_Body.m_PushKind = m_BodyUnknown;
        } else {
            m_Cylinder.m_Radius = m_BodyRadius;
            m_Body.m_PushKind = 4;
        }
        m_Cylinder.m_Center = m_Position;
        if (m_pRootCtrl != NULL) {
            m_pRootCtrl->AddTranslation(m_pModel, &m_Cylinder.m_Center, false);
        }
        m_Body.Update();
    }
    if (is7533C4) {
        vf_0xE0();
    }
    m_Flags.Set(FLAG_UNKNOWN_33, is7533C4);
    return oml::framework::RESULT_SUCCESS;
}

// 0x0057BA04 slot 0xB8
bool AcNpc::vf_0xB8(u8 kind, const ssys::ma::Vec3* position, math::Angle16 angle)
{
    m_Position = *position;
    m_BackupPosition = *position;
    m_Rotation.y = angle;
    m_PrevRotation.y = angle;
    if (kind != 8 && kind != 5) {
        m_Action.RequestState0(0, g_Unknown8816A4);
    }
    const s32 oldX = m_UnitX;
    const s32 oldZ = m_UnitZ;
    FdInfo::ToUnit(m_UnitX, m_UnitZ, m_Position);
    if (m_UnitX != oldX || m_UnitZ != oldZ) {
        m_Flags.Set(FLAG_MATRIX_DIRTY, true);
    }
    return true;
}

// 0x0057BABC (name is ours)
bool AcNpc::Func57BABC()
{
    if (m_Unknown938 <= static_cast<u32>(net::Net::s_Instance.GetSessionTime())) {
        OffFlag(FLAG_NET_WAIT);
    }
    return !IsFlag(FLAG_NET_WAIT);
}

// 0x0057BBBC slot 0x50
void AcNpc::vf_0x50(u8 message, netgame::PlayerNo player)
{
    const bool isOwn = player == netgame::PLAYER_NO_MY_NO;
    switch (message) {
    case 1:
    case 3:
    case 5:
    case 7: {
        if (!isOwn && Func7533C4()) {
            NpcNetPacketMgr::Record* record = m_pNetRecord;
            if (record != NULL) {
                record->owner = player;
                record->counter++;
                Func29D730(record, m_NetIndex);
            }
            return;
        }
        if (IsFlag(FLAG_UNKNOWN_26)) {
            m_Flags.Set(FLAG_UNKNOWN_26, false);
            m_Flags.Set(FLAG_UNKNOWN_13, true);
            m_TalkState = 0;
            m_pTalkCheck = m_pTalkCheckOverride != NULL ? m_pTalkCheckOverride : &m_TalkDelegate;
        } else {
            vf_0x90(message);
        }
        NpcTalkRecept* recept = m_pRecept;
        sead::IDelegateR<bool>* check = recept->m_TalkCtrl.m_pStartCheck;
        if (IsFlag(FLAG_UNKNOWN_13)) {
            return;
        }
        if (player != netgame::PLAYER_NO_MY_NO) {
            recept->m_TalkPlayer = player;
        } else {
            recept->m_TalkPlayer = netgame::GetMyPlayerNo();
        }
        if (check != NULL) {
            const bool isEnded = check->invoke();
            if (isEnded) {
                m_pRecept->m_TalkCtrl.m_pStartCheck = NULL;
            }
            m_pRecept->m_TalkCtrl.m_IsStartWaiting = !isEnded;
            if (!isEnded) {
                return;
            }
        }
        if (IsFlag(FLAG_UNKNOWN_5)) {
            m_pRecept->m_TalkCtrl.Prepare(true);
        } else {
            m_pRecept->m_TalkCtrl.PrepareTurn(PlayerGetActorEntry(player, false), g_Unknown9547E2.value);
        }
        m_pRecept->vf_0xFC();
        return;
    }
    case 2:
    case 4:
    case 6:
    case 8:
        if (!isOwn) {
            return;
        }
        if (IsFlag(FLAG_UNKNOWN_13)) {
            m_Flags.Set(FLAG_UNKNOWN_14, true);
        } else if (IsFlag(FLAG_UNKNOWN_5)) {
            m_pRecept->m_TalkCtrl.StartTalk(true);
        } else {
            m_pRecept->m_TalkCtrl.StartTalkTurn(PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false),
                                                g_Unknown9547E2.value);
        }
        return;
    case 14:
        if (!isOwn) {
            return;
        }
        if (IsFlag(FLAG_UNKNOWN_13) && IsFlag(FLAG_UNKNOWN_14)) {
            m_Flags.Set(FLAG_UNKNOWN_14, false);
            m_Flags.Set(FLAG_UNKNOWN_13, false);
            return;
        }
        m_pRecept->m_TalkPlayer = netgame::PLAYER_NO_INVALID;
        if (m_pNetRecord != NULL) {
            m_pNetRecord->player = netgame::PLAYER_NO_INVALID;
            ReleaseRecord(m_pNetRecord, m_NetIndex);
        }
        return;
    case 10:
        if (BsStrcMgr::s_InitState == BsStrcMgr::INIT_STATE_READY && BsStrcMgr::s_pInstance != NULL) {
            vf_0x138(BsStrcMgr::s_pInstance->FindStrcById(demo::FindHolder(GetId())));
        }
        return;
    case 11:
    case 12:
        if (BsStrcMgr::s_InitState == BsStrcMgr::INIT_STATE_READY && BsStrcMgr::s_pInstance != NULL) {
            vf_0x13C(BsStrcMgr::s_pInstance->FindStrcById(demo::FindHolder(GetId())), message);
        }
        return;
    }
}

// 0x0057BF74 slot 0xE8
s32 AcNpc::vf_0xE8(const void* /* arg */)
{
    return 2;
}

// 0x0057BF7C slot 0x118
void AcNpc::vf_0x118()
{
    // empty (in the original too)
}

// 0x0057BF80
AcNpc::AcNpc(NpcTalkRecept* recept, HumanModel* model)
    : m_pModel(model), m_Handles(this), m_Action(&m_Audio), m_pRecept(recept), m_MoveFrames(0),
      m_Velocity(0.0f, 0.0f, 0.0f), m_Unknown948(0), m_NetIndex(NpcNetPacketMgr::INDEX_NONE),
      m_pTalkCheck(NULL), m_pSequence(NULL), m_pStepCheck(NULL), m_TalkDelegate(this, &AcNpc::Func57A0C0),
      m_pTalkCheckOverride(NULL), m_SequenceDelegate(), m_Delegate990(this, &AcNpc::Func579770),
      m_Info(stage::NpcInfo::KIND_UNKNOWN_3), m_Unknown9B0(-1), m_pNetRecord(NULL),
      m_pHandItemOffset(g_AcNpcHandItemOffset), m_pHandFishOffset(g_AcNpcHandFishOffset), m_ShadowRadiusX(16.0f),
      m_ShadowRadiusZ(16.0f), m_UnknownAE4(1.0f), m_ToolScale(1.0f), m_UnitX(-1), m_UnitZ(-1), m_EmoticonKind(0),
      m_Emoticon(0), m_EmoticonCount(3)
{
    for (s32 i = 0; i < 4; i++) {
        m_Anims.steps[i].isEnabled = false;
    }
    m_MoveAngle.value = 0;
    m_Anims.Set(g_AcNpcDefaultAnims[0], g_AcNpcDefaultAnims[1], g_AcNpcDefaultAnims[2], g_AcNpcDefaultAnims[3]);
    std::memset(&m_Flags, 0, sizeof(m_Flags));
    m_Flags.Set(FLAG_UNKNOWN_10, false);
    m_Flags.Set(FLAG_UNKNOWN_5, false);
    m_Flags.Set(FLAG_DRAW, true);
    m_Flags.Set(FLAG_UNKNOWN_4, true);
    m_Flags.Set(FLAG_DRAWN, true);
    m_Flags.Set(FLAG_UNKNOWN_18, false);
    m_Flags.Set(FLAG_UNKNOWN_9, true);
    m_Flags.Set(FLAG_UNKNOWN_21, false);
    m_Flags.Set(FLAG_UNKNOWN_35, false);
    m_FootMark.Initialize(16);
}

// 0x003064C4 slot 0x80
bool AcNpc::EndInitialize()
{
    bool isBell = false;
    bool isHeel = false;
    m_DemoIndex = 0;
    if (!vf_0xA8(&m_DemoIndex)) {
        switch (m_Info.kind) {
        case stage::NpcInfo::KIND_ID:
            m_DemoIndex = m_Info.villager.id;
            break;
        case stage::NpcInfo::KIND_MODEL:
            if (IsEqualString(m_Info.model, "sza")) {
                isBell = true;
            } else if (IsEqualString(m_Info.model, "otg")) {
                isHeel = true;
            }
            break;
        case stage::NpcInfo::KIND_VALUE:
            if (BsNpcMgr::s_pInstance != NULL) {
                m_DemoIndex = BsNpcMgr::s_pInstance->m_NextDemoIndex++;
            }
            break;
        }
    }
    SetIndexOnly(m_DemoIndex);

    if (IsFlag(FLAG_NET)) {
        SetFlag2();
        bool (AcNpc::*isTalkable)() = NULL;
        if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
            isTalkable = &AcNpc::Func7532E4;
        } else if (stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent()) &&
                   stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
            isTalkable = &AcNpc::Func753344;
        } else if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) ||
                   stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage::GetCurrent())) {
            isTalkable = &AcNpc::Func75329C;
        }
        m_pIsTalkable = isTalkable;
        if (!netgame::IsStageControl()) {
            vf_0xE4();
            ApplyNetRecord();
        }
    }
    if (!IsFlag(FLAG_FIXED_HEIGHT)) {
        m_Position.y = FdInfo::GetHeightOrBgHeight(m_Position, FIELD_NAME_CURRENT);
    }
    NpcModelBase* npcModel = vf_0xF4();
    if (npcModel != NULL) {
        m_pRootCtrl = &npcModel->m_RootCtrl;
        npcModel->m_RootCtrl.m_pPosition = static_cast<ssys::ma::Vec3*>(&m_Position);
    }
    m_pModel->vf_0x08();
    m_pModel->vf_0x0C();
    if (IsFlag(FLAG_UNKNOWN_37)) {
        m_UnknownAE4 = Func1ABA38(static_cast<const ssys::ma::Vec3*>(&m_Position));
    } else {
        m_UnknownAE4 = 1.0f;
    }
    m_pModel->SetTransform(static_cast<const ssys::ma::Vec3*>(&m_Position), &m_Rotation, m_UnknownAE4);
    m_pModel->vf_0x10();
    m_TopPosition = m_pModel->m_HeadCtrl.m_HeadPosition;
    m_TopPosition.y += m_TopOffsetY;
    const s32 oldX = m_UnitX;
    const s32 oldZ = m_UnitZ;
    FdInfo::ToUnit(m_UnitX, m_UnitZ, m_Position);
    if (m_UnitX != oldX || m_UnitZ != oldZ) {
        m_Flags.Set(FLAG_MATRIX_DIRTY, true);
    }
    m_Flags.Set(FLAG_UNKNOWN_22, stage::HasWorldCurve(stage::GetCurrent()) &&
                                     !stage::IsKind(stage::KIND_ISLAND_DEMO, stage::GetCurrent()));

    m_Cylinder.m_Radius = 15.5f;
    m_BodyRadius = 15.5f;
    m_Cylinder.m_Center = m_Position;
    m_Cylinder.m_Height = 48.0f;
    m_BodyHeight = 48.0f;
    m_Body.Initialize(&m_Cylinder, 2, 0x7FFFFFFF, 2, NULL, NULL);
    m_Body.m_Unknown34 = GetId();
    m_BodyUnknown = 2;
    m_BodyGrowFrames = -1;
    m_IsMoving = false;
    m_MoveFrames = 0;
    m_MoveAngle.value = 0;
    m_Move = VEC3_ZERO;
    m_Audio.Start(static_cast<const ssys::ma::Vec3*>(&m_Position));
    m_Audio.m_MaxSpeed = NpcMove::PARAM_UNKNOWN_D4.speed;
    if (isBell) {
        m_Audio.m_Obj.m_Footstep.m_IsBell = isBell;
    }
    if (isHeel) {
        m_Audio.m_Obj.m_Footstep.m_IsHeel = isHeel;
    }
    LoadUserData(m_pModel->m_Model.GetModel()->GetResModel());
    return true;
}

// 0x00306990 slot 0x78
bool AcNpc::StartInitialize()
{
    if (GetArg() != 0) {
        Func10C71C(reinterpret_cast<const stage::NpcInfo*>(GetArg()), &m_Info);
        if (!stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent()) &&
            !stage::IsKind(stage::KIND_MINI_GAME, stage::GetCurrent())) {
            NpcNetPacketMgr* mgr = NpcNetPacketMgr::s_pInstance;
            bool hasNet = true;
            if (m_Info.kind == stage::NpcInfo::KIND_ID) {
                switch (m_Info.villager.netKind) {
                case 0:
                    m_NetIndex = m_Info.villager.netValue;
                    m_pNetRecord = GetNetRecord(mgr, m_NetIndex);
                    break;
                case 1:
                    m_NetIndex = (m_Info.villager.netValue & 0x1F) + 10;
                    m_pNetRecord = GetNetRecord(mgr, m_NetIndex);
                    break;
                case 2:
                    m_NetIndex = 21;
                    m_pNetRecord = GetNetRecord(mgr, m_NetIndex);
                    break;
                case 3:
                    m_NetIndex = m_Info.villager.netValue + 10;
                    m_pNetRecord = GetNetRecord(mgr, m_NetIndex);
                    break;
                case 4:
                    m_NetIndex = stage::GetCurrent() == stage::NAME_CAMPING_CAR_A ? 22 : 23;
                    m_pNetRecord = GetNetRecord(mgr, m_NetIndex);
                    break;
                default:
                    hasNet = false;
                    break;
                }
            } else if (m_Info.kind == stage::NpcInfo::KIND_MODEL) {
                if (stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage::GetCurrent())) {
                    m_NetIndex = stage::GetCurrent() == stage::NAME_CAMPING_CAR_A ? 22 : 23;
                    m_pNetRecord = GetNetRecord(mgr, m_NetIndex);
                } else if (GetIndex() == PROC_AC_NPC_AUTO_CAMP_OUT) {
                    m_NetIndex = 24;
                    m_pNetRecord = GetNetRecord(mgr, m_NetIndex);
                } else {
                    const u16 index = Func724650(&g_UnknownA8513C, m_Info.model);
                    if (index != 0xFFFF && g_UnknownA8513C.entries != NULL && index < 72) {
                        const UnknownA8513C::Entry* entry = &g_UnknownA8513C.entries[index];
                        if (entry != NULL && entry->villager >= 0) {
                            m_NetIndex = entry->villager + 25;
                            m_pNetRecord = GetNetRecord(mgr, m_NetIndex);
                        }
                    }
                }
            } else {
                hasNet = false;
            }
            if (hasNet) {
                m_Flags.Set(FLAG_NET, true);
            }
        }
    }
    m_Flags.Set(FLAG_UNKNOWN_37, stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()));
    m_ReachDistanceSq = 48.0f * 48.0f;
    m_ReachHeight = 32.0f;
    m_Flags.Set(FLAG_UNKNOWN_2, true);
    m_Flags.Set(FLAG_UNKNOWN_1, true);
    m_Flags.Set(FLAG_FIXED_HEIGHT, false);
    return true;
}

// (the copies of the inline functions of the header in the shared code)

// 0x00752DAC slot 0x5C
void* AcNpc::vf_0x5C()
{
    return &m_TopPosition;
}

// 0x00752DB8 slot 0x58
const nn::math::VEC3_* AcNpc::vf_0x58()
{
    if (m_pRecept->m_Flags.Test(NpcTalkRecept::FLAG_UNKNOWN_1)) {
        return DemoActor::vf_0x58();
    }
    return NULL;
}

// 0x00752DE0 (name is ours)
bool AcNpc::Func752DE0(DemoActor* actor, bool flag)
{
    if (actor == NULL || IsFlag(FLAG_UNKNOWN_10) || m_Action.m_State == 27) {
        return false;
    }
    if (!netgame::IsMultiplePlayer()) {
        AcNpc* npc = BsNpcMgr::s_Unknown951180;
        if (npc != NULL && npc != this) {
            return false;
        }
    }
    if (IsFlag(FLAG_NET)) {
        NpcNetPacketMgr::Record* record = m_pNetRecord;
        if (netgame::IsStageControl()) {
            if (record != NULL) {
                if (!IsRecordControlledHere(record)) {
                    return false;
                }
                if (record->state == NpcNetPacketMgr::STATE_1 || record->state == NpcNetPacketMgr::STATE_3) {
                    return false;
                }
            }
        } else {
            if (record != NULL && record->player != netgame::PLAYER_NO_INVALID) {
                return false;
            }
            if ((!flag || IsFlag(FLAG_UNKNOWN_38)) && IsFlag(FLAG_UNKNOWN_34) && m_pIsTalkable != NULL &&
                (this->*m_pIsTalkable)()) {
                return false;
            }
            if (record != NULL &&
                (record->state == NpcNetPacketMgr::STATE_1 || record->state == NpcNetPacketMgr::STATE_3)) {
                return false;
            }
        }
    }
    if (!m_pRecept->m_Unknown20D && !m_pRecept->m_TalkCtrl.IsActive()) {
        return true;
    }
    return false;
}

// 0x00752DD8 slot 0x70
bool AcNpc::vf_0x70(DemoActor* actor)
{
    return Func752DE0(actor, true);
}

// 0x00752F54 slot 0xA8
bool AcNpc::vf_0xA8(u16* /* index */)
{
    return false;
}

// 0x00752F5C (name is ours)
f32 AcNpc::GetDistanceToPlayer(u8 player, const nn::math::VEC3_* position, bool flag)
{
    const ssys::ma::Vec3* playerPosition = PlayerGetActorPosition(player, flag);
    if (position == NULL) {
        position = &m_Position;
    }
    if (playerPosition != NULL) {
        const ssys::ma::Vec3 delta(position->x - playerPosition->x, position->y - playerPosition->y,
                                   position->z - playerPosition->z);
        return std::sqrt(delta.x * delta.x + delta.z * delta.z);
    }
    return FdInfo::UNIT_WORLD_SIZE_XF * 16.0f * 10.0f;
}

// 0x00752FF4 (name is ours)
u8 AcNpc::FindNearestPlayer(u8 player, bool checkFacing, bool checkHeight, f32 maxDistance, u8 exclude,
                            bool findNearest, const nn::math::VEC3_* position)
{
    if (player > netgame::PLAYER_NO_MAX) {
        return netgame::PLAYER_NO_INVALID;
    }
    u32 first;
    u8 end;
    if (player == netgame::PLAYER_NO_MAX) {
        first = 0;
        end = netgame::PLAYER_NO_MAX;
    } else {
        first = player;
        end = player + 1;
    }
    if (position == NULL) {
        position = &m_Position;
    }
    ssys::ma::Vec3 from(*position);
    f32 nearest = maxDistance;
    f32 height = 0.0f;
    u8 found = netgame::PLAYER_NO_INVALID;
    if (checkHeight) {
        height = FdInfo::GetUnitHeight(from, FIELD_NAME_CURRENT);
    }
    const f32 maxHeight = FdInfo::UNIT_WORLD_SIZE_XF * 1.5f;
    for (u32 i = first; i < end; i++) {
        const u8 no = i;
        if (no == exclude) {
            continue;
        }
        const ssys::ma::Vec3* playerPosition = PlayerGetActorPosition(no, false);
        if (playerPosition == NULL) {
            continue;
        }
        const ssys::ma::Vec3 delta(from.x - playerPosition->x, from.y - playerPosition->y,
                                   from.z - playerPosition->z);
        const f32 distance = std::sqrt(delta.x * delta.x + delta.z * delta.z);
        if (!(nearest > distance)) {
            continue;
        }
        if (checkFacing &&
            !m_pModel->m_HeadCtrl.IsInView(&from, &m_Rotation, playerPosition, maxDistance,
                                           HumanModel::s_HeadViewHeight[0], HumanModel::s_HeadViewHeight[1],
                                           g_Unknown869488)) {
            continue;
        }
        if (checkHeight && !(maxHeight > std::fabs(height - playerPosition->y))) {
            continue;
        }
        if (!findNearest) {
            return no;
        }
        nearest = distance;
        found = no;
    }
    return found;
}

// 0x007531B8 slot 0xB4
u32 AcNpc::vf_0xB4()
{
    return 0;
}

// 0x007531C0 (name is ours)
math::Angle16 AcNpc::GetAngleTo(const Actor* actor)
{
    math::Angle16 angle;
    if (actor != NULL) {
        angle = Actor::CalcAngleY(&m_Position, &actor->m_Position);
    }
    return angle;
}

// 0x007531EC slot 0xAC
bool AcNpc::GetHandOffset(ssys::ma::Vec3* out, bool isFish)
{
    if (isFish) {
        const f32* offset = m_pHandFishOffset;
        out->x = offset[0];
        out->y = offset[1];
        out->z = offset[2];
        return true;
    }
    const f32* offset = m_pHandItemOffset;
    out->x = 0.0f;
    out->y = offset[0];
    out->z = offset[1];
    return true;
}

// 0x00753224 (name is ours)
void AcNpc::GetUnit(s32* x, s32* z) const
{
    *x = m_UnitX;
    *z = m_UnitZ;
}

// 0x00753238 slot 0x60
const nn::math::VEC3_* AcNpc::vf_0x60()
{
    if (!m_pRecept->m_Flags.Test(NpcTalkRecept::FLAG_UNKNOWN_2)) {
        return NULL;
    }
    if (IsFlag(FLAG_UNKNOWN_15)) {
        return &m_Unknown80C;
    }
    return static_cast<const nn::math::VEC3_*>(vf_0x5C());
}

// 0x00753274 slot 0x100
void* AcNpc::vf_0x100()
{
    return NULL;
}

// 0x0075327C slot 0x98
bool AcNpc::vf_0x98()
{
    return true;
}

// 0x00753284 slot 0x108
void* AcNpc::vf_0x108()
{
    return NULL;
}

// 0x0075328C slot 0xF8
void* AcNpc::vf_0xF8()
{
    return NULL;
}

// 0x00753294 slot 0x110
void* AcNpc::vf_0x110()
{
    return NULL;
}

// 0x0075329C (name is ours)
bool AcNpc::Func75329C()
{
    if (!HasAttributeFlag01At(m_UnitX, m_UnitZ, FIELD_NAME_CURRENT)) {
        return true;
    }
    if (ftr::IsUnitBlocked(m_UnitX, m_UnitZ, 1)) {
        return true;
    }
    return false;
}

// 0x007532E4 (name is ours)
bool AcNpc::Func7532E4()
{
    if (!HasAttributeFlag01At(m_UnitX, m_UnitZ, FIELD_NAME_CURRENT)) {
        return true;
    }
    return FdInfo::IsAttribute02_03_04_A2_A5_F8(m_UnitX, m_UnitZ, FIELD_NAME_CURRENT) ||
        BsSnowBallMgr::IsSnowBallAt(m_UnitX, m_UnitZ);
}

// 0x00753344 (name is ours)
bool AcNpc::Func753344()
{
    if (!HasAttributeFlag01At(m_UnitX, m_UnitZ, FIELD_NAME_CURRENT)) {
        return true;
    }
    if (FdInfo::IsAttribute02_03_04_A2_A5_F8(m_UnitX, m_UnitZ, FIELD_NAME_CURRENT)) {
        return true;
    }
    return false;
}

// 0x0075338C (name is ours)
u16 AcNpc::Anims::Get(const u16* ids, u16 animId)
{
    if (animId == HumanAnimName::NML_WAIT_1) {
        return ids[0];
    }
    if (animId == HumanAnimName::NML_WALK_1) {
        return ids[1];
    }
    if (animId == HumanAnimName::NML_RUN_1) {
        return ids[2];
    }
    if (animId == HumanAnimName::NML_DASH_1) {
        return ids[3];
    }
    return animId;
}

// 0x007533C4 (name is ours)
bool AcNpc::Func7533C4()
{
    if (netgame::IsMultiPlayer() && IsFlag(FLAG_NET) && m_pNetRecord != NULL) {
        if (!IsRecordControlledHere(m_pNetRecord) || IsFlag(FLAG_UNKNOWN_20)) {
            return false;
        }
    }
    return true;
}

// 0x00753424 (name is ours)
bool NpcViewBox::IsOutsideOfPlayers(u8 player, const Actor* actor) const
{
    return IsOutsideOfPlayers(player, &actor->m_Position);
}

namespace {
// position is outside of the box around center
inline bool IsOutsideAt(const NpcViewBox* box, const ssys::ma::Vec3* center,
                                      const nn::math::VEC3_* position)
{
    return position->x <= center->x + box->m_Min.x || center->x + box->m_Max.x <= position->x ||
           center->z + box->m_Min.z >= position->z || center->z + box->m_Max.z <= position->z;
}
} // namespace

// 0x0075342C (name is ours)
bool NpcViewBox::IsOutsideOfPlayers(u8 player, const nn::math::VEC3_* position) const
{
    if (position == NULL || player > netgame::PLAYER_NO_MAX) {
        return true;
    }
    u32 first;
    u8 end;
    if (player == netgame::PLAYER_NO_MAX) {
        first = 0;
        end = netgame::PLAYER_NO_MAX;
    } else {
        first = player;
        end = player + 1;
    }
    const u8 my = netgame::GetMyPlayerNo();
    for (u32 i = first; i < end; i++) {
        if (i == my) {
            if (BsCamera::s_pInstance == NULL) {
                return false;
            }
            if (!IsOutsideAt(this, &BsCamera::s_pInstance->m_pCamera->m_Target, position)) {
                return false;
            }
        } else {
            const ssys::ma::Vec3* playerPosition = PlayerGetActorPosition(i, true);
            if (playerPosition != NULL && position != NULL && !IsOutsideAt(this, playerPosition, position)) {
                return false;
            }
        }
    }
    return true;
}

// 0x00753588 (name is ours)
bool NpcViewBox::IsOutside(const Actor* actor) const
{
    return IsOutside(&actor->m_Position);
}

// 0x00753618 (name is ours)
bool NpcViewBox::IsOutside(const nn::math::VEC3_* position) const
{
    if (BsCamera::s_pInstance == NULL) {
        return false;
    }
    return IsOutsideAt(this, &BsCamera::s_pInstance->m_pCamera->m_Target, position);
}

// 0x007536A4 slot 0xB0
s32 AcNpc::vf_0xB0()
{
    return 8;
}

// 0x007536AC slot 0x48
bool AcNpc::vf_0x48(DemoActor* actor)
{
    if (m_pNetRecord != NULL && m_pNetRecord->state == NpcNetPacketMgr::STATE_2) {
        return false;
    }
    return Func752DE0(actor, false);
}

// 0x007536D8 (name is ours)
bool AcNpc::Func7536D8()
{
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera == NULL) {
        return true;
    }
    nw::math::SPHERE sphere;
    sphere.center = ssys::ma::Vec3(0.0f, 28.0f, 0.0f);
    sphere.radius = 30.0f;
    sead::Vector3CalcCtr<f32>::mul(sphere.center, m_pModel->m_Model.GetLocalTransform().m_TransformMatrix,
                                   sphere.center);
    if (!camera->m_Frustum.IntersectSphere(sphere)) {
        return false;
    }
    const bool isFar = g_PlayerWork.unk_0x2AA08 > 0.99f || !(0.99f <= m_UnknownAE4);
    const f32 dz = m_Position.z - camera->m_pCamera->m_Target.z;
    f32 min = -496.0f;
    if (isFar) {
        min = -616.0f;
    }
    if (!IsFlag(FLAG_UNKNOWN_22)) {
        return true;
    }
    return ssys::ma::IsInRange(dz, min, 160.0f);
}

// 0x00306D68 (name is ours)
void AcNpc::SetNetIndex(u8 index)
{
    m_NetIndex = index;
    m_pNetRecord = GetNetRecord(NpcNetPacketMgr::s_pInstance, index);
}

// 0x003042BC (name is ours)
void AcNpc::RequestState27()
{
    m_Action.RequestState27(0);
}

// 0x003040C0 (name is ours)
void AcNpc::Func3040C0(bool on)
{
    OnFlag(25);
    if (on) {
        OnFlag(27);
    } else {
        OffFlag(27);
    }
}

// 0x0022CF1C (name is ours)
AcNpc::AnimData::AnimData() : animId(HumanAnimName::COUNT), pFrames(NULL), frameNum(0), isEnabled(false)
{
}

// (placeholder for the derived classes that are not decompiled yet)
AcNpc::AcNpc() : m_Handles(this), m_Action(&m_Audio)
{
}

// The Thumb part of AcNpc (the result of the initialization and the steps of the finalization).
#pragma thumb

// 0x0010C669
void AcNpc::HandleInitializationResult(oml::framework::Result result)
{
    if (result == oml::framework::RESULT_SUCCESS) {
        if (Func7533C4()) {
            vf_0xE0();
            m_Flags.Set(FLAG_UNKNOWN_33, true);
        } else {
            m_Flags.Set(FLAG_UNKNOWN_33, false);
        }
    }
    DemoActor::HandleInitializationResult(result);
}

// 0x0010C6AD
bool AcNpc::EndFinalize()
{
    m_Audio.Stop();
    RemoveUnit();
    BsNpcMgr::ClearUnknown951180(this);
    if (BsNpcMgr::s_pInstance != NULL) {
        BsNpcMgr::s_pInstance->RemoveNpc(this);
    }
    return true;
}

// 0x0010C6E1
bool AcNpc::StartFinalize()
{
    if (m_Flags.Test(FLAG_UNKNOWN_32)) {
        NpcNetPacketMgr::Record* record = m_pNetRecord;
        if (record != NULL) {
            record->SetPlayer(netgame::PLAYER_NO_INVALID);
            ReleaseRecord(record, m_NetIndex);
        }
    }
    return true;
}

// 0x00304175
oml::framework::Result AcNpc::UpdateInitialize()
{
    const oml::framework::Result result = oml::framework::Process::Initialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    m_Action.Initialize(this);
    m_HeadCtrl.Initialize(this);
    m_HeadCtrl.LookAtMyPlayer(0);
    return oml::framework::RESULT_SUCCESS;
}

// 0x003041A9
oml::framework::Result AcNpc::UpdateFinalize()
{
    m_Action.m_Particle.SetUserData(NULL);
    NpcNetPacketMgr::Record* record = m_pNetRecord;
    if (netgame::IsMultiPlayer() && m_Flags.Test(FLAG_NET) && !applet::ErrEulaMgr::s_pInstance->m_FB0 &&
        record != NULL) {
        if (netgame::GetMyPlayerNo() == record->owner) {
            if (record->state == NpcNetPacketMgr::STATE_1 || record->state == NpcNetPacketMgr::STATE_3) {
                vf_0xE4();
            }
            if (record->state == NpcNetPacketMgr::STATE_0) {
                ReleaseRecord(record, m_NetIndex);
                record->SetPlayer(netgame::PLAYER_NO_INVALID);
                vf_0xE0();
            }
            return oml::framework::RESULT_RETRY;
        }
        if (m_Flags.Test(FLAG_UNKNOWN_20)) {
            return oml::framework::RESULT_RETRY;
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

#pragma arm
