#include <float.h>
#include "ftr/dFtrApi.h"
#include "Other/dTourResult.h"
#include "Audio/bgm/dBgmMgr.h"
#include "Bs/dBsPlayerMgr.h"
#include "Bs/dBsNpcMgr.h"
#include "Other/dProcMgr.h"
#include "Sound/dSoundLabel.h"
#include "fgobj/dPlace.h"
#include "netgame/dNetGameMgr.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "graphic/dShadow.h"
#include "nn/math/math_Api.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "stage/stage_Extern.h"
#include "weather/weather_Api.h"
#include "time/time_Api.h"
#include "Other/dTourData.h"
#include "Bs/dBsShowMgr.h"
#include "Bs/dBsSnowBallMgr.h"
#include "fgobj/fgobj_Api.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "Other/dToolBank.h"
#include "field/dFieldAttribute.h"
#include "fgobj/dTramplePacket.h"
#include "Human/dHumanModel.h"
#include "Sv/dSvPlayerFlags.h"
#include "Sv/dSvPlayer.h"
#include "Utl/dUtlBase.h"
#include "Player/dPlayerSimpleMessage.h"
#include "Other/dDemoActor.h"
#include "Ac/dAcPlayer.h"
#include "Ac/dAcPlayer_ActionPosition.h"
#include <math.h>
#include <string.h>
#include "Ac/dAcNpcSpMaikoExtern.h"
#include "Bank/bank_Extern.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Bs/dBsStrcMgr.h"
#include "netgame/dGameFunctions.h"
#include "Camera/camera_Api.h"
#include "demo/demo_Api.h"
#include "field/dFdInfo.h"
#include "netgame/netgame_Api.h"
#include "Player/dPlayerApi.h"
#include "script/dScriptExtern.h"
#include "ssys/ma/ma_Math.h"
#include "Sv/dSvApi.h"
#include "Human/human_Extern.h"
#include "Item/item_Api.h"
#include "netgame/dGameGlobals.h"
#include "Other/dToolBankExtern.h"
#include "Npc/npc_Extern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "fgobj/fgobj_Extern.h"
#include "sead/ptcl/seadEmitterCalc.h"
#include "sead/ptcl/seadPtclInstance.h"
#include "sead/ptcl/seadPtclSystem.h"
#include "Other/dWorldCurve.h"
#include "Other/dSeadParticle.h"
#include "Bs/dBsCamera.h"
#include "camera/dCameraBase.h"
#include "stage/stage_Api.h"
#include "Player/player_Extern.h"
#include "Other/dSeadParticle.h"
#include "Particle/dParticleId.h"
#include "field/dStrcMap.h"
#include "stage/dTransitionMgr.h"
#include "Other/dFrameCounter.h"

// 0x0094EEB0
AcPlayer::CreateArg AcPlayer::s_CreateArg = {netgame::PLAYER_NO_MY_NO, 0};
// 0x009866F4
nn::math::VEC3 AcPlayer::s_CameraPosition;
// 0x0094EEF4
const char* AcPlayer::s_ScoopEffectNames[4] = {"t_scoop", "m_grass", "m_block", "tex_grass"};
// 0x0094EF24
const char* AcPlayer::s_ScoopEffectAnims[4] = {"t_dig", "t_dig_get", "t_dig_stump", "t_bury"};
// 0x0094EF14
f32 AcPlayer::s_Unknown94EF14 = FdInfo::UNIT_WORLD_SIZE_HALF_XF + 15.0f;

namespace {
// (Func64E264: a countdown of 27000 frames after bit 1 of SvPlayerFlags +0xB was set, minus 900 per call)
// 0x00AAFF30
u16 g_UnknownAAFF30;

// (the globals of the file that the static initializer computes from the size of a unit; names are ours)
// 0x0094EF20
f32 s_Unknown94EF20 = static_cast<u16>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f);
// (MoveTo: closer than this the player arrived)
// 0x0094EF18
f32 s_ArriveDistance = FdInfo::UNIT_WORLD_SIZE_XF * 0.03125f;
// 0x0094EF1C
f32 s_Unknown94EF1C = FdInfo::UNIT_WORLD_SIZE_XF * 0.0625f;
// (the static initializer of the globals of this file)
// 0x0078648C (static initializer)

// the values of PlayerWork::unk_0x2AA04/unk_0x2AA08 from the height of the own player (an inline function: a removed call before it)
inline void UpdateUnknownAAFF90()
{
    g_PlayerWork.unk_0x2AA04 = PlayerGetHeightRatio();
    g_PlayerWork.unk_0x2AA08 = PlayerGetCameraHeightRatio();
}

// (an inline helper: the original copies these vectors member by member; the name is ours)
inline void CopyVector(nn::math::VEC3_& dest, const nn::math::VEC3_& source)
{
    dest.x = source.x;
    dest.y = source.y;
    dest.z = source.z;
}

// sets a second flag of a byte BitFlag96::On has just written: written with |=, ARMCC stores the byte once but keeps
// the two orr of the original (an inline helper; the name is ours)
inline void OnAgain(BitFlag96& flags, u32 bit)
{
    flags.m_Bits[bit >> 3] |= 1 << (bit & 7);
}
} // namespace

// 0x0064D0B8 (name is ours)
bool IsDreamNetgame()
{
    return netgame::GetNetgameType() == netgame::TYPE_DREAM;
}

// 0x0064D740 (name is ours)
math::Angle16 CalcAngleYNormalized(const nn::math::VEC3* from, const nn::math::VEC3* to)
{
    nn::math::VEC3 direction(to->x - from->x, to->y - from->y, to->z - from->z);
    ssys::ma::NormalizeIfPossible(&direction);
    return math::Angle16::Atan2(direction.x, direction.z);
}

// 0x0064D79C (name is ours)
bool ChasePositionXZ(nn::math::VEC3* position, const nn::math::VEC3* target, f32 scale)
{
    const nn::math::VEC3 goal = *target;
    f32 distance = std::sqrt(GetDistanceSquaredXZ(&goal, position));
    ssys::ma::ChaseScale(&distance, 0.0f, scale, FdInfo::UNIT_WORLD_SIZE_HALF_XF);
    nn::math::VEC3 direction(position->x - goal.x, 0.0f, position->z - goal.z);
    if (distance > 0.1f && ssys::ma::Normalize(&direction)) {
        direction.x *= distance;
        direction.y *= distance;
        direction.z *= distance;
        *position = nn::math::VEC3(goal.x + direction.x, goal.y + direction.y, goal.z + direction.z);
        distance = std::sqrt(GetDistanceSquaredXZ(&goal, position));
        if (distance > 0.1f) {
            return false;
        }
    }
    *position = goal;
    return true;
}

// 0x0064D8E8 (name is ours)
bool IsUmbrella(const SvFgName* item)
{
    return GetItemParamKind(item) == item::PARAM_KIND_UMBRELLA;
}

// 0x0064D098 (name is ours)
AcPlayer::SlingshotShot::SlingshotShot()
{
    // (only the members are constructed)
}

// 0x0033200C (name is ours)
AcPlayer::FrameLerp::FrameLerp() : remaining(0), from(0.0f), to(0.0f), total(0)
{
}

// 0x00331FF8 (name is ours)
void AcPlayer::FrameLerp::Set(u16 frames, f32 from, f32 to)
{
    remaining = frames;
    total = frames;
    this->from = from;
    this->to = to;
}

// 0x005C1D78 (name is ours)
void AcPlayer::Unknown870::Clear()
{
    unknown0 = 11;
    unknown8 = 0;
    unknown4 = 0;
    unknown10 = 0.0f;
    unknownC = 0.0f;
}

// 0x00758B50 (name is ours)
nn::math::VEC3 AcPlayer::Unknown870::GetPosition() const
{
    nn::math::VEC3 position(unknownC, 0.0f, unknown10);
    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    return position;
}

// 0x00758B88 (name is ours)
void AcPlayer::Unknown870::GetUnit(s32& x, s32& z) const
{
    nn::math::VEC3 position(unknownC, 0.0f, unknown10);
    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    FdInfo::ToUnit(x, z, position);
}

// 0x0068EC58
AcPlayer::AcPlayer()
    : m_ActionFlags(), m_AddedMixes(), m_StruggleLeft(300), m_StruggleCooldown(0), m_CurrentAction(0), m_PreviousAction(0),
      m_NextAction(6), m_Unknown5AC(), m_Unknown5B8(300), m_Unknown5BA(), m_Unknown5D8(), m_ItemNameTimer(0), m_Unknown5E0(0), m_FrameStartAnimId(0x276),
      m_Unknown5E4(0), m_ExitIndex(-1), m_Unknown844(-1), m_Unknown86C(0), m_Unknown888(-1),
      m_TargetRotationX(0), m_TargetRotationY(0), m_FgSitdownTimer(0), m_Unknown9A8(0),
      m_JumpAngle(0), m_GoSwimAngle(0), m_UnknownA92(0), m_UnknownB74(0), m_ScoopAngleX(), m_ScoopAngleY(),
      m_BoatSitStartAngle(0), m_BoatJumpAngle(0), m_Unknown14F0(0), m_Unknown1514(0), m_Unknown1516(0),
      m_Unknown1518(0), m_Unknown1534(), m_Unknown1538(0.0f), m_ActionFrames(0), m_Unknown1540(0x2A30),
      m_Unknown1544(0), m_Unknown1548(0.0f), m_Unknown154C(0.0f), m_TumbleTimer(0), m_Unknown1552(0),
      m_Unknown1554(0), m_Unknown1556(0), m_Unknown1558(0.0f, 0.0f, 0.0f)
{
    m_Emoticon.m_pAudio = &m_Audio;
    m_Unknown848 = 1.0f;
    m_Brightness = 1.0f;
    m_AnimationLoops = 0;
    m_Unknown84C = 0.0f;
    m_Unknown850 = 1.0f;
    m_Unknown870.Clear();

    // the stamps: the last one is cleared, the others take it over
    m_Stamps[2].stamp.position = nn::math::VEC3(0.0f, 0.0f, 0.0f);
    m_Stamps[2].stamp.unknownC.value = 0;
    m_Stamps[2].unknown10[0] = 0;
    m_Stamps[2].unknown10[1] = 0;
    m_Stamps[2].unknown10[2] = 0;
    m_Stamps[2].stamp.unknownE.m_Bits = 0;
    m_Stamps[2].stamp.unknownF.m_Bits = 0;
    m_Stamps[2].unknown10[3] = 0;
    for (s32 i = 1; i >= 0; i--)
    {
        m_Stamps[i].stamp = m_Stamps[i + 1].stamp;
        m_Stamps[i].unknown10[0] = 0;
        m_Stamps[i].unknown10[1] = 0;
        m_Stamps[i].unknown10[2] = 0;
        m_Stamps[i].unknown10[3] = 0;
    }

    PlayerSimpleMessage::Reset();
    m_FootMark.Initialize(16);
}

// 0x0064D6FC slot 0x20 | slot vf_0x20 of oml::framework::Process
bool AcPlayer::CanCalc() const
{
    // (the slot is const)
    AcPlayer* self = const_cast<AcPlayer*>(this);
    CopyVector(self->m_Unknown860, m_BackupPosition);
    if (!Actor::CanCalc()) {
        return false;
    }
    reinterpret_cast<math::Angle16&>(self->m_Unknown86C) = m_Rotation.y;
    return true;
}

// the kind of movement of an action for ApplyMove (an inline helper of this file; the name is ours)
static inline u32 GetMoveKind(u8 action)
{
    if (action < PLAYER_ACTION_NUM) {
        const PlayerActionInfo* info = GetPlayerActionInfo(action);
        if (info != NULL) {
            const u32 kind = info->unknown5 & 15;
            if (kind < 5) {
                return kind;
            }
        }
    }
    return 0;
}

// 0x0068DB7C slot 0x24 | slot vf_0x24 of oml::framework::Process
oml::framework::Result AcPlayer::Calc()
{
    if (Func64EA60() && CalcAction()) {
        if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_55)) {
            m_Position.y = FdInfo::GetHeight(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
            m_MoveTest.Reset();
        } else {
            u32 kind = GetMoveKind(m_CurrentAction);
            if (stage::GetCurrent() == stage::NAME_STATION && m_CurrentAction == PlayerAction::EXIT_CONNECTION_WALK) {
                kind = 2;
            }
            if (!ApplyMove(kind)) {
                return oml::framework::RESULT_SUCCESS;
            }
        }
        if (UpdateAfterAction()) {
            Func64E4AC();
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0068D44C slot 0x30 | slot vf_0x30 of oml::framework::Process
oml::framework::Result AcPlayer::Draw()
{
    const bool isDrawTool = m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR);
    const bool isSkipped = m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_13);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_13);
    if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_22) || !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23) || isSkipped) {
        return oml::framework::RESULT_SUCCESS;
    }

    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_21)) {
        // (the parts are exchanged until the model is drawn)
        if (m_Model.Draw(isDrawTool, false)) {
            m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_21);
        }
    } else {
        m_Model.Draw(isDrawTool, true);
    }

    ToolBank* bank = m_Model.GetToolBank();
    bank->AddSubModelsToScene(m_SlingshotShotFlags.Test(0), m_SlingshotShotFlags.Test(1), m_SlingshotShotFlags.Test(2));

    // the shadow
    f32 scale;
    if (std::fabs(m_Unknown850) > FLT_EPSILON) {
        scale = m_Unknown848 * PLAYER_CONST_887A54 * m_Unknown850;
    } else {
        scale = 0.0f;
    }
    f32 alpha = m_Unknown848;
    if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    alpha = m_Brightness * alpha;
    // (at the base bone, or m_Unknown84C ahead of it on the ground)
    const nn::math::VEC3* shadow = &m_BasePosition;
    nn::math::VEC3 position;
    if (std::fabs(m_Unknown84C) > FLT_EPSILON) {
        position = m_Position;
        CalcPositionAtAngle(&position, &m_BasePosition, m_Rotation.y, m_Unknown84C);
        position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
        shadow = &position;
    }
    graphic::PutShadow(shadow, 0, true, 0, scale, scale, m_Unknown85C, alpha, g_Unknown887D20);
    return oml::framework::RESULT_SUCCESS;
}

// 0x00650CFC slot 0x40
void AcPlayer::OnThrownBeanLand(const nn::math::VEC3* position)
{
    g_PlayerWork.stage.beanLandList.Add(position, 10);
}

// 0x007631D4 slot 0x5C | virtual slot, introduced by DemoActor
void* AcPlayer::vf_0x5C()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_22)) {
        return NULL;
    }
    return &m_Model.m_HeadCtrl.m_HeadPosition;
}

// 0x0064DD30 slot 0x78
bool AcPlayer::StartInitialize()
{
    m_PlayerNo = s_CreateArg.playerNo;
    m_Unknown1B0 = s_CreateArg.unknown1;
    s_CreateArg.playerNo = netgame::PLAYER_NO_MY_NO;
    s_CreateArg.unknown1 = 0;
    InitializeActionFlags();
    RelocateFromBlockedUnit();
    m_TargetRotationY = m_Rotation.y.value;
    m_TargetRotationX = m_Rotation.x.value;
    m_Unknown850 = 0.0f;
    m_BackupPosition.y = m_Position.y =
        FdInfo::GetHeightOrBgHeight(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
    m_Unknown860 = m_Position;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        s_CameraPosition = static_cast<const nn::math::VEC3&>(m_Position);
    }
    m_Unknown85C = -1.0f;
    m_Unknown844 = -1;
    m_Unknown5E0 = 900;
    m_Unknown490 = -1;
    m_Unknown48C = -1;
    InitializeOwnState();
    m_MapPositionF = static_cast<const nn::math::VEC3&>(m_Position);
    m_LeftFootPosition = static_cast<const nn::math::VEC3&>(m_Position);
    m_RightFootPosition = static_cast<const nn::math::VEC3&>(m_Position);
    m_LeftHandPosition = static_cast<const nn::math::VEC3&>(m_Position);
    m_RightHandPosition = static_cast<const nn::math::VEC3&>(m_Position);
    m_BasePosition = static_cast<const nn::math::VEC3&>(m_Position);
    m_HeadPosition = static_cast<const nn::math::VEC3&>(m_Position);
    FdInfo::ToUnit(m_MapPosition.x, m_MapPosition.z, m_MapPositionF);
    m_MapPosition2 = m_MapPosition;
    PlayerSetActor(static_cast<netgame::PlayerNo>(m_PlayerNo), this);
    SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player != NULL) {
        SvPlayerAppearance* appearance = &player->playerAppearance;
        appearance->playerOutfit.Func27B1AC();
        m_Outfit = appearance->playerOutfit;
        m_HairStyle = GetValidHairStyle(appearance);
        m_HairColor = GetValidHairColor(appearance);
        m_EyeColor = GetValidEyeColor(appearance);
        m_HasBeeSting = false;
    }
    player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player != NULL && player->playerFlags.hasBeeSting) {
        m_HasBeeSting = true;
    }
    m_Unknown1558 = static_cast<const nn::math::VEC3&>(m_Position);
    m_IsItemNameShown = 0;
    m_ItemNameUnitX = -1;
    m_ItemNameUnitZ = -1;
    m_ItemNameItem = SvFgName::s_Empty;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        Func5C7230();
        if (m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
            UpdateUnknownAAFF90();
        }
    }
    return true;
}

// 0x0064D0D0 slot 0x80
bool AcPlayer::EndInitialize()
{
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    const bool isOther = !isControlled;
    if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_12) && Func76BA8C(GetNetPlayerTool(m_PlayerNo))) {
        SetToolScale(1.0f);
    } else {
        SetToolScale(0.0f);
    }
    m_Audio.Start(static_cast<const nn::math::VEC3*>(&m_Position));
    m_Audio.SetIsIgnoreMaster(isControlled);
    m_Audio.m_MaxSpeed = GetStepSoundMaxSpeed();
    {
        const SvFgName* shoes = m_Model.m_Outfit.GetShoes();
        m_Audio.m_Obj.m_Footstep.m_Variable = shoes->IsUsual() ? item::GetShoesFootstep(*shoes) : 0;
    }
    m_Emoticon.SetModel(&m_Model);
    {
        const PlayerState* state = NULL;
        if (isOther) {
            state = PlayerMakeStartState(static_cast<netgame::PlayerNo>(m_PlayerNo));
        }
        if (isControlled || !SyncWithState(state, true, true)) {
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) &&
                netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH &&
                (netgame::g_TourStatus.talkRequests & (1 << m_PlayerNo)) != 0) {
                PlayMenuThinkAnim(0.0f);
                DoAction(PlayerAction::DISAPPEAR);
            } else {
                DoAction(static_cast<PlayerAction::Name>(GetArg()));
            }
            if (isControlled && m_CurrentAction != PlayerAction::HIDE &&
                !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_55) && Func7665AC(NULL) &&
                m_CurrentAction != PlayerAction::BOAT_SIT_PREPARE && m_CurrentAction != PlayerAction::BOAT_SIT_DOWN &&
                m_CurrentAction != PlayerAction::BOAT_SITTING && m_CurrentAction != PlayerAction::BOAT_GET_UP_PREPARE &&
                m_CurrentAction != PlayerAction::BOAT_GET_UP) {
                m_ActionFlags.On(ACTION_FLAG_UNKNOWN_56);
                DoAction(PlayerAction::IDLE);
            }
        }
    }
    {
        const u16 anim = m_Model.m_AnimIds[0];
        if (anim == 12 || anim == 174 || anim == 203) {
            const nw::anim::res::ResAnim res = Func770970(&g_HumanAnimTable, anim)->anim0;
            const f32 frameSize = res.IsValid() ? res.GetFrameSize() : 0.0f;
            m_Model.SetAnimFrame(0, static_cast<f32>(static_cast<s32>(GetRandom(static_cast<s32>(frameSize)))));
        }
        if (!m_Model.IsAnim123WithHammer(m_Model.m_AnimIds[0])) {
            m_Model.PlayToolAnim(m_Model.m_Outfit.GetHeldItem(), false, false, 0.0f, true, false, false);
        }
    }
    SetIndexOnly(m_PlayerNo);
    m_ActionFlags.Set(ACTION_FLAG_UNKNOWN_22, true);
    m_ActionFlags.Set(ACTION_FLAG_UNKNOWN_23, false);
    UpdateModel();
    m_MapPosition2 = m_MapPosition;
    SetupPushBody();
    SetupToolBody(&static_cast<const nn::math::VEC3&>(m_Position), FdInfo::UNIT_WORLD_SIZE_ZF,
                  FdInfo::UNIT_WORLD_SIZE_ZF);
    if (isControlled) {
        if (m_CurrentAction == PlayerAction::BOAT_GET_UP) {
            Func5C933C();
            Func5C7568();
        }
        if (stage::GetCurrent() == stage::NAME_RESET_MONITORING_CENTER) {
            Func4DEF14(0);
        }
    }
    m_ActionFlags.Set(ACTION_FLAG_UNKNOWN_22, !(m_CurrentAction == PlayerAction::HIDE || m_CurrentAction == PlayerAction::DOOR_EXIT_BEGIN ||
                                              m_CurrentAction == PlayerAction::ROOM_EDIT));
    if (m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        m_Unknown1524 = Func1ABA38(static_cast<const nn::math::VEC3*>(&m_Position));
    } else {
        m_Unknown1524 = 0.0f;
    }
    m_ActionFlags.Set(ACTION_FLAG_UNKNOWN_23, IsOutsideCameraView(m_Unknown1524));
    SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player != NULL) {
        SvPlayerAppearance* appearance = &player->playerAppearance;
        m_HairStyle = GetValidHairStyle(appearance);
        m_HairColor = GetValidHairColor(appearance);
        m_EyeColor = GetValidEyeColor(appearance);
        m_HasBeeSting = player->playerFlags.hasBeeSting;
        m_Outfit = appearance->playerOutfit;
        m_Model.SetOutfit(&m_Outfit);
        m_Model.SetHair(m_HairStyle, m_HairColor);
        m_Model.m_HeadKeyword.eyeColor = m_EyeColor;
        m_Model.m_HeadKeyword.m_IsFaceB = m_HasBeeSting;
        m_ActionFlags.On(ACTION_FLAG_UPDATE_SHOES_FOOTSTEP);
        OnAgain(m_ActionFlags, ACTION_FLAG_UNKNOWN_21);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && stage::GetCurrent() == stage::NAME_TOUR_DESK &&
        stage::GetPrevious() == stage::NAME_PREPARE_TOUR &&
        (m_State.flags2.m_Bits & (1 << PlayerState::FLAG2_SITTING)) != 0) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_64);
    }
    SetUnkFlag2IfOutdoor();
    if ((g_PlayerWork.flags.flags0 & UnknownAAEAD4::FLAG0_UNKNOWN_6) != 0 || Func5C2834() || Func5C2244()) {
        g_PlayerWork.unkFlags.On(PlayerWork::UNK_FLAG_2);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && netgame::GetNetgameType() != netgame::TYPE_DREAM) {
        player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if ((player != NULL && Func23DF58(player)) || Func23E810(player) || Func23E79C(player)) {
            player->AddInitiativeProgress(SvInitiative::LuckyItem, 1);
        }
    }
    return true;
}

// 0x0064ED40 (name is ours)
void AcPlayer::SetToolScale(f32 scale)
{
    m_Model.SetToolScale(scale);
    const bool isRetrieve = scale < 1.0f;
    m_ActionFlags.Set(ACTION_FLAG_NEED_RETRIEVE_TOOL, isRetrieve);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags.Set(PlayerState::FLAG_RETRIEVE_TOOL, isRetrieve);
    }
}

// 0x00651E74 (name is ours)
// 0x00651E58 (copy)
f32 AcPlayer::GetStepSoundMaxSpeed()
{
    return PLAYER_CONST_887880 * 5.4f;
}

// 0x00651E54 (name is ours)
f32 AcPlayer::GetStepSoundMaxSpeedEntry()
{
    return GetStepSoundMaxSpeed();
}

// 0x0064FE68 (name is ours)
__declspec(noinline) const PlayerActionInfo* GetPlayerActionInfo(u8 action)
{
    if (action < PLAYER_ACTION_NUM) {
        return &s_PlayerActionInfos[action];
    }
    return NULL;
}

// 0x0064DB90 | libgarden [tier A]
bool AcPlayer::DoAction(PlayerAction::Name name, const PlayerState* state, bool unknown)
{
    const u8 previous = m_CurrentAction;
    // 0x00986638 (guard 0x0094EEB4)
    static PlayerState s_State;
    memcpy(&s_State, &m_State, sizeof(PlayerState));
    if (state != NULL) {
        memcpy(&s_State, state, sizeof(PlayerState));
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        s_State.flags.Set(PlayerState::FLAG_UNKNOWN_9, unknown);
    }
    if (previous < PlayerAction::COUNT) {
        (this->*s_ActionFuncs[previous].end)(name, &s_State);
    }
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_18);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_30);
    m_PreviousAction = previous;
    m_CurrentAction = name;
    memcpy(&m_State, &s_State, sizeof(PlayerState));
    m_ActionFrames = 0;
    PrepareDoAction(previous, name);
    if (name < PlayerAction::COUNT) {
        (this->*s_ActionFuncs[name].begin)(state);
    }
    FinishDoAction(previous, name);
    return true;
}

// 0x006576F8 | libgarden [tier A]
__pure PlayerState* AcPlayer::GetScratchState() const
{
    // 0x0098669C (guard 0x0094EEBC)
    static PlayerState s_State;
    memcpy(&s_State, &m_State, sizeof(PlayerState));
    for (u32 i = 0; i < 6; i++) {
        s_State.action[i] = 0;
    }
    return &s_State;
}

// 0x0064D9A8 (name is ours)
void AcPlayer::UpdateCamera()
{
    const bool updatesAAFF90 = m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR);
    if ((g_PlayerWork.flags.flags1 & UnknownAAEAD4::FLAG1_UNKNOWN_6) == 0 &&
        (demo::CheckOrder(demo::ORDER_13) ||
         (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !demo::IsAnyOrder() && !demo::IsCreditsRunningEntry()))) {
        if (!updatesAAFF90) {
            camera::UpdateManual();
            return;
        }
        const PlayerActionInfo* info = GetActionInfo();
        if (!m_ActionFlags.Test(ACTION_FLAG_CAMERA_CHANGED)) {
            if ((info->cameraFlags & PlayerActionInfo::CAMERA_FLAG_REVERT_UPWARD_TILT) != 0 ||
                m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_62)) {
                camera::RevertUpwardTilt();
                m_Unknown5B8 = 300;
            } else if (m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_DPAD_UP)) {
                if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_45) &&
                    (info->cameraFlags & PlayerActionInfo::CAMERA_FLAG_UPWARD_TILT) != 0) {
                    camera::StartUpwardTilt();
                    m_Unknown5B8 = 300;
                }
            } else {
                // (armlink replaced the call of a function that returns false)
                const bool unknown = false;
                if (!unknown && m_Unknown5B8 == 0 &&
                    (info->cameraFlags & PlayerActionInfo::CAMERA_FLAG_UPWARD_TILT) != 0) {
                    camera::StartUpwardTiltNow();
                }
            }
        }
    }
    if (updatesAAFF90) {
        UpdateUnknownAAFF90();
    }
}

// 0x0064DB14 (name is ours)
bool AcPlayer::StingByBee()
{
    if (PlayerStartRodOut(ActionRodOut::NEXT_STING_BEE)) {
        return true;
    }
    if (PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_NET, false) || PlayerIsStandingNpcEmoticon()) {
        netgame::PlayerNo no = netgame::PLAYER_NO_MY_NO;
        AcPlayer* player = PlayerGetActor(no, false);
        if (player != NULL && !player->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
            return player->DoAction(PlayerAction::STING_BEE);
        }
    }
    return false;
}

// 0x0064E014 (name is ours)
void AcPlayer::PlaceItem88C()
{
    if (m_Item88C.IsEmpty()) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_22) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        if (m_ItemFlags & ITEM_FROM_HAND) {
            nn::math::VEC3* hand = &m_LeftHandPosition;
            m_Model.GetBonePosition(hand, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], true);
            nn::math::VEC3 position = *hand + m_ItemHandOffset;
            m_ItemPosition = position;
            m_ItemHandOffset.x = 0.0f;
            m_ItemHandOffset.y = 0.0f;
            m_ItemHandOffset.z = 0.0f;
        } else if (m_ItemFlags & ITEM_FROM_TOOL) {
            if (std::fabs(m_ItemToolOffset.x * m_ItemToolOffset.x + m_ItemToolOffset.y * m_ItemToolOffset.y +
                          m_ItemToolOffset.z * m_ItemToolOffset.z) <= FLT_EPSILON) {
                m_Model.GetToolEffectPosition(&m_ItemPosition);
            } else {
                m_Model.TransformByTool(&m_ItemPosition, &m_ItemToolOffset);
            }
        }
        const u8 action = m_CurrentAction;
        const u8 unknown8B8 = m_Unknown8B8;
        const bool withFlag40000 =
            action == PlayerAction::PICK_UP_SHOW_OFF || action == PlayerAction::PICK_UP_SHOW_OFF_2 || action == PlayerAction::PUT_AWAY;
        nn::math::VEC3 scale(m_ItemScale, m_ItemScale, m_ItemScale);
        bool isShown = false;
        if (unknown8B8 != 1) {
            switch (m_Item88C.GetKind()) {
            case item::KIND_FISH:
            case item::KIND_DIVE_FISH:
            case item::KIND_INSECT:
            case item::KIND_AMULET:
            case item::KIND_SMP:
            case item::KIND_SNOW_CRYSTAL:
            case item::KIND_FEATHER:
                isShown = true;
                break;
            default:
                break;
            }
        }
        if (isShown) {
            BsShowMgr::ShowInHand(&m_Item88C, &m_ItemPosition, &scale, m_PlayerNo);
        } else {
            fgobj::PlaceOther(m_Item88C, &m_ItemPosition, &scale, static_cast<s32>(reinterpret_cast<uptr>(this)), 8.0f, true,
                              false, 0, withFlag40000);
        }
    }
    m_Item88C = SvFgName::s_Empty;
    m_ItemScale = 1.0f;
    m_ItemToolOffset.x = 0.0f;
    m_ItemToolOffset.y = 0.0f;
    m_ItemToolOffset.z = 0.0f;
    m_ItemFlags &= ~(ITEM_FROM_HAND | ITEM_FROM_TOOL);
}

// 0x0064E264 (name after the address)
void AcPlayer::Func64E264()
{
    if (m_CurrentAction == PlayerAction::HIDE) {
        return;
    }
    if (m_Unknown5E0 != 0) {
        m_Unknown5E0 = m_Unknown5E0 >= 1 ? m_Unknown5E0 - 1 : 0;
        return;
    }
    m_Unknown5E0 = 900;
    SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL || player->playerFlags.unk_0xB_1) {
        return;
    }
    const SvFgName* tool = m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem();
    if (GetItemParamKind(tool) == item::PARAM_KIND_UMBRELLA) {
        return;
    }
    SvFgName hat(*m_Model.m_Outfit.GetHat());
    const item::ParamItemEntry* entry = item::GetParamItemEntry(hat);
    if ((entry != NULL && (entry->unk_0x1B[1] & 0x40)) || IsMiiMask(&hat)) {
        return;
    }
    SvFgName accessory(*m_Model.m_Outfit.GetAccessory());
    entry = item::GetParamItemEntry(accessory);
    if (entry != NULL && (entry->unk_0x1B[1] & 0x40)) {
        return;
    }
    const weather::Weather weather = weather::GetCurrentWeather();
    if (weather == weather::WEATHER_RAIN || weather == weather::WEATHER_HEAVY_RAIN) {
        return;
    }
    const weather::Weather weather2 = weather::GetCurrentWeather();
    if (weather2 == weather::WEATHER_SNOW || weather2 == weather::WEATHER_HEAVY_SNOW) {
        return;
    }
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    if (static_cast<u32>(date->hour - 10) >= 7) {
        return;
    }
    if (!stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
        switch (date->month) {
        case 7:
            if (date->day < 16) {
                return;
            }
            break;
        case 8:
            break;
        case 9:
            if (date->day > 15) {
                return;
            }
            break;
        default:
            return;
        }
    }
    if (g_UnknownAAFF30 != 0) {
        if (g_UnknownAAFF30 < 900) {
            g_UnknownAAFF30 = 0;
        } else {
            g_UnknownAAFF30 -= 900;
            if (g_UnknownAAFF30 != 0) {
                return;
            }
        }
    }
    player->playerFlags.unk_0xB_1 = 1;
    g_UnknownAAFF30 = 27000;
}

// 0x0064E4AC (name after the address)
bool AcPlayer::Func64E4AC()
{
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    const bool isUnknown25 = m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR);
    if (isUnknown25) {
        bool changedUnit = false;
        if (m_MapPosition.x != m_MapPosition2.x || m_MapPosition.z != m_MapPosition2.z) {
            Func6A6A28(m_MapPosition2.x, m_MapPosition2.z);
            changedUnit = true;
        }
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Speed > 0.0f) {
            const bool isUnknown2 = Func651E94() < m_Speed;
            const bool isUnknown1 = Func6508A4() < m_Speed;
            fgobj::Trample(m_MapPosition.x, m_MapPosition.z, changedUnit, isUnknown1, isUnknown2);
        }
        SwingLargeFgAhead();
        if (isControlled) {
            Func6C9FB4();
            Func64E264();
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_28) && HumanModel::s_Mode != 0) {
        const PlayerActionInfo* info = m_CurrentAction < PLAYER_ACTION_NUM ? GetPlayerActionInfo(m_CurrentAction) : NULL;
        if (!(info->cameraFlags & PlayerActionInfo::CAMERA_FLAG_UNKNOWN_0)) {
            m_Model.SetBrightness(Func1AC174(static_cast<const nn::math::VEC3*>(&m_Position)));
        }
    }
    if (!m_Item88C.IsEmpty()) {
        PlaceItem88C();
    }
    m_MapPosition2 = m_MapPosition;
    if (isControlled) {
        UpdateCamera();
        if (m_Unknown5AC[1] != 0) {
            m_Unknown5AC[1] = m_Unknown5AC[1] >= 1 ? m_Unknown5AC[1] - 1 : 0;
        }
        PlayerSimpleMessage::Update();
        UpdateOwnState();
        if (m_Unknown5D8[1] != 0) {
            m_Unknown5D8[1] = m_Unknown5D8[1] >= 1 ? m_Unknown5D8[1] - 1 : 0;
        }
        if (isUnknown25) {
            const u16 anim = m_Model.m_AnimIds[0];
            if (m_State.flags.Test(PlayerState::FLAG_SWIMMING) || IsDashAnim(anim) || anim == 17) {
                m_ActionFlags.On(ACTION_FLAG_UNKNOWN_17);
                m_State.flags.On(PlayerState::FLAG_UNKNOWN_10);
            } else {
                m_State.flags.Clear(PlayerState::FLAG_UNKNOWN_10);
            }
        }
        if (m_Unknown1552 != 0) {
            m_Unknown1552 = m_Unknown1552 >= 1 ? m_Unknown1552 - 1 : 0;
        }
    } else if (isUnknown25 && m_State.flags.Test(PlayerState::FLAG_UNKNOWN_10)) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_17);
    }
    m_Unknown5E4++;
    return true;
}

// 0x0064E760 (name after the address)
__declspec(noinline) void AcPlayer::PlayNmlWaitAnim(f32 frame)
{
    if (m_Model.m_AnimIds[0] == 12) {
        m_Model.SetAnimPlayMode(1, 0);
    }
    PlayAnim(HumanAnimName::NML_WAIT_1, 0.0f, 1, 1.0f, 0, frame, frame, frame, 1);
}

// 0x0064E7D8 (name after the address)
bool Func64E7D8(const nn::math::VEC3& position)
{
    if (GetAttribute95E93EAt(position, FIELD_NAME_CURRENT) == 2) {
        const f32 surfaceHeight = FdInfo::GetSurfaceHeight(position, FIELD_NAME_CURRENT);
        if (position.y < surfaceHeight && FdInfo::GetHeight(position, FIELD_NAME_CURRENT) == 0.0f) {
            return true;
        }
    }
    return false;
}

// 0x0064E838 (name is ours)
u8 GetTourUnknown1D()
{
    TourData* tour = TourData::s_pInstance;
    return tour != NULL ? tour->m_Unknown1D : 0;
}

// (inline helpers of this file; the names are ours)
static inline bool TestAndOn(BitFlag96& flags, u32 bit)
{
    if (flags.Test(bit)) {
        return true;
    }
    flags.On(bit);
    return false;
}

static inline bool TestAndClear(BitFlag96& flags, u32 bit)
{
    if (!flags.Test(bit)) {
        return false;
    }
    flags.Clear(bit);
    return true;
}

// 0x0064E850 (name is ours)
void AcPlayer::StartFanfareGet(bool fadeHornet)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (fadeHornet) {
        m_ActionFlags.On(ACTION_FLAG_HORNET_FADED);
        audio::bgm::GetFieldMusic()->FadeHornetNow(5);
    }
    if (!TestAndOn(m_ActionFlags, ACTION_FLAG_FANFARE_GET_REQUESTED)) {
        audio::bgm::GetFieldMusic()->RequestFanfareGet();
    }
    m_Fanfare = FANFARE_GET_1;
}

// 0x00650D0C (name is ours)
void AcPlayer::StartFanfareShobon(bool fadeHornet)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (fadeHornet) {
        m_ActionFlags.On(ACTION_FLAG_HORNET_FADED);
        audio::bgm::GetFieldMusic()->FadeHornetNow(5);
    }
    if (!TestAndOn(m_ActionFlags, ACTION_FLAG_SHOBON_REQUESTED)) {
        audio::bgm::GetFieldMusic()->RequestShobonLoop();
    }
    m_Fanfare = FANFARE_SHOBON;
}

// 0x0064E8C4 (name after the address)
void AcPlayer::Func64E8C4()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        audio::bgm::GetFieldMusic()->RequestKind17();
    }
}

// 0x0064E8E8 (name is ours)
void AcPlayer::PlayPickUpSound(s32 x, s32 z, u8 layer, bool isWeed)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
        PlaySe(SE_ACT_ITEM_CMN_PICK_UP, false);
        return;
    }
    const SvFgName* fg = GetCurrentFieldFg(x, z, layer);
    if (fg == NULL) {
        return;
    }
    SvFgName item(*fg);
    fgobj::ConvertLuckyClover(&item);
    if (fg->IsName(SvFgName::NAME_CLOVERS_WEED) || fg->IsName(SvFgName::NAME_LUCKY_CLOVERS_00C9)) {
        PlaySe(SE_ACT_PULL_OUT_PLANT, false);
    } else if (isWeed) {
        PlaySe(SE_ACT_PULL_OUT_WEED, false);
    } else {
        SvFgName inventoryItem(item);
        inventoryItem.PrepareForInventory();
        const item::Kind kind = item.GetKind();
        const item::Kind inventoryKind = inventoryItem.GetKind();
        if (kind == item::KIND_MUSH_FTR || kind == item::KIND_MUSHROOM || inventoryKind == item::KIND_FLOWER) {
            PlaySe(SE_ACT_PULL_OUT_PLANT, false);
        } else {
            PlaySe(SE_ACT_ITEM_CMN_PICK_UP, false);
        }
    }
}

// 0x0064EA60 (name after the address)
bool AcPlayer::Func64EA60()
{
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_17);
    m_FrameStartAnimId = m_Model.m_AnimIds[0];
    m_Unknown858 = 0.0f;
    m_Unknown85C = -1.0f;
    m_Unknown870.Clear();
    m_ActionFlags.Clear(ACTION_FLAG_SPEED_UPDATED);
    m_ActionFlags.Clear(ACTION_FLAG_ROTATION_X_UPDATED);
    m_ActionFlags.Clear(ACTION_FLAG_ROTATION_Y_UPDATED);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_84);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_85);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_86);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_87);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_62);
    m_ActionFlags.Clear(ACTION_FLAG_CAMERA_CHANGED);
    m_ActionFlags.Set(ACTION_FLAG_UNKNOWN_28, !((m_PlayerNo ^ g_FrameCounter) & 1));
    m_Unknown1544 = 0;
    if (isControlled) {
        if (!stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
            const SvFgName* tool =
                m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem();
            SvFgName item(*tool);
            Func4DEFDC(&item);
        }
        if (demo::IsCounterRunning()) {
            m_Unknown5D8[1] = 8;
        }
        UpdateInput();
        if (m_Unknown5BA[2] != 0) {
            m_Unknown5BA[2] = m_Unknown5BA[2] >= 1 ? m_Unknown5BA[2] - 1 : 0;
        }
        if (m_Unknown5BA[1] != 0) {
            m_Unknown5BA[1] = m_Unknown5BA[1] >= 1 ? m_Unknown5BA[1] - 1 : 0;
        }
        const PlayerActionInfo* info = m_CurrentAction < PLAYER_ACTION_NUM ? GetPlayerActionInfo(m_CurrentAction) : NULL;
        const u32 kind = info->unknown5 >> 4;
        if (kind < 7 && (kind == PlayerActionInfo::TALK_POSE_STAND || kind == PlayerActionInfo::TALK_POSE_SIT || kind == PlayerActionInfo::TALK_POSE_LIE || kind == PlayerActionInfo::TALK_POSE_SWIM ||
                          kind == PlayerActionInfo::TALK_POSE_UNKNOWN_1)) {
            if ((g_pUnknown976400 == NULL || g_pUnknown976400->GetState() != 2) &&
                (g_pUnknown976400 == NULL || g_pUnknown976400->GetState() != 3)) {
                if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_64)) {
                    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_64);
                    DoEmoticonAction(EMOTICON_SHOCKED, 1, 0, 0, 0, 0, 2, 0);
                } else {
                    UpdateArrival();
                }
            }
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_UPDATE_SHOES_FOOTSTEP)) {
        m_ActionFlags.Clear(ACTION_FLAG_UPDATE_SHOES_FOOTSTEP);
        const SvFgName* shoes = m_Model.m_Outfit.GetShoes();
        u32 footstep = 0;
        if (shoes->IsUsual()) {
            footstep = item::GetShoesFootstep(*shoes);
        }
        m_Audio.m_Obj.m_Footstep.m_Variable = footstep;
    }
    return true;
}

// 0x00650C18 (name is ours)
const SvFgName* GetCurrentFieldFg(s32 x, s32 z, u8 layer)
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return NULL;
    }
    return field->GetFg(x, z, layer);
}

// 0x0068E6EC (name is ours)
void AcPlayer::PlaySe(u32 se, bool isUnknown)
{
    const bool isFinalizing = (m_UtlFlags >> 5) & 1; // UTL_FLAG_FINALIZING (the original shifts the bit out)
    if (isFinalizing) {
        return;
    }
    m_Audio.StartSound(se);
    if (isUnknown) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_17);
        OnAgain(m_ActionFlags, ACTION_FLAG_UNKNOWN_18);
    }
}

// 0x0064EDAC (name is ours)
bool AcPlayer::MoveTo(const nn::math::VEC3* target, const math::Angle16* angle, bool turnOnArrival, bool playAnim)
{
    const f32 distance = std::sqrt(GetDistanceSquaredXZ(&m_Position, target));
    const u16 anim = m_Model.m_AnimIds[0];
    const math::Angle16 angleY = Actor::CalcAngleY(&m_Position, target);
    if (FdInfo::UNIT_WORLD_SIZE_XF * 8.0f < distance) {
        nn::math::VEC3 position = *target;
        position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
        m_Position = position;
        m_BackupPosition = position;
        m_Unknown860 = position;
        StopMove();
        if (angle != NULL) {
            m_Rotation.y = *angle;
            ResetTurn();
        }
        return true;
    }
    if (s_ArriveDistance <= distance) {
        TurnTo(angleY.value, 6, 6144, 384);
        // 0x0094EECC (guard 0x0094EEC8)
        static f32 s_SlowDistance = FdInfo::UNIT_WORLD_SIZE_XF * 0.7f;
        const s32 angleDistance = ssys::ma::GetAngleDistance(m_Rotation.y.value, angleY.value);
        f32 scale = 1.0f;
        if (distance < s_SlowDistance) {
            scale = 0.1f + distance / s_SlowDistance * 0.9f;
        }
        m_TargetSpeed = Func67C968() * scale;
        m_SpeedStep = Func65E080();
        m_ActionFlags.On(ACTION_FLAG_MOVING);
        if (m_TargetSpeed == m_Speed) {
            m_ActionFlags.Clear(ACTION_FLAG_MOVING);
        }
        UpdateSpeed();
        f32 maxSpeed = nn::math::CosIdx(static_cast<u16>(angleDistance));
        if (maxSpeed < 0.0f) {
            maxSpeed = 0.0f;
        }
        maxSpeed = maxSpeed * maxSpeed * distance;
        if (m_Speed > maxSpeed) {
            m_Speed = maxSpeed;
        }
        if (playAnim) {
            PlayAnim(198, 0.0f, 1, Func658210(), 0, Func67C940(), Func67C954(), Func67C984(), 1);
        }
        return false;
    }
    if (turnOnArrival) {
        if (angle != NULL) {
            TurnTo(angle->value, 12, 6144, 256);
        }
        ResetTurn();
        m_Position.x = target->x;
        m_Position.z = target->z;
        StopMove();
        if (playAnim) {
            PlayAnim(198, 0.0f, 1, Func658210(), 0, Func67C940(), Func67C954(), Func67C984(), 1);
        }
        return false;
    }
    StopMove();
    if (angle == NULL) {
        if (playAnim) {
            PlaySwimWaitAnim(16.0f);
        }
        return true;
    }
    const bool isTurned = TurnTo(angle->value, 6, 6144, 256);
    const s32 turned = static_cast<s16>(m_Rotation.y.value) - static_cast<s16>(m_Unknown86C);
    if (playAnim) {
        u32 turnAnim = 203;
        if (turned > PLAYER_CONST_846004) {
            turnAnim = 202;
        } else if (-PLAYER_CONST_846004 > turned) {
            turnAnim = 201;
        }
        if (anim != turnAnim) {
            f32 frame = 0.0f;
            if (anim == 202 || anim == 201 || anim == 203) {
                frame = m_Model.GetAnimFrame(0);
            }
            PlayAnim(turnAnim, frame, 1, 1.0f, 0, Func67C940(), Func67C954(), Func67C984(), 1);
        }
    }
    return isTurned;
}

// 0x0064F27C (name is ours)
bool AcPlayer::WalkTo(const nn::math::VEC3* target, const math::Angle16* angle, s32 kind, f32 speed, u32 flags)
{
    const f32 distance = std::sqrt(GetDistanceSquaredXZ(&m_Position, target));
    const math::Angle16 angleY = Actor::CalcAngleY(&m_Position, target);
    const u16 anim = m_Model.m_AnimIds[0];
    if (FdInfo::UNIT_WORLD_SIZE_XF * 16.0f < distance) {
        nn::math::VEC3 position = *target;
        position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
        m_Position = position;
        m_BackupPosition = position;
        m_Unknown860 = position;
        StopMove();
        if (angle != NULL) {
            m_Rotation.y = *angle;
            ResetTurn();
        }
        return true;
    }
    f32 step = 1.0f;
    if (flags & WALK_FLAG_SLIDE) {
        if (angle != NULL) {
            TurnTo(angle->value, 6, 6144, 256);
        }
        ResetTurn();
        StopMove();
        f32 moved = std::sqrt(GetDistanceSquaredXZ(&m_Position, &m_Unknown860));
        if (moved > distance) {
            moved = distance;
        }
        if (moved != 0.0f) {
            step = moved;
        }
        if (step > distance) {
            step = distance;
        }
        nn::math::VEC3 direction(target->x - m_Position.x, target->y - m_Position.y, target->z - m_Position.z);
        direction.y = 0.0f;
        ssys::ma::NormalizeIfPossible(&direction);
        direction.x *= step;
        direction.y *= step;
        direction.z *= step;
        m_Position.x += direction.x;
        m_Position.y += direction.y;
        m_Position.z += direction.z;
        if (std::sqrt(GetDistanceSquaredXZ(&m_Position, target)) < s_ArriveDistance) {
            m_Position.x = target->x;
            m_Position.z = target->z;
            m_Unknown53C.Set(VEC3_ZERO);
            StopMove();
            PlayNmlWaitAnim(Func67C940());
            return true;
        }
        const u32 walkAnim = GetWalkAnim(step, false);
        if (anim != walkAnim) {
            const f32 frame3 = Func67C984();
            const f32 frame2 = Func67C954();
            const f32 frame1 = Func67C940();
            const f32 animSpeed = GetWalkAnimSpeed(step, false);
            PlayAnim(walkAnim, m_Model.GetAnimFrame(0), 1, animSpeed, 0, frame1, frame2, frame3, 1);
            m_Model.PlayerModel::vf_0x08();
        }
        return true;
    }
    if (distance < s_ArriveDistance) {
        bool isTurned = true;
        if (angle != NULL) {
            isTurned = TurnTo(angle->value, 6, 6144, 256);
            if (isTurned) {
                ResetTurn();
            }
        }
        m_Position.x = target->x;
        m_Position.z = target->z;
        StopMove();
        PlayNmlWaitAnim(Func67C940());
        return isTurned;
    }
    TurnTo(angleY.value, 4, 6144, 384);
    u32 speedKind;
    if (kind == WALK_KIND_SLOW) {
        speedKind = MOVE_SPEED_WALK_SLOW_HALF;
    } else {
        const f32 farDistance = FdInfo::UNIT_WORLD_SIZE_XF * 1.5f;
        if (kind == WALK_KIND_RUN) {
            speedKind = farDistance < distance ? MOVE_SPEED_RUN : MOVE_SPEED_WALK;
        } else if (kind == WALK_KIND_RUN_FAST) {
            speedKind = farDistance < distance ? MOVE_SPEED_RUN_FAST : MOVE_SPEED_WALK;
        } else if (kind == WALK_KIND_UNKNOWN_4) {
            speedKind = MOVE_SPEED_UNKNOWN_6;
        } else {
            speedKind = MOVE_SPEED_WALK_SLOW;
        }
    }
    const s32 angleDistance = ssys::ma::GetAngleDistance(m_Rotation.y.value, angleY.value);
    f32 cos = nn::math::CosIdx(static_cast<u16>(angleDistance));
    if (cos < 0.0f) {
        cos = 0.0f;
    }
    // 0x0094EEC4 (guard 0x0094EEC0)
    static f32 s_SlowDistance = FdInfo::UNIT_WORLD_SIZE_XF * 0.7f;
    f32 scale;
    if (distance >= s_SlowDistance) {
        scale = 1.0f;
    } else {
        scale = 0.1f + distance / s_SlowDistance * 0.9f;
    }
    const f32 result = SetMoveTargetSpeed(speedKind, 0, 0, m_Speed, scale, 1.0f, speed);
    UpdateSpeed();
    const f32 maxSpeed = cos * cos * distance;
    if (m_Speed > maxSpeed) {
        m_Speed = maxSpeed;
    }
    const f32 animSpeed = GetWalkAnimSpeed(m_Speed, false);
    const u32 walkAnim = GetWalkAnim(m_Speed, false);
    if (result != 0.0f || !IsDashAnim(m_Model.m_AnimIds[0])) {
        const f32 frame = IsMovingAnim(anim) ? m_Model.GetAnimFrame(0) : 0.0f;
        f32 frame1;
        if (!(flags & WALK_FLAG_UNKNOWN_0) || IsMovingAnim(anim)) {
            frame1 = Func67AF44();
        } else {
            frame1 = Func67C940();
        }
        if (anim != walkAnim) {
            const f32 frame3 = Func67C984();
            const f32 frame2 = Func67C954();
            PlayAnim(walkAnim, frame, 1, GetWalkAnimSpeed(m_Speed, false), 0, frame1, frame2, frame3, 1);
            m_Model.PlayerModel::vf_0x08();
        }
    }
    m_Model.SetAnimSpeed(0, animSpeed);
    return false;
}

// 0x00652088 (name after the address)
void AcPlayer::PlaySwimWaitAnim(f32 frame)
{
    PlayAnim(HumanAnimName::SWIM_WAIT_1, 0.0f, 1, 1.0f, 0, frame, frame, frame, 1);
}

// 0x00655214 (name is ours)
__declspec(noinline) math::Angle16 AcPlayer::GetCameraAngleY()
{
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera == NULL) {
        math::Angle16 zero;
        zero.value = 0;
        return zero;
    }
    return Actor::CalcAngleY(&camera->m_pCamera->m_Target, &camera->m_pCamera->m_Eye);
}

// 0x006552BC (name is ours)
bool AcPlayer::TurnTo(s16 target, s32 divisor, s16 maxStep, s16 minStep)
{
    ssys::ma::ChaseDivide(reinterpret_cast<s16*>(&m_Rotation.y.value), target, divisor, maxStep, minStep);
    ResetTurn();
    return static_cast<s16>(m_Rotation.y.value) == target;
}

// 0x00658210 (name after the address)
f32 AcPlayer::Func658210()
{
    return PLAYER_CONST_887954;
}

// 0x0065E080 (name after the address)
f32 AcPlayer::Func65E080()
{
    return PLAYER_CONST_887898 * 2.0f * PLAYER_CONST_887880;
}

// 0x0067C728 (name is ours)
void AcPlayer::ApplyAppearance()
{
    m_Model.SetOutfit(&m_Outfit);
    m_Model.SetHair(m_HairStyle, m_HairColor);
    m_Model.m_HeadKeyword.eyeColor = m_EyeColor;
    m_Model.m_HeadKeyword.m_IsFaceB = m_HasBeeSting;
    m_ActionFlags.On(ACTION_FLAG_UPDATE_SHOES_FOOTSTEP);
    OnAgain(m_ActionFlags, ACTION_FLAG_UNKNOWN_21);
}

// 0x0067AF44 (name after the address)
f32 AcPlayer::Func67AF44()
{
    return 6.0f;
}

// 0x0067C770 (name is ours)
bool AcPlayer::ProcessScoopAtUnit(const SvFgName* item)
{
    (void)item;
    if (!m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        return false;
    }
    m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
    const ActionDigHole* data = m_State.GetActionData<ActionDigHole>();
    const s32 x = data->x;
    const s32 z = data->z;
    SetUnknown870Kind5(x, z);
    StartPlaceActionAt(x, z);
    return true;
}

// 0x0067C848 (name is ours)
void AcPlayer::UpdateFossilDigTourScore()
{
    if (IsCurrentTour(isfactory::TOUR_TYPE_FOSSIL_DIG, TourData::TOUR_ANY) && TourResult::s_pInstance != NULL) {
        TourResult::s_pInstance->ScoreMarkedHut();
    }
}

// 0x0067C940 (name after the address)
f32 AcPlayer::Func67C940()
{
    return PLAYER_CONST_887C4C;
}

// 0x0067C954 (name after the address)
f32 AcPlayer::Func67C954()
{
    return PLAYER_CONST_887C50;
}

// 0x0067C968 (name after the address)
f32 AcPlayer::Func67C968()
{
    return PLAYER_CONST_88795C * 2.0f;
}

// 0x0067C984 (name after the address)
f32 AcPlayer::Func67C984()
{
    return PLAYER_CONST_887C50;
}

// 0x0064F96C (name after the address)
void Func64F96C(nn::math::VEC3* out, const nn::math::VEC3* from, math::Angle16 angle, f32 distance, bool onGround)
{
    CalcPositionAtAngle(out, from, angle, distance);
    if (onGround) {
        out->y = FdInfo::GetHeight(*out, FIELD_NAME_CURRENT);
    }
}

namespace {
// (the body of IsValidGroundPosition; the original embeds it into the loop of IsValidGroundCircle)
inline bool IsValidGroundPositionInline(const nn::math::VEC3* position, bool needFlat)
{
    nn::math::VEC3 min;
    nn::math::VEC3 max;
    Func6F97EC(&min, &max);
    if ((min.x >= 0.0f && position->x < min.x) || (max.x >= 0.0f && position->x > max.x) ||
        (min.z >= 0.0f && position->z < min.z) || (max.z >= 0.0f && position->z > max.z)) {
        return false;
    }
    if (!FdInfo::IsPart95E93E2(*position, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (needFlat && FdInfo::GetHeight(*position, FIELD_NAME_CURRENT) != 0.0f) {
        return false;
    }
    return true;
}
} // namespace

// 0x0064F998 (name is ours)
bool IsValidGroundCircle(const nn::math::VEC3* center, bool needFlat, f32 radius)
{
    if (!IsValidGroundPosition(center, needFlat)) {
        return false;
    }
    if (radius == 0.0f) {
        return true;
    }
    for (s32 angle = 0; angle < 0x10000; angle += 0x2000) {
        nn::math::VEC3 position = *center;
        position.x += radius * nn::math::CosIdx(angle);
        position.z += radius * nn::math::SinIdx(angle);
        if (!IsValidGroundPositionInline(&position, needFlat)) {
            return false;
        }
    }
    return true;
}

// 0x0064FAF0 (name is ours)
bool PutIntoPockets(const SvFgName* item, netgame::PlayerNo player)
{
    SvPlayer* sv = SvGetNetPlayer(player);
    SvPlayerInventory* inventory = sv != NULL ? &sv->inventory : NULL;
    if (inventory == NULL) {
        return false;
    }
    const bool isTourItem = IsTourStage() ? TourResult::IsTourItem(item) : false;
    return Func2BFDE0(inventory, item, 0, !isTourItem);
}

// 0x0064FB40 (name is ours)
__declspec(noinline) bool IsCurrentTour(isfactory::TourType type, s32 tour)
{
    TourData* data = TourData::s_pInstance;
    if (data != NULL && data->GetCurrentTourType() == type && (tour == TourData::TOUR_ANY || data->m_Tour == tour)) {
        return true;
    }
    return false;
}

// 0x0064FB94 (name is ours)
bool IsWeatherClearOrLightClouds()
{
    const weather::Weather weather = weather::GetCurrentWeather();
    return weather == weather::WEATHER_LIGHT_CLOUDS ? true : weather == weather::WEATHER_CLEAR;
}

// 0x0064FBB4 (name is ours)
bool IsWeatherRain()
{
    const weather::Weather weather = weather::GetCurrentWeather();
    return weather == weather::WEATHER_RAIN || weather == weather::WEATHER_HEAVY_RAIN;
}

// 0x0064FBD0 (name is ours)
void AcPlayer::UpdateSpeed()
{
    if (m_ActionFlags.Test(ACTION_FLAG_SPEED_UPDATED)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_MOVING)) {
        if (m_SpeedStep != 0.0f) {
            ssys::ma::Chase(&m_Speed, m_TargetSpeed, m_SpeedStep);
        }
        if (m_TargetSpeed == m_Speed) {
            m_ActionFlags.Clear(ACTION_FLAG_MOVING);
        }
    }
    m_ActionFlags.On(ACTION_FLAG_SPEED_UPDATED);
}

// 0x0064FC54 (name is ours)
void AcPlayer::SwingLargeFgAhead()
{
    nn::math::VEC3 ahead;
    CalcPositionAtAngle(&ahead, &m_Position, m_Rotation.y, 20.0f);
    ahead.y = FdInfo::GetHeight(ahead, FIELD_NAME_CURRENT);
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, ahead);
    nn::math::VEC3 center;
    FdInfo::ToCenterWorld(&center, x, z);
    if (Func6508A4() > m_Speed) {
        m_Unknown490 = -1;
        m_Unknown48C = -1;
        return;
    }
    if ((m_Unknown48C != x || m_Unknown490 != z) && GetDistanceSquaredXZ(&center, &ahead) <= 400.0f &&
        fgobj::IsLargeFgAt(x, z)) {
        fgobj::SwingFgAt(x, z);
        SetUnknown870Kind1(x, z);
    }
    m_Unknown48C = x;
    m_Unknown490 = z;
}

// 0x0064FD70 (name is ours)
void AcPlayer::GetFgPosition(nn::math::VEC3* out, s32 x, s32 z, u8 layer)
{
    Field* field = FdInfo::GetCurrentField();
    if (field != NULL) {
        const SvFgName* fg = field->GetFg(x, z, layer);
        if (fg != NULL) {
            fgobj::GetObjectPosition(out, *fg, x, z, layer);
            return;
        }
    }
    FdInfo::ToCenterWorld(out, x, z);
    out->y = FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT);
}

// 0x0064FDEC (name is ours)
bool AcPlayer::PutIntoOwnPockets(const SvFgName* item)
{
    return PutIntoPockets(item, static_cast<netgame::PlayerNo>(m_PlayerNo));
}

// 0x0064FE84 (name is ours)
void AcPlayer::AddMix41()
{
    AddMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_41);
}

// 0x0064FE8C (name is ours)
void AcPlayer::AddMixOnce(u32 mix)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || m_AddedMixes.Test(mix)) {
        return;
    }
    audio::bgm::GetTrackMixer()->AddMix(mix);
    m_AddedMixes.On(mix);
}

// 0x0064FF00 (name is ours)
void AcPlayer::UpdateUnknown848()
{
    if (m_Unknown858 != 0.0f) {
        m_Unknown848 = m_Unknown858;
        return;
    }
    const PlayerActionInfo* info = GetPlayerActionInfo(m_CurrentAction);
    f32 target = 1.0f;
    if (info != NULL) {
        if (m_ActionFlags.Test(ACTION_FLAG_WALK_DONE) ||
            ((m_State.flags2.m_Bits & (1 << PlayerState::FLAG2_SITTING)) && m_CurrentAction == PlayerAction::MOVE_FTR)) {
            target = 0.0f;
        } else {
            target = info->unknown2 * 0.01f;
        }
    }
    if (m_Unknown848 == target) {
        return;
    }
    const f32 step = (info != NULL && info->unknown3 != 0) ? info->unknown3 * 0.01f : ToolBank::s_FloatShadowStep;
    ssys::ma::Chase(&m_Unknown848, target, step);
}

// 0x0064FFE0 (name is ours)
void AcPlayer::ChasePosition(const nn::math::VEC3* target, f32 scale)
{
    if (target != NULL) {
        ChasePositionXZ(static_cast<nn::math::VEC3*>(&m_Position), target, scale);
        return;
    }
    nn::math::VEC3 position(m_State.position.x * 0.25f, 0.0f, m_State.position.z * 0.25f);
    position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
    ChasePositionXZ(static_cast<nn::math::VEC3*>(&m_Position), &position, scale);
}

// 0x00650090 (name is ours)
bool AcPlayer::MoveHeightTo(f32 y)
{
    const f32 current = m_Position.y;
    const u16 steps = m_Unknown5AC[3];
    if (steps == 0) {
        m_Position.y = y;
        return true;
    }
    m_Position.y = current + (y - current) / steps;
    m_Unknown5AC[3] = steps >= 1 ? steps - 1 : 0;
    return false;
}

// 0x0068DDF0 (name is ours)
bool IsValidGroundPosition(const nn::math::VEC3* position, bool needFlat)
{
    return IsValidGroundPositionInline(position, needFlat);
}

// 0x006500E8 (name is ours)
bool AcPlayer::ApplyMove(u32 kind)
{
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    // 0x00986660 (guard 0x0094EEB8)
    static const nn::math::VEC3 s_CheckOffsets[5] = {
        nn::math::VEC3(0.0f, 0.0f, 0.0f),  nn::math::VEC3(3.0f, 0.0f, 3.0f),   nn::math::VEC3(3.0f, 0.0f, -3.0f),
        nn::math::VEC3(-3.0f, 0.0f, 3.0f), nn::math::VEC3(-3.0f, 0.0f, -3.0f),
    };
    bool isReset = false;
    if (isControlled) {
        if ((m_State.flags2.m_Bits & (1 << PlayerState::FLAG2_SITTING)) && m_CurrentAction == PlayerAction::MOVE_FTR) {
            kind = 4;
        } else if (s_IsLoweredForMoveTest[kind] && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_88)) {
            m_Position.y -= FdInfo::UNIT_WORLD_SIZE_XF * 0.5f;
        }
    }
    bool isTested = false;
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_56)) {
        m_Position.y = FdInfo::GetHeightDefault(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
    } else if (kind != 3) {
        nn::math::VEC3 from;
        nn::math::VEC3 to;
        if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_84)) {
            from = m_MapPositionF;
            const nn::math::VEC3 delta(m_Position.x - m_BackupPosition.x, m_Position.y - m_BackupPosition.y,
                                       m_Position.z - m_BackupPosition.z);
            to = nn::math::VEC3(from.x + delta.x, from.y + delta.y, from.z + delta.z);
        } else if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_85)) {
            from = m_HeadPosition;
            from.y = m_MapPositionF.y;
            const nn::math::VEC3 delta(m_Position.x - m_BackupPosition.x, m_Position.y - m_BackupPosition.y,
                                       m_Position.z - m_BackupPosition.z);
            to = nn::math::VEC3(from.x + delta.x, from.y + delta.y, from.z + delta.z);
        } else {
            from = m_BackupPosition;
            to = m_Position;
        }
        nn::math::VEC3 start = to;
        switch (kind) {
        case 0:
            if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_6) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_83)) {
                m_MoveTest.Test(&to, &from, this, 15.0f, 1, bgcheck::MoveTest::GetDefaultMask(),
                                m_CurrentAction == PlayerAction::FTR_PULL);
                isTested = true;
            } else {
                AdjustStepHeight(&to, &from);
            }
            break;
        case 1:
            if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_6) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_83)) {
                m_MoveTest.Test(&to, &from, this, 15.0f, 1, bgcheck::MoveTest::GetDefaultMask(),
                                m_CurrentAction == PlayerAction::FTR_PULL);
                to.y = start.y;
                isTested = true;
            }
            break;
        case 2:
            AdjustStepHeight(&to, &from);
            break;
        case 4:
            if (!m_State.flags.Test(PlayerState::FLAG_SITTING_BOAT)) {
                AdjustStepHeight(&to, &from);
            }
            break;
        }
        if (isTested && isControlled) {
            bool isBad = Func7665AC(NULL);
            if (!isBad) {
                const u8 attribute = GetAttribute95E93EAt(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
                if (attribute == 0 || attribute == 2) {
                    const f32 height = FdInfo::GetHeightOrBgHeight(from, FIELD_NAME_CURRENT);
                    for (u32 i = 0; i < 5; i++) {
                        const nn::math::VEC3 position(to.x + s_CheckOffsets[i].x, to.y + s_CheckOffsets[i].y,
                                                      to.z + s_CheckOffsets[i].z);
                        if (std::fabs(height - FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT)) >
                            FdInfo::UNIT_WORLD_SIZE_ZF) {
                            isBad = true;
                            break;
                        }
                    }
                } else {
                    isBad = true;
                }
            }
            if (isBad) {
                isReset = true;
                m_BackupPosition = m_Unknown1558;
                m_Position = m_BackupPosition;
                start = m_Position;
                from = start;
                to = start;
            }
        }
        if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_86)) {
            to.z = start.z;
        }
        if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_87)) {
            to.x = start.x;
        }
        const nn::math::VEC3 move(to.x - start.x, to.y - start.y, to.z - start.z);
        m_Position.x += move.x;
        m_Position.y += move.y;
        m_Position.z += move.z;
    }
    if (!isTested) {
        m_MoveTest.Reset();
    } else if (m_MoveTest.IsHit(bgcheck::MoveTest::HIT_SIDES)) {
        m_Unknown1552 = 8;
    }
    if (!isControlled) {
        return true;
    }
    if (isTested && m_MoveTest.IsHit(bgcheck::MoveTest::RAISED_TO_GROUND)) {
        u32 i;
        for (i = 0; i < 5; i++) {
            const nn::math::VEC3 position(m_Position.x + s_CheckOffsets[i].x, m_Position.y + s_CheckOffsets[i].y,
                                          m_Position.z + s_CheckOffsets[i].z);
            const u8 attribute = GetAttribute95E93EAt(position, FIELD_NAME_CURRENT);
            if ((attribute != 0 && attribute != 2) || Func7665AC(&position)) {
                break;
            }
        }
        if (i == 5) {
            m_Unknown1558 = m_Position;
        }
    }
    m_State.flags.Set(PlayerState::FLAG_UNKNOWN_4, isReset || m_MoveTest.IsHit(bgcheck::MoveTest::HIT_SIDES));
    if (m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        nn::math::VEC3 min;
        nn::math::VEC3 max;
        Func6F97EC(&min, &max);
        if (min.x >= 0.0f && m_Position.x < min.x) {
            m_Position.x = min.x;
        } else if (max.x >= 0.0f && m_Position.x > max.x) {
            m_Position.x = max.x;
        }
        if (min.z >= 0.0f && m_Position.z < min.z) {
            m_Position.z = min.z;
        } else if (max.z >= 0.0f && m_Position.z > max.z) {
            m_Position.z = max.z;
        }
    }
    return true;
}

// 0x006508C0 (name is ours)
void AcPlayer::UpdateRemoteMove()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const PlayerActionInfo* info = GetPlayerActionInfo(m_CurrentAction);
    if (info == NULL) {
        return;
    }
    const u32 move = (info->unknown6 >> 2) & 3;
    if (move > PlayerActionInfo::REMOTE_MOVE_NONE || move == PlayerActionInfo::REMOTE_MOVE_STOP) {
        math::Angle16 level;
        level.value = 0;
        RotateXTo(level, 240);
        StopMove();
        return;
    }
    if (move != PlayerActionInfo::REMOTE_MOVE_WALK) {
        return;
    }
    nn::math::VEC3 target(m_State.position.x * 0.25f, 0.0f, m_State.position.z * 0.25f);
    target.y = FdInfo::GetHeight(target, FIELD_NAME_CURRENT);
    nn::math::VEC3 last(m_Unknown53C.x * 0.25f, 0.0f, m_Unknown53C.z * 0.25f);
    last.y = FdInfo::GetHeight(last, FIELD_NAME_CURRENT);
    bool isSlide = false;
    if (m_State.flags.Test(PlayerState::FLAG_PUSHED_BY_COLLISION) || m_State.flags.Test(PlayerState::FLAG_UNKNOWN_4)) {
        isSlide = true;
        m_Unknown53C.x = m_State.position.x;
        m_Unknown53C.z = m_State.position.z;
    } else if (std::fabs(last.x * last.x + last.y * last.y + last.z * last.z) > FLT_EPSILON &&
               GetDistanceSquaredXZ(&target, &last) <= 0.5f) {
        isSlide = true;
    }
    math::Angle16 angle;
    angle.value = m_State.rotation;
    const u32 flags = isSlide ? WALK_FLAG_SLIDE : 0;
    if (info->cameraFlags & PlayerActionInfo::CAMERA_FLAG_UNKNOWN_7) {
        MoveTo(&target, &angle, m_State.flags.Test(PlayerState::FLAG_MOVING), true);
    } else {
        WalkTo(&target, &angle, WALK_KIND_RUN, 0.0f, flags);
    }
    ToolBank* bank = m_Model.GetToolBank();
    nn::math::MTX34 matrix;
    m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false);
    bank->HoldFloat(this, &matrix, 0);
}

// 0x00650BD0 (name is ours)
const SvFgName* GetFgAtPosition(const nn::math::VEC3* position, u8 layer)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    return GetCurrentFieldFg(x, z, layer);
}

// (an inline helper of this file; the name is ours)
static inline BsStrcMgr* GetStrcMgr()
{
    if (BsStrcMgr::s_InitState != BsStrcMgr::INIT_STATE_READY) {
        return NULL;
    }
    return BsStrcMgr::s_pInstance;
}

// 0x00650C4C (name is ours)
Actor* FindStrcOfStructure(u32 structure)
{
    nn::math::VEC3 position;
    if (!GetStructureUnitPosition(&position, structure)) {
        return NULL;
    }
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, position);
    return FindStrcAtUnit(x, z);
}

// 0x00650CBC (name is ours)
Actor* FindStrcAtUnit(s32 x, s32 z)
{
    BsStrcMgr* mgr = GetStrcMgr();
    if (mgr == NULL) {
        return NULL;
    }
    return mgr->FindStrcAt(x, z);
}

// 0x00650D80 (name is ours)
void AcPlayer::UpdateRotationX()
{
    if (m_ActionFlags.Test(ACTION_FLAG_ROTATION_X_UPDATED)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_ROTATING_X)) {
        const s16 target = m_TargetRotationX;
        ssys::ma::ChaseAngle(reinterpret_cast<s16*>(&m_Rotation.x.value), target, m_RotationXStep);
        if (static_cast<s16>(m_TargetRotationX) == static_cast<s16>(m_Rotation.x.value)) {
            m_ActionFlags.Clear(ACTION_FLAG_ROTATING_X);
        }
    }
    m_ActionFlags.On(ACTION_FLAG_ROTATION_X_UPDATED);
}

// 0x00650DE8 (name is ours)
void AcPlayer::UpdateRotationY()
{
    if (m_ActionFlags.Test(ACTION_FLAG_ROTATION_Y_UPDATED)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_TURNING)) {
        const s16 target = m_TargetRotationY;
        ssys::ma::ChaseAngle(reinterpret_cast<s16*>(&m_Rotation.y.value), target, m_RotationYStep);
        if (static_cast<s16>(m_TargetRotationY) == static_cast<s16>(m_Rotation.y.value)) {
            m_ActionFlags.Clear(ACTION_FLAG_TURNING);
        }
    }
    m_ActionFlags.On(ACTION_FLAG_ROTATION_Y_UPDATED);
}

// 0x0068E484 (name is ours)
void AcPlayer::MoveForward()
{
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    UpdateSpeed();
    UpdateRotationX();
    UpdateRotationY();
    const PlayerActionInfo* info = GetActionInfo();
    if (!isControlled || (info != NULL && info->prevRotationFollows)) {
        m_PrevRotation = m_Rotation;
    }
    const math::Angle16 angle = m_PrevRotation.y;
    m_Position.x += nn::math::SinIdx(angle.value) * m_Speed;
    m_Position.z += nn::math::CosIdx(angle.value) * m_Speed;
}

// 0x00650E54 (name is ours)
bool AcPlayer::UnlockItem(const SvFgName* item)
{
    SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return false;
    }
    SvPlayerUnlockedItems* unlockedItems = &player->unlockedItems;
    return unlockedItems->Unlock(*item, true);
}

// 0x00650E88 (name is ours)
bool AcPlayer::StartEatItem(const SvFgName* item, SvFgName* result, u8 unknown)
{
    PlayerState* state = GetScratchState();
    PlayerActionEatItem* data = state->GetActionData<PlayerActionEatItem>();
    memcpy(&data->item, item, sizeof(data->item));
    data->unknown8 = unknown;
    memcpy(&data->result, &SvFgName::s_Empty, sizeof(data->result));
    data->cameraAngle = GetCameraAngleY().value >> 8;
    if (!IsFortuneCookie(item) && !IsEgg(item) && !IsFortuneTsunekichi(item)) {
        data->kind = item->GetItemEatKind() == 2 ? PlayerActionEatItem::KIND_EAT_2 : PlayerActionEatItem::KIND_EAT_1;
        return DoAction(PlayerAction::EAT_ITEM, state, false);
    }
    data->kind = PlayerActionEatItem::KIND_EVENT_ITEM;
    if (IsFortuneCookie(item)) {
        SvFgName eaten;
        eaten.SetWord(data->item);
        const SvFgName fortune(item::KIND_PAPER_FORTUNE, GetFortuneCookieIndex(&eaten));
        memcpy(&data->result, &fortune, sizeof(data->result));
    } else if (IsFortuneTsunekichi(item)) {
        const SvFgName fortune(item::KIND_PAPER_TSUNEKICHI, GetFortuneTsunekichiIndex(item));
        memcpy(&data->result, &fortune, sizeof(data->result));
    } else if (IsEgg(item)) {
        // (a getter of the result for testing that armlink replaced by 0)
        const s32 testResult = 0;
        SvFgName::Name got;
        switch (testResult) {
        case 1:
            got = SvFgName::NAME_WINNING_TICKET;
            break;
        case 2:
            got = SvFgName::NAME_GRAND_PRIZE_TICKET;
            break;
        case 3:
            got = SvFgName::NAME_CANDY;
            break;
        default: {
            const item::Kind kind = item->GetKind();
            const u32 random = GetRandom(100);
            s32 bonus = 0;
            if (IsTownState(6)) {
                bonus = 10;
            } else if (IsTownState(7)) {
                bonus = -5;
            }
            u32 winning;
            u32 grandPrize;
            if (kind == item::KIND_BURY_EGG || kind == item::KIND_TREE_EGG || kind == item::KIND_ROCK_EGG) {
                winning = PLAYER_CONST_887CEC + bonus;
                grandPrize = PLAYER_CONST_887CF0 + bonus;
            } else {
                winning = PLAYER_CONST_887CF4 + bonus;
                grandPrize = PLAYER_CONST_887CF8 + bonus;
            }
            if (winning > random) {
                got = SvFgName::NAME_WINNING_TICKET;
            } else if (winning + grandPrize > random) {
                got = SvFgName::NAME_GRAND_PRIZE_TICKET;
            } else {
                got = SvFgName::NAME_CANDY;
            }
            break;
        }
        }
        const SvFgName gotItem(static_cast<SvFgName::ID>(got));
        memcpy(&data->result, &gotItem, sizeof(data->result));
    }
    if (result != NULL) {
        SvFgName got;
        got.SetWord(data->result);
        *result = got;
    }
    return DoAction(PlayerAction::EAT_EVENT_ITEM, state, false);
}

// 0x006511EC (name is ours)
bool AcPlayer::StepTo(const nn::math::VEC3* target)
{
    const f32 distance = std::sqrt(GetDistanceSquaredXZ(&m_Position, target));
    m_ActionFlags.Clear(ACTION_FLAG_MOVING);
    if (m_Unknown5AC[2] == 0) {
        m_Position.x = target->x;
        m_Position.z = target->z;
        return true;
    }
    const math::Angle16 angle = Actor::CalcAngleY(&m_Position, target);
    const f32 step = distance / m_Unknown5AC[2];
    const f32 x = nn::math::SinIdx(angle.value) * step;
    const f32 z = nn::math::CosIdx(angle.value) * step;
    m_Position.x += x;
    m_Position.z += z;
    if (m_Unknown5AC[2] != 0) {
        m_Unknown5AC[2] = m_Unknown5AC[2] >= 1 ? m_Unknown5AC[2] - 1 : 0;
    }
    return false;
}

// 0x006512C0 (name is ours)
void AcPlayer::SetItem88C(const SvFgName& item, const nn::math::VEC3* position, u8 unknown8B8, f32 scale)
{
    m_Item88C = item;
    CopyVector(m_ItemPosition, *position);
    m_ItemScale = scale;
    m_ItemFlags &= ~(ITEM_FROM_HAND | ITEM_FROM_TOOL);
    m_Unknown8B8 = unknown8B8;
}

// 0x00653D30 (name is ours)
f32 AcPlayer::MoveItemToHand(nn::math::VEC3* position, const SvFgName& item, const ItemMoveFrames* frames, f32 frame,
                             const nn::math::VEC3* fromOffset, const nn::math::VEC3* toOffset, u8 unknown8B8)
{
    const f32 scale = CalcClampedRatio(frame, frames->scaleFrom, frames->scaleTo);
    const f32 moveBegin = frames->moveBegin;
    const f32 moveEnd = frames->moveEnd;
    nn::math::VEC3 offset = *fromOffset * (1.0f - scale) + *toOffset * scale;
    RotateY(&offset, m_Rotation.y);
    if (moveBegin != moveEnd) {
        if (moveBegin > frame || scale == 0.0f) {
            return scale;
        }
        nn::math::VEC3* hand = &m_LeftHandPosition;
        m_Model.GetBonePosition(hand, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], true);
        const nn::math::VEC3 start = *position;
        *position = *hand + offset;
        if (frame < moveEnd) {
            const f32 remaining = moveEnd - frame;
            if (static_cast<u32>(remaining) != 0) {
                const nn::math::VEC3 step = (*hand - start) * (1.0f / remaining);
                position->x = start.x + step.x;
                position->y = start.y + step.y;
                position->z = start.z + step.z;
            }
            SetItem88C(item, position, unknown8B8, scale);
            return scale;
        }
    } else if (scale == 0.0f) {
        return scale;
    }
    SetItem88CAtHand(item, &offset, unknown8B8, scale);
    return scale;
}

// 0x00655354 (name is ours)
void AcPlayer::StartCameraState3()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        camera::StartState3();
        m_ActionFlags.On(ACTION_FLAG_CAMERA_CHANGED);
    }
}

// 0x00670E80 (name is ours)
void AcPlayer::SetItem88CAtHand(const SvFgName& item, const nn::math::VEC3* offset, u8 unknown8B8, f32 scale)
{
    m_Item88C = item;
    m_ItemScale = scale;
    CopyVector(m_ItemHandOffset, *offset);
    m_ItemFlags = (m_ItemFlags & ~ITEM_FROM_TOOL) | ITEM_FROM_HAND;
    m_Unknown8B8 = unknown8B8;
}

// (an inline helper of this file; the name is ours)
static inline void SetPlaceFlags(u8& flags, u32 clear, u32 set, u8& dest, u32 unknown8B8)
{
    flags = (flags & ~clear) | set;
    dest = unknown8B8;
}

// 0x0065F24C (name is ours)
void AcPlayer::SetItem88CAtTool(const SvFgName& item, f32 scale, const nn::math::VEC3* offset)
{
    m_Item88C = item;
    m_ItemScale = scale;
    CopyVector(m_ItemToolOffset, *offset);
    SetPlaceFlags(m_ItemFlags, ITEM_FROM_HAND, ITEM_FROM_TOOL, m_Unknown8B8, 1);
}

// 0x00651CC8 (name is ours)
void AcPlayer::UpdateWindmillTool()
{
    const SvFgName* tool =
        m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem();
    if (GetItemParamKind(tool) != item::PARAM_KIND_PINWHEEL) {
        return;
    }
    ToolBank* bank = m_Model.GetToolBank();
    bank->UpdateWindmill(static_cast<const nn::math::VEC3*>(&m_BackupPosition),
                         static_cast<const nn::math::VEC3*>(&m_Position), &m_Rotation.y);
    if (bank->m_WindmillVolume > 10) {
        const bool isFinalizing = (m_UtlFlags >> 5) & 1; // UTL_FLAG_FINALIZING, like PlaySe
        if (!isFinalizing) {
            m_Audio.HoldSound(SE_ACT_WINDMILL_ROTATE);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_17);
            OnAgain(m_ActionFlags, ACTION_FLAG_UNKNOWN_18);
        }
    }
}

// 0x00651DC0 (name is ours)
bool AcPlayer::PutFootMark(const nn::math::VEC3* position, math::Angle16 angleY, u32 foot)
{
    math::Angle16Vec3 rotate = {{0}, angleY, {0}};
    if (foot != 0 && foot != 1) {
        return m_FootMark.PutRight(position, &rotate, 2);
    }
    const s32 kind = m_Model.m_Outfit.GetShoes()->IsUsual();
    if (foot != 0) {
        return m_FootMark.PutRight(position, &rotate, kind);
    }
    return m_FootMark.PutLeft(position, &rotate, kind);
}

// 0x00651EB0 (name is ours)
bool AcPlayer::SetTargetSpeed(f32 speed, f32 step)
{
    m_TargetSpeed = speed;
    m_SpeedStep = step;
    m_ActionFlags.On(ACTION_FLAG_MOVING);
    if (m_TargetSpeed == m_Speed) {
        m_ActionFlags.Clear(ACTION_FLAG_MOVING);
        return true;
    }
    return false;
}

// 0x00651EF4 (name is ours)
void AcPlayer::PlayWaitAnim(f32 frame)
{
    if (m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        PlayAnim(HumanAnimName::SWIM_WAIT_1, 0.0f, 1, 1.0f, 0, frame, frame, frame, 1);
    } else if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        PlaySitWaitAnim(frame);
    } else {
        PlayNmlWaitAnim(frame);
    }
}

// 0x00651F5C (name is ours)
void AcPlayer::EndByMode(u32 mode, f32 frame)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (mode == 0) {
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionFixed>()->Set(frame);
            DoAction(PlayerAction::THINK, state, false);
        } else if (mode == 1) {
            PlayNmlWaitAnim(frame);
            DoAction(PlayerAction::TALK, NULL, false);
        } else {
            StartRest(frame);
        }
    } else if (mode != 0) {
        PlayWaitAnim(frame);
    } else {
        // (the original falls into it)
        PlayMenuThinkAnim(frame);
    }
}

// 0x0065201C (name is ours)
void AcPlayer::PlayMenuThinkAnim(f32 frame)
{
    PlayAnim(GetMenuThinkAnim(m_State.flags.Test(PlayerState::FLAG_THINK_2)), 0.0f, 1, 1.0f, 0, frame, frame, frame,
               1);
}

// 0x006520C4 (name is ours)
SvPlayerAppearance* GetNetPlayerAppearance(netgame::PlayerNo player)
{
    SvPlayer* sv = SvGetNetPlayer(player);
    return sv != NULL ? &sv->playerAppearance : NULL;
}

// 0x006520D8 (name is ours)
void AcPlayer::EndFanfares(s32 stopWait)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (TestAndClear(m_ActionFlags, ACTION_FLAG_HORNET_FADED)) {
        audio::bgm::GetFieldMusic()->SetHornetWait(0);
    }
    if (TestAndClear(m_ActionFlags, ACTION_FLAG_FANFARE_GET_REQUESTED)) {
        if (stopWait >= 0) {
            audio::bgm::GetFieldMusic()->FadeFanfareGet(5, stopWait);
        } else {
            audio::bgm::GetFieldMusic()->FadeFanfareGet(5, 15);
        }
    }
    if (TestAndClear(m_ActionFlags, ACTION_FLAG_FANFARE_GET_2_REQUESTED)) {
        audio::bgm::GetFieldMusic()->FadeFanfareGetWait(5);
    }
    if (TestAndClear(m_ActionFlags, ACTION_FLAG_COMPLETE_REQUESTED)) {
        if (stopWait >= 0) {
            audio::bgm::GetFieldMusic()->FadeComplete(5, stopWait);
        } else {
            audio::bgm::GetFieldMusic()->FadeComplete(5, 15);
        }
    }
    if (TestAndClear(m_ActionFlags, ACTION_FLAG_SHOBON_REQUESTED)) {
        if (stopWait >= 0) {
            audio::bgm::GetFieldMusic()->FadeShobonLoop(5, stopWait);
        } else {
            audio::bgm::GetFieldMusic()->FadeShobonLoop(5, 15);
        }
    }
    m_Fanfare = FANFARE_NONE;
}

// 0x00652244 (name is ours)
void AcPlayer::RequestShobon()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        audio::bgm::GetFieldMusic()->RequestShobon(PLAYER_CONST_887B64);
    }
}

// 0x00652274 (name is ours)
void AcPlayer::ApplyPush()
{
    if (m_CurrentAction >= PLAYER_ACTION_NUM) {
        return;
    }
    const PlayerActionInfo* info = GetPlayerActionInfo(m_CurrentAction);
    if (info == NULL) {
        return;
    }
    u32 push = info->unknown6 & 3;
    if (push > PlayerActionInfo::PUSH_KIND_ALWAYS) {
        push = PlayerActionInfo::PUSH_KIND_DEFAULT;
    }
    if (push != PlayerActionInfo::PUSH_KIND_ALWAYS &&
        (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || push == PlayerActionInfo::PUSH_KIND_NONE)) {
        return;
    }
    const nn::math::VEC3 move = m_Body4FC.GetPush();
    m_State.flags.Clear(PlayerState::FLAG_PUSHED_BY_COLLISION);
    if (std::fabs(move.x * move.x + move.y * move.y + move.z * move.z) > FLT_EPSILON) {
        m_State.flags.On(PlayerState::FLAG_PUSHED_BY_COLLISION);
    }
    m_Position.x += move.x;
    m_Position.y += move.y;
    m_Position.z += move.z;
}

// 0x0065234C (name after the address)
void AcPlayer::Func65234C()
{
    const nn::math::VEC3_* target = static_cast<const nn::math::VEC3_*>(vf_0x5C());
    if (target != NULL) {
        m_Unknown84C = __sqrtf(GetDistanceSquaredXZ(&m_BasePosition, target)) * PLAYER_CONST_887CE4;
        m_Unknown850 = (m_Unknown84C + PLAYER_CONST_887A54) / PLAYER_CONST_887A54;
    }
}

// 0x006523B0 (name is ours)
bool AcPlayer::StartMenuShowOff(const SvFgName* item)
{
    PlayerState* state = GetScratchState();
    PlayerActionMenuShowOff* data = state->GetActionData<PlayerActionMenuShowOff>();
    data->item = item->GetWord();
    data->isDone = 0;
    data->cameraAngle = static_cast<s16>(GetCameraAngleY().value) >> 8;
    return DoAction(PlayerAction::MENU_SHOW_OFF, state, false);
}

// (an inline helper of this file; the name is ours)
static inline void SetSwimFastData(AcPlayer::ActionSwimFast* data, u32 unknown0, f32 frame)
{
    data->unknown0 = unknown0;
    data->frame.Set(frame);
}

// 0x00652400 (name is ours)
bool AcPlayer::StartSwimFast(u8 unknown0, u32 frame)
{
    PlayerState* state = GetScratchState();
    SetSwimFastData(state->GetActionData<ActionSwimFast>(), unknown0, frame);
    return DoAction(PlayerAction::SWIM_FAST, state, false);
}

// 0x00652444 (name is ours)
bool AcPlayer::StartIdle(f32 frame)
{
    if (m_CurrentAction == PlayerAction::IDLE) {
        return true;
    }
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionFixed>()->Set(frame);
    return DoAction(PlayerAction::IDLE, state, false);
}

// 0x006524A0 (name is ours)
bool AcPlayer::StepRotationXTo(math::Angle16 target)
{
    const s16 difference = target.value - m_Rotation.x.value;
    m_ActionFlags.Clear(ACTION_FLAG_ROTATING_X);
    if (m_Unknown5AC[4] == 0) {
        m_Rotation.x = target;
        return true;
    }
    m_Rotation.x.value += static_cast<s32>(difference / static_cast<f32>(m_Unknown5AC[4]));
    if (m_Unknown5AC[4] != 0) {
        m_Unknown5AC[4] = m_Unknown5AC[4] >= 1 ? m_Unknown5AC[4] - 1 : 0;
    }
    return false;
}

// 0x00652540 (name is ours)
bool AcPlayer::StepRotationYTo(math::Angle16 target)
{
    const s16 difference = target.value - m_Rotation.y.value;
    m_ActionFlags.Clear(ACTION_FLAG_TURNING);
    if (m_Unknown5AC[5] == 0) {
        m_Rotation.y = target;
        return true;
    }
    m_Rotation.y.value += static_cast<s32>(difference / static_cast<f32>(m_Unknown5AC[5]));
    if (m_Unknown5AC[5] != 0) {
        m_Unknown5AC[5] = m_Unknown5AC[5] >= 1 ? m_Unknown5AC[5] - 1 : 0;
    }
    return false;
}

// 0x007642B4 (name is ours)
u32 AcPlayer::GetEffectGround(const nn::math::VEC3* position) const
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        return EFFECT_GROUND_NONE;
    }
    const weather::Weather current = weather::GetCurrentWeather();
    if (current == weather::WEATHER_RAIN || current == weather::WEATHER_HEAVY_RAIN) {
        const FieldAttribute attribute = FdInfo::GetPartAttribute(*position, FIELD_NAME_CURRENT);
        if (attribute == FIELD_ATTRIBUTE_SAND_16) {
            return EFFECT_GROUND_WET_SAND;
        }
        if (attribute == FIELD_ATTRIBUTE_SOIL_14 && FdInfo::Func6C92C8(*position) < 64) {
            return EFFECT_GROUND_WET_BARE_SOIL;
        }
        return EFFECT_GROUND_WET;
    }
    const FieldAttribute attribute = FdInfo::GetPartAttribute(*position, FIELD_NAME_CURRENT);
    if (attribute == FIELD_ATTRIBUTE_SOIL_14) {
        if (FdInfo::Func6C92C8(*position) < 64) {
            return EFFECT_GROUND_BARE_SOIL;
        }
        return weather::IsSnowCoverSeason() ? EFFECT_GROUND_SNOW : EFFECT_GROUND_SOIL;
    }
    if (attribute == FIELD_ATTRIBUTE_STONE_11 || attribute == FIELD_ATTRIBUTE_STONE_17) {
        return EFFECT_GROUND_STONE;
    }
    if (attribute == FIELD_ATTRIBUTE_SAND_16) {
        return EFFECT_GROUND_SAND;
    }
    if (attribute == FIELD_ATTRIBUTE_WATER) {
        return EFFECT_GROUND_WATER;
    }
    return EFFECT_GROUND_NONE;
}

// 0x006525E0 (name is ours)
void AcPlayer::PutRunSmoke(const nn::math::VEC3* position, const math::Angle16* angleY, bool isFull)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR) || m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        return;
    }
    if (m_MoveTest.IsHit(bgcheck::MoveTest::HIT_FRONT)) {
        return;
    }
    if (m_MoveTest.IsHit(bgcheck::MoveTest::HIT_SIDES)) {
        const f32 moved = std::sqrt(GetDistanceSquaredXZ(&m_Position, &m_BackupPosition));
        if (Func651E94() > moved) {
            return;
        }
    }
    const math::Angle16Vec3 rotate = {{0}, {angleY->value}, {0}};
    const s32 effectId = s_RunSmokeEffects[GetEffectGround(position)];
    if (effectId < 0) {
        return;
    }
    SeadParticleHandle handle;
    if (SeadParticle::Start(&handle, effectId, position, &rotate, &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT) &&
        !isFull) {
        handle.SetPtclScale(0.75f);
    }
}

// (an inline helper of this file; the name is ours)
static inline void SetRotation(math::Angle16Vec3& rotate, u16 x, u16 y, u16 z)
{
    rotate.x.value = x;
    rotate.y.value = y;
    rotate.z.value = z;
}

// 0x00652710 (name is ours)
void AcPlayer::PutSlideEffect(SeadParticleHandle* handle, const nn::math::VEC3* position, const math::Angle16* angleY)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR) || m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        return;
    }
    if (handle->GetEmitterSet() != NULL) {
        handle->Release();
    }
    const u32 ground = GetEffectGround(position);
    if (ground >= EFFECT_GROUND_NUM) {
        return;
    }
    math::Angle16Vec3 rotate;
    SetRotation(rotate, 0, angleY->value, 0);
    const GroundEffect* effect = &s_SlideEffects[ground];
    if (effect->effectId < 0) {
        return;
    }
    SeadParticle::Start(handle, effect->effectId, position, &rotate, &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT);
    if (effect->callback != NULL) {
        handle->SetTransform(position, &rotate, true);
        handle->SetPtclCallback(effect->callback, -1);
    }
}

// 0x00687EE8 (name is ours)
void AcPlayer::SoapBubbleLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl)
{
    const nn::math::VEC3 local(ptcl->mPos.x, ptcl->mPos.y, ptcl->mPos.z);
    const nn::math::MTX34 srt = *sead::ptcl::EmitterCalc::getPtclSRT(emitter, ptcl);
    nn::math::VEC3 world;
    sead::Vector3CalcCtr<f32>::mul(world, srt, local);
    nn::math::VEC3 position;
    Func52EA98(&position, &world);
    const f32 rangeSq = FdInfo::UNIT_WORLD_SIZE_HALF_XF * FdInfo::UNIT_WORLD_SIZE_HALF_XF;
    for (u32 i = 0; i < 4; i++) {
        const AcPlayer* player = PlayerGetActor(static_cast<netgame::PlayerNo>(i), false);
        if (player == NULL) {
            continue;
        }
        const f32 dx = player->m_Position.x - position.x;
        const f32 dz = player->m_Position.z - position.z;
        if (dx * dx + dz * dz > rangeSq) {
            continue;
        }
        if (position.y > player->m_Position.y + 42.0f) {
            continue;
        }
        SeadParticle::GetInstance()->m_pSystem->removePtcl(emitter, ptcl);
        return;
    }
    SeadParticle::LandCallback(emitter, ptcl, SeadParticle::LAND_EFFECT_REMOVE, SeadParticle::LAND_EFFECT_NONE);
}

// 0x00683E48 (name is ours)
void AcPlayer::BeanCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl)
{
    BeanHit(emitter, ptcl, 1.0f, 1.0f);
}

// 0x00683E5C (name is ours)
void AcPlayer::SlideWaterLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl)
{
    SeadParticle::LandCallback(emitter, ptcl, SeadParticle::LAND_EFFECT_NONE, PARTICLE_CG_WATERS);
}

// 0x00683E68 (name is ours)
void AcPlayer::SlideSandLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl)
{
    SeadParticle::LandCallback(emitter, ptcl, SeadParticle::LAND_EFFECT_NONE, PARTICLE_CG_WATERS);
}

// 0x00683E74 (name is ours)
void AcPlayer::SlideSnowLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl)
{
    SeadParticle::LandCallback(emitter, ptcl, PARTICLE_CG_SNOW, PARTICLE_CG_WATER);
}

// 0x00683E84 (name is ours)
void AcPlayer::ClearAutoCampCameraEnded()
{
    m_ActionFlags.Clear(ACTION_FLAG_AUTO_CAMP_CAMERA_ENDED);
}

// 0x0068A844 (name is ours)
void AcPlayer::DownRainLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl)
{
    SeadParticle::LandCallback(emitter, ptcl, PARTICLE_CGU_LANDWATER, PARTICLE_CG_WATER);
}

// 0x007CB774 (name is ours)
void AcPlayer::SpillLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl)
{
    SeadParticle::LandCallback(emitter, ptcl, PARTICLE_CGU_ITM_COFFEE_MARK, PARTICLE_CG_WATER);
}

// 0x007CB784 (name is ours)
void AcPlayer::SplashLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl)
{
    SeadParticle::LandCallback(emitter, ptcl, SeadParticle::LAND_EFFECT_NONE, PARTICLE_CG_WATER);
}

// 0x0076346C (name is ours)
void AcPlayer::GetSwingPositions(nn::math::VEC3* front, nn::math::VEC3* side1, nn::math::VEC3* side2)
{
    if (front != NULL) {
        *front = static_cast<const nn::math::VEC3&>(m_Position);
    }
    if (side1 != NULL) {
        *side1 = static_cast<const nn::math::VEC3&>(m_Position);
    }
    if (side2 != NULL) {
        *side2 = static_cast<const nn::math::VEC3&>(m_Position);
    }
    const nn::math::VEC3* head = static_cast<const nn::math::VEC3*>(vf_0x5C());
    if (head == NULL) {
        return;
    }
    nn::math::VEC3 center = *head;
    CalcPositionAtAngle(&center, &center, m_Rotation.y, FdInfo::UNIT_WORLD_SIZE_XF + 7.0f);
    center.y = FdInfo::GetHeight(center, FIELD_NAME_CURRENT);
    if (front != NULL) {
        *front = center;
    }
    CalcPositionAtAngle(&center, &center, m_Rotation.y, -5.0f);
    center.y = FdInfo::GetHeight(center, FIELD_NAME_CURRENT);
    nn::math::VEC3 side;
    CalcPositionAtAngle(&side, &center, math::Angle16::Make(m_Rotation.y.value + 0x4000), 13.0f);
    side.y = FdInfo::GetHeight(side, FIELD_NAME_CURRENT);
    if (side1 != NULL) {
        *side1 = side;
    }
    CalcPositionAtAngle(&side, &center, math::Angle16::Make(m_Rotation.y.value + 0xC000), 13.0f);
    side.y = FdInfo::GetHeight(side, FIELD_NAME_CURRENT);
    if (side2 != NULL) {
        *side2 = side;
    }
}

// 0x00654BB0 (name is ours)
bool AcPlayer::RotateXTo(math::Angle16 target, s16 step)
{
    reinterpret_cast<math::Angle16&>(m_TargetRotationX) = target;
    m_RotationXStep = step;
    m_ActionFlags.On(ACTION_FLAG_ROTATING_X);
    if (static_cast<s16>(m_TargetRotationX) == static_cast<s16>(m_Rotation.x.value)) {
        m_ActionFlags.Clear(ACTION_FLAG_ROTATING_X);
        return true;
    }
    return false;
}

// 0x00654BFC (name is ours)
bool AcPlayer::TurnYTo(math::Angle16 target, s16 step)
{
    reinterpret_cast<math::Angle16&>(m_TargetRotationY) = target;
    m_RotationYStep = step;
    m_ActionFlags.On(ACTION_FLAG_TURNING);
    if (static_cast<s16>(m_TargetRotationY) == static_cast<s16>(m_Rotation.y.value)) {
        m_ActionFlags.Clear(ACTION_FLAG_TURNING);
        return true;
    }
    return false;
}

// 0x0065EB70 (name is ours)
bool AcPlayer::IsNetAction(u8 action)
{
    return action == PlayerAction::NET_IDLE || action == PlayerAction::NET_WALK || action == PlayerAction::NET_SLIP;
}

// 0x0076C968 (name is ours)
u32 AcPlayer::GetDrinkSips(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL || entry->paramKind >= item::PARAM_KIND_NUM || entry->paramKind != item::PARAM_KIND_DRINK) {
        return 0;
    }
    return item->flags & ~SvFgName::FLAGS_COMMON;
}

// 0x00763658 (name is ours)
bool AcPlayer::IsRemoteOrInDemo() const
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return true;
    }
    return demo::IsAnyOrder();
}

// 0x00763D54 (name after the address)
bool AcPlayer::Func763D54() const
{
    const SvFgName* tool = m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL)
                               ? &SvFgName::s_Empty
                               : const_cast<PlayerModel&>(m_Model).GetToolItem();
    if (GetItemParamKind(tool) != item::PARAM_KIND_NET || m_Stamps[2].unknown10[3] == 0) {
        return false;
    }
    const u8 flags = stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent()) ? m_Stamps[1].stamp.unknownF.m_Bits
                                                                                : m_Stamps[2].stamp.unknownF.m_Bits;
    if ((flags >> Stamp::INPUT_A) & 1) {
        return true;
    }
    return Func7636DC();
}

// 0x0065E580 (name after the address)
bool AcPlayer::Func65E580(nn::math::VEC3* position, math::Angle16* angleY, f32* speed)
{
    const f32 magnitude = m_Stamps[2].unknown10[3] != 0 ? m_Stamps[2].stamp.position.z : 0.0f;
    return RollSnowBalls(position, angleY, speed, m_Stamps[2].stamp.unknownC, magnitude);
}

// 0x00661148 (name is ours)
void AcPlayer::LeanBySpeed(f32 speed)
{
    const f32 low = PLAYER_CONST_887880 * 3.2f;
    f32 ratio = 0.0f;
    if (speed > low) {
        ratio = (speed - low) / (PLAYER_CONST_887880 * 5.4f - low);
    }
    const math::Angle16 angle = {static_cast<u16>(static_cast<s32>(ratio * 1792.0f))};
    RotateXTo(angle, 240);
}

// 0x006541FC (name is ours)
oml::framework::Process* AcPlayer::Create(netgame::PlayerNo playerNo, const nn::math::VEC3_* position,
                                          const math::Angle16Vec3* rotation, u32 arg, u8 unknown1)
{
    s_CreateArg.playerNo = playerNo;
    s_CreateArg.unknown1 = unknown1;
    if (BsPlayerMgr::s_pInstance == NULL) {
        return NULL;
    }
    return Actor::Create(PROC_AC_PLAYER, BsPlayerMgr::s_pInstance, arg, position, rotation);
}

// 0x00654254 (name is ours)
SvPlayerInitiative* AcPlayer::GetInitiativeOf(netgame::PlayerNo playerNo)
{
    SvPlayer* player = SvGetNetPlayer(playerNo);
    if (player == NULL) {
        return NULL;
    }
    return &player->initiative;
}

// 0x0065426C (name is ours)
void AcPlayer::StopShobon()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        audio::bgm::GetFieldMusic()->StopShobon();
    }
}

// 0x00654290 (name is ours)
void AcPlayer::StartFanfareComplete(bool withDelay, bool fadeHornet)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (fadeHornet) {
        m_ActionFlags.On(ACTION_FLAG_HORNET_FADED);
        audio::bgm::GetFieldMusic()->FadeHornetNow(5);
    }
    if (!TestAndOn(m_ActionFlags, ACTION_FLAG_COMPLETE_REQUESTED)) {
        audio::bgm::GetFieldMusic()->RequestComplete();
    }
    if (withDelay && m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        audio::bgm::GetFieldMusic()->SetCompleteDelay(PLAYER_CONST_887B68);
    }
}

// 0x0065432C (name is ours)
// 0x006582FC (copy)
void AcPlayer::UnlockItem(const SvFgName& item)
{
    SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player != NULL) {
        SvPlayerUnlockedItems* unlockedItems = &player->unlockedItems;
        unlockedItems->Unlock(item, true);
    }
}

// 0x00654360 (name is ours)
bool AcPlayer::StartFtrBedLiedown(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown5, u8 unknown6)
{
    PlayerState* state = GetScratchState();
    ActionFtrBedLiedown* data = state->GetActionData<ActionFtrBedLiedown>();
    data->position.Set(*position);
    data->angle = static_cast<u8>(static_cast<s16>(angle.value) >> 8);
    data->unknown5 = unknown5;
    data->unknown6 = unknown6;
    return DoAction(PlayerAction::FTR_BED_LIEDOWN, state, false);
}

// 0x006543B8 (name is ours)
bool AcPlayer::TurnToward(const s16* angle)
{
    if (angle != NULL) {
        return TurnTo(*angle, 6, 0x1000, 0x100);
    }
    return TurnTo(static_cast<s16>(m_State.rotation), 6, 0x1000, 0x100);
}

// 0x00654414 (name is ours)
void AcPlayer::ResetUnknown84C()
{
    m_Unknown84C = 0.0f;
    m_Unknown850 = 1.0f;
}

// 0x00654434 (name is ours)
void AcPlayer::UpdatePushBody()
{
    m_Body4FC.ResetBounds();
    u32 pushKind = 4;
    if (m_CurrentAction < PLAYER_ACTION_NUM) {
        const PlayerActionInfo* info = GetPlayerActionInfo(m_CurrentAction);
        if (info != NULL) {
            u32 kind = info->unknown6 & 3;
            if (kind > PlayerActionInfo::PUSH_KIND_ALWAYS) {
                kind = PlayerActionInfo::PUSH_KIND_DEFAULT;
            } else if (kind == PlayerActionInfo::PUSH_KIND_ALWAYS) {
                return;
            }
            pushKind = 2;
            if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || kind == PlayerActionInfo::PUSH_KIND_NONE) {
                pushKind = 4;
            }
        }
    }
    f32 x = m_BasePosition.x;
    f32 z = m_BasePosition.z;
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_85)) {
        const nn::math::VEC3* position = static_cast<const nn::math::VEC3*>(vf_0x5C());
        if (position != NULL) {
            x = position->x;
            z = position->z;
        }
    }
    m_Cylinder4E0.m_Center.x = x;
    m_Cylinder4E0.m_Center.y = m_Position.y;
    m_Cylinder4E0.m_Center.z = z;
    m_Body4FC.Initialize(&m_Cylinder4E0, 1, 0x7FFFFFFF, pushKind, NULL, NULL);
    m_Body4FC.Update();
}

// 0x00654540 (name is ours)
bool AcPlayer::CalcAction()
{
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    if (isControlled) {
        ApplyPush();
        CheckStartActions();
    }
    if (!isControlled) {
        SyncWithState(NULL, true, false);
    }
    m_ActionFlags.On(ACTION_FLAG_UPDATING_ACTION);
    const u8 action = m_CurrentAction;
    if (action < PlayerAction::COUNT) {
        (this->*s_ActionFuncs[action].update)();
        if (m_CurrentAction == action) {
            m_ActionFrames++;
        }
        UpdateUnknown848();
    }
    m_ActionFlags.Clear(ACTION_FLAG_UPDATING_ACTION);

    const s8 chairDist = m_State.chairDist;
    if (chairDist != 0) {
        m_Unknown1544 = (m_State.flags2.m_Bits & (1 << PlayerState::FLAG2_SITTING)) ? chairDist : 0;
        if (m_CurrentAction < PLAYER_ACTION_NUM) {
            const PlayerActionInfo* info = GetPlayerActionInfo(m_CurrentAction);
            if (info != NULL && (info->flags & PlayerActionInfo::FLAG_UNKNOWN_5)) {
                m_Unknown1538 = m_Unknown1544 > 0 ? static_cast<f32>(m_Unknown1544) - 16.0f : 0.0f;
            }
        }
    }

    if (isControlled) {
        const ftr::Touch::Entry* entry = ftr::g_Touch.Get(0);
        if (entry != NULL) {
            m_Unknown1528 = entry->target;
            m_Unknown1534.value = entry->angle;
        }
        ftr::g_Touch.Clear();
    } else {
        UpdateRemoteMove();
    }
    MoveForward();
    return true;
}

// 0x00653BCC (name is ours)
void AcPlayer::SetupPushBody()
{
    f32 x = m_BasePosition.x;
    f32 z = m_BasePosition.z;
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_85)) {
        const nn::math::VEC3* position = static_cast<const nn::math::VEC3*>(vf_0x5C());
        if (position != NULL) {
            x = position->x;
            z = position->z;
        }
    }
    m_Cylinder4E0.m_Radius = 16.0f;
    m_Cylinder4E0.m_Center.x = x;
    m_Cylinder4E0.m_Center.y = m_Position.y;
    m_Cylinder4E0.m_Center.z = z;
    m_Cylinder4E0.m_Height = 42.0f;
    m_Body4FC.Initialize(&m_Cylinder4E0, 1, 0x7FFFFFFF, m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) ? 2 : 4, NULL,
                         NULL);
    m_Body4FC.SetUnknown34(m_PlayerNo);
}

// 0x00653CA8 (name is ours)
void AcPlayer::SetupToolBody(const nn::math::VEC3* center, f32 radius, f32 height)
{
    m_Cylinder540.m_Center = *center;
    m_Cylinder540.m_Radius = radius;
    m_Cylinder540.m_Height = height;
    m_Body55C.Initialize(&m_Cylinder540, 16, 0x7FFFFFFF, 0, NULL, &m_ToolFunctor);
    m_Body55C.m_Unknown34 = 0;
    m_ToolFunctor.m_PlayerNo = m_PlayerNo;
    m_ToolFunctor.m_HitGroup = 0;
    m_ToolFunctor.m_HitValue = 0;
}

// 0x006AD3FC (name is ours)
void AcPlayer::UpdateToolBody(const nn::math::VEC3* center)
{
    if (center != NULL) {
        m_Cylinder540.m_Center.x = center->x;
        m_Cylinder540.m_Center.y = center->y;
        m_Cylinder540.m_Center.z = center->z;
    }
    // (the original falls into it)
    m_Body55C.Update();
}

// 0x006508A4 (name after the address)
f32 AcPlayer::Func6508A4()
{
    return PLAYER_CONST_887880 * 4.0f;
}

// 0x00651E94 (name after the address)
f32 AcPlayer::Func651E94()
{
    return PLAYER_CONST_887880 * 3.2f;
}

// 0x00669A9C (name after the address)
f32 AcPlayer::Func669A9C()
{
    return PLAYER_CONST_887880 * 3.2f * PLAYER_CONST_8878F4;
}

// 0x0067862C (name is ours)
s32 AcPlayer::SetGuardFollowGoal(const nn::math::VEC3* goal, u32 doorKind)
{
    BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
    if (mgr == NULL) {
        return 0;
    }
    return mgr->PassToGuardOwner(goal, doorKind);
}

// The Thumb part of AcPlayer (the result of the initialization, the loading of the model and the steps of the
// finalization).
#pragma thumb

// 0x001170A5 slot 0x10
void AcPlayer::HandleInitializationResult(oml::framework::Result result)
{
    m_Unknown86C = m_Rotation.y.value;
    DemoActor::HandleInitializationResult(result);
}

// 0x001170B9 slot 0x7C
oml::framework::Result AcPlayer::UpdateInitialize()
{
    const bool isMale = m_ActionFlags.Test(ACTION_FLAG_IS_MALE);
    const bool isBothFaces = !(m_Unknown1B0 & 2);
    const SvPlayerAppearance* appearance = GetNetPlayerAppearance(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (appearance == NULL) {
        return oml::framework::RESULT_RETRY;
    }
    const SvPlayer* player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return oml::framework::RESULT_RETRY;
    }
    // (the face with the bee stings)
    if (!m_Model.LoadAppearance(appearance, isMale, true, player->playerFlags.hasBeeSting, isBothFaces, m_PlayerNo)) {
        return oml::framework::RESULT_RETRY;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00117175 slot 0x84
bool AcPlayer::StartFinalize()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        Func4DF040(0);
    }
    m_Unk = 0;
    m_BeanEffect.SetUserData(NULL);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // (not when the next stage takes the player back to a stored position)
        const stage::ReturnPoint* ret = &stage::GetTransitionMgr()->m_Return;
        const bool isLeaving = ret->stage == stage::NAME_NONE || !ret->isFromPlayer;
        if (m_State.flags2.Test(PlayerState::FLAG2_SITTING) && isLeaving) {
            ftr::ReleaseSeat2(this);
        }
        if (m_State.flags2.Test(PlayerState::FLAG2_SLEEPING) && isLeaving) {
            ftr::ReleaseSeat(this);
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_31)) {
        m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_31);
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.chairDist = 0;
    }
    ReleaseMix();
    RemoveMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_41);
    RemoveMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_40);
    RemoveMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_42);
    RemoveMixOnce(audio::bgm::TrackMixer::MIX_MEGAPHONE);
    EndFanfares(0);
    m_Audio.Stop();
    if (m_IsSlingshotSoundOn != 0) {
        m_IsSlingshotSoundOn = 0;
        m_SlingshotAudio.Stop();
    }
    EndOwnDemoOrder5();
    PlayerSetActor(static_cast<netgame::PlayerNo>(m_PlayerNo), NULL);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_DIALOG, m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL));
        g_PlayerWork.own.savedStateFlags2 = m_State.flags2.m_Bits;
    }
    (this->*s_ActionFuncs[m_CurrentAction].end)(static_cast<PlayerAction::Name>(0), &m_State);
    UpdateOwnState();
    return true;
}

// 0x0011715D slot 0x88
oml::framework::Result AcPlayer::UpdateFinalize()
{
    if (m_Model.Unload()) {
        return oml::framework::RESULT_SUCCESS;
    }
    return oml::framework::RESULT_RETRY;
}

// 0x00117125 slot 0x8C
bool AcPlayer::EndFinalize()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        g_PlayerWork.unkFlags.Clear(PlayerWork::UNK_FLAG_1);
    }
    SetUnkFlag2IfOutdoor();
    return true;
}

#pragma arm

// 0x0064FE40
void AcPlayer::StopMove()
{
    m_ActionFlags.Clear(ACTION_FLAG_MOVING);
    m_TargetSpeed = 0.0f;
    m_SpeedStep = 0.0f;
    m_Speed = 0.0f;
}
