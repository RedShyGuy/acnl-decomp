#include "Ac/dAcPlayer.h"
#include "ftr/dFtrApi.h"
#include "Ac/dAcFtr.h"
#include "Ac/dAcFtrBed.h"
#include "field/field_Extern.h"
#include "Other/dRegion.h"
#include "Other/dCatalogList.h"
#include "Player/dPlayerWork.h"
#include "script/dSysErrorLabel.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsFishFieldMgr.h"
#include "Sound/sound_Extern.h"
#include "Bank/bank_Extern.h"
#include "Ac/dAcPlayer_ActionPosition.h"
#include "Ac/dAcPlayer_ToolBank.h"
#include "Sc/dScStageExtern.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsCamera.h"
#include "Camera/dCameraBase.h"
#include "Bs/dBsPlayerMgrExtern.h"
#include "Other/dBoatPart.h"
#include "netgame/dGameFunctions.h"
#include "hha/dHha.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSvMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvGardenPlus.h"
#include "Bs/dBsShadowExtern.h"
#include "hobj/hobj_Extern.h"
#include "g3d/modelEffect/dModelEffectHandle.h"
#include "g3d/modelEffect/dModelEffectContainer.h"
#include "g3d/dSkeletalModel.h"
#include "g3d/g3d_System.h"
#include "nw/gfx/gfx_Material.h"
#include "nw/gfx/gfx_Model.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvInitiative.h"
#include "time/time_Api.h"
#include "Bs/dBsBalloonChat.h"
#include "Bs/dBsStrcMgr.h"
#include "Ac/dAcStrcCampingCar.h"
#include "Other/dEmoticonId.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Ac/dAcStrc.h"
#include "Other/dBoardingExtern.h"
#include "Npc/dNpcModelBase.h"
#include "Bs/dBsDemoCancelMgr.h"
#include "Bs/dBsMenuItemExtern.h"
#include "Bs/dBsFtrMgr.h"
#include "Human/dHumanFaceAnimControl.h"
#include "Other/dToolBankExtern.h"
#include "Other/dController.h"
#include "Npc/npc_Extern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "demo/demo_Api.h"
#include "Sv/dSvFgNameExtern.h"
#include "g3d/dFrameController.h"
#include "netgame/dNetGameMgr.h"
#include "stage/dTransitionMgr.h"
#include "stage/stage_Api.h"
#include "Human/dHumanModel.h"
#include "Human/human_Extern.h"
#include "Item/item_Api.h"
#include "Other/dSeadParticle.h"
#include "Audio/bgm/dBgmMgr.h"
#include "fgobj/dPlace.h"
#include "fgobj/dWaterPacket.h"
#include "fgobj/fgobj_Extern.h"
#include "Particle/dParticleId.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "Player/player_Extern.h"
#include "Sound/dSoundLabel.h"
#include "nn/math/math_Api.h"
#include "script/dScriptExtern.h"
#include "script/dSysGetCookieLabel.h"
#include "script/dSysGetInsectLabel.h"
#include "script/dSysGetDivingLabel.h"
#include "script/dSysGetFishLabel.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Other/dTourResult.h"
#include "netgame/netgame_Api.h"
#include "Sv/dSvPlayerInventory.h"
#include "script/dSysPlayerLabel.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Extern.h"

#include <string.h>
#include <math.h>
#include "Ac/dAcNpcSpMaikoExtern.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsShowMgr.h"
#include "Bs/dBsSnowBallMgr.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsPikoHanObjMgr.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Other/dWorldCurve.h"
#include "Ac/dAcNpc.h"
#include "sead/ptcl/seadEmitterCalc.h"
#include "sead/ptcl/seadEmitterInstance.h"
#include "sead/ptcl/seadEmitterSet.h"
#include "sead/ptcl/seadPtclInstance.h"
#include "sead/ptcl/seadPtclSystem.h"
#include "sead/seadMathCalcCommon.h"
#include "Other/dToolBank.h"
#include "Other/dTourData.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "Camera/camera_Api.h"
#include "Bs/dBsShootingStarMgr.h"
#include "Bs/dBsIndoorDoorSE.h"
#include "Player/dPlayerApi.h"
#include "fgobj/fgobj_Api.h"
#include "fgobj/dProc.h"
#include "netgame/dGameGlobals.h"
#include "weather/weather_Api.h"
#include <float.h>
#include "field/dStrcMap.h"
#include "Other/dHelpers30.h"
#include "Other/dFrameCounter.h"

namespace {
// (the globals of the file that the static initializer computes from the size of a unit; names are ours; the
// function-local statics of the file lie next to them, 0x0094EF34..)
// (nothing reads it in code.bin)
// 0x0094EFA0
f32 s_Unknown94EFA0 = static_cast<u16>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f);
// (BeginExitConnectionWalk, TryStartExit: how far the player starts behind the end of the walk)
// 0x0094EF9C
f32 s_ExitWalkDistance = FdInfo::UNIT_WORLD_SIZE_XF * 3.0f;
// (the static initializer of these globals)
// 0x007981F8 (static initializer)
} // namespace

// (ten words that only BeginUnknown5 and EndUnknown5 set to -1; nothing in code.bin reads them; names after the
// addresses)
// 0x00954F38
s32 g_Unknown954F38 = -1;
// 0x00954F3C
s32 g_Unknown954F3C = -1;
// 0x00954F40
s32 g_Unknown954F40 = -1;
// 0x00954F44
s32 g_Unknown954F44 = -1;
// 0x00954F48
s32 g_Unknown954F48 = -1;
// 0x00954F4C
s32 g_Unknown954F4C = -1;
// 0x00954F50
s32 g_Unknown954F50 = -1;
// 0x00954F54
s32 g_Unknown954F54 = -1;
// 0x00954F58
s32 g_Unknown954F58 = -1;
// 0x00954F5C
s32 g_Unknown954F5C = -1;

namespace {
// an item of a word of the action data (the word is read behind the constructor call and stored through the pointer
// it returns; name is ours)
struct SvFgNameWord : public SvFgName
{
    explicit SvFgNameWord(const __packed u32* word) { SetWord(*word); }
};

// (inline) the three angles of a rotation are stored one by one (name is ours)
inline void SetRotation(math::Angle16Vec3& rotation, u16 x, u16 y, u16 z)
{
    rotation.x.value = x;
    rotation.y.value = y;
    rotation.z.value = z;
}

// (inline) SetRotation for BeginBeans: a copy of its own, sharing it changes the registers of its other callers (name
// is ours)
inline void SetBeanRotation(math::Angle16Vec3& rotation, u16 x, u16 y, u16 z)
{
    rotation.x.value = x;
    rotation.y.value = y;
    rotation.z.value = z;
}

// (inline) clears the flag; true if it was set (name is ours)
inline bool TestAndClearFlag(BitFlag96& flags, u32 bit)
{
    if ((flags.m_Bits[bit >> 3] >> (bit & 7)) & 1) {
        flags.Clear(bit);
        return true;
    }
    return false;
}

// (inline) the same, writing the byte that was tested (some End functions of the original; name is ours)
inline bool TestAndClearFlagByte(BitFlag96& flags, u32 bit)
{
    u8& bits = flags.m_Bits[bit >> 3];
    const u8 value = bits;
    const bool isSet = (value >> (bit & 7)) & 1;
    if (isSet) {
        bits = value & ~(1 << (bit & 7));
    }
    return isSet;
}

// (inline) sets the flag; true if it already was (name is ours)
inline bool TestAndOnFlag(BitFlag96& flags, u32 bit)
{
    const u8 value = flags.m_Bits[bit >> 3];
    const bool isSet = (value >> (bit & 7)) & 1;
    if (!isSet) {
        flags.m_Bits[bit >> 3] = value | (1 << (bit & 7));
    }
    return isSet;
}

// (inline) the bit of a byte of flags, with a range check (name is ours)
inline bool TestByteBit(const u8& flags, u32 bit)
{
    if (bit < 8) {
        return (flags >> bit) & 1;
    }
    return false;
}

// (inline) the angle and the byte beside it of the data of an action (name is ours)
inline void SetActionAngle(u8& high, u8& byte, const math::Angle16& angle, u8 value)
{
    high = static_cast<s16>(angle.value) >> 8;
    byte = value;
}

// (inline) sets the ten words to -1
inline void ResetUnknown954F38()
{
    g_Unknown954F38 = -1;
    g_Unknown954F3C = -1;
    g_Unknown954F40 = -1;
    g_Unknown954F44 = -1;
    g_Unknown954F48 = -1;
    g_Unknown954F4C = -1;
    g_Unknown954F50 = -1;
    g_Unknown954F54 = -1;
    g_Unknown954F58 = -1;
    g_Unknown954F5C = -1;
}

// (inline) PlayNmlWaitAnim with a morph time from a constant: taking it by reference gives the original's load of
// its address into r1
inline void PlayNmlWaitAnimByConst(AcPlayer* player, const u32& morphFrames)
{
    player->PlayNmlWaitAnim(static_cast<f32>(morphFrames));
}

// (inline) the morph frames of PlayAnim from the constants: through a function the compiler loads them in the
// original's order
inline f32 GetPlayerConst887C4C()
{
    return static_cast<f32>(PLAYER_CONST_887C4C);
}

inline f32 GetPlayerConst887C50()
{
    return static_cast<f32>(PLAYER_CONST_887C50);
}

// (inline) PlayAnim with the morph frames from the constants (name is ours)
inline bool PlayAnimByConst(AcPlayer* player, u32 anim, f32 frame, u32 playMode, f32 speed, u8 flags)
{
    return player->PlayAnim(anim, frame, playMode, speed, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(),
                            GetPlayerConst887C50(), flags);
}

// a temporary angle with a constructor: the original materializes it on the stack and loads the argument from there
// (name is ours)
struct Angle16Temporary : public math::Angle16
{
    explicit Angle16Temporary(u16 angle) { value = angle; }
};

// (inline) the bank of the handle of the model's tool: the original keeps the index of the handle across the virtual
// CheckBit of the table (name is ours)
__forceinline ToolBank* GetToolBankByHandle(PlayerModel* model)
{
    BsPlayerMgr::BankTables* tables = BsPlayerMgr::GetBankTables();
    BankTable<ToolBank, 7u>& table = tables->m_Tool;
    BankTableBase* base = &table;
    if (model->m_ToolHandle.m_pTable == base) {
        const s32 index = model->m_ToolHandle.m_Index;
        if (base->m_Size > static_cast<u32>(index) &&
            static_cast<BankTableBase*>(&table)->CheckBit(index)) {
            return &table.m_Banks[index];
        }
    }
    return NULL;
}
} // namespace

// 0x0094EFA4
const char* AcPlayer::s_AnnouncementFiles[3] = {"SYS_Player", "SYS_Error", "SYS_Get_Badge"};

// the functions of the player actions (see AcPlayer::s_ActionFuncs)

// (armlink placed it in front of PlayerModel::SetBrightness, which it tail-calls)
// 0x001D2270
void AcPlayer::BeginHide(const PlayerState*)
{
    m_Model.SetBrightness(Func1AC174(static_cast<const nn::math::VEC3*>(&m_Position)));
}

// 0x002E68EC
void AcPlayer::EndEatItem(PlayerAction::Name next, PlayerState* state)
{
    const PlayerActionEatItem* data = m_State.GetActionData<PlayerActionEatItem>();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && data->kind == PlayerActionEatItem::KIND_EVENT_ITEM) {
        EndCameraState();
        EndFanfares(-1);
    }
    m_ParticleCE4.Release();
}

// (a nop entry that falls into UpdateEatItem)
// 0x0065131C
void AcPlayer::UpdateEatEventItem()
{
    UpdateEatItem();
}

// 0x00651320
void AcPlayer::UpdateEatItem()
{
    const PlayerActionEatItem* data = m_State.GetActionData<PlayerActionEatItem>();
    SvFgName item;
    item.SetWord(data->item);
    SvFgName result;
    result.SetWord(data->result);
    const u8 kind = data->kind;
    const u8 unknown8 = data->unknown8;
    const f32 frame = m_Model.GetAnimFrame(0);
    if (IsRemoteActionDone()) {
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
    }
    TurnTo(static_cast<s16>(data->cameraAngle << 8), 9, 4096, 256);
    if ((kind == PlayerActionEatItem::KIND_EAT_1 || kind == PlayerActionEatItem::KIND_EAT_2) && m_Model.IsAnimFramePassed(71.0f, 0) &&
        !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        nn::math::MTX34 matrix;
        if (m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_FEEL], false)) {
            SeadParticle::StartMatrix(&m_ParticleCE4, PARTICLE_CGU_PLY_MENU_EAT, &matrix, 0);
        }
    }
    if (m_Model.IsAnimFramePassed(22.0f, 0)) {
        PlaySe(SE_ACT_EAT, false);
    }
    if (kind == PlayerActionEatItem::KIND_EAT_2 && m_Model.IsAnimFramePassed(100.0f, 0)) {
        PlaySe(SE_ACT_FEEL_DELICIOUS, false);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && kind == PlayerActionEatItem::KIND_EVENT_ITEM && m_Model.IsAnimFramePassed(66.0f, 0)) {
        StartFanfareGet(false);
    }
    if (item.IsName(SvFgName::NAME_FAMOUS_MUSHROOM) && m_Model.IsAnimFramePassed(50.0f, 0)) {
        PlayerState* state = GetScratchState();
        state->GetActionData<PlayerActionSuperMushroom>()->isRestAfter = 0;
        DoAction(PlayerAction::SUPER_MUSHROOM, state, false);
        return;
    }
    if (m_Model.GetAnimFrame(0) >= 10.0f) {
        // (0x00843BF0: the item stays at the hand and shrinks from frame 22 to 54)
        const ItemMoveFrames frames = {0, 0, 22, 54};
        const f32 height = item.GetFgNameId() == SvFgName::NAME_CHERRY ? -3.0f : -4.5f;
        if (frame >= 25.0f) {
            f32 rise = (frame - 25.0f) * 0.04f;
            if (rise > 1.0f) {
                rise = 1.0f;
            }
            const f32 sin = nn::math::SinIdx(static_cast<u16>(static_cast<s32>(rise * 16384.0f)));
            if (sin != 0.0f) {
                m_EatOffset.y += sin;
            }
            if (m_EatOffset.y > PLAYER_CONST_887A84) {
                m_EatOffset.y = PLAYER_CONST_887A84;
            }
        } else if (frame >= 15.0f) {
            ssys::ma::ChaseScale(&m_EatOffset.y, height, 0.4f, 2.0f, 0.2f);
        }
        if (frame >= 15.0f) {
            ssys::ma::ChaseScale(&m_EatOffset.x, -5.5f, 0.2f, 2.0f, 0.2f);
        }
        nn::math::VEC3 offset(m_EatOffset.x, m_EatOffset.y, 0.0f);
        const math::Angle16 cameraAngle = {static_cast<u16>(data->cameraAngle << 8)};
        if (m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
            RotateY(&offset, cameraAngle);
            // (the start position is not set: the original reads it uninitialized)
            nn::math::VEC3 position;
            MoveItemToHand(&position, item, &frames, m_Model.GetAnimFrame(0), &offset, &offset, 1);
        } else {
            const f32 scale = m_EatLerp.GetValue();
            m_EatLerp.Step();
            nn::math::VEC3 resultOffset(m_EatOffset.x * (1.0f - scale), m_EatOffset.y * (1.0f - scale), 0.0f);
            RotateY(&resultOffset, cameraAngle);
            SetItem88CAtHand(result, &resultOffset, 1, scale * 0.8f);
        }
    }
    if (kind == PlayerActionEatItem::KIND_EAT_1 || kind == PlayerActionEatItem::KIND_EAT_2) {
        if (m_Model.GetAnimFrame(0) >= 78.0f || m_Model.IsAnimFinished(0)) {
            const bool isKind1 = kind == PlayerActionEatItem::KIND_EAT_2;
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                m_State.flags.Set(PlayerState::FLAG_THINK_2, true);
                if (unknown8 != 1) {
                    PlayerState* state = GetScratchState();
                    state->GetActionData<ActionFixed>()->Set(10.0f);
                    DoAction(PlayerAction::THINK, state, false);
                } else {
                    StartIdleOrRetrieveTool(8.0f, false);
                }
            } else {
                if (unknown8 != 1) {
                    PlayAnim(GetMenuThinkAnim(isKind1), 0.0f, 1, 1.0f, 0, 10.0f, 10.0f, 10.0f, 1);
                } else {
                    PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
                }
                m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
            }
        }
        return;
    }
    if (m_Model.IsAnimFramePassed(59.0f, 0)) {
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        m_EatLerp.Set(8, 0.0f, 1.0f);
        PlaySe(SE_ACT_FORTUNE_COOKIE, false);
    }
    if (m_Model.IsAnimFramePassed(113.0f, 0)) {
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            return;
        }
        StartCameraState3();
        if (IsFortuneCookie(&item)) {
            Request(true, "SYS_Get_Cookie", SYS_GET_COOKIE_FORTUNE_INSIDE,
                    SYS_GET_COOKIE_FORTUNE_COOKIE_0 + GetFortuneCookieIndex(&item), -1, -1, -1, 0, SvFgName::s_Empty, 0, -1,
                    -1, -1, -1);
        } else if (IsFortuneTsunekichi(&item)) {
            Request(true, "SYS_Get_Cookie", SYS_GET_COOKIE_PRIZE_SLIP_INSIDE,
                    SYS_GET_COOKIE_REDD_COOKIE_0 + GetFortuneTsunekichiIndex(&item), -1, -1, -1, 0, SvFgName::s_Empty, 0,
                    -1, -1, -1, -1);
        } else if (IsEgg(&item)) {
            const item::Kind resultKind = result.GetKind();
            if (resultKind == item::KIND_PRIZE_TICKET) {
                Request(true, "SYS_Player", SYS_PLAYER_EGG_WINNING_TICKET, -1, -1, -1, -1, 0, SvFgName::s_Empty, 0, -1, -1,
                        -1, -1);
            } else if (resultKind == item::KIND_BIG_PRIZE_TICKET) {
                Request(true, "SYS_Player", SYS_PLAYER_EGG_GRAND_PRIZE_TICKET, -1, -1, -1, -1, 0, SvFgName::s_Empty, 0, -1,
                        -1, -1, -1);
            } else {
                Request(true, "SYS_Player", SYS_PLAYER_EGG_CANDY, -1, -1, -1, -1, 0, SvFgName::s_Empty, 0, -1, -1, -1, -1);
            }
        }
    } else if (m_Model.IsAnimFinished(0) && m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && CanRequest()) {
        StartPutAway(result.IsEmpty() ? &item : &result, 0,
                     unknown8 == 1 ? ActionPutAway::NEXT_WAIT : ActionPutAway::NEXT_THINK, HumanAnimName::PICKUP_GET_2, 1,
                     static_cast<const nn::math::VEC3*>(&VEC3_ZERO));
    }
}

// 0x00652810
void AcPlayer::UpdateHide()
{
    // empty (in the original too)
}

// 0x00652814
void AcPlayer::UpdateNetWalk()
{
    // (the original falls into it)
    UpdateWalk();
}

// 0x00652818
void AcPlayer::UpdateWalk()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (Func64E7D8(static_cast<const nn::math::VEC3&>(m_Position))) {
        PlayerState* state = GetScratchState();
        ActionSwimFast* data = state->GetActionData<ActionSwimFast>();
        data->unknown0 = 1;
        data->frame.Set(1.0f);
        DoAction(PlayerAction::SWIM_FAST, state, false);
        return;
    }

    u32 kind = MOVE_SPEED_UNKNOWN_5;
    if (Func763D54()) {
        m_Unknown1514 = 10;
    } else if (m_Stamps[2].unknown10[3] == 0) {
        kind = MOVE_SPEED_WALK;
        m_Unknown1514 = 10;
    } else if (m_Stamps[2].stamp.unknownF.Test(Stamp::INPUT_B_L_R)) {
        kind = MOVE_SPEED_RUN;
    } else {
        kind = MOVE_SPEED_WALK;
        m_Unknown1514 = 10;
    }

    if (IsNetAction(m_CurrentAction)) {
        if (!Func763D54()) {
            DoAction(PlayerAction::WALK, NULL, false);
            return;
        }
    } else if (Func763D54()) {
        m_Unknown978 = 0;
        AddMix41();
        if (IsDashAnim(m_Model.m_AnimIds[0])) {
            DoAction(PlayerAction::NET_SLIP, NULL, false);
        } else {
            DoAction(PlayerAction::NET_WALK, NULL, false);
        }
        return;
    }

    // (pushing a snowball: Func65E580)
    bool isRolling = false;
    f32 targetSpeed;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        if (TryStartFgSitdown()) {
            return;
        }
        if (UpdateTumbleTimer()) {
            return;
        }
        nn::math::VEC3 position = m_Position;
        math::Angle16 angleY = m_Rotation.y;
        f32 speed = m_Speed;
        isRolling = Func65E580(&position, &angleY, &speed);
        if (isRolling) {
            m_Position = position;
            m_Rotation.y = angleY;
            ResetTurn();
            UpdateRotationY();
            targetSpeed = m_Speed;
            const math::Angle16 level = {0};
            RotateXTo(level, 240);
        }
    }
    if (!isRolling) {
        f32 factor = 1.0f;
        const bool isInput = m_Stamps[2].unknown10[3] != 0 && m_Stamps[2].stamp.position.z != 0.0f;
        const s32 distance =
            ssys::ma::GetAngleDistance(m_Rotation.y.value, static_cast<s16>(m_Stamps[2].stamp.unknownC.value));
        if (kind != MOVE_SPEED_RUN && isInput && distance >= 6144) {
            // (1 at a quarter turn less 6144, 0 when turned around)
            const f32 scale = 1.0f - static_cast<f32>(distance - 6144) * (1.0f / 26624.0f);
            factor = scale * scale;
        }
        bool isBlocked = false;
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            if (m_MoveTest.IsHit(bgcheck::MoveTest::HIT_FRONT)) {
                isBlocked = true;
            } else {
                const nn::math::VEC3 push = m_Body4FC.GetPush();
                if (std::fabs(push.x * push.x + push.y * push.y + push.z * push.z) > FLT_EPSILON) {
                    const math::Angle16 pushAngle = math::Angle16::Atan2(push.x, push.z);
                    if (ssys::ma::GetAngleDistance(m_Rotation.y.value, static_cast<s16>(pushAngle.value + 0x8000)) <
                        8192) {
                        isBlocked = true;
                    }
                }
            }
        }
        targetSpeed = SetMoveTargetSpeed(kind, isBlocked, 1, m_Speed,
                                 m_Stamps[2].unknown10[3] != 0 ? m_Stamps[2].stamp.position.z : 0.0f, factor, 0.0f);
        UpdateSpeed();
        const s16 step = static_cast<s16>(PLAYER_CONST_8878B0 * 2);
        if (!isInput) {
            m_RotationYStep = step;
        } else {
            TurnYTo(m_Stamps[2].stamp.unknownC, step);
        }
        UpdateRotationY();
        LeanBySpeed(m_Speed);
    }

    UpdateRotationX();
    const f32 animScale = isRolling ? PLAYER_CONST_887884 : 1.0f;
    const f32 animSpeed = GetWalkAnimSpeed(m_Speed, false) * animScale;
    const u32 anim = m_Model.m_AnimIds[0];
    if (targetSpeed != 0.0f || !IsDashAnim(anim)) {
        const bool isNet = IsNetAction(m_CurrentAction);
        const u32 nextAnim = isRolling ? static_cast<u32>(HumanAnimName::SNOWBALL_ROLL_1) : GetWalkAnim(m_Speed, isNet);
        if (anim != nextAnim) {
            const f32 blend = (isNet && !isRolling) ? 15.0f : 6.0f;
            const f32 frames = static_cast<f32>(PLAYER_CONST_887C50);
            const f32 speed = m_Model.GetAnimSpeed(0);
            PlayAnim(nextAnim, m_Model.GetAnimFrame(0), 1, speed, 0, blend, frames, frames, 0);
            m_Model.vf_0x08();
        }
    }
    m_Model.SetAnimSpeed(0, animSpeed);
    if (isRolling) {
        StopMove();
        UpdateSpeed();
        return;
    }

    if (m_Unknown1514 != 0) {
        m_Unknown1514 = m_Unknown1514 >= 1 ? m_Unknown1514 - 1 : 0;
    }
    if (m_Stamps[2].unknown10[3] != 0 && m_Stamps[2].stamp.position.z > 0.8f &&
        !(PLAYER_CONST_887880 * 5.0f > m_Speed) && m_Unknown1514 == 0 &&
        ssys::ma::GetAngleDistance(m_Rotation.y.value, static_cast<s16>(m_Stamps[2].stamp.unknownC.value)) > 16384) {
        DoAction(PlayerAction::SLIDE, NULL, false);
        return;
    }
    if (targetSpeed == 0.0f && IsDashAnim(m_Model.m_AnimIds[0])) {
        if (!m_Model.IsAnimFramePassed(3.0f, 0) && !m_Model.IsAnimFramePassed(11.0f, 0)) {
            return;
        }
    } else if (std::fabs(m_Speed) >= 1.0f || targetSpeed != 0.0f) {
        return;
    }
    if (IsNetAction(m_CurrentAction)) {
        DoAction(PlayerAction::NET_IDLE, NULL, false);
    } else {
        StartIdleOrRetrieveTool(8.0f, false);
    }
}

// 0x00652F10
void AcPlayer::UpdateMenuShowOff()
{
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    if (!isControlled) {
        ChasePosition(NULL, 0.2f);
    }
    PlayerActionMenuShowOff* data = m_State.GetActionData<PlayerActionMenuShowOff>();
    SvFgNameWord item(&data->item);
    TurnTo(static_cast<s16>(data->cameraAngle << 8), 9, 4096, 256);
    // (the original leaves the position uninitialized, MoveItemToHand does not read it outside of the moving frames)
    nn::math::VEC3 position;
    MoveItemToHand(&position, item, &s_ShowOffFrames, m_Model.GetAnimFrame(0), GetShowItemOffset(),
                   static_cast<const nn::math::VEC3*>(&VEC3_ZERO), 0);
    if (isControlled) {
        bool isDone = m_Model.IsAnimFinished(0);
        if (isDone) {
            UpdateInsectZoom(&item);
            isDone = true;
        }
        data->isDone = isDone;
    }
    if (m_Model.IsAnimFramePassed(8.0f, 0)) {
        PlaySe(SE_ACT_ITEM_CMN_PUT_OUT_S, false);
        SwayFgAtPosition(&m_MapPositionF, true);
    }
    if (m_Model.IsAnimFramePassed(20.0f, 0)) {
        PlaySe(SE_ACT_ITEM_DISPLAY, false);
    }
    if (m_Model.IsAnimFramePassed(37.0f, 0)) {
        PlaySe(SE_ACT_DISPLAY_ITEM, false);
        SwayFgAtPosition(&m_MapPositionF, true);
    }
}

// 0x006530D0
void AcPlayer::UpdateSwimFast()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const ActionSwimFast* data = m_State.GetActionData<ActionSwimFast>();
    const bool isFast = !(data->unknown0 == 1 || data->unknown0 == 2);
    const f32 strength = static_cast<f32>(data->frame.m_Value) * (1.0f / 4096.0f);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_85);
    ssys::ma::ChaseScale(&m_Position.y, 1.0f, PLAYER_CONST_887940, FdInfo::UNIT_WORLD_SIZE_HALF_XF);
    f32 y = m_Position.y;
    if (y > m_BackupPosition.y) {
        if (y > 0.0f) {
            y = 0.0f;
        }
    } else if (y <= 0.0f) {
        y = 0.0f;
    }
    m_Position.y = y;
    if (!Func64E7D8(static_cast<const nn::math::VEC3&>(m_Position)) && GetAttribute95E93EAt(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT) == 0) {
        DoAction(PlayerAction::WALK, NULL, false);
        return;
    }
    if (TryStartJellySting()) {
        return;
    }
    if (TryStartLeaveWater(0)) {
        return;
    }

    if (m_Model.m_AnimIds[0] == HumanAnimName::SWIM_ADVANCE_1) {
        f32 animSpeed = m_Model.GetAnimSpeed(0);
        ssys::ma::ChaseScale(&animSpeed, 1.0f, 0.15f, 1.0f);
        m_Model.SetAnimSpeed(0, animSpeed);
        if (m_Model.IsAnimFinished(0)) {
            PlayAnim(HumanAnimName::SWIM_ADVANCE_2, 0.0f, 0, PLAYER_CONST_887954, 0, 3.0f, 3.0f, 3.0f, 15);
            m_Model.vf_0x08();
        }
    } else if (m_Model.IsAnimFinished(0)) {
        PlayAnim(HumanAnimName::SWIM_WAIT_1, 0.0f, 1, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
        m_Model.vf_0x08();
        DoAction(PlayerAction::SWIM_SLOW, NULL, false);
        return;
    }

    const f32 maxSpeed = (isFast ? PLAYER_CONST_88795C : PLAYER_CONST_887958) * 2.0f;
    const f32 speed = m_Speed;
    const f32 targetSpeed = maxSpeed * strength;
    const u32 accelerateEnd = static_cast<u32>(static_cast<f32>(PLAYER_CONST_887964) * 0.5f);
    const u32 accelerateFrames = static_cast<u32>(static_cast<f32>(PLAYER_CONST_887968) * 0.5f);
    if (m_UnknownA00 < accelerateEnd) {
        if (m_UnknownA00 > PLAYER_CONST_88796C >> 1 && TryStartSwimFastOrDive(true)) {
            return;
        }
        const f32 frames = static_cast<f32>(accelerateEnd - accelerateFrames + 1);
        if (frames == 0.0f) {
            m_Speed = targetSpeed;
        } else {
            m_Speed += (targetSpeed - m_Speed) / frames;
        }
    } else if (m_UnknownA00 < accelerateEnd + accelerateFrames) {
        if (m_UnknownA00 > PLAYER_CONST_88796C >> 1 && TryStartSwimFastOrDive(true)) {
            return;
        }
        m_Speed = targetSpeed;
    } else {
        const HumanAnimEntry* advance1 = Func770970(&g_HumanAnimTable, HumanAnimName::SWIM_ADVANCE_1);
        const f32 frames1 = advance1->anim0.IsValid() ? advance1->anim0.GetFrameSize() : 0.0f;
        const HumanAnimEntry* advance2 = Func770970(&g_HumanAnimTable, HumanAnimName::SWIM_ADVANCE_2);
        const f32 frames2 = advance2->anim0.IsValid() ? advance2->anim0.GetFrameSize() : 0.0f;
        const f32 frames = static_cast<f32>(static_cast<u32>(frames1 + frames2) - m_UnknownA00 + 1);
        if (m_UnknownA00 > PLAYER_CONST_88796C >> 1 && TryStartSwimFastOrDive(m_Speed >= maxSpeed * 0.6f)) {
            return;
        }
        if (frames == 0.0f) {
            m_Speed = 0.0f;
        } else {
            m_Speed += -m_Speed / frames;
        }
        if (m_Speed < 0.0f) {
            m_Speed = 0.0f;
        }
    }
    if (DriftWithCurrent()) {
        m_Speed = speed;
        SetTargetSpeed(0.0f, 0.15f);
        UpdateSpeed();
        return;
    }
    if (m_Stamps[2].unknown10[3] != 0) {
        if (m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_Y)) {
            StartDiveBegin();
            return;
        }
        if (m_Stamps[2].stamp.position.z != 0.0f) {
            TurnYTo(m_Stamps[2].stamp.unknownC, static_cast<s16>(PLAYER_CONST_8879B8 >> 1));
            UpdateRotationY();
            m_UnknownA00++;
            return;
        }
    }
    m_TargetRotationY = m_Rotation.y.value;
    m_UnknownA00++;
}

// 0x0065360C
void AcPlayer::UpdateSlide()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (m_Unknown1516 != 0) {
        if (m_Unknown1516 < 1) {
            m_Unknown1516 = 0;
        } else if (--m_Unknown1516 != 0) {
            m_Model.GetBonePosition(&m_RightFootPosition,
                                    m_Model.m_BoneIndices[HumanModel::BONE_R_FOOT_3], true);
            const math::Angle16Vec3 rotate = {{0}, {static_cast<u16>(m_PrevRotation.y.value + 0x8000)}, {0}};
            if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_32)) {
                m_FootMark.MoveLast(&m_RightFootPosition, &rotate);
            }
            if (m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
                m_ParticleC34.SetTransform(&m_RightFootPosition, &rotate, true);
            }
            return;
        }
    }
    StartIdleOrRetrieveTool(8.0f, false);
}

// 0x00653708
void AcPlayer::UpdateNetIdle()
{
    // (armlink made it a nop that falls into UpdateIdle)
    UpdateIdle();
}

// 0x0065370C
void AcPlayer::UpdateIdle()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (m_CurrentAction == PlayerAction::UNKNOWN_2 || m_CurrentAction == PlayerAction::INTERRUPTION) {
        return;
    }
    if (Func64E7D8(static_cast<const nn::math::VEC3&>(m_Position))) {
        DoAction(PlayerAction::SWIM_SLOW, NULL, false);
        return;
    }
    if (m_Unknown5B8 != 0) {
        m_Unknown5B8 = m_Unknown5B8 >= 1 ? m_Unknown5B8 - 1 : 0;
    }
    SetTargetSpeed(0.0f, PLAYER_CONST_88789C * 2.0f * PLAYER_CONST_887880 * 2.0f);
    UpdateSpeed();

    if (IsNetAction(m_CurrentAction)) {
        if (!Func763D54()) {
            StartIdle(8.0f);
            return;
        }
    } else if (Func763D54()) {
        AddMix41();
        DoAction(PlayerAction::NET_IDLE, NULL, false);
        return;
    }
    if (m_Stamps[2].unknown10[3] != 0 && m_Stamps[2].stamp.position.z != 0.0f) {
        if (IsNetAction(m_CurrentAction)) {
            DoAction(PlayerAction::NET_WALK, NULL, false);
        } else {
            DoAction(PlayerAction::WALK, NULL, false);
        }
        return;
    }

    // the name of the item under the player (outdoors the unit 12 in front, in the own room the furniture in front)
    if (demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL)) {
        HideItemName();
    } else if (m_ItemNameTimer == 0 &&
               ((g_FrameCounter & 15) == 0 || m_ItemNamePosition.x != m_Position.x ||
                m_ItemNamePosition.y != m_Position.y || m_ItemNamePosition.z != m_Position.z)) {
        SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
        s32 x = 0;
        s32 z = 0;
        if (stage::IsOutdoorField()) {
            nn::math::VEC3 front;
            Func64F96C(&front, &static_cast<const nn::math::VEC3&>(m_Position), m_Rotation.y, 12.0f, true);
            FdInfo::ToUnit(x, z, front);
            const SvFgName* fg = GetCurrentFieldFg(x, z, 0);
            if (fg != NULL) {
                item = *fg;
            }
        } else if (stage::IsAloneInPrivateRoom()) {
            BsFtrMgr::SearchResult result;
            if (BsFtrMgr::SearchFtrOfPlayer(&result, 0) != -1) {
                const u8 layer = result.unk18;
                FdInfo::ToUnit(x, z, result.position);
                const SvFgName* fg = GetCurrentFieldFg(x, z, layer);
                if (fg != NULL && ((fg->IsUsual() && !fg->Func30B658()) || fg->Func769190())) {
                    item = *fg;
                }
            }
        }
        if (m_IsItemNameShown) {
            if (item.IsEmpty() || !Func76BA20(&item, &m_ItemNameItem) || m_ItemNameUnitX != x ||
                m_ItemNameUnitZ != z) {
                HideItemName();
            }
        } else {
            ShowItemName(&item, x, z);
        }
    }
    if (m_ItemNameTimer != 0) {
        m_ItemNameTimer = m_ItemNameTimer >= 1 ? m_ItemNameTimer - 1 : 0;
    }

    HumanFaceAnimControl* face = m_Model.GetFaceCtrl();
    if (face != NULL) {
        face->PlayAnimB(HumanAnimName::NML_WAIT_1, g3d::FrameController::PLAY_MODE_LOOP, false, 0.0f, 1.0f);
    }
}

// 0x006611FC (name is ours)
void AcPlayer::SetUnknown870Kind2(s32 x, s32 z)
{
    SetUnknown870(2, x, z);
}

// 0x0066551C (name is ours)
bool AcPlayer::ShowItemName(const SvFgName* item, s32 x, s32 z)
{
    if ((item->IsUsual() || item->Func769190()) && !item->IsBuried() && !m_IsItemNameShown) {
        const item::Kind kind = item->GetKind();
        if (kind != item::KIND_MUSHROOM && kind != item::KIND_MUSH_FTR) {
            BsBalloonChat::SetItem(item);
            m_IsItemNameShown = 1;
            m_ItemNameUnitX = x;
            m_ItemNameUnitZ = z;
            m_ItemNameItem = *item;
            m_ItemNameTimer = 0;
            m_ItemNamePosition = m_Position;
            return true;
        }
    }
    m_ItemNamePosition = m_Position;
    return false;
}

// 0x0066AB4C (name is ours)
bool AcPlayer::HideItemName()
{
    if (!m_IsItemNameShown) {
        return false;
    }
    BsBalloonChat::ClearItem();
    m_IsItemNameShown = 0;
    m_ItemNameUnitX = -1;
    m_ItemNameUnitZ = -1;
    m_ItemNameItem = SvFgName::s_Empty;
    m_ItemNameTimer = 15;
    // (the original stores m_IsItemNameShown a second time here)
    m_ItemNamePosition = VEC3_ZERO;
    return true;
}

// 0x00653F80 (name is ours)
bool AcPlayer::UpdateStruggle()
{
    const u32 slot = m_Model.IsArmAnimPlaying();
    ActionFixed* speedData = m_State.GetActionData<ActionFixed>();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_Model.SetAnimSpeed(slot, speedData->Get());
        return false;
    }

    f32 power = 0.0f;
    if (m_StruggleCooldown == 0) {
        const nn::math::VEC3& stick = m_Stamps[2].stamp.position;
        if (stick.x != 0.0f || stick.y != 0.0f) {
            power += std::sqrt(stick.x * stick.x + stick.y * stick.y) * PLAYER_CONST_887A74;
        }
        if (Controller::IsTrig(Controller::A)) {
            power += PLAYER_CONST_887A78;
        }
        if (Controller::IsTrig(Controller::B)) {
            power += PLAYER_CONST_887A78;
        }
        if (Controller::IsTrig(Controller::X)) {
            power += PLAYER_CONST_887A78;
        }
        if (Controller::IsTrig(Controller::Y)) {
            power += PLAYER_CONST_887A78;
        }
        if (Controller::IsTrig(Controller::DPAD_UP)) {
            power += PLAYER_CONST_887A78;
        }
        if (Controller::IsTrig(Controller::DPAD_LEFT)) {
            power += PLAYER_CONST_887A78;
        }
        if (Controller::IsTrig(Controller::DPAD_DOWN)) {
            power += PLAYER_CONST_887A78;
        }
        if (Controller::IsTrig(Controller::DPAD_RIGHT)) {
            power += PLAYER_CONST_887A78;
        }
        m_StruggleSpeed = power / (PLAYER_CONST_887A78 * PLAYER_CONST_887A7C) + 1.0f;
    }

    f32 speed = m_Model.GetAnimSpeed(slot);
    ssys::ma::Chase(&speed, m_StruggleSpeed, PLAYER_CONST_887A80);
    m_Model.SetAnimSpeed(slot, speed);
    speedData->Set(speed);
    if (m_StruggleLeft == 0) {
        return true;
    }
    if (power > 0.0f) {
        const u16 step = static_cast<u16>(static_cast<u32>(power));
        m_StruggleLeft = m_StruggleLeft >= step ? m_StruggleLeft - step : 0;
        m_StruggleCooldown = 2;
    } else {
        m_StruggleLeft = m_StruggleLeft >= 1 ? m_StruggleLeft - 1 : 0;
    }
    if (m_StruggleCooldown != 0) {
        m_StruggleCooldown = m_StruggleCooldown >= 1 ? m_StruggleCooldown - 1 : 0;
    }
    return false;
}

// (a nop entry that falls into ResetUnknown84C)
// 0x00654410
void AcPlayer::EndAxeMiss(PlayerAction::Name next, PlayerState* state)
{
    ResetUnknown84C();
}

// 0x00654718
void AcPlayer::UpdateFtrBedLiedown()
{
    ActionFtrBedLiedown* data = m_State.GetActionData<ActionFtrBedLiedown>();
    const bool isRightSide = data->unknown5 != 0;
    Func770970(&g_HumanAnimTable, m_UnknownCBE);
    nn::math::VEC3 bed;
    data->position.GetPositionOnUnit(&bed);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    math::Angle16 side = angle;
    side.value += isRightSide ? 0x4000 : 0xC000;
    nn::math::VEC3 front;
    Func64F96C(&front, &bed, angle, s_Unknown94EF14, true);
    nn::math::VEC3 target;
    Func64F96C(&target, &front, side, PLAYER_BED_SLEEP_OFFSET, true);
    target.y = FdInfo::GetHeightOrBgHeight(target, FIELD_NAME_CURRENT);
    if (m_Model.GetAnimFrame(0) > 2.0f) {
        StepTo(&target);
        StepRotationYTo(angle);
    }
    if (m_Model.IsAnimFramePassed(17.0f, 0)) {
        BsFtrMgr::Func691D34(&target, false, m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED));
    }
    if (m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && data->unknown6 == 1) {
            DoAction(PlayerAction::LIE_TALK, NULL, false);
        } else {
            DoAction(PlayerAction::FTR_BED_SLEEP, NULL, false);
        }
    }
}

// 0x006548C8
void AcPlayer::UpdateUnknown4()
{
    // empty (in the original too)
}

// 0x006548CC
void AcPlayer::EndHide(PlayerAction::Name next, PlayerState* state)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // (a player of another console appears at the position of the next state)
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_13);
        nn::math::VEC3 position;
        state->position.GetPosition(&position);
        position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
        m_Position = position;
        m_BackupPosition = position;
        m_Unknown53C.Set(VEC3_ZERO);
        const math::Angle16Vec3 rotation = {{0}, {state->rotation}, {0}};
        m_Rotation = rotation;
        m_BackupRotation = rotation;
    }
    UpdateAppearance();
    m_Model.SetBrightness(Func1AC174(&static_cast<const nn::math::VEC3&>(m_Position)));
    m_Model.SetScale(1.0f);
    m_Brightness = 1.0f;
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
}

// 0x006549FC
void AcPlayer::EndWalk(PlayerAction::Name next, PlayerState* state)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const math::Angle16 level = {0};
    RotateXTo(level, 240);
    ResetTurn();
    if (next != PlayerAction::SLIDE && next != PlayerAction::JUMP && next != PlayerAction::TUMBLE &&
        m_Unknown978 != 0) {
        StopMove();
    }
    m_FgSitdownTimer = 10;
    m_FgSitdownUnitX = 0;
    m_FgSitdownUnitZ = 0;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !m_ActionFlags.Test(ACTION_FLAG_IS_GRASS_SOUND)) {
        // (the step of the right foot)
        m_Model.GetBonePosition(&m_RightFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_R_FOOT_3],
                                true);
        PlayStepSound(&m_RightFootPosition, false);
    }
}

// 0x00654AE4
void AcPlayer::EndSwimFast(PlayerAction::Name next, PlayerState* state)
{
    if (next == PlayerAction::SWIM_FAST || next == PlayerAction::DIVE_BEGIN) {
        return;
    }
    StopMove();
    ResetTurn();
}

// 0x00654B20
void AcPlayer::EndSlide(PlayerAction::Name next, PlayerState* state)
{
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_32);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StopMove();
        ResetTurn();
    }
}

// 0x00654B7C
void AcPlayer::EndIdle(PlayerAction::Name next, PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        HideItemName();
        {
            u16& frameCount = m_Unknown5B8;
            frameCount = 300;
        }
    }
}

// 0x00654FDC (name is ours)
void AcPlayer::UpdateModel()
{
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_8)) {
        const bool wasFinished = m_Model.IsAnimFinished(0);
        m_Model.vf_0x08();
        if (m_Model.GetAnimPlayMode(0) == g3d::FrameController::PLAY_MODE_ONETIME && !wasFinished &&
            m_Model.IsAnimFinished(0) && (Func6E6268(m_Model.m_AnimIds[0])->flags2 & HumanAnimInfo::FLAG2_SWAY_FG_AT_END)) {
            SwayFgAtPosition(&m_MapPositionF, true);
        }
    }
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_8);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CLUB_DJKK)) {
        m_Model.UpdateRhythmHeadFrame();
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_22)) {
        return;
    }
    if (!isControlled && m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        const bool isEvaluate = (m_PlayerNo ^ g_FrameCounter) & 1;
        m_Model.Update(isEvaluate, false);
        if (isEvaluate) {
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_29);
        }
    } else {
        m_Model.Update(true, true);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_29);
    }
    UpdateModelTransform(false);
    m_Model.vf_0x10();
    UpdateBonePositions();
}

// 0x00655204 (name is ours)
void AcPlayer::GetPositionInFront(nn::math::VEC3* out, const nn::math::VEC3* from, math::Angle16 angle)
{
    Func64F96C(out, from, angle, 12.0f, true);
}

// 0x0065524C (name is ours)
bool AcPlayer::IsUnknown976400Busy()
{
    if (g_pUnknown976400 != NULL && g_pUnknown976400->GetState() == 2) {
        return true;
    }
    if (g_pUnknown976400 != NULL && g_pUnknown976400->GetState() == 3) {
        return true;
    }
    return false;
}

// 0x006552A8 (name is ours)
SvPlayerOutfit* AcPlayer::GetOutfitOf(netgame::PlayerNo player)
{
    SvPlayer* sv = SvGetNetPlayer(player);
    return sv != NULL ? &sv->playerAppearance.playerOutfit : NULL;
}

// 0x0065530C (name is ours)
void AcPlayer::FadeCoffeeMusic()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && TestAndClearFlag(m_ActionFlags, ACTION_FLAG_COFFEE_MUSIC)) {
        audio::bgm::GetFieldMusic()->FadeCoffee(PLAYER_CONST_887B70);
    }
}

// 0x00655384 (name is ours)
bool AcPlayer::ChangeAction(PlayerAction::Name name, const PlayerState* state, bool unknown)
{
    if (m_CurrentAction == name) {
        return true;
    }
    return DoAction(name, state, unknown);
}

// 0x0065539C (name is ours)
bool AcPlayer::StartFtrBedStandup(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown5, u8 unknown6,
                                  u8 unknown7)
{
    PlayerState* state = GetScratchState();
    ActionFtrBedStandup* data = state->GetActionData<ActionFtrBedStandup>();
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle.value) >> 8;
    data->unknown5 = unknown5;
    data->unknown6 = unknown6;
    data->unknown7 = unknown7;
    return DoAction(PlayerAction::FTR_BED_STANDUP, state, false);
}

// 0x006553FC (name is ours)
bool AcPlayer::StartDoorEnter(u8 unknown0, const nn::math::VEC3_* position, const math::Angle16* angle, u8 unknown1,
                              u8 unknown8)
{
    PlayerState* state = GetScratchState();
    ActionDoorEnter* data = state->GetActionData<ActionDoorEnter>();
    data->unknown0 = unknown0;
    data->position.Set(nn::math::VEC3(*position));
    data->angle = static_cast<s16>(angle->value) >> 8;
    data->unknown1 = unknown1;
    data->unknown7 = 0;
    data->unknown8 = unknown8;
    return DoAction(PlayerAction::DOOR_ENTER, state, false);
}

// 0x00655474 (name is ours)
void AcPlayer::StartDiveEffects()
{
    const math::Angle16Vec3 rotate = {{0}, {m_Rotation.y.value}, {0}};
    if (m_DiveBubbleEffect.GetEmitterSet() == NULL) {
        const nn::math::VEC3* head = static_cast<const nn::math::VEC3*>(vf_0x5C());
        if (head != NULL) {
            SeadParticle::Start(&m_DiveBubbleEffect, PARTICLE_CG_PLY_DIVEBUBBLE, head, &rotate, &VEC3_ONE, true,
                                SeadParticle::GROUP_DEFAULT);
        }
    }
    if (m_DiveLeftFootEffect.GetEmitterSet() == NULL) {
        m_Model.GetBonePosition(&m_LeftFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_FOOT_3], true);
        SeadParticle::Start(&m_DiveLeftFootEffect, PARTICLE_CG_PLY_DIVEFOOT, &m_LeftFootPosition, &rotate, &VEC3_ONE,
                            true, SeadParticle::GROUP_DEFAULT);
    }
    if (m_DiveRightFootEffect.GetEmitterSet() == NULL) {
        m_Model.GetBonePosition(&m_RightFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_R_FOOT_3], true);
        SeadParticle::Start(&m_DiveRightFootEffect, PARTICLE_CG_PLY_DIVEFOOT, &m_RightFootPosition, &rotate,
                            &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT);
    }
}

// 0x006555B4 (name is ours)
void AcPlayer::UpdateSwing(f32 frame)
{
    nn::math::VEC3 front;
    nn::math::VEC3 side1;
    nn::math::VEC3 side2;
    s32 x;
    s32 z;
    if (m_Model.IsAnimFramePassed(frame, 0)) {
        GetSwingPositions(&front, &side1, &side2);
        SwayFgAtUnitOf(&front, true);
        FdInfo::ToUnit(x, z, front);
    } else if (m_Model.IsAnimFramePassed(frame + 1.0f, 0)) {
        GetSwingPositions(&side1, &front, &side2);
        SwayFgAtUnitOf(&front, true);
        FdInfo::ToUnit(x, z, front);
    } else if (m_Model.IsAnimFramePassed(frame + 2.0f, 0)) {
        GetSwingPositions(&side1, &side2, &front);
        SwayFgAtUnitOf(&front, true);
        FdInfo::ToUnit(x, z, front);
    } else {
        return;
    }
    if (fgobj::IsLargeFgAt(x, z)) {
        fgobj::SwingFgAt(x, z);
        SetUnknown870Kind1(x, z);
    }
}

// 0x00655748 (name is ours)
void AcPlayer::PutDownEffects()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
        return;
    }
    const math::Angle16Vec3 rotate = {{0}, {m_Rotation.y.value}, {0}};
    nn::math::VEC3 position;
    CalcPositionAtAngle(&position, &m_Position, m_Rotation.y, PLAYER_CONST_887AD8);
    position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
    const u32 ground = GetEffectGround(&position);
    if (ground == EFFECT_GROUND_SNOW || ground == EFFECT_GROUND_SAND || ground == EFFECT_GROUND_WET_SAND) {
        const f32 height = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
        if (m_Position.y <= height || std::fabs(height - m_Position.y) < 1.0f) {
            m_DownTrackPosition = static_cast<const nn::math::VEC3&>(m_Position);
            SeadParticle::Start(&m_DownTrackEffect, PARTICLE_CGU_PLY_DOWN_TRACK, &m_DownTrackPosition, &rotate,
                                &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT);
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        return;
    }
    CalcPositionAtAngle(&position, &m_Position, m_Rotation.y, PLAYER_CONST_887ADC);
    position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
    const GroundEffect* effect = &s_DownEffects[GetEffectGround(&position)];
    if (effect->effectId < 0) {
        return;
    }
    m_DownEffectPosition = static_cast<const nn::math::VEC3&>(m_Position);
    if (SeadParticle::Start(&m_DownEffect, effect->effectId, &m_DownEffectPosition, &rotate, &VEC3_ONE, true,
                            SeadParticle::GROUP_DEFAULT) &&
        effect->callback != NULL) {
        m_DownEffect.SetTransform(&m_DownEffectPosition, &rotate, true);
        m_DownEffect.SetPtclCallback(effect->callback, -1);
    }
}

// 0x00655B48 (name is ours)
bool AcPlayer::UpdateAfterAction()
{
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    const bool isUnknown25 = m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR);
    if (isControlled && m_CurrentAction == PlayerAction::FAINT && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_56)) {
        if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_40)) {
            nn::math::VEC3 behind;
            CalcPositionAtAngle(&behind, &m_Position, m_Rotation.y, -8.0f);
            if (!(m_Position.y + 0.5f >= FdInfo::GetHeightOrBgHeight(behind, FIELD_NAME_CURRENT))) {
                m_ActionFlags.On(ACTION_FLAG_UNKNOWN_40);
            }
        }
        if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_40)) {
            const f32 scale = CalcClampedRatio(m_Model.GetAnimFrame(0), 22.0f, 56.0f);
            m_Position.y = FdInfo::GetHeightOrBgHeight(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT) + scale * 8.0f;
        }
    }
    if (isUnknown25) {
        const SvFgName* tool =
            m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem();
        switch (tool->GetKind()) {
        case item::KIND_ROD:
        case item::KIND_END: {
            ToolBank* bank = m_Model.GetToolBank();
            nn::math::MTX34 matrix;
            m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false);
            bank->UpdateFloat(this, &matrix);
            break;
        }
        case item::KIND_SLINGSHOT:
            UpdateSlingshotShots();
            break;
        case item::KIND_WINDMILL:
            UpdateWindmillTool();
            break;
        default:
            break;
        }
        if (m_CurrentAction == PlayerAction::TUMBLE) {
            MoveTumbleEffects();
        }
    }
    UpdateModel();
    if (m_Emoticon.m_Emoticon != 0) {
        m_Emoticon.m_Effects.Update(m_Emoticon.m_pModel);
    }
    UpdateAnimEffects();
    if (isControlled) {
        TryStartExit(false);
    } else if (isUnknown25) {
        u8 isShown = 0;
        const nn::math::VEC3* position = BsShowMgr::GetShownPosition(m_PlayerNo, &isShown);
        if (isShown && position != NULL) {
            MarkShownPosition(position);
        }
    }
    m_Audio.SetPosition(&m_MapPositionF, isControlled);
    UpdatePushBody();
    m_ActionFlags.Set(ACTION_FLAG_UNKNOWN_22, m_CurrentAction != PlayerAction::HIDE &&
                                                  m_CurrentAction != PlayerAction::DOOR_EXIT_BEGIN &&
                                                  m_CurrentAction != PlayerAction::ROOM_EDIT);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        m_Unknown1524 = Func1ABA38(&static_cast<const nn::math::VEC3&>(m_Position));
    } else {
        m_Unknown1524 = 0.0f;
    }
    m_ActionFlags.Set(ACTION_FLAG_UNKNOWN_23, IsOutsideCameraView(m_Unknown1524));
    return true;
}

// 0x00655940 (name is ours)
bool AcPlayer::UpdateTumbleTimer()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        return false;
    }
    if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
        return false;
    }
    if (!m_Model.GetCapItem()->IsName(SvFgName::NAME_KING_TUT_MASK) && !IsTownState(9)) {
        return false;
    }
    if (m_Model.GetCapItem()->IsName(SvFgName::NAME_KING_TUT_MASK)) {
        // (a text for debugging that nothing shows)
        sead::FixedSafeString<32> text;
        text.format("TUMB To<%.2f> C<%d>", m_TumbleTimer * (1.0f / 30.0f), m_Unknown1552);
    }
    if (!IsDashAnim(m_Model.m_AnimIds[0])) {
        return false;
    }
    if (m_TumbleTimer == 0) {
        m_TumbleTimer = GetRandom(static_cast<s32>(PLAYER_CONST_887AD4 * 30.0f)) +
                        static_cast<u32>(PLAYER_CONST_887AD0 * 30.0f);
        return false;
    }
    if (--m_TumbleTimer != 0) {
        return false;
    }
    if (StartTumble()) {
        return true;
    }
    m_TumbleTimer = 1;
    return false;
}

// (the copy of the inline function of the header is 0x00763718)
inline bool AcPlayer::IsUnevenAhead(f32 distance, s32 angle)
{
    nn::math::VEC3 position;
    CalcPositionAtAngle(&position, &m_Position, math::Angle16::Make(m_Rotation.y.value + angle), distance);
    position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
    if (GetAttribute95E740At(position, FIELD_NAME_CURRENT) >= 0) {
        return true;
    }
    nn::math::VEC3 normal;
    FdInfo::GetNormal(&normal, position, FIELD_NAME_CURRENT);
    return !(normal.y >= 0.9f);
}

// 0x00665998 (name is ours)
bool AcPlayer::StartTumble()
{
    if (m_Unknown1552 != 0) {
        return false;
    }
    if (IsUnevenAhead(0.0f, 0) || IsUnevenAhead(8.0f, 0) || IsUnevenAhead(FdInfo::UNIT_WORLD_SIZE_HALF_ZF, 0) ||
        IsUnevenAhead(8.0f, 0x1000) || IsUnevenAhead(FdInfo::UNIT_WORLD_SIZE_HALF_ZF, 0x1000) ||
        IsUnevenAhead(8.0f, -0x1000) || IsUnevenAhead(FdInfo::UNIT_WORLD_SIZE_HALF_ZF, -0x1000) ||
        IsUnevenAhead(FdInfo::UNIT_WORLD_SIZE_ZF, 0) || IsUnevenAhead(FdInfo::UNIT_WORLD_SIZE_ZF * 1.5f, 0) ||
        IsUnevenAhead(FdInfo::UNIT_WORLD_SIZE_ZF * 2.5f, 0) || IsUnevenAhead(FdInfo::UNIT_WORLD_SIZE_ZF * 3.0f, 0)) {
        return false;
    }
    const f32 distance = FdInfo::UNIT_WORLD_SIZE_XF * 0.75f;
    for (u32 i = 0; i < 3; i++) {
        nn::math::VEC3 position;
        CalcPositionAtAngle(&position, &m_Position, math::Angle16::Make(m_Rotation.y.value + s_TumbleCheckAngles[i]), distance);
        if (FdInfo::IsPart95E93ENonZero(position, FIELD_NAME_CURRENT)) {
            return false;
        }
    }
    nn::math::VEC3 crossing;
    if (GetStructureUnitPosition(&crossing, STRUCTURE_RAILROAD_CROSSING_ARMS)) {
        s32 crossingX;
        s32 crossingZ;
        Func307340(&crossingX, &crossingZ, &crossing);
        s32 x;
        s32 z;
        Func307340(&x, &z, static_cast<const nn::math::VEC3*>(&m_Position));
        if (crossingX == x && crossingZ == z) {
            return false;
        }
    }
    DoAction(PlayerAction::TUMBLE, NULL, false);
    return true;
}

// 0x00654C48 (name is ours)
void AcPlayer::StartEmoticon(u8 emoticon)
{
    m_Emoticon.Start(emoticon, HumanAnimName::NML_WAIT_1);
    m_Model.PlayToolAnim(m_Model.m_Outfit.GetHeldItem(), false, false, 8.0f, true, false, false);
    m_Unknown5BA[0] = EmoticonAction::s_Infos[emoticon < EmoticonAction::EMOTICON_NUM ? emoticon : 0].unknown8;
    m_Unknown1554 = emoticon;
    m_Unknown1556 = 0;
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_30);
}

// 0x00654CEC (name is ours)
void AcPlayer::EndRemoteAction(f32 frame)
{
    PlayNmlWaitAnim(frame);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
}

// 0x00654D08 (name is ours)
void AcPlayer::PlayStepSound(const nn::math::VEC3* position, bool unknown)
{
    if (TestByteBit(m_UtlFlags, 5)) { // UTL_FLAG_FINALIZING
        return;
    }
    const u32 ground = Func6C7B38(position);
    if (ground == static_cast<u32>(-1)) {
        return;
    }
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    const f32 maxSpeed = GetStepSoundMaxSpeed();
    f32 speed = m_Speed;
    if (speed == 0.0f) {
        speed = m_BaseMoveDistance;
    }
    if (speed > maxSpeed) {
        speed = maxSpeed;
    }
    m_Audio.Walk(speed, ground, Func6C92FC(x, z));
    m_ActionFlags.On(ACTION_FLAG_IS_GRASS_SOUND);
}

// 0x00654DB4 (name is ours)
void AcPlayer::PlayJumpSoundAt(u8 attribute)
{
    if (m_UtlFlags & UTL_FLAG_FINALIZING) {
        return;
    }
    if (attribute != FIELD_ATTRIBUTE_NUM) {
        const s32 walkSound = GetAttributeWalkSound(static_cast<FieldAttribute>(attribute));
        if (walkSound < 0) {
            return;
        }
        PlayJumpSound(walkSound, 0xFF);
    } else {
        const u32 walkSound = Func6C7B38(&m_Position);
        if (walkSound == static_cast<u32>(-1)) {
            return;
        }
        PlayJumpSound(walkSound, Func6C92FC(m_MapPosition.x, m_MapPosition.z));
    }
}

// 0x00654E7C (name is ours)
void AcPlayer::PlayJumpSound(u32 walkSound, u32 groundValue)
{
    if (m_UtlFlags & UTL_FLAG_FINALIZING) {
        return;
    }
    m_Audio.Jump(walkSound, groundValue);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_17);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_18);
    SwayFgAtPosition(&m_MapPositionF, true);
}

// 0x00654EC8 (name is ours)
void AcPlayer::PlayLandSoundAt(u8 attribute)
{
    if (m_UtlFlags & UTL_FLAG_FINALIZING) {
        return;
    }
    if (attribute != FIELD_ATTRIBUTE_NUM) {
        const s32 walkSound = GetAttributeWalkSound(static_cast<FieldAttribute>(attribute));
        if (walkSound < 0) {
            return;
        }
        PlayLandSound(walkSound, 0xFF);
    } else {
        const u32 walkSound = Func6C7B38(&m_Position);
        if (walkSound == static_cast<u32>(-1)) {
            return;
        }
        PlayLandSound(walkSound, Func6C92FC(m_MapPosition.x, m_MapPosition.z));
    }
}

// 0x00654F90 (name is ours)
void AcPlayer::PlayLandSound(u32 walkSound, u32 groundValue)
{
    if (m_UtlFlags & UTL_FLAG_FINALIZING) {
        return;
    }
    m_Audio.Land(walkSound, groundValue);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_17);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_18);
    SwayFgAtPosition(&m_MapPositionF, true);
}

// 0x00655E90
void AcPlayer::UpdateAxeMiss()
{
    if (IsRemoteActionDone()) {
        return;
    }
    Func65234C();
    if (m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            StartIdleOrRetrieveTool(8.0f, false);
            return;
        }
        PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        return;
    }
    if (m_Model.IsAnimFramePassed(7.0f, 0)) {
        PlaySe(SE_ACT_AXE_SWING, false);
        SwayFgAtPosition(&m_MapPositionF, true);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        TurnToward(NULL);
    }
}

// 0x00655F9C
void AcPlayer::UpdateFtrBedStandup()
{
    ActionFtrBedStandup* data = m_State.GetActionData<ActionFtrBedStandup>();
    const bool isUnknown7 = data->unknown7 != 0;
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, m_UnknownCC0);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    nn::math::VEC3 bed;
    data->position.GetPositionOnUnit(&bed);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    const bool isRightSide = data->unknown5 != 0;
    const bool isUnknown6Zero = data->unknown6 == 0;
    const bool isUnknown6One = data->unknown6 == 1;
    const f32 landFrame = frameSize - 8.0f;
    const f32 endFrame = landFrame - 2.0f;
    if ((m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_3) || m_Model.m_AnimIds[0] == HumanAnimName::PITFALL_FALL_2B ||
         m_Model.m_AnimIds[0] == HumanAnimName::PITFALL_FALL_2) &&
        !m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        SyncWithState(NULL, false, false);
        return;
    }
    nn::math::VEC3 position;
    math::Angle16 sideAngle;
    sideAngle.value = 0;
    GetBedSidePosition(&position, &sideAngle, &bed, angle, isRightSide);
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, position);
    if (m_Model.GetAnimFrame(0) >= PLAYER_CONST_887A8C) {
        StepTo(&position);
        StepRotationYTo(angle);
    }
    if (m_Model.IsAnimFramePassed(0.0f, 0)) {
        BsFtrMgr::Func692088(&static_cast<const nn::math::VEC3&>(m_Position), false, m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED));
    }
    if (m_Model.GetAnimFrame(0) >= 16.0f) {
        m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    }
    if (isUnknown6Zero) {
        if (m_Model.IsAnimFramePassed(endFrame, 0)) {
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                StartFallInHole(x, z, true);
                return;
            }
            SvFgName tool = *GetHeldTool();
            const item::ParamKind kind = GetItemParamKind(&tool);
            const u32 anim = kind == item::PARAM_KIND_MEGAPHONE || kind == item::PARAM_KIND_WATERING_CAN ||
                                     kind == item::PARAM_KIND_TOY_HAMMER
                                 ? HumanAnimName::PITFALL_FALL_2B
                                                                  : HumanAnimName::PITFALL_FALL_2;
            PlayAnim(anim, 2.0f, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, 15);
            m_Position = position;
            m_Rotation.y = sideAngle;
            return;
        }
    } else if (m_Model.IsAnimFramePassed(landFrame, 0)) {
        PlayLandSoundAt(255);
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayNmlWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        m_Position = position;
        m_Rotation.y = sideAngle;
        return;
    }
    PlayNmlWaitAnim(0.0f);
    if (isUnknown7) {
        DoAction(PlayerAction::TALK, NULL, false);
    } else if (isUnknown6One) {
        StartFallInHole(x, z, true);
    } else {
        StartIdleOrRetrieveTool(8.0f, false);
    }
}

// 0x0065634C
void AcPlayer::UpdateDiveBegin()
{
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::SWIM_DOWN_1);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    const f32 fadeFrame = frameSize * 0.3f;
    const f32 frame = m_Model.GetAnimFrame(0);
    const f32 splashFrame = PLAYER_CONST_887A40;
    MoveHeightTo(0.0f);
    m_Speed -= m_UnknownB28;
    if (m_Speed < 0.0f) {
        m_Speed = 0.0f;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && frame <= 20.0f && TryStartJellySting()) {
        return;
    }
    if (m_Model.IsAnimFramePassed(splashFrame, 0) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        const nn::math::VEC3* head = static_cast<const nn::math::VEC3*>(vf_0x5C());
        if (head != NULL) {
            nn::math::VEC3 position = *head;
            GetPositionTo(position, m_Rotation.y, PLAYER_CONST_887A44, true);
            position.y = FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT);
            m_ParticleAC8.Release();
            if (SeadParticle::Start(&m_ParticleAC8, PARTICLE_CG_PLY_SWIMDOWNSPLASH, &position, &ANGLE16_VEC3_ZERO,
                                    &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT)) {
                m_ParticleAC8.SetPtclCallback(SlideWaterLandCallback, -1);
            }
        }
    }
    const f32 endFrame = frameSize - PLAYER_CONST_8879AC - 1.0f;
    if (m_Model.IsAnimFramePassed(endFrame, 0)) {
        CreateDiveShadow();
    } else if (frame >= endFrame) {
        UpdateDiveShadow((frame - endFrame) / (frameSize - endFrame));
    }
    const s16 step = static_cast<s16>(PLAYER_CONST_8879B8 >> 1);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (m_Stamps[2].unknown10[3] != 0 && m_Stamps[2].stamp.position.z != 0.0f) {
            TurnYTo(m_Stamps[2].stamp.unknownC, step);
            UpdateRotationY();
        } else {
            m_TargetRotationY = m_Rotation.y.value;
        }
    } else {
        const math::Angle16 rotation = {m_State.rotation};
        TurnYTo(rotation, step);
        UpdateRotationY();
    }
    if (frame > fadeFrame) {
        m_Model.FadeBrightness(0.0f, static_cast<s32>(frameSize - frame));
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Model.IsAnimFinished(0)) {
        DoAction(PlayerAction::DIVE, NULL, false);
    }
}

// 0x00656678
void AcPlayer::UpdateDoorEnter()
{
    ActionDoorEnter* data = m_State.GetActionData<ActionDoorEnter>();
    u32 kind = data->unknown0;
    if (kind >= 7) {
        kind = 0;
    }
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    const bool isUnknown8 = data->unknown8 != 0;
    const bool isUnknown7 = data->unknown7 != 0;
    const bool isKind6 = kind == 6;
    if (m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        if (isUnknown8) {
            NotifyNearestStrc(&position);
        }
    }
    if (m_Unknown1518 != 0) {
        m_Unknown1518 = m_Unknown1518 >= 1 ? m_Unknown1518 - 1 : 0;
    }
    if (kind != 4 && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_1)) {
        m_Model.SetBrightness(GetDoorEnterBrightness(kind, isUnknown7, m_Model.GetAnimFrame(0)));
    }
    if (m_Unknown1518 != 0) {
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_65)) {
                WalkTo(&position, &angle, WALK_KIND_RUN_FAST, 0.0f, 0);
            } else {
                StepTo(&position);
                m_Position.y = FdInfo::GetHeightOrBgHeight(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
                StepRotationYTo(angle);
            }
        }
    } else {
        StepTo(&position);
        m_Position.y = FdInfo::GetHeightOrBgHeight(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
        StepRotationYTo(angle);
        if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_1)) {
            m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_1);
            const u32 anim = isUnknown7 ? static_cast<u32>(HumanAnimName::DOOR_IN_2) : s_DoorEnterAnims[kind];
            PlayAnim(anim, 0.0f, 0, 1.0f, 0, PLAYER_CONST_8879C0, GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
        } else if (m_Model.IsAnimFinished(0)) {
            if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                PlayerUpdateStateAt(m_PlayerNo, stage::GetCurrent(), &m_Position, m_Rotation.y.value, PlayerAction::HIDE);
            }
            DoAction(PlayerAction::HIDE, NULL, false);
        } else if (isKind6) {
            m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
            const f32 frame = m_Model.GetAnimFrame(0);
            if (frame < 3.0f) {
                m_Unknown858 = 1.0f;
            } else {
                m_Unknown858 = CalcClampedRatio(frame, 19.0f, 3.0f);
            }
            if (m_Unknown858 == 0.0f) {
                m_Unknown858 = 0.01f;
            }
        }
    }
    m_Unknown85C = m_Position.y;
}

// 0x006569C0
void AcPlayer::UpdatePickUpMain()
{
    ActionPickUpMain* data = m_State.GetActionData<ActionPickUpMain>();
    SvFgNameWord item(&data->item);
    const f32 frame = m_Model.GetAnimFrame(0);
    const s32 x = data->x;
    const s32 z = data->z;
    const u8 layer = data->layer;
    nn::math::VEC3 target;
    data->position.GetPosition(&target);
    Func65234C();
    TurnTo(m_Unknown9A8, 9, 4096, 256);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StepTo(&target);
    }
    if (IsRemoteActionDone()) {
        return;
    }
    const ItemMoveFrames* frames = &s_PickUpFrames[layer];
    MoveItemToHand(&m_PickUpItemPosition, item, frames, frame, GetShowItemOffset(), &VEC3_ZERO, 1);
    if (m_Model.IsAnimFramePassed(frames->moveBegin, 0)) {
        PlayPickUpSound(x, z, layer, false);
        PutIntoOwnPockets(&item);
        ProcessPickUpPlace();
    }
    if (m_Model.IsAnimFramePassed(20.0f, 0)) {
        PlaySe(SE_ACT_ITEM_CMN_PUT_IN, false);
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        return;
    }
    if (data->unknown7 != 2) {
        StartIdleOrRetrieveTool(8.0f, false);
        return;
    }
    PlayerState* state = GetScratchState();
    ActionPutAwayFail* fail = state->GetActionData<ActionPutAwayFail>();
    fail->message = SYS_PLAYER_POCKETS_FULL_SWAP;
    memcpy(&fail->item, &item, sizeof(fail->item));
    fail->mode = 1;
    fail->position.Set(VEC3_ZERO);
    DoAction(PlayerAction::PUT_AWAY_FAIL, state, false);
}

namespace {

// marks the unit of the object at the float (name is ours)
inline void MarkFloatTarget(AcPlayer* player, ToolBank* bank)
{
    nn::math::VEC3 position = player->GetFloatTargetPosition();
    bank->SetHookedTarget(&position);
    s32 x, z;
    FdInfo::ToUnit(x, z, position);
    g_PlayerWork.stage.unitMarks[0].SetUnit(x, z);
}

} // namespace

// 0x00656C4C
// (ROD_FALL is the fight with a hooked fish: UpdateRodWait starts it instead of ROD_OUT when the fish at the float bites
// and is hooked (TryHookFish, AcFsFdShadow::Hook); it ends with ROD_CATCH when the fish is landed (TryLandFish))
void AcPlayer::UpdateRodFall()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ToolBank* bank = m_Model.GetToolBank();
        if (bank == NULL) {
            return;
        }
        if (!IsFloatHooked()) {
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionPosition>()->Set(bank->m_FloatPosition);
            DoAction(PlayerAction::ROD_CATCH_FALL, state, false);
            return;
        }
        MarkFloatTarget(this, bank);
        if (TryLandFish()) {
            SvFgName item = bank->m_FloatHandle.GetItem();
            PlayerState* state = GetScratchState();
            ActionRodCatch* data = state->GetActionData<ActionRodCatch>();
            data->position.Set(bank->m_FloatPosition);
            memcpy(&data->item, &item, sizeof(data->item));
            DoAction(PlayerAction::ROD_CATCH, state, false);
        }
        return;
    }

    ToolBank* bank = m_Model.GetToolBank();
    if (bank != NULL && IsFloatHooked()) {
        MarkFloatTarget(this, bank);
    }
    ChasePosition(NULL, 0.2f);
    TurnToward(NULL);
}

// 0x00656EFC
void AcPlayer::UpdateTumble()
{
    const u16 anim = m_Model.m_AnimIds[0];
    SvFgName tool = *GetHeldTool();
    const item::ParamKind toolKind = GetItemParamKind(&tool);
    const item::Kind kind = tool.GetKind();
    if (IsRemoteActionDone()) {
        return;
    }
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_85);
    Func65234C();
    if (anim != HumanAnimName::TUMBLE_DOWN_A_1 && anim != HumanAnimName::TUMBLE_DOWN_B_1 &&
        anim != HumanAnimName::TUMBLE_DOWN_C_1) {
        // getting up
        if (!m_Model.IsAnimFinished(0)) {
            if (m_Model.IsAnimFramePassed(21.0f, 0)) {
                PlaySe(SE_ACT_TUMBLE_UP, false);
                SwayFgAtPosition(&m_MapPositionF, true);
            }
            return;
        }
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            StopMove();
        }
        ResetUnknown84C();
        if (m_ActionFlags.Test(ACTION_FLAG_TUMBLE_BALLOON_RELEASED)) {
            // the player looks after the balloon until it is gone, at least for the frames of the timer
            ToolBank* bank = m_Model.GetToolBank();
            bool isGone = false;
            if (bank != NULL) {
                nn::math::VEC3 position;
                if (bank->GetModelPosition(&position, true)) {
                    m_Model.m_HeadCtrl.SetTarget(&position, 20, HumanModel::s_HeadDivisors[0],
                                                 HumanModel::s_HeadDivisors[1]);
                }
                isGone = bank->IsBalloonGone();
            }
            if (!isGone && m_Unknown5BA[3] != 0) {
                ToolBank::CountDown(&m_Unknown5BA[3]);
                return;
            }
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                StartIdleOrRetrieveTool(8.0f, false);
            } else {
                PlayNmlWaitAnim(GetPlayerConst887C4C());
                m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
            }
            m_ActionFlags.Clear(ACTION_FLAG_TUMBLE_BALLOON_RELEASED);
            return;
        }
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            StartIdleOrRetrieveTool(8.0f, false);
        } else {
            PlayNmlWaitAnim(GetPlayerConst887C4C());
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        }
        return;
    }

    // falling down
    if (m_Model.GetAnimFrame(0) >= 7.0f) {
        SetTargetSpeed(0.0f, PLAYER_CONST_88789C * 2.0f * PLAYER_CONST_887880);
        UpdateSpeed();
    }
    if (m_Model.IsAnimFramePassed(0.0f, 0)) {
        PlaySe(SE_ACT_TUMBLE, true);
    }
    if (m_Model.IsAnimFramePassed(9.0f, 0)) {
        PutDownEffects();
    }
    UpdateSwing(9.0f);
    switch (toolKind) {
    case item::PARAM_KIND_BALLOON:
        // the balloon flies away
        if (m_Model.IsAnimFramePassed(11.0f, 0)) {
            ToolBank* bank = m_Model.GetToolBank();
            if (bank != NULL && bank->ReleaseBalloon(&m_Rotation.y)) {
                m_Model.StopToolAnim(6.0f);
                m_ActionFlags.On(ACTION_FLAG_TUMBLE_BALLOON_RELEASED);
                m_Unknown5BA[3] = 60;
                PlaySe(SE_ACT_BALLOON_FREE, false);
            }
        }
        break;
    case item::PARAM_KIND_DRINK:
        // the drink is spilled
        if (m_Model.IsAnimFramePassed(PLAYER_CONST_887B5C, 0)) {
            m_SpillPosition = GetToolEffectPosition(NULL);
            const math::Angle16Vec3 rotate = {0, m_Rotation.y, 0};
            SeadParticle::Start(&m_SpillEffect, PARTICLE_CGU_ITM_COFFEE, &m_SpillPosition, &rotate, &VEC3_ONE, true, 0);
            m_SpillEffect.SetPtclCallback(SpillLandCallback, -1);
            if (kind == item::KIND_COFFEE) {
                m_SpillEffect.SetColor(0.4f, 0.24f, 0.0f);
            } else {
                m_SpillEffect.SetColor(1.0f, 0.77f, 0.23f);
            }
            PlaySe(SE_ACT_TAKEOUT_SPILL, true);
        }
        if (m_Model.IsAnimFramePassed(10.0f, 0)) {
            PlayToolBankAnim(HumanAnimName::TS_TAKEOUTCOFFEE_TUMBLE_1, 0, 0.0f, 1.0f, 0.0f);
        }
        if (m_Model.IsAnimFinished(0)) {
            m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
            ApplyAppearance();
        }
        break;
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    StopMove();
    u32 upAnim;
    switch (toolKind) {
    case item::PARAM_KIND_AXE:
    case item::PARAM_KIND_SHOVEL:
        upAnim = HumanAnimName::TUMBLE_UP_A_1;
        break;
    case item::PARAM_KIND_FISHING_ROD:
    case item::PARAM_KIND_NET:
    case item::PARAM_KIND_UMBRELLA:
        upAnim = HumanAnimName::TUMBLE_UP_B_1;
        break;
    case item::PARAM_KIND_BAG:
        upAnim = HumanAnimName::ANIM_EC;
        break;
    default:
        upAnim = HumanAnimName::TUMBLE_UP_C_1;
        break;
    }
    PlayAnim(upAnim, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
}

// 0x006575A0
void AcPlayer::EndFtrBedLiedown(PlayerAction::Name next, PlayerState* state)
{
    // the player stands at the side of the bed (as UpdateFtrBedLiedown)
    ActionFtrBedLiedown* data = m_State.GetActionData<ActionFtrBedLiedown>();
    const bool isRightSide = data->unknown5 != 0;
    nn::math::VEC3 bed;
    data->position.GetPositionOnUnit(&bed);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    math::Angle16 side = angle;
    side.value += isRightSide ? 0x4000 : 0xC000;
    nn::math::VEC3 front;
    Func64F96C(&front, &bed, angle, s_Unknown94EF14, true);
    nn::math::VEC3 position;
    Func64F96C(&position, &front, side, PLAYER_BED_SLEEP_OFFSET, true);
    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    m_Position = position;
    m_BackupPosition = position;
    m_Unknown53C.Set(VEC3_ZERO);
    const math::Angle16Vec3 rotation = {{0}, side, {0}};
    m_Rotation = rotation;
    m_BackupRotation = rotation;
    ClearRootTranslation();
}

// 0x006576DC
void AcPlayer::EndUnknown4(PlayerAction::Name next, PlayerState* state)
{
    m_Position.y =
        FdInfo::GetHeightOrBgHeight(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
}

// 0x00657814
void AcPlayer::PlayPutAwayAnim()
{
    if (m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        if (m_Model.GetAnimPlayMode(0) != 1) {
            PlayAnim(HumanAnimName::SWIM_GET_WAIT_1, 0.0f, 1, 1.0f, 0, 7.0f, PLAYER_CONST_887C50,
                       PLAYER_CONST_887C50, 1);
        } else {
            PlayAnim(HumanAnimName::SWIM_GET_WAIT_1, m_Model.GetAnimFrame(0), 1, 1.0f, 0, 2.0f,
                       PLAYER_CONST_887C50, PLAYER_CONST_887C50, 1);
        }
    }
    PlayAnim(HumanAnimName::PUTAWAY_WAIT_1, 0.0f, 1, 1.0f, 0, PLAYER_CONST_887C4C, PLAYER_CONST_887C50,
               PLAYER_CONST_887C50, 1);
}

// 0x00657934
void AcPlayer::PlaySitWaitAnim(f32 morphFrames)
{
    const u32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    const f32 frame = anim == HumanAnimName::CHAIR_SLEEP_WAIT_1 ? m_Model.GetAnimFrame(slot) : 0.0f;
    PlayAnim(HumanAnimName::CHAIR_SITDOWN_WAIT_1, frame, 1, 1.0f, 0, morphFrames, morphFrames, morphFrames, 1);
}

// 0x006579B4
void AcPlayer::OnCatchJunk(const SvFgName& item)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || IsDreamNetgame() || !PlayerIsOwnSaveValid()) {
        return;
    }
    SvPlayer* player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return;
    }
    AddPermitPoint(player);
    if (IsNetPlayerSaveValid(static_cast<netgame::PlayerNo>(m_PlayerNo))) {
        player->AddInitiativeProgress(SvInitiative::ClearWater, 1);
    }
    GetCensus()->AddJunkCatch(item::GetIndex(item), 1);
}

// 0x00657A4C
void AcPlayer::OnCatchFish(const SvFgName& fish)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || IsDreamNetgame() || IsCurrentTour(isfactory::TOUR_TYPE_FISHING, TourData::TOUR_ANY)) {
        return;
    }
    UnlockItem(&fish);
    SvAddActivity(SV_ACTIVITY_FISH_CAUGHT, 1);
    AddBadgeValue(SV_BADGE_VALUE_FISH, 1);
    UpdateCaughtFishSize(fish);
    SvCensus* census = GetCensus();
    census->AddFishCaught(1);
    census->AddFishCatch(item::GetIndex(fish), 1);
    if (Func309C6C(0, time::GetCurrentDate())) {
        // the day of the fishing tourney: the fish of the tourney (or any)
        const SvFgName* target = &GetGardenPlus()->data.townData.unk_0x1C7A8.fishingConvention.targetFish;
        if (target->IsEmpty() || Func2FE704(target, &fish)) {
            census->AddTourneyFishCaught(1);
        }
    }
    SvPlayerInitiative* initiative = GetInitiativeOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (initiative == NULL) {
        return;
    }
    initiative->AddProgress(SvInitiative::ReelEm, 1);
    switch (fish.GetFgNameId()) {
    case SvFgName::NAME_KOI:
        initiative->AddProgress(SvInitiative::Koi, 1);
        break;
    case SvFgName::NAME_SOFT_SHELLED_TURTLE:
        initiative->AddProgress(SvInitiative::SoftShelledTurtle, 1);
        break;
    case SvFgName::NAME_GIANT_SNAKEHEAD:
        initiative->AddProgress(SvInitiative::GiantSnakehead, 1);
        break;
    case SvFgName::NAME_PIKE:
        initiative->AddProgress(SvInitiative::Pike, 1);
        break;
    case SvFgName::NAME_STRINGFISH:
        initiative->AddProgress(SvInitiative::Stringfish, 1);
        break;
    case SvFgName::NAME_SALMON:
        initiative->AddProgress(SvInitiative::Salmon, 1);
        break;
    case SvFgName::NAME_KING_SALMON:
        initiative->AddProgress(SvInitiative::KingSalmon, 1);
        break;
    case SvFgName::NAME_MITTEN_CRAB:
        initiative->AddProgress(SvInitiative::MittenCrab, 1);
        break;
    case SvFgName::NAME_NIBBLE_FISH:
        initiative->AddProgress(SvInitiative::NibbleFish, 1);
        break;
    case SvFgName::NAME_DORADO:
        initiative->AddProgress(SvInitiative::Dorado, 1);
        break;
    case SvFgName::NAME_SADDLED_BICHIR:
        initiative->AddProgress(SvInitiative::SaddledBichir, 1);
        break;
    case SvFgName::NAME_NAPOLEONFISH:
        initiative->AddProgress(SvInitiative::Napoleonfish, 1);
        break;
    case SvFgName::NAME_MORAY_EEL:
        initiative->AddProgress(SvInitiative::MorayEel, 1);
        break;
    case SvFgName::NAME_TUNA:
        initiative->AddProgress(SvInitiative::Tuna, 1);
        break;
    case SvFgName::NAME_BLUE_MARLIN:
        initiative->AddProgress(SvInitiative::BlueMarlin, 1);
        break;
    case SvFgName::NAME_OCEAN_SUNFISH:
        initiative->AddProgress(SvInitiative::OceanSunfish, 1);
        break;
    case SvFgName::NAME_HAMMERHEAD_SHARK:
    case SvFgName::NAME_SHARK:
    case SvFgName::NAME_SAW_SHARK:
    case SvFgName::NAME_WHALE_SHARK:
        initiative->AddProgress(SvInitiative::Shark, 1);
        break;
    case SvFgName::NAME_OARFISH:
        initiative->AddProgress(SvInitiative::Oarfish, 1);
        break;
    case SvFgName::NAME_COELACANTH:
        initiative->AddProgress(SvInitiative::Coelacanth, 1);
        break;
    }
}

// 0x0065E5BC (name after the address)
bool AcPlayer::Func65E5BC()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return false;
    }
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_31);
    return true;
}

// 0x0067086C (name is ours)
bool AcPlayer::StartCrackerSetoff(u8 isTalk)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionCrackerSetoff>()->isTalk = isTalk;
    return DoAction(PlayerAction::CRACKER_SETOFF, state, false);
}

// 0x00670898 (name is ours)
bool AcPlayer::StartRoomEditBegin()
{
    return DoAction(PlayerAction::ROOM_EDIT_BEGIN);
}

// 0x0067C7CC (name is ours)
bool AcPlayer::SetHeadTarget(const nn::math::VEC3* target, u32 frames, s16 divisor, s16 returnDivisor)
{
    const PlayerActionInfo* info = GetActionInfo();
    if (info == NULL) {
        return false;
    }
    if (!info->canTurnHead) {
        return false;
    }
    m_Model.m_HeadCtrl.SetTarget(target, frames, divisor, returnDivisor);
    return true;
}

// 0x0065E5E4 (name is ours; the insect counterpart of OnCatchFish)
void AcPlayer::OnCatchInsect(const SvFgName& insect)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || IsDreamNetgame() || IsCurrentTour(isfactory::TOUR_TYPE_INSECT_CATCHING, TourData::TOUR_ANY)) {
        return;
    }
    UnlockItem(insect);
    SvAddActivity(SV_ACTIVITY_INSECT_CAUGHT, 1);
    AddBadgeValue(SV_BADGE_VALUE_INSECTS, 1);
    UpdateCaughtInsectSize(insect);
    SvCensus* census = GetCensus();
    census->AddBugsCaught(1);
    census->AddInsectCatch(item::GetIndex(insect), 1);
    if (Func309C6C(12, time::GetCurrentDate())) {
        // the day of the Bug-Off
        census->AddTourneyInsectCaught(1);
    }
    SvPlayerInitiative* initiative = GetInitiativeOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (initiative == NULL) {
        return;
    }
    initiative->AddProgress(SvInitiative::BugBoss, 1);
    switch (insect.GetFgNameId()) {
    case SvFgName::NAME_CICADA_SHELL:
        initiative->AddProgress(SvInitiative::CicadaResearch, 1);
        break;
    case SvFgName::NAME_BEE:
        initiative->AddProgress(SvInitiative::Beekeeper, 1);
        break;
    case SvFgName::NAME_MOLE_CRICKET:
        initiative->AddProgress(SvInitiative::MoleCricket, 1);
        break;
    case SvFgName::NAME_BANDED_DRAGONFLY:
        initiative->AddProgress(SvInitiative::BandedDragonfly, 1);
        break;
    case SvFgName::NAME_PETALTAIL_DRAGONFLY:
        initiative->AddProgress(SvInitiative::PetaltailDragonfly, 1);
        break;
    case SvFgName::NAME_TARANTULA:
        initiative->AddProgress(SvInitiative::Tarantula, 1);
        break;
    case SvFgName::NAME_SCORPION:
        initiative->AddProgress(SvInitiative::Scorpion, 1);
        break;
    case SvFgName::NAME_WALKING_LEAF:
        initiative->AddProgress(SvInitiative::WalkingLeaf, 1);
        break;
    case SvFgName::NAME_TIGER_BEETLE:
        initiative->AddProgress(SvInitiative::TigerBeetle, 1);
        break;
    case SvFgName::NAME_ORCHID_MANTIS:
        initiative->AddProgress(SvInitiative::OrchidMantis, 1);
        break;
    case SvFgName::NAME_BIRDWING_BUTTERFLY:
        initiative->AddProgress(SvInitiative::BirdwingButterfly, 1);
        break;
    case SvFgName::NAME_DIVING_BEETLE:
        initiative->AddProgress(SvInitiative::DivingBeetle, 1);
        break;
    case SvFgName::NAME_HORNED_ATLAS:
    case SvFgName::NAME_HORNED_ELEPHANT:
    case SvFgName::NAME_HORNED_HERCULES:
        initiative->AddProgress(SvInitiative::HQHornedBeetle, 1);
        break;
    case SvFgName::NAME_RAINBOW_STAG:
    case SvFgName::NAME_CYCLOMMATUS_STAG:
    case SvFgName::NAME_GOLDEN_STAG:
        initiative->AddProgress(SvInitiative::HQStagBeetle, 1);
        break;
    }
}

// 0x0065E918 (name is ours)
bool AcPlayer::UpdateEmoticonFrame(u32 kind, bool canEnd)
{
    if (m_Unknown1554 == EmoticonAction::EMOTICON_UNKNOWN_30 && m_Unknown1556 >= 7) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
    }
    const u16 anim = m_Model.m_AnimIds[m_Model.IsArmAnimPlaying()];
    if (canEnd && m_Unknown5BA[0] == 0) {
        return true;
    }
    m_Unknown1556++;
    m_Emoticon.Update();
    ToolBank::CountDown(&m_Unknown5BA[0]);
    if (m_Model.m_AnimIds[m_Model.IsArmAnimPlaying()] != anim) {
        m_Model.PlayToolAnim(m_Model.m_Outfit.GetHeldItem(), false, false, 8.0f, true, false, false);
    }
    return false;
}

// 0x0065EB90 (name is ours)
bool AcPlayer::InterruptAction()
{
    const PlayerActionInfo* info = m_CurrentAction < PLAYER_ACTION_NUM ? GetPlayerActionInfo(m_CurrentAction) : NULL;
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_7);
    if (info != NULL) {
        const u8 action = info->interruptAction;
        if (action < PLAYER_ACTION_NUM && action != 0) {
            if (action != PlayerAction::IDLE) {
                DoAction(static_cast<PlayerAction::Name>(action), NULL, false);
            } else {
                StartIdle(GetInterruptIdleFrame());
            }
        }
    }
    return true;
}

// 0x0067AF50 (name is ours)
f32 AcPlayer::GetInterruptIdleFrame()
{
    return 8.0f;
}

// 0x0065EC18 (name is ours)
bool AcPlayer::StartChestOpen(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown)
{
    PlayerState* state = GetScratchState();
    ActionChestOpen* data = state->GetActionData<ActionChestOpen>();
    data->position.Set(*position);
    SetActionAngle(data->angle, data->unknown0, angle, unknown);
    return DoAction(PlayerAction::CHEST_OPEN, state, false);
}

// 0x0065EC68 (name is ours)
bool AcPlayer::StartUnknown227(u8 unknown)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionUnknown227>()->unknown0 = unknown;
    return DoAction(PlayerAction::UNKNOWN_227, state, false);
}

// 0x0065EC94 (name is ours)
bool AcPlayer::StartDoorKnock(const nn::math::VEC3* position, const math::Angle16* angle, u32 isTalk, s32 sound,
                              u32 enterUnknown1)
{
    PlayerState* state = GetScratchState();
    ActionDoorKnock* data = state->GetActionData<ActionDoorKnock>();
    data->sound = sound;
    data->isTalk = isTalk;
    data->enterUnknown1 = enterUnknown1;
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle->value) >> 8;
    return DoAction(PlayerAction::DOOR_KNOCK, state, false);
}

// 0x0065ED10 (name is ours)
bool AcPlayer::StartFtrTurn(u8 unknown)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionFtrTurn>()->unknown0 = unknown;
    return DoAction(PlayerAction::FTR_TURN, state, false);
}

// 0x0065ED3C (name is ours)
bool AcPlayer::StartTrainWalkBegin(u8 unknown)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionTrainWalkBegin>()->unknown0 = unknown;
    return DoAction(PlayerAction::TRAIN_WALK_BEGIN, state, false);
}

// 0x0065ED68 (name is ours)
bool AcPlayer::StartPostClose(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown)
{
    PlayerState* state = GetScratchState();
    ActionPostClose* data = GetScratchState()->GetActionData<ActionPostClose>();
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle.value) >> 8;
    state->GetActionData<ActionPostClose>()->unknown5 = unknown;
    return DoAction(PlayerAction::POST_CLOSE, state, false);
}

// 0x0065EDB8 (name is ours)
bool AcPlayer::StartScoopFillHole(s8 x, s8 z, u8 unknown3, bool isBury, u8 unknown8)
{
    PlayerState* state = GetScratchState();
    ActionScoopFillHole* data = state->GetActionData<ActionScoopFillHole>();
    data->x = x;
    data->z = z;
    data->isBury = isBury;
    data->unknown3 = unknown3;
    data->unknown8 = unknown8;
    if (isBury) {
        if (!DoAction(PlayerAction::BURY_ITEM, state, false)) {
            return false;
        }
    } else if (!DoAction(PlayerAction::SCOOP_FILL_HOLE, state, false)) {
        return false;
    }
    return true;
}

// 0x0065EE30 (name is ours)
bool AcPlayer::StartFortuneSeiza1(const nn::math::VEC3* position, math::Angle16 angle)
{
    PlayerState* state = GetScratchState();
    ActionFortuneSeiza1* data = state->GetActionData<ActionFortuneSeiza1>();
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle.value) >> 8;
    return DoAction(PlayerAction::FORTUNE_SEIZA_1, state, false);
}

// 0x0065EE78 (name is ours)
void AcPlayer::CreateScoopEffect(const nn::math::VEC3* position, math::Angle16 angle, u32 anim)
{
    void* viewMgr = g_pOutdoorViewMgr;
    if (viewMgr == NULL) {
        return;
    }
    g3d::ResourceLoader* additional = Func2B6AC4();
    if (additional == NULL) {
        return;
    }
    g3d::ResourceLoader* loader = g3d::modelEffect::GetResourceLoader(0);
    loader->InitializeCgfx(g3d::modelEffect::GetHeapAllocator(), additional, true);
    const nw::gfx::res::ResModelData* model = static_cast<const nw::gfx::res::ResModelData*>(
        loader->GetGraphicsFile().ptr()->models.GetData(s_ScoopEffectNames[0]));
    g3d::ResourceLoader* grass = Func1502A8(viewMgr);
    if (grass != NULL) {
        nw::gfx::res::ResMaterialData* material =
            static_cast<nw::gfx::res::ResMaterialData*>(model->materials.GetData(s_ScoopEffectNames[1]));
        void* texture = grass->GetGraphicsFile().ptr()->textures.GetData(s_ScoopEffectNames[3]);
        g3d::SetTexture(nw::gfx::res::ResMaterial(material), s_ScoopEffectNames[3], nw::gfx::res::ResTexture(texture));
    }
    const math::Angle16Vec3 rotation = {0, angle.value, 0};
    const char* animName = anim < 4 ? s_ScoopEffectAnims[anim] : NULL;
    if (!g3d::modelEffect::Create(&m_ModelEffect190, g3d::modelEffect::RESOURCE_GRD_SOIL, *position, &rotation.x, VEC3_ONE, true, s_ScoopEffectNames[0],
                                  animName)) {
        return;
    }
    g3d::SkeletalModel* effectModel = m_ModelEffect190.GetContainer()->m_pModel;
    const s32 grassIndex = model->materials.GetIndex(s_ScoopEffectNames[1]);
    const s32 blockIndex = model->materials.GetIndex(s_ScoopEffectNames[2]);
    nw::gfx::res::ResMaterialData* grassMaterial = effectModel->GetModel()->GetMaterial(grassIndex)->GetBuffer().ptr();
    nw::gfx::res::ResMaterialData* blockMaterial = effectModel->GetModel()->GetMaterial(blockIndex)->GetBuffer().ptr();
    const s32 column = env::GetCurrentSeasonValue(SEASON_COLUMN_GROUND);
    sead::Color4u8 color0;
    env::GetSeasonColor4u8(&color0, env::COLOR_SEASON_1, column);
    sead::Color4u8 color1;
    env::GetSeasonColor4u8(&color1, env::COLOR_SEASON_2, column);
    g3d::SetConstantColor(blockMaterial, 1, color0.r, color0.g, color0.b, -1);
    g3d::SetConstantColor(blockMaterial, 2, color1.r, color1.g, color1.b, -1);
    g3d::SetConstantColor(grassMaterial, 0, -1, -1, -1, FdInfo::Func6C92C8(*position));
}

// 0x0065EA28 (name is ours)
void AcPlayer::OnBeanFallIntoWater(Actor* actor, const nn::math::VEC3* position, const void* owner)
{
    if (actor != NULL && (actor->m_Unk & 2) == 0) {
        actor->m_Unk |= 2;
        SoundMgr::SPlaySharedSound(SE_OBJ_MAME_WATER, position, owner, false);
    }
    s32 x, z;
    FdInfo::ToUnit(x, z, *position);
    g_PlayerWork.stage.unitMarks[0].SetUnit(x, z);
    g_PlayerWork.stage.unitMarks[1].Set(x, z);
}

// 0x00657DBC (name is ours)
inline void AcPlayer::UpdateBonePositions()
{
    const nn::math::VEC3 previousBase = m_BasePosition;
    m_Model.GetBonePosition(&m_MapPositionF, m_Model.m_BoneIndices[HumanModel::BONE_ROOT], true);
    FdInfo::ToUnit(m_MapPosition.x, m_MapPosition.z, m_MapPositionF);
    m_Model.GetBonePosition(&m_RightHandPosition, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], true);
    m_Model.GetBonePosition(&m_BasePosition, m_Model.m_BoneIndices[HumanModel::BONE_BASE], true);
    m_BaseMoveDistance = std::sqrt(GetDistanceSquaredXZ(&m_BasePosition, &previousBase));
    if (m_BaseMoveDistance < 0.01f) {
        m_BaseMoveDistance = 0.0f;
    }
    const nn::math::VEC3* head = static_cast<const nn::math::VEC3*>(vf_0x5C());
    if (head != NULL) {
        m_HeadPosition = *head;
    }
}

// 0x00657E9C (name is ours)
void AcPlayer::UpdateDiveEffects()
{
    math::Angle16Vec3 rotate;
    SetRotation(rotate, 0, m_Rotation.y.value, 0);
    if (m_DiveBubbleEffect.GetEmitterSet() != NULL) {
        const nn::math::VEC3* head = static_cast<const nn::math::VEC3*>(vf_0x5C());
        if (head != NULL) {
            m_DiveBubbleEffect.SetTransform(head, &rotate, true);
        }
    }
    if (m_DiveLeftFootEffect.GetEmitterSet() != NULL) {
        m_Model.GetBonePosition(&m_LeftFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_FOOT_3], true);
        const nn::math::VEC3* foot = &m_LeftFootPosition;
        m_DiveLeftFootEffect.SetTransform(foot, &rotate, true);
    }
    if (m_DiveRightFootEffect.GetEmitterSet() != NULL) {
        m_Model.GetBonePosition(&m_RightFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_R_FOOT_3], true);
        m_DiveRightFootEffect.SetTransform(&m_RightFootPosition, &rotate, true);
    }
}

// 0x00657784
void AcPlayer::BeginEatItem(const PlayerState* state)
{
    PlayAnim(s_EatAnims[m_State.GetActionData<PlayerActionEatItem>()->kind], 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    m_EatOffset.x = 0.0f;
    m_EatOffset.y = 0.0f;
}

// 0x00657F9C (name is ours)
void AcPlayer::UpdateDiveRiseEffects(bool isLeftHand)
{
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::SWIM_UP_1);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    const f32 splashFrame = frameSize - static_cast<f32>(PLAYER_CONST_887A48);
    if (m_Model.IsAnimFramePassed(1.0f, 0) || m_Model.IsAnimFramePassed(25.0f, 0)) {
        const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
        if (isLeftHand) {
            m_Model.GetBonePosition(&m_LeftHandPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], true);
            SeadParticle::Start(PARTICLE_CG_PLY_RISEBUBBLE, &m_LeftHandPosition, &rotate, &VEC3_ONE, true,
                                SeadParticle::GROUP_DEFAULT);
        } else {
            SeadParticle::Start(PARTICLE_CG_PLY_RISEBUBBLE, &m_RightHandPosition, &rotate, &VEC3_ONE, true,
                                SeadParticle::GROUP_DEFAULT);
        }
    }
    if (m_Model.IsAnimFramePassed(splashFrame, 0)) {
        if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
            const nn::math::VEC3* head = static_cast<const nn::math::VEC3*>(vf_0x5C());
            if (head != NULL) {
                nn::math::VEC3 position = *head;
                position.y = FdInfo::GetSurfaceHeight(position, FIELD_NAME_CURRENT);
                m_ParticleB34.Release();
                if (SeadParticle::Start(&m_ParticleB34, PARTICLE_CG_PLY_DIVESPLASH_S, &position, &ANGLE16_VEC3_ZERO,
                                        &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT)) {
                    m_ParticleB34.SetPtclCallback(SlideWaterLandCallback, -1);
                }
                g3d::modelEffect::ModelEffectHandle effect;
                g3d::modelEffect::Create(&effect, g3d::modelEffect::RESOURCE_PLY_DIVEWATER_S, position,
                                         &ANGLE16_VEC3_ZERO.x, VEC3_ONE, true, NULL, NULL);
            }
        }
        PlaySe(SE_ACT_SEA_SUBMERGE_UP, true);
    }
}

// 0x006581D0 (name is ours)
void AcPlayer::ClearSpilledDrink(netgame::PlayerNo player)
{
    SvPlayer* svPlayer = SvGetNetPlayer(player);
    if (svPlayer != NULL) {
        SvPlayerOutfit* outfit = &svPlayer->playerAppearance.playerOutfit;
        if (GetItemParamKind(outfit->GetHeldItem()) == item::PARAM_KIND_DRINK) {
            outfit->heldItem = SvFgName::s_Empty;
        }
    }
}

// 0x0065EB30 (name is ours)
void AcPlayer::ClearHeldBalloon(netgame::PlayerNo player)
{
    SvPlayer* svPlayer = SvGetNetPlayer(player);
    if (svPlayer != NULL) {
        SvPlayerOutfit* outfit = &svPlayer->playerAppearance.playerOutfit;
        if (GetItemParamKind(outfit->GetHeldItem()) == item::PARAM_KIND_BALLOON) {
            outfit->heldItem = SvFgName::s_Empty;
        }
    }
}

// 0x00764610 (name is ours)
void AcPlayer::StartPlaceActionAtPosition(const nn::math::VEC3* position) const
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    fgobj::StartPlaceActionAt(x, z);
}

// 0x00658220
bool AcPlayer::IsTourItemOnTourStage(const SvFgName* item)
{
    return IsTourStage() && TourResult::IsTourItem(item);
}

// 0x00658244
bool AcPlayer::Func658244(const SvFgName* item)
{
    TourData* tour = TourData::s_pInstance;
    if (tour != NULL) {
        return TourData::Func76F828(&tour->m_Seed, item);
    }
    return false;
}

// 0x00658268 (name is ours)
void AcPlayer::SetCameraPosition(const nn::math::VEC3* position)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        s_CameraPosition = *position;
    }
}

// 0x0065829C (name is ours)
void AcPlayer::StartBoatCamera()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        camera::StartBoat();
        m_ActionFlags.On(ACTION_FLAG_CAMERA_CHANGED);
    }
}

// 0x006582CC (name is ours)
void AcPlayer::StartCameraState2()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        camera::StartState2();
        m_ActionFlags.On(ACTION_FLAG_CAMERA_CHANGED);
    }
}

// 0x0066073C (name is ours)
bool AcPlayer::SwingLargeFgAtPosition(const nn::math::VEC3* position, bool unused)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    if (!fgobj::IsLargeFgAt(x, z)) {
        return false;
    }
    fgobj::SwingFgAt(x, z);
    SetUnknown870Kind1(x, z);
    return true;
}

// 0x00660798 (name is ours)
bool AcPlayer::SwingLargeFgAt(s32 x, s32 z, bool)
{
    if (!fgobj::IsLargeFgAt(x, z)) {
        return false;
    }
    fgobj::SwingFgAt(x, z);
    SetUnknown870Kind1(x, z);
    return true;
}

// 0x00661494 (name is ours)
void AcPlayer::EndCameraState()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        camera::EndState();
        m_ActionFlags.On(ACTION_FLAG_CAMERA_CHANGED);
    }
}

// 0x006614C4 (name is ours)
void AcPlayer::StartCameraState12()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        camera::StartState12();
        m_ActionFlags.On(ACTION_FLAG_CAMERA_CHANGED);
    }
}

// 0x00670614 (name is ours)
bool AcPlayer::IsTourDeskFront(u32 stage, const nn::math::VEC3_* position)
{
    return stage == stage::NAME_TOUR_DESK && position->z <= 300.0f;
}

// 0x0067063C (name is ours)
void AcPlayer::EndCameraState12()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        camera::EndState12();
        m_ActionFlags.On(ACTION_FLAG_CAMERA_CHANGED);
    }
}

// 0x006614F4 (name is ours)
void AcPlayer::StartCameraState6()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        camera::StartState6();
        m_ActionFlags.On(ACTION_FLAG_CAMERA_CHANGED);
    }
}

inline bool AcPlayer::GetRodCastPoint(nn::math::VEC3* out)
{
    nn::math::VEC3 point;
    GetPositionTo(point, m_Rotation.y, 94.0f, true);
    point.y = FdInfo::GetHeight(point, FIELD_NAME_CURRENT);
    if (out != NULL) {
        *out = point;
    }
    if (point.y > m_Position.y) {
        return false;
    }
    return Func6F9D80(&point, FdInfo::UNIT_WORLD_SIZE_HALF_XF);
}

// 0x0067066C (name is ours)
bool AcPlayer::StartRodCast(bool isCheckOnly)
{
    if (GetItemParamKind(GetHeldTool()) != item::PARAM_KIND_FISHING_ROD) {
        return false;
    }
    if (isCheckOnly) {
        return true;
    }
    nn::math::VEC3 floatPosition = m_Position;
    ToolBank* bank = m_Model.GetToolBank();
    if (bank != NULL) {
        floatPosition = bank->m_FloatPosition;
    }
    nn::math::VEC3 point;
    if (GetRodCastPoint(&point)) {
        return StartRodBegin(&point, &floatPosition);
    }
    return StartRodFail(&point, &floatPosition);
}

// 0x00670770 (name is ours)
bool AcPlayer::StartAutocampDance(const nn::math::VEC3& position, const math::Angle16* angle)
{
    PlayerState* state = GetScratchState();
    ActionAutocampDance* data = state->GetActionData<ActionAutocampDance>();
    data->angle = static_cast<s16>(angle->value) >> 8;
    data->position.Set(position);
    return DoAction(PlayerAction::AUTOCAMP_DANCE, state, false);
}

// 0x006707BC (name is ours)
bool AcPlayer::StartChestWait(u8 unknown0)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionChestWait>()->unknown0 = unknown0;
    return DoAction(PlayerAction::CHEST_WAIT, state, false);
}

// 0x006707E8 (name is ours)
bool AcPlayer::StartFillHoleWait(s32 x, s32 z)
{
    PlayerState* state = GetScratchState();
    ActionFillHoleWait* data = state->GetActionData<ActionFillHoleWait>();
    data->x = x;
    data->z = z;
    return DoAction(PlayerAction::FILL_HOLE_WAIT, state, false);
}

// 0x0067081C (name is ours)
bool AcPlayer::StartSignboardWait(const nn::math::VEC3& position, math::Angle16 angle, u8 face)
{
    PlayerState* state = GetScratchState();
    ActionSignboardWait* data = GetScratchState()->GetActionData<ActionSignboardWait>();
    data->position.Set(position);
    data->angle = static_cast<s16>(angle.value) >> 8;
    state->GetActionData<ActionSignboardWait>()->face = face;
    return DoAction(PlayerAction::SIGNBOARD_WAIT, state, false);
}

namespace {

// the height at position nearer to y of the ground and of the background, unless that one is not below limit
inline f32 GetWaterHitHeight(const nn::math::VEC3& position, f32 y, f32 limit)
{
    const f32 background = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    const f32 ground = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
    if (std::fabs(background - y) < std::fabs(ground - y)) {
        return limit > background ? background : ground;
    }
    return limit > ground ? ground : background;
}

} // namespace

inline void AcPlayer::GetWaterHitPosition(nn::math::VEC3* out, s16 angle, const nn::math::VEC3* target,
                                          const nn::math::VEC3* nozzle)
{
    nn::math::VEC3 position = *target;
    position.y = GetWaterHitHeight(position, m_Position.y, m_RightHandPosition.y);
    if (!(position.y <= m_Position.y)) {
        const f32 y = m_Position.y;
        nn::math::VEC3 direction(position.x - nozzle->x, y - nozzle->y, position.z - nozzle->z);
        const f32 t = (position.y - nozzle->y) / (y - nozzle->y) * 1.5f;
        direction.x *= t;
        direction.y *= t;
        direction.z *= t;
        const nn::math::VEC3 hit(nozzle->x + direction.x, nozzle->y + direction.y, nozzle->z + direction.z);
        *out = hit;
        return;
    }
    if (std::fabs(position.y - m_Position.y) >= 6.0f) {
        GetPositionTo(position, math::Angle16::Make(angle), FdInfo::UNIT_WORLD_SIZE_ZF * 1.05f, true);
    }
    position.y = GetWaterHitHeight(position, m_Position.y, m_RightHandPosition.y);
    *out = position;
}

// 0x00670B38 (name is ours)
void AcPlayer::PutWaterHitEffect(const nn::math::VEC3* target, s16 angle)
{
    const nn::math::VEC3 position = *target;
    ToolBank* bank = m_Model.GetToolBank();
    nn::math::VEC3 nozzle;
    if (bank == NULL || !bank->GetBonePosition(&nozzle, bank->m_EffectBoneIndex, true)) {
        return;
    }
    nn::math::VEC3 hit;
    GetWaterHitPosition(&hit, angle, &position, &nozzle);
    const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
    if (GetAttribute95E93EAt(hit, FIELD_NAME_CURRENT) != 0) {
        hit.y = FdInfo::GetSurfaceHeightEx(hit, FIELD_NAME_CURRENT);
        if (m_WaterRippleEffect.GetEmitterSet() == NULL) {
            SeadParticle::Start(&m_WaterRippleEffect, PARTICLE_CG_JORO_HAMON, &hit, &rotate, &VEC3_ONE, true,
                                SeadParticle::GROUP_DEFAULT);
            m_WaterRippleEffect.SetStartFrameMax(true);
        }
        nn::math::MTX34 matrix;
        MakeWorldCurveMatrix(&matrix, &hit, m_Rotation.y);
        m_WaterRippleEffect.SetMatrix(&matrix);
        const nn::math::VEC3 offset(0.0f, 0.0f, 0.0f);
        m_WaterRippleEffect.EmitParticle(&offset);
        return;
    }
    if (FdInfo::GetHeightDefault(hit, FIELD_NAME_CURRENT) == FdInfo::GetHeight(hit, FIELD_NAME_CURRENT)) {
        // (no mark when a body stands around the point)
        for (s32 i = 0; i < 0x10000; i += 0x4000) {
            nn::math::VEC3 from = hit;
            from.x += nn::math::CosIdx(static_cast<u16>(i));
            from.z += nn::math::SinIdx(static_cast<u16>(i));
            from.y = hit.y - 4.0f;
            const u32 mask = bgcheck::MoveTest::GetDefaultMask() ^ 0xC04;
            bgcheck::MoveTest test;
            test.Test(&from, &hit, NULL, 8.0f, 1, mask, 0);
            if (test.IsHit(bgcheck::MoveTest::HIT_SIDES)) {
                return;
            }
        }
    }
    if (m_WaterMarkEffect.GetEmitterSet() == NULL) {
        SeadParticle::Start(&m_WaterMarkEffect, PARTICLE_CG_JORO_ATO, &hit, &rotate, &VEC3_ONE, true,
                            SeadParticle::GROUP_DEFAULT);
        m_WaterMarkEffect.SetStartFrameMax(true);
    }
    nn::math::MTX34 matrix;
    SeadParticle::MakeGroundMatrix(&matrix, &hit, m_Rotation.y.value, false);
    m_WaterMarkEffect.SetMatrix(&matrix);
    const nn::math::VEC3 offset(0.0f, 0.0f, 0.0f);
    m_WaterMarkEffect.EmitParticle(&offset);
}

// 0x00673E24 (name is ours)
void AcPlayer::ProcessPickUpPlace()
{
    const ActionPickUpMain* data = m_State.GetActionData<ActionPickUpMain>();
    const s32 x = data->x;
    const s32 z = data->z;
    if (!m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        return;
    }
    m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
    SetUnknown870Kind7(x, z);
    StartPlaceActionAt(x, z);
}

// 0x00673E88 (name is ours)
void AcPlayer::UpdateOwnState()
{
    if (stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent())) {
        return;
    }
    const PlayerActionInfo* info = GetPlayerActionInfo(m_CurrentAction);
    if (info != NULL && info->isStateHeld) {
        return;
    }
    m_State.position.x = static_cast<s16>(m_Position.x * 4.0f);
    m_State.position.z = static_cast<s16>(m_Position.z * 4.0f);
    m_State.rotation = m_Rotation.y.value;
    m_State.flags.Set(PlayerState::FLAG_MOVING, m_Speed != 0.0f);
    if (netgame::GetMyPlayerNo() == m_PlayerNo) {
        PlayerSetState(m_PlayerNo, &m_State);
    }
}

// 0x00673F74 (name is ours)
void AcPlayer::MarkShownPosition(const nn::math::VEC3* position)
{
    m_Unknown870.unknown0 = 9;
    m_Unknown870.unknown4 = m_MapPosition.x;
    m_Unknown870.unknown8 = m_MapPosition.z;
    m_Unknown870.unknownC = position->x;
    m_Unknown870.unknown10 = position->z;
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    for (s32 dz = -1; dz <= 1; dz++) {
        for (s32 dx = -1; dx <= 1; dx++) {
            g_PlayerWork.stage.unitMarks[0].SetUnit(x + dx, z + dz);
        }
    }
}

// 0x0067459C (name is ours)
bool AcPlayer::StartEnterConnectionStair(const nn::math::VEC3* target, const math::Angle16* angle, u8 isUp)
{
    PlayerState* state = GetScratchState();
    ActionEnterConnectionStair* data = state->GetActionData<ActionEnterConnectionStair>();
    data->target[0] = static_cast<s16>(target->x * 4.0f);
    data->target[1] = static_cast<s16>(target->y * 4.0f);
    data->target[2] = static_cast<s16>(target->z * 4.0f);
    data->angle = static_cast<s16>(angle->value) >> 8;
    data->isUp = isUp;
    return DoAction(PlayerAction::ENTER_CONNECTION_STAIR, state, false);
}

// 0x00674634 (name is ours)
bool AcPlayer::StartShakeTreeWait(s32 x, s32 z, u8 hasBees)
{
    PlayerState* state = GetScratchState();
    ActionShakeTree* data = state->GetActionData<ActionShakeTree>();
    data->x = x;
    data->z = z;
    data->hasBees = hasBees;
    return DoAction(PlayerAction::SHAKE_TREE_WAIT, state, false);
}

// 0x006746D8 (name is ours)
void AcPlayer::PutToolLightEffect(const SvFgName* tool, u32 isPutaway)
{
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        return;
    }
    ToolBank* bank = m_Model.GetToolBank();
    nn::math::VEC3 position;
    bank->GetModelPosition(&position, true);
    switch (tool->GetFgNameId()) {
    case SvFgName::NAME_SILVER_AXE:
    case SvFgName::NAME_GOLDEN_AXE: {
        const nn::math::VEC3 offsets[2] = {
            nn::math::VEC3(PLAYER_CONST_887B74, PLAYER_CONST_887B78, PLAYER_CONST_887B7C),
            nn::math::VEC3(PLAYER_CONST_887B80, PLAYER_CONST_887B84, PLAYER_CONST_887B88),
        };
        bank->TransformByBone(&position, "axe_grip", &offsets[isPutaway], true);
        break;
    }
    case SvFgName::NAME_SILVER_NET:
    case SvFgName::NAME_GOLDEN_NET: {
        const nn::math::VEC3 offsets[2] = {
            nn::math::VEC3(PLAYER_CONST_887BD4, PLAYER_CONST_887BD8, PLAYER_CONST_887BDC),
            nn::math::VEC3(PLAYER_CONST_887BE0, PLAYER_CONST_887BE4, PLAYER_CONST_887BE8),
        };
        bank->TransformByBone(&position, "root_net", &offsets[isPutaway], true);
        break;
    }
    case SvFgName::NAME_SILVER_ROD:
    case SvFgName::NAME_GOLDEN_ROD: {
        const nn::math::VEC3 offsets[2] = {
            nn::math::VEC3(PLAYER_CONST_887BBC, PLAYER_CONST_887BC0, PLAYER_CONST_887BC4),
            nn::math::VEC3(PLAYER_CONST_887BC8, PLAYER_CONST_887BCC, PLAYER_CONST_887BD0),
        };
        bank->TransformByBone(&position, "root_pole", &offsets[isPutaway], true);
        break;
    }
    case SvFgName::NAME_SILVER_SHOVEL:
    case SvFgName::NAME_GOLDEN_SHOVEL: {
        const nn::math::VEC3 offsets[2] = {
            nn::math::VEC3(PLAYER_CONST_887B8C, PLAYER_CONST_887B90, PLAYER_CONST_887B94),
            nn::math::VEC3(PLAYER_CONST_887B98, PLAYER_CONST_887B9C, PLAYER_CONST_887BA0),
        };
        bank->TransformByModel(&position, &offsets[isPutaway], true);
        break;
    }
    case SvFgName::NAME_SILVER_CAN:
    case SvFgName::NAME_GOLDEN_CAN: {
        const nn::math::VEC3 offsets[2] = {
            nn::math::VEC3(PLAYER_CONST_887BA4, PLAYER_CONST_887BA8, PLAYER_CONST_887BAC),
            nn::math::VEC3(PLAYER_CONST_887BB0, PLAYER_CONST_887BB4, PLAYER_CONST_887BB8),
        };
        bank->TransformByBone(&position, "jyoro_mdl", &offsets[isPutaway], true);
        break;
    }
    case SvFgName::NAME_SILVER_SLINGSHOT:
    case SvFgName::NAME_GOLDEN_SLINGSHOT: {
        const nn::math::VEC3 offsets[2] = {
            nn::math::VEC3(PLAYER_CONST_887BEC, PLAYER_CONST_887BF0, PLAYER_CONST_887BF4),
            nn::math::VEC3(PLAYER_CONST_887BF8, PLAYER_CONST_887BFC, PLAYER_CONST_887C00),
        };
        bank->TransformByBone(&position, "j1_sling", &offsets[isPutaway], true);
        break;
    }
    default:
        break;
    }
    if (IsGoldenTool(tool)) {
        SeadParticle::Start(PARTICLE_CGU_ITM_GLDLIGHT, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
    } else if (IsSilverTool(tool)) {
        SeadParticle::Start(PARTICLE_CGU_ITM_SLVLIGHT, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
    }
}

// 0x006708A8 (name is ours)
void AcPlayer::RelocateFromBlockedUnit()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || netgame::IsMultiplePlayer()) {
        return;
    }
    const u8 attribute = GetAttribute95E93EAt(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
    if (attribute != 1 && attribute != 3) {
        return;
    }
    nn::math::VEC3 position(0.0f, 0.0f, 0.0f);
    s32 px;
    s32 pz;
    FdInfo::ToUnit(px, pz, static_cast<const nn::math::VEC3&>(m_Position));
    for (s32 i = 0; i <= 5; i++) {
        for (s32 isPositiveX = 0; isPositiveX <= 1; isPositiveX++) {
            if (i == 0 && isPositiveX != 0) {
                continue;
            }
            const s32 dx = isPositiveX ? i : -i;
            for (s32 j = 0; j <= 3; j++) {
                for (s32 isPositiveZ = 0; isPositiveZ <= 1; isPositiveZ++) {
                    if (j == 0 && isPositiveZ != 0) {
                        continue;
                    }
                    const s32 dz = isPositiveZ ? j : -j;
                    const s32 x = px + dx;
                    const s32 z = pz + dz;
                    if (!HasAttributeFlag01At(x, z, FIELD_NAME_CURRENT)) {
                        continue;
                    }
                    const SvFgName* item = GetCurrentFieldFg(x, z, 0);
                    if (item != NULL) {
                        const fgobj::FgModel* model = fgobj::GetFgModelOf(item);
                        if (model != NULL && model->collisionRadius != 0) {
                            continue;
                        }
                    }
                    FdInfo::ToCenterWorld(&position, x, z);
                    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
                    m_Position = position;
                    return;
                }
            }
        }
    }
}

// 0x00670A8C (name is ours)
void AcPlayer::StartScoopEffect(const nn::math::VEC3* position, math::Angle16 angle, u32 kind)
{
    if (FdInfo::GetPartAttribute(*position, FIELD_NAME_CURRENT) != FIELD_ATTRIBUTE_SAND_16) {
        CreateScoopEffect(position, angle, kind);
        return;
    }
    const math::Angle16Vec3 rotation = {0, angle.value, 0};
    const char* animName = kind < 4 ? s_ScoopEffectAnims[kind] : NULL;
    g3d::modelEffect::Create(&m_ScoopSandEffect, g3d::modelEffect::RESOURCE_GRD_SOIL, *position, &rotation.x, VEC3_ONE,
                             true, "t_scoop_sand", animName);
}

// 0x0067032C (name is ours)
void AcPlayer::UpdateSwimLimitEffects()
{
    const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
    nn::math::VEC3 position = m_Position;
    CalcPositionAtAngle(&position, &m_Position, m_Rotation.y, FdInfo::UNIT_WORLD_SIZE_HALF_XF * 0.4f);
    position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
    if (m_SwimLimitEffect.GetEmitterSet() != NULL) {
        position.y = FdInfo::GetHeight95E93E(position, FIELD_NAME_CURRENT) + 0.01f;
        const f32 ratio = static_cast<f32>(PLAYER_CONST_887A58 - m_UnknownA92) / static_cast<f32>(PLAYER_CONST_887A58);
        const f32 interval = static_cast<f32>(PLAYER_CONST_887A60) +
                             ratio * static_cast<f32>(PLAYER_CONST_887A5C - PLAYER_CONST_887A60);
        m_SwimLimitEffect.SetTransform(&position, &rotate, true);
        m_SwimLimitEffect.SetEmitInterval(interval * 0.05f);
    }
    if (m_UnknownA92 > PLAYER_CONST_887A64) {
        return;
    }
    nn::math::VEC3 ripple = position;
    ripple.y = FdInfo::GetSurfaceHeight(ripple, FIELD_NAME_CURRENT);
    if (m_UnknownA92 == PLAYER_CONST_887A64) {
        if (m_SwimLimitRippleEffect.GetEmitterSet() == NULL) {
            SeadParticle::Start(&m_SwimLimitRippleEffect, PARTICLE_CG_PLY_SWIMLIMITRIPPLE, &ripple, &rotate, &VEC3_ONE,
                                true, SeadParticle::GROUP_DEFAULT);
        }
    } else if (m_SwimLimitRippleEffect.GetEmitterSet() != NULL) {
        m_SwimLimitRippleEffect.SetTransform(&ripple, &rotate, true);
    }
    if (!(m_UtlFlags & UTL_FLAG_FINALIZING)) {
        m_Audio.HoldSound(SE_ACT_SEA_SWIM_BUBBLE);
    }
}

// 0x006702D4 (name is ours)
void AcPlayer::ReleaseDiveParticles()
{
    if (m_SwimLimitEffect.GetEmitterSet() != NULL) {
        m_SwimLimitEffect.Release();
    }
    if (m_SwimLimitRippleEffect.GetEmitterSet() != NULL) {
        m_SwimLimitRippleEffect.Release();
    }
}

// 0x00658330 (name is ours)
bool AcPlayer::UpdateBrightness()
{
    const PlayerActionInfo* info = m_CurrentAction < PLAYER_ACTION_NUM ? GetPlayerActionInfo(m_CurrentAction) : NULL;
    if (info->cameraFlags & PlayerActionInfo::CAMERA_FLAG_UNKNOWN_0) {
        return false;
    }
    m_Model.SetBrightness(Func1AC174(static_cast<const nn::math::VEC3*>(&m_Position)));
    return true;
}

// 0x00658370 (name is ours)
bool AcPlayer::StartDiveEnd(const SvFgName& item, f32 unknown4, u8 unknown8)
{
    PlayerState* state = GetScratchState();
    ActionDiveEnd* data = state->GetActionData<ActionDiveEnd>();
    SvFgName copy = item;
    data->unknown4.Set(unknown4);
    memcpy(&data->item, &copy, sizeof(data->item));
    data->unknown8 = copy.IsEmpty() ? 0 : unknown8;
    return DoAction(PlayerAction::DIVE_END, state, false);
}

// 0x00658400 (name is ours)
bool AcPlayer::StartDoorExit(u8 unknown0, u8 unknown1)
{
    PlayerState* state = GetScratchState();
    ActionDoorExit* data = state->GetActionData<ActionDoorExit>();
    data->unknown0 = unknown0;
    data->unknown1 = unknown1;
    return DoAction(PlayerAction::DOOR_EXIT, state, false);
}

// 0x00658434 (name is ours)
bool AcPlayer::StartMoveFtr(const nn::math::VEC3* position, const math::Angle16* angle)
{
    PlayerState* state = GetScratchState();
    ActionMoveFtr* data = state->GetActionData<ActionMoveFtr>();
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle->value) >> 8;
    return DoAction(PlayerAction::MOVE_FTR, state, false);
}

// 0x00658480 (name is ours)
bool AcPlayer::StartThrowInsectfish(const SvFgName* item, const nn::math::VEC3* position, u8 unknown9, u8 unknown10)
{
    PlayerState* state = GetScratchState();
    ActionThrowInsectfish* data = state->GetActionData<ActionThrowInsectfish>();
    data->item = item->GetWord();
    data->position.Set(*position);
    data->unknown9 = unknown9;
    data->unknown10 = unknown10;
    return DoAction(PlayerAction::THROW_INSECTFISH, state, false);
}

inline bool AcPlayer::StartFtrBedPrepare(PlayerAction::Name action, const nn::math::VEC3* position,
                                         math::Angle16 angle, u8 unknown5)
{
    PlayerState* state = GetScratchState();
    ActionFtrBedPrepare* data = state->GetActionData<ActionFtrBedPrepare>();
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle.value) >> 8;
    data->unknown5 = unknown5;
    return DoAction(action, state, false);
}

inline bool AcPlayer::StartFtrBedFail(u8 unknown0)
{
    PlayerState* state = GetScratchState();
    ActionFtrBedFail* data = state->GetActionData<ActionFtrBedFail>();
    data->unknown0 = unknown0;
    data->unknown1 = 1;
    return DoAction(PlayerAction::FTR_BED_FAIL, state, false);
}

// 0x00658500
void AcPlayer::UpdateFtrBedSleep()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
        ftr::UpdateSleepBed(this);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const u8 input = m_Stamps[2].unknown10[0];
    if (demo::IsAnyOrder() || input == 0) {
        return;
    }
    nn::math::VEC3 behind;
    GetPositionTo(behind, m_Rotation.y, -PLAYER_BED_SLEEP_OFFSET, true);
    const nn::math::VEC3 position = m_Position;
    const math::Angle16 angle = m_Rotation.y;
    if (input == 2) {
        switch (CheckBedSideRight(&behind, angle)) {
        case AcFtrBed::GET_OUT_FAIL:
            StartFtrBedFail(1);
            break;
        case AcFtrBed::GET_OUT_TURN_OVER:
            StartFtrBedPrepare(PlayerAction::FTR_BED_TURN_PREPARE, &position, angle, 1);
            break;
        case AcFtrBed::GET_OUT_STAND_UP:
            StartFtrBedPrepare(PlayerAction::FTR_BED_STANDUP_PREPARE, &position, angle, 1);
            break;
        }
    } else if (input == 4) {
        switch (CheckBedSideLeft(&behind, angle)) {
        case AcFtrBed::GET_OUT_FAIL:
            StartFtrBedFail(0);
            break;
        case AcFtrBed::GET_OUT_TURN_OVER:
            StartFtrBedPrepare(PlayerAction::FTR_BED_TURN_PREPARE, &position, angle, 0);
            break;
        case AcFtrBed::GET_OUT_STAND_UP:
            StartFtrBedPrepare(PlayerAction::FTR_BED_STANDUP_PREPARE, &position, angle, 0);
            break;
        }
    }
}

// 0x0076338C (name is ours; a copy of a header inline function in the original)
const SvFgName* AcPlayer::GetHeldItem() const
{
    const SvPlayer* sv = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (sv == NULL) {
        return &SvFgName::s_Empty;
    }
    return sv->playerAppearance.playerOutfit.GetHeldItem();
}

// 0x007690BC (name is ours; a copy of a header inline function in the original)
bool AcPlayer::IsGoldenTool(const SvFgName* item)
{
    const u32 id = item->id & 0x7FFF;
    return id == SvFgName::NAME_GOLDEN_AXE || id == SvFgName::NAME_GOLDEN_NET || id == SvFgName::NAME_GOLDEN_ROD ||
           id == SvFgName::NAME_GOLDEN_SHOVEL || id == SvFgName::NAME_GOLDEN_CAN ||
           id == SvFgName::NAME_GOLDEN_SLINGSHOT;
}

inline s32 AcPlayer::GetHeldCanArea() const
{
    const SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    const SvFgName* can = player != NULL ? player->playerAppearance.playerOutfit.GetHeldItem() : &SvFgName::s_Empty;
    if (IsSilverTool(can)) {
        return fgobj::WATER_AREA_CROSS;
    }
    if (IsGoldenTool(can)) {
        return fgobj::WATER_AREA_SQUARE;
    }
    return fgobj::WATER_AREA_UNIT;
}

// 0x007658D4 (name is ours)
void AcPlayer::StartEffect(SeadParticleHandle* handle, math::Angle16Vec3* outRotate, u32 effectId,
                           const nn::math::VEC3* position)
{
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        return;
    }
    const nn::math::VEC3 at = *position;
    const math::Angle16Vec3 rotate = {{0}, {m_Rotation.y.value}, {0}};
    if (handle != NULL) {
        if (handle->GetEmitterSet() != NULL) {
            handle->Release();
        }
        SeadParticle::Start(handle, effectId, &at, &rotate, &VEC3_ONE, true, 0);
    } else {
        SeadParticle::Start(effectId, &at, &rotate, &VEC3_ONE, true, 0);
    }
    if (outRotate != NULL) {
        *outRotate = rotate;
    }
}

// 0x00763AD4 (name is ours)
void AcPlayer::StartDigEffect(s32 x, s32 z, bool isGet)
{
    SwayFgAtPosition(&m_MapPositionF, true);
    nn::math::VEC3 position;
    FdInfo::ToCenterWorldWithUnitHeight(&position, x, z);
    if (FdInfo::GetPartAttribute(position, FIELD_NAME_CURRENT) == FIELD_ATTRIBUTE_SAND_16) {
        if (isGet) {
            StartEffect(NULL, NULL, PARTICLE_CG_SCP_DIGGET_SAND, &position);
        } else {
            StartEffect(NULL, NULL, PARTICLE_CG_SCP_DIG_SAND, &position);
        }
    } else if (isGet) {
        StartEffect(NULL, NULL, PARTICLE_CG_SCP_DIGGET_SOIL, &position);
    } else {
        StartEffect(NULL, NULL, PARTICLE_CG_SCP_DIG, &position);
    }
}

// 0x00764708 (name is ours)
void AcPlayer::StartDigStumpEffect(s32 x, s32 z)
{
    nn::math::VEC3 position;
    FdInfo::ToCenterWorldWithUnitHeight(&position, x, z);
    if (FdInfo::GetPartAttribute(position, FIELD_NAME_CURRENT) == FIELD_ATTRIBUTE_SAND_16) {
        StartEffect(NULL, NULL, PARTICLE_CGU_FG_DIGSTUMP_SAND, &position);
    } else {
        StartEffect(NULL, NULL, PARTICLE_CGU_FG_DIGSTUMP_SOIL, &position);
    }
}

// 0x00763E08 (name is ours)
void AcPlayer::StartBuryEffect(s32 x, s32 z)
{
    nn::math::VEC3 position;
    FdInfo::ToCenterWorldWithUnitHeight(&position, x, z);
    if (FdInfo::GetPartAttribute(position, FIELD_NAME_CURRENT) == FIELD_ATTRIBUTE_SAND_16) {
        StartEffect(NULL, NULL, PARTICLE_CG_SCP_BURY_SAND, &position);
    } else {
        StartEffect(NULL, NULL, PARTICLE_CG_SCP_BURY, &position);
    }
}

// 0x007659BC (name is ours)
void AcPlayer::StartPatEffects(SeadParticleHandle* handle1, SeadParticleHandle* handle2, s32 x, s32 z)
{
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        return;
    }
    if (handle1->GetEmitterSet() != NULL) {
        handle1->Release();
    }
    if (handle2->GetEmitterSet() != NULL) {
        handle2->Release();
    }
    nn::math::VEC3 position;
    FdInfo::ToCenterWorldWithUnitHeight(&position, x, z);
    const PatEffect& effect = s_PatEffects[GetEffectGround(&position)];
    if (effect.first.effectId >= 0) {
        math::Angle16Vec3 rotate = {{0}, {0}, {0}};
        StartEffect(handle1, &rotate, effect.first.effectId, &position);
        if (effect.first.callback != NULL) {
            handle1->SetTransform(&position, &rotate, true);
            handle1->SetPtclCallback(effect.first.callback, -1);
        }
    }
    if (effect.second.effectId >= 0) {
        math::Angle16Vec3 rotate = {{0}, {0}, {0}};
        StartEffect(handle2, &rotate, effect.second.effectId, &position);
        if (effect.second.callback != NULL) {
            handle2->SetTransform(&position, &rotate, true);
            handle2->SetPtclCallback(effect.second.callback, -1);
        }
    }
}

// 0x00764638 (name is ours)
u32 AcPlayer::GetWalkAnim(f32 speed, bool isNet)
{
    if (isNet) {
        return HumanAnimName::NET_POSE_WALK_1;
    }
    // (the initialization image of the array is at 0x00844620)
    struct WalkAnim
    {
        f32 minSpeed;
        u16 anims[2]; // by PlayerModel::Func70F240
    };
    WalkAnim anims[2] = {
        {PLAYER_CONST_887880 * 4.0f, {HumanAnimName::NML_DASH_1_G, HumanAnimName::NML_DASH_1}},
        {PLAYER_CONST_887880 * 3.2f, {HumanAnimName::NML_RUN_1, HumanAnimName::NML_RUN_1}},
    };
    const u32 variant = m_Model.Func70F240(m_ActionFlags.Test(ACTION_FLAG_IS_MALE));
    for (u32 i = 0; i < 2; i++) {
        if (anims[i].minSpeed < speed) {
            return anims[i].anims[variant];
        }
    }
    return HumanAnimName::NML_WALK_1;
}

// 0x00764A8C (name is ours)
f32 AcPlayer::GetWalkAnimSpeed(f32 speed, bool isNet)
{
    f32 base = PLAYER_CONST_887890;
    if (isNet) {
        base *= 0.5f;
    }
    const f32 minSpeed = PLAYER_CONST_88788C * 2.0f;
    f32 ratio;
    if (speed < minSpeed) {
        ratio = 0.01f;
    } else {
        ratio = (speed - minSpeed) / (PLAYER_CONST_887880 * 5.4f - minSpeed);
    }
    return (base + ratio * (1.0f - base)) * PLAYER_CONST_887888;
}

// 0x007648F4 (name is ours)
bool AcPlayer::AdjustStepHeight(nn::math::VEC3* to, const nn::math::VEC3* from)
{
    f32 height;
    if (m_State.flags.Test(PlayerState::FLAG_SITTING_BOAT)) {
        height = FdInfo::GetHeightDefault(*to, FIELD_NAME_CURRENT);
    } else {
        height = FdInfo::GetHeightOrBgHeight(*to, FIELD_NAME_CURRENT);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (to->y < height) {
            to->y = height;
            return true;
        }
        return false;
    }
    switch (m_CurrentAction) {
    case PlayerAction::ENTER_CONNECTION_WALK_2:
    case PlayerAction::ENTER_DOWNTOWN:
    case PlayerAction::ENTER_AUTOCAMP:
    case PlayerAction::EXIT_CONNECTION_WALK_SLOW:
    case PlayerAction::EXIT_CONNECTION_RUN:
    case PlayerAction::EXIT_AUTOCAMP:
        to->y = FdInfo::GetHeightOrBgHeight(*to, FIELD_NAME_CURRENT);
        return true;
    default:
        break;
    }
    // (PlayerAction::CompactXZ::GetPosition, embedded)
    nn::math::VEC3 target;
    target.x = static_cast<f32>(m_State.position.x) * 0.25f;
    target.y = 0.0f;
    target.z = static_cast<f32>(m_State.position.z) * 0.25f;
    target.y = FdInfo::GetHeight(target, FIELD_NAME_CURRENT);
    const f32 ground = FdInfo::GetHeightOrBgHeight(target, FIELD_NAME_CURRENT);
    const f32 before = to->y;
    if (from->y <= height && height <= ground) {
        to->y = height;
    } else if (ground > height || from->y < height) {
        ssys::ma::Chase(&to->y, height, 0.7f);
    } else {
        to->y = height;
    }
    return to->y != before;
}

// 0x00764E24 (name is ours)
nn::math::VEC3 AcPlayer::GetPositionAwayFromTalkNpc() const
{
    const DemoActor* actor = demo::GetTalkActor();
    if (actor != NULL && BsNpcMgr::s_pInstance != NULL) {
        const BsNpcMgr::Vector<AcNpc*>& npcs = BsNpcMgr::s_pInstance->m_Npcs;
        for (u32 i = 0; i < npcs.GetSize(); i++) {
            const f32 radius = PLAYER_CONST_8439E4 * 2.0f + 5.0f;
            if (static_cast<const DemoActor*>(npcs.At(i)) != actor) {
                continue;
            }
            const nn::math::VEC3 center = actor->m_Position;
            const nn::math::VEC3 offset = center - static_cast<const nn::math::VEC3&>(m_Position);
            if (sqrtf(offset.x * offset.x + offset.z * offset.z) >= radius) {
                continue;
            }
            nn::math::VEC3 direction(m_Position.x - center.x, 0.0f, m_Position.z - center.z);
            ssys::ma::NormalizeIfPossible(&direction);
            direction.x *= radius;
            direction.y *= radius;
            direction.z *= radius;
            nn::math::VEC3 position(center.x + direction.x, center.y + direction.y, center.z + direction.z);
            position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
            return position;
        }
    }
    return m_Position;
}

// 0x00765068 (name is ours)
bool AcPlayer::NotifyNearestStrc(const nn::math::VEC3* position)
{
    if (BsStrcMgr::s_InitState != BsStrcMgr::INIT_STATE_READY || BsStrcMgr::s_pInstance == NULL) {
        return false;
    }
    AcStrc* strc = BsStrcMgr::s_pInstance->FindNearestStrc(position);
    if (strc == NULL || strc->oml::framework::Process::GetState() == oml::framework::Process::STATE_CREATED) {
        return false;
    }
    strc->vf_0x7C(1, m_PlayerNo);
    return true;
}

// 0x00763EB4 (name is ours)
const nn::math::VEC3* AcPlayer::GetExitAreaCenter(s8 index) const
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return NULL;
    }
    // 0x009866C4 (guard 0x0094EF04)
    static nn::math::VEC3 s_ExitAreaCenter;
    s_ExitAreaCenter = VEC3_ZERO;
    u32 num = 0;
    for (s32 z = 0; static_cast<u32>(z) < static_cast<u32>(field->GetUnitHeight()); z++) {
        for (s32 x = 0; static_cast<u32>(x) < static_cast<u32>(field->GetUnitWidth()); x++) {
            const s8 area = FdInfo::Get95E740(x, z, FIELD_NAME_CURRENT);
            if (area >= 0 && area == index) {
                nn::math::VEC3 position;
                FdInfo::ToCenterWorld(&position, x, z);
                s_ExitAreaCenter.x += position.x;
                s_ExitAreaCenter.y += position.y;
                s_ExitAreaCenter.z += position.z;
                num++;
            }
        }
    }
    if (num == 0) {
        return NULL;
    }
    const f32 scale = 1.0f / static_cast<f32>(num);
    s_ExitAreaCenter.x *= scale;
    s_ExitAreaCenter.y *= scale;
    s_ExitAreaCenter.z *= scale;
    s_ExitAreaCenter.y = m_Position.y;
    return &s_ExitAreaCenter;
}

// 0x007643B4 (name is ours)
const nn::math::VEC3* AcPlayer::GetExitAreaFrontPosition(u32 index) const
{
    const nn::math::VEC3* center = GetExitAreaCenter(static_cast<s8>(index));
    if (center == NULL) {
        return NULL;
    }
    stage::ExitPoint point;
    if (!stage::GetTransitionMgr()->GetExitPoint(&point, index)) {
        return NULL;
    }
    const math::Angle16 angle = {static_cast<u16>(point.rotation.y.value + 0x8000)};
    nn::math::VEC3 offset(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_ZF);
    ssys::ma::RotateY(&offset, angle);
    // 0x009866D0 (guard 0x0094EF08)
    static nn::math::VEC3 s_ExitAreaFrontPosition;
    s_ExitAreaFrontPosition = *center + offset;
    return &s_ExitAreaFrontPosition;
}

// 0x00765C00 (name is ours)
nn::math::VEC3 AcPlayer::GetFaintPosition() const
{
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        const nn::math::VEC3* position = GetHouseFrontPosition();
        if (position != NULL) {
            return *position;
        }
    } else if (stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent())) {
        if (IsStructurePlaced(GetTownHallStructure())) {
            return nn::math::VEC3(1024.0f, 0.0f, 528.0f);
        }
    } else if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        const nn::math::VEC3* position = GetExitAreaFrontPosition(0);
        if (position != NULL) {
            return *position;
        }
    }
    return GetFaintFallbackPosition();
}

// 0x00766BAC (name is ours)
nn::math::VEC3 AcPlayer::GetFaintFallbackPosition() const
{
    nn::math::VEC3 position = m_Position;
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        if (IsStructurePlaced(GetTownHallStructure())) {
            GetStructurePosition(&position, GetTownHallStructure());
            position.z += FdInfo::UNIT_WORLD_SIZE_XF;
            position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
        }
    } else if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
        if (IsStructurePlaced(STRUCTURE_ISLAND_HUT)) {
            GetStructurePosition(&position, STRUCTURE_ISLAND_HUT);
            position.z += FdInfo::UNIT_WORLD_SIZE_XF;
            position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
        }
    } else if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
        if (BsNpcMgr::s_pInstance != NULL) {
            const AcNpc* npc = BsNpcMgr::s_pInstance->FindNpcByModel("ttl");
            if (npc != NULL) {
                position.x = npc->m_Position.x;
                position.y = npc->m_Position.y;
                position.z = npc->m_Position.z + FdInfo::UNIT_WORLD_SIZE_XF;
                position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
            }
        }
    }
    return position;
}

// 0x00769754 (name is ours)
s32 AcPlayer::GetQuarterPrice(const SvFgName* item)
{
    const s32 price = item->GetItemPrice();
    if (price > 0) {
        return price / 4;
    }
    return 0;
}

// 0x00763090 (name is ours)
bool AcPlayer::IsOutsideCameraView(f32 stationRatio)
{
    if (g_PlayerWork.flags.flags1 & UnknownAAEAD4::FLAG1_UNKNOWN_0) {
        return true;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        return false;
    }
    if (BsCamera::s_pInstance == NULL) {
        return true;
    }
    const nn::math::VEC3 offset = static_cast<const nn::math::VEC3&>(m_Position) - BsCamera::s_pInstance->m_pCamera->m_Target;
    const f32 t = 1.0f - stationRatio;
    const f32 s = 1.0f - t;
    const f32 unit = FdInfo::UNIT_WORLD_SIZE_XF;
    if (fabsf(offset.x) > (PLAYER_CONST_887C34 * t + s * 13.0f) * unit) {
        return true;
    }
    if (offset.z < (PLAYER_CONST_887C3C * t + s * -16.0f) * unit) {
        return true;
    }
    if (offset.z > (PLAYER_CONST_887C38 * t + s * 7.0f) * unit) {
        return true;
    }
    return false;
}

// 0x007691A8 (name is ours; a copy of a header inline function in the original)
bool AcPlayer::CanKeepHeldItemAt(const SvFgName* item, stage::Name stage)
{
    const item::OutfitParam* param = item::GetOutfitParam(item);
    if (param == NULL) {
        return false;
    }
    const u32 part = param->part;
    if (part >= item::CLOTHES_PART_NUM || part != item::CLOTHES_PART_TOOL) {
        return false;
    }
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage)) {
        return false;
    }
    if (!stage::IsKind(stage::KIND_VILLAGE, stage) && !stage::IsKind(stage::KIND_ISLAND, stage)) {
        stage::IsKind(stage::KIND_TOUR, stage);
    }
    return true;
}

// 0x0076478C (name is ours; a copy of a header inline function in the original)
void AcPlayer::StartWaterEffectsAt(s32 x, s32 z)
{
    const s32 area = GetHeldCanArea();
    fgobj::StartWaterEffects(x, z, m_Position.y, area, m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED));
}

// 0x00765B14 (name is ours; a copy of a header inline function in the original)
void AcPlayer::WaterAt(s32 x, s32 z)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const s32 area = GetHeldCanArea();
    fgobj::Water(x, z, area, false);
}

// 0x00765B90 (name is ours; a copy of a header inline function in the original)
void AcPlayer::FinishPendingPlaceRequest()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        fgobj::FinishPendingRequest();
    }
}

// 0x00764494 (name is ours; a copy of a header inline function in the original)
void AcPlayer::EndOwnDemoOrder5()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayerEndDemoOrder5();
    }
}

// 0x007644AC (name is ours; a copy of a header inline function in the original, no caller in code.bin)
bool AcPlayer::StartRotateTouchedFtrLeft()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return ftr::g_Touch.StartRotateLeft();
    }
    return false;
}

// 0x007644CC (name is ours; a copy of a header inline function in the original, no caller in code.bin)
bool AcPlayer::StartRotateTouchedFtrRight()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return ftr::g_Touch.StartRotateRight();
    }
    return false;
}

// 0x00764774 (name is ours; a copy of a header inline function in the original)
void AcPlayer::CancelPendingPlaceRequest()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        fgobj::CancelPendingRequest();
    }
}

// 0x0076551C (name is ours; a copy of a header inline function in the original)
bool AcPlayer::CanMoveFtrFromSeat()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || !m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR) ||
        !ftr::CanMoveFtr()) {
        return false;
    }
    if (!m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        return false;
    }
    nn::math::VEC3 front;
    CalcPositionAtAngle(&front, &m_Position, m_Rotation.y, FdInfo::UNIT_WORLD_SIZE_ZF);
    front.y = FdInfo::GetHeight(front, FIELD_NAME_CURRENT);
    const void* object = ftr::GetUnitMap()->GetActorAt(&front, 1);
    if (object != NULL && !static_cast<AcFtr*>(const_cast<void*>(object))->IsRoomParamFlag2() && !static_cast<AcFtr*>(const_cast<void*>(object))->IsWallItem()) {
        return true;
    }
    object = ftr::GetUnitMap()->GetActorAt(&front, 0);
    if (object != NULL && !static_cast<AcFtr*>(const_cast<void*>(object))->IsRoomParamFlag2() && !static_cast<AcFtr*>(const_cast<void*>(object))->IsWallItem()) {
        return true;
    }
    return false;
}

// 0x00765DE4 (name is ours; a copy of a header inline function in the original)
bool AcPlayer::IsOnCreditsSeat()
{
    if (!stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        return false;
    }
    const SvFgName item = ftr::GetVillageFtrItemAt(&static_cast<const nn::math::VEC3&>(m_Position));
    const u16 id = item.GetFgNameId();
    return id == SvFgName::NAME_UNKNOWN_SEAT_2070_INVISIBLE || id == SvFgName::NAME_UNKNOWN_SEAT_2071_INVISIBLE ||
           id == SvFgName::NAME_UNKNOWN_SEAT_2072_INVISIBLE;
}

// 0x00766AC8 (name is ours; a copy of a header inline function in the original)
s32 AcPlayer::CheckStandupLeft(const nn::math::VEC3* position, math::Angle16 angle)
{
    nn::math::VEC3 point = *position;
    if (!m_State.flags2.Test(PlayerState::FLAG2_SITTING_STRC)) {
        CalcPositionAtAngle(&point, position, angle, -GetSitdownOffset());
        point.y = FdInfo::GetHeight(point, FIELD_NAME_CURRENT);
    }
    return ftr::CheckStandupLeft(&point, angle);
}

// 0x00766D08 (name is ours; a copy of a header inline function in the original)
s32 AcPlayer::CheckStandupRight(const nn::math::VEC3* position, math::Angle16 angle)
{
    nn::math::VEC3 point = *position;
    if (!m_State.flags2.Test(PlayerState::FLAG2_SITTING_STRC)) {
        CalcPositionAtAngle(&point, position, angle, -GetSitdownOffset());
        point.y = FdInfo::GetHeight(point, FIELD_NAME_CURRENT);
    }
    return ftr::CheckStandupRight(&point, angle);
}

// 0x00769704 (name is ours; a copy of a header inline function in the original)
bool AcPlayer::IsSilverTool(const SvFgName* item)
{
    const u32 id = item->id & 0x7FFF;
    return id == SvFgName::NAME_SILVER_AXE || id == SvFgName::NAME_SILVER_NET || id == SvFgName::NAME_SILVER_ROD ||
           id == SvFgName::NAME_SILVER_SHOVEL || id == SvFgName::NAME_SILVER_CAN ||
           id == SvFgName::NAME_SILVER_SLINGSHOT;
}

// 0x007632E4 (name is ours; a copy of a header inline function in the original)
bool AcPlayer::GetToolPoints(nn::math::VEC3* point0, nn::math::VEC3* point1, nn::math::VEC3* point2,
                             nn::math::VEC3* point3)
{
    return ToolBank::GetToolPoints(point0, point1, point2, point3, &m_Model);
}

// 0x00763340 (name is ours; a copy of a header inline function in the original)
bool AcPlayer::IsItemUnlocked(const SvFgName& item) const
{
    const SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return false;
    }
    return player->unlockedItems.IsUnlocked(item);
}

// 0x00766534 (name is ours; a copy of a header inline function in the original)
bool AcPlayer::HasCaughtAllInsects() const
{
    const SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return false;
    }
    return player->unlockedItems.IsKindComplete(item::KIND_INSECT);
}

// 0x00766098 (name is ours; a copy of a header inline function in the original)
bool AcPlayer::HasCaughtAllFish() const
{
    const SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return false;
    }
    return player->unlockedItems.IsKindComplete(item::KIND_FISH);
}

// 0x0076437C (name is ours; a copy of a header inline function in the original)
bool AcPlayer::HasItemKindInPockets(item::Kind kind) const
{
    const SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return false;
    }
    return player->inventory.ContainsKind(kind, SvPlayerInventory::ITEM_APPEARANCE_DEFAULT);
}

// 0x00766650 (name is ours; a copy of a header inline function in the original)
bool AcPlayer::HasCaughtAllSeaCreatures() const
{
    const SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return false;
    }
    return player->unlockedItems.IsKindComplete(item::KIND_DIVE_FISH);
}

// 0x00683C58 (name is ours)
void AcPlayer::NotifyMoveOutPitfall()
{
    if (BsNpcMgr::s_pInstance != NULL) {
        BsNpcMgr::s_pInstance->OnMoveOutPitfall();
    }
}

// 0x0067F414 (name is ours)
bool AcPlayer::DriftWithCurrent()
{
    const u8 attribute = GetAttribute95E93EAt(m_Position, FIELD_NAME_CURRENT);
    if (attribute == 0) {
        return false;
    }
    if (attribute != 1) {
        return false;
    }
    const u8 flow = GetAttribute95E83FAt(m_Position, FIELD_NAME_CURRENT);
    if (flow == FIELD_FLOW_NONE) {
        return false;
    }
    const f32 speed = PLAYER_CONST_88794C * 0.5f * 10.0f;
    const u16 angle = flow << 13;
    const f32 x = nn::math::SinIdx(angle) * speed;
    const f32 z = nn::math::CosIdx(angle) * speed;
    m_Position.x += x;
    m_Position.z += z;
    return true;
}

// 0x0067F4C0 (name is ours)
bool AcPlayer::GetBoatMatrix(nn::math::MTX34* out)
{
    if (BsStrcMgr::s_InitState != BsStrcMgr::INIT_STATE_READY || BsStrcMgr::s_pInstance == NULL) {
        return false;
    }
    Actor* boat = BsStrcMgr::s_pInstance->GetBoat();
    if (boat == NULL) {
        return false;
    }
    Func150160(boat, out);
    return true;
}

// 0x0067F518 (name is ours)
s32 AcPlayer::FindDiveSpot(const nn::math::VEC3_* position, nn::math::VEC3* out)
{
    for (u32 i = 0; i < BsFishFieldMgr::GetWaterItemNum(); i++) {
        SvFgName item;
        nn::math::VEC3 spot;
        if (BsFishFieldMgr::s_pInstance != NULL && BsFishFieldMgr::s_pInstance->GetActiveWaterItem(i, &spot, &item)) {
            const nn::math::VEC3 delta(position->x - spot.x, position->y - spot.y, position->z - spot.z);
            if (sqrtf(delta.x * delta.x + delta.z * delta.z) <= PLAYER_CONST_887A3C) {
                if (out != NULL) {
                    *out = spot;
                }
                return i;
            }
        }
    }
    return -1;
}

// 0x0067F618 (name is ours)
bool AcPlayer::TryInterruptByInput(bool withButtons)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || m_Stamps[2].unknown10[3] == 0) {
        return false;
    }
    if (m_Stamps[2].stamp.position.z != 0.0f && StartRest(GetInterruptIdleFrame())) {
        return true;
    }
    if (withButtons &&
        (m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_DPAD_LEFT) || m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_DPAD_RIGHT) ||
         m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_DPAD_DOWN))) {
        if (StartRest(GetInterruptIdleFrame())) {
            return true;
        }
    }
    if (!CheckStartButtonActions(true)) {
        return false;
    }
    if (!StartRest(GetInterruptIdleFrame())) {
        return false;
    }
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_59);
    return true;
}

// 0x0067F718 (name is ours)
bool AcPlayer::TryStartLeaveWater(u32 needButton)
{
    if (needButton != 0 && !Func7636DC()) {
        return false;
    }
    if (m_CurrentAction != PlayerAction::SWIM_FAST && m_CurrentAction != PlayerAction::SWIM_SLOW) {
        return false;
    }
    const f32 distances[3] = {
        FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f,
        FdInfo::UNIT_WORLD_SIZE_ZF * 2.35f,
        static_cast<f32>(PLAYER_CONST_887944),
    };
    for (u32 i = 0; i < 3; i++) {
        nn::math::VEC3 target;
        CalcPositionAtAngle(&target, &m_Position, m_Rotation.y, distances[i]);
        target.y = FdInfo::GetHeight(target, FIELD_NAME_CURRENT);
        if (CanLeaveWaterAt(&target, 15.0f)) {
            StartLeaveWater(target, m_Rotation.y);
            return true;
        }
    }
    for (u32 i = 0; i < 3; i++) {
        const f32 distance = distances[i];
        nn::math::VEC3 target;
        CalcPositionAtAngle(&target, &m_Position, m_Rotation.y, distance);
        target.y = FdInfo::GetHeight(target, FIELD_NAME_CURRENT);
        for (s32 angle = 0; angle < 0x10000; angle += 0x2000) {
            if (ssys::ma::GetAngleDistance(m_Rotation.y.value, static_cast<s16>(angle)) > 0x2800) {
                continue;
            }
            CalcPositionAtAngle(&target, &m_Position, math::Angle16::Make(angle), distance);
            target.y = FdInfo::GetHeight(target, FIELD_NAME_CURRENT);
            if (CanLeaveWaterAt(&target, 15.0f)) {
                const math::Angle16 direction = {static_cast<u16>(angle)};
                StartLeaveWater(target, direction);
                return true;
            }
        }
    }
    return false;
}

// 0x007638F0 (name is ours)
bool AcPlayer::CanLeaveWaterAt(const nn::math::VEC3* target, f32 radius) const
{
    nn::math::VEC3 center = *target;
    center.y = m_Position.y;
    if (!FdInfo::IsShorePosition(center, FIELD_NAME_CURRENT)) {
        return false;
    }
    for (s32 angle = 0; angle < 0x10000; angle += 0x1000) {
        nn::math::VEC3 position = center;
        position.x += radius * nn::math::CosIdx(angle);
        position.z += radius * nn::math::SinIdx(angle);
        if (!FdInfo::IsShorePosition(position, FIELD_NAME_CURRENT)) {
            return false;
        }
    }
    for (u32 i = 0; i < 4; i++) {
        const AcPlayer* player = PlayerGetActorCopy(static_cast<netgame::PlayerNo>(i), false);
        if (player == NULL || player == this) {
            continue;
        }
        const f32 dx = player->m_Position.x - target->x;
        const f32 dz = player->m_Position.z - target->z;
        if (dx * dx + dz * dz < 1024.0f) {
            return false;
        }
    }
    if (BsNpcMgr::s_pInstance != NULL) {
        for (u32 i = 0; i < BsNpcMgr::s_pInstance->m_Npcs.GetSize(); i++) {
            const AcNpc* npc = i < BsNpcMgr::s_pInstance->m_Npcs.GetSize() ? BsNpcMgr::s_pInstance->m_Npcs.first[i] : NULL;
            if (npc == NULL) {
                continue;
            }
            const f32 dx = npc->m_Position.x - target->x;
            const f32 dz = npc->m_Position.z - target->z;
            const f32 distance = npc->m_Cylinder.m_Radius + 16.0f;
            if (distance * distance > dx * dx + dz * dz) {
                return false;
            }
        }
    }
    return true;
}

// 0x00688004 (name is ours)
nn::math::VEC3 AcPlayer::GetBoatSeatOffset(u32 seat)
{
    if (BsStrcMgr::s_InitState != BsStrcMgr::INIT_STATE_READY || BsStrcMgr::s_pInstance == NULL) {
        return VEC3_ZERO;
    }
    Actor* boat = BsStrcMgr::s_pInstance->GetBoat();
    if (boat == NULL) {
        return VEC3_ZERO;
    }
    nn::math::VEC3 offset;
    Func1502D8(boat, &offset, seat);
    return offset;
}

// 0x0066AE24 (name is ours)
math::Angle16 AcPlayer::GetBoatAngleY()
{
    const math::Angle16 none = {0x2000};
    if (BsStrcMgr::s_InitState == BsStrcMgr::INIT_STATE_READY && BsStrcMgr::s_pInstance != NULL) {
        const Actor* boat = BsStrcMgr::s_pInstance->GetBoat();
        if (boat != NULL) {
            return boat->m_Rotation.y;
        }
    }
    return none;
}

// 0x00766580 (name is ours; a copy of a header inline function in the original)
u8 AcPlayer::GetBoatSeat() const
{
    if (!PlayerHasBoatSeat(static_cast<netgame::PlayerNo>(m_PlayerNo))) {
        return m_PlayerNo & 3;
    }
    return PlayerGetBoatSeat(static_cast<netgame::PlayerNo>(m_PlayerNo));
}

// 0x00764D9C (name is ours; a copy of a header inline function in the original)
nn::math::VEC3 AcPlayer::GetBoatPosition() const
{
    if (BsStrcMgr::s_InitState == BsStrcMgr::INIT_STATE_READY && BsStrcMgr::s_pInstance != NULL) {
        const Actor* boat = BsStrcMgr::s_pInstance->GetBoat();
        if (boat != NULL) {
            return boat->m_Position;
        }
    }
    return m_Position;
}

// 0x007666D4 (name is ours; a copy of a header inline function in the original)
nn::math::VEC3 AcPlayer::GetBoatSeatPosition() const
{
    nn::math::MTX34 matrix;
    if (GetBoatMatrix(&matrix)) {
        const nn::math::VEC3 offset = GetBoatSeatOffset(GetBoatSeat());
        nn::math::VEC3 position;
        sead::Vector3CalcCtr<f32>::mul(position, matrix, offset);
        return position;
    }
    return GetBoatPosition();
}

// 0x00766840 (name is ours; a copy of a header inline function in the original)
nn::math::VEC3 AcPlayer::GetBoatStepPosition() const
{
    nn::math::MTX34 matrix;
    if (!GetBoatMatrix(&matrix)) {
        return VEC3_ZERO;
    }
    const u8 seat = GetBoatSeat();
    f32 x[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    x[0] = PLAYER_CONST_887B1C;
    x[2] = PLAYER_CONST_887B34;
    f32 z[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    z[0] = PLAYER_CONST_887B20;
    z[2] = PLAYER_CONST_887B38;
    const f32 stepX = x[seat & 3];
    const f32 stepZ = z[seat & 3];
    if (static_cast<s32>(stepX) == 0 && static_cast<s32>(stepZ) == 0) {
        return VEC3_ZERO;
    }
    const nn::math::VEC3 offset(stepX, PLAYER_CONST_887B14, stepZ);
    nn::math::VEC3 position;
    sead::Vector3CalcCtr<f32>::mul(position, matrix, offset);
    return position;
}

// 0x00766954 (name is ours; a copy of a header inline function in the original)
nn::math::VEC3 AcPlayer::GetBoatGetUpStepPosition() const
{
    nn::math::MTX34 matrix;
    if (!GetBoatMatrix(&matrix)) {
        return VEC3_ZERO;
    }
    const u8 seat = GetBoatSeat();
    f32 x[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    x[0] = PLAYER_CONST_887B24;
    x[2] = PLAYER_CONST_887B3C;
    f32 z[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    z[0] = PLAYER_CONST_887B28;
    z[2] = PLAYER_CONST_887B40;
    const f32 stepX = x[seat & 3];
    const f32 stepZ = z[seat & 3];
    if (static_cast<s32>(stepX) == 0 && static_cast<s32>(stepZ) == 0) {
        return GetBoatSeatPosition();
    }
    const nn::math::VEC3 offset(stepX, PLAYER_CONST_887B14, stepZ);
    nn::math::VEC3 position;
    sead::Vector3CalcCtr<f32>::mul(position, matrix, offset);
    return position;
}

// 0x00766D70 (name is ours; a copy of a header inline function in the original)
nn::math::VEC3 AcPlayer::GetBoatDockPosition() const
{
    const u8 seat = GetBoatSeat();
    const f32 offsets[4] = {PLAYER_CONST_887B18, PLAYER_CONST_887B2C, PLAYER_CONST_887B30, PLAYER_CONST_887B44};
    nn::math::VEC3 position = GetDockBasePosition();
    const f32 offset = offsets[seat & 3];
    position.x += offset;
    position.z += offset;
    position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
    return position;
}

// 0x0076567C (name is ours; a copy of a header inline function in the original)
nn::math::VEC3 AcPlayer::GetDockBasePosition() const
{
    nn::math::VEC3 position;
    nn::math::VEC3_ structure;
    if (GetStructureUnitPosition(&structure, STRUCTURE_ISLAND_STORAGE_BIN)) {
        position = structure;
    } else {
        position = m_Position;
    }
    position.x -= FdInfo::UNIT_WORLD_SIZE_XF + FdInfo::UNIT_WORLD_SIZE_HALF_ZF * 0.5f;
    position.z += FdInfo::UNIT_WORLD_SIZE_ZF * 4.0f;
    position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
    return position;
}

// 0x00764D50 (name is ours; a copy of a header inline function in the original)
void AcPlayer::RockBoat()
{
    if (BsStrcMgr::s_InitState == BsStrcMgr::INIT_STATE_READY && BsStrcMgr::s_pInstance != NULL) {
        Actor* boat = BsStrcMgr::s_pInstance->GetBoat();
        if (boat != NULL) {
            GetBoatPart(boat)->isRocked = 1;
        }
    }
}

// 0x007631EC (name is ours; a copy of a header inline function in the original)
bool AcPlayer::IsPocketsFull() const
{
    const SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return false;
    }
    return player->inventory.FindEmptySlot() < 0;
}

// 0x00658794
void AcPlayer::UpdateDiveEnd()
{
    const ActionDiveEnd* data = m_State.GetActionData<ActionDiveEnd>();
    SvFgName item;
    item.SetWord(data->item);
    const bool isUsual = item.IsUsual();
    if (m_Model.m_AnimIds[0] == HumanAnimName::SWIM_UP_1) {
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::SWIM_UP_1);
        const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
        const f32 fadeFrame = frameSize * 0.5f;
        m_Model.FadeBrightness(1.0f, static_cast<s32>(fadeFrame - m_Model.GetAnimFrame(0)));
    }
    UpdateDiveShadow(data->unknown4.Get() *
               (static_cast<f32>(m_UnknownB2E) / static_cast<f32>(PLAYER_CONST_8879B0)));
    if (m_Model.m_AnimIds[0] != HumanAnimName::SWIM_UP_1 && m_UnknownB30 == 0) {
        PlayAnim(HumanAnimName::SWIM_UP_1, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        SetTargetSpeed(0.0f, 0.3f);
        UpdateSpeed();
        if (m_Model.m_AnimIds[0] == HumanAnimName::SWIM_UP_1) {
            if (m_Model.GetAnimFrame(0) >= 32.0f && TryStartJellySting()) {
                return;
            }
            if (isUsual) {
                TurnTo(0, 9, 0x1000, 0x100);
                if (m_MapPositionF.y >= -0.5f) {
                    PlayerState* state = GetScratchState();
                    ActionDiveCatch* catchData = state->GetActionData<ActionDiveCatch>();
                    memcpy(&catchData->item, &item, sizeof(catchData->item));
                    catchData->isPocketsFull = IsPocketsFull();
                    catchData->isAllCaught = 0;
                    catchData->isEncyclopedia = 0;
                    catchData->canSwap = 0;
                    catchData->isAnimFinished = 0;
                    DoAction(PlayerAction::DIVE_CATCH, state, false);
                    return;
                }
            } else if (m_UnknownB2C >= PLAYER_CONST_887970 >> 1 && m_Stamps[2].unknown10[3] != 0 &&
                       m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_A)) {
                PlayerState* state = GetScratchState();
                ActionSwimFast* swimData = state->GetActionData<ActionSwimFast>();
                swimData->unknown0 = 1;
                swimData->frame.Set(1.0f);
                DoAction(PlayerAction::SWIM_FAST, state, false);
                return;
            }
            if (m_Model.IsAnimFinished(0)) {
                DoAction(PlayerAction::SWIM_SLOW, NULL, false);
                return;
            }
        }
    }
    if (m_Model.m_AnimIds[0] == HumanAnimName::SWIM_UP_1) {
        UpdateDiveRiseEffects(true);
    }
    if (m_UnknownB30 != 0) {
        m_UnknownB30--;
    }
    if (m_UnknownB2E != 0) {
        m_UnknownB2E--;
    }
    if (m_Model.m_AnimIds[0] == HumanAnimName::SWIM_UP_1 && m_UnknownB2C < PLAYER_CONST_887970 >> 1) {
        m_UnknownB2C++;
    }
}

// 0x00658B04
void AcPlayer::UpdateDoorExit()
{
    struct DoorExitAnim
    {
        u16 anim;
        f32 morphFrames;
    };

    const ActionDoorExit* data = m_State.GetActionData<ActionDoorExit>();
    u32 kind = data->unknown0;
    if (kind >= 7) {
        kind = 0;
    }
    const bool isKind0 = kind == 0;
    const bool isKind6 = !isKind0 && kind == 6;
    // (the initialization image 0x008445BC)
    const DoorExitAnim anims[7] = {
        {HumanAnimName::DOOR_OUT_1, PLAYER_CONST_887A28},     {HumanAnimName::NODOOR_OUT_1, PLAYER_CONST_887A28},
        {HumanAnimName::NODOOR_TENT_OUT_1, PLAYER_CONST_887A28}, {HumanAnimName::DOOR_OUT_1, PLAYER_CONST_887A28},
        {HumanAnimName::PHOTOBOX_OUT_1, PLAYER_CONST_887A28}, {HumanAnimName::DEPART_OUT_1, 0.0f},
        {HumanAnimName::R_VCAR_OUT_1, 0.0f},
    };
    if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_41)) {
        u8 result;
        if (!Func76573C(static_cast<const nn::math::VEC3*>(&m_Position), &result) && result == 2) {
            return;
        }
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_41);
    }
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_41) && m_Unknown1518 == 0) {
        m_Unknown154C = 0.0f;
        if (isKind0) {
            m_Model.SetAnimSpeed(0, 1.0f);
        } else {
            const DoorExitAnim& anim = anims[kind];
            PlayAnim(anim.anim, 0.0f, 0, 1.0f, 0, anim.morphFrames, anim.morphFrames, anim.morphFrames, 1);
            m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
        }
        if (kind == 4) {
            m_Model.SetBrightness(1.0f);
        } else {
            m_Model.SetBrightness(GetDoorExitBrightness(kind, m_Model.GetAnimFrame(0)));
        }
    } else if (kind == 5) {
        m_Model.SetBrightness(0.0f);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_13);
    } else if (kind == 4) {
        m_Model.SetBrightness(1.0f);
    } else {
        m_Model.SetBrightness(0.0f);
    }
    // (the original compares the entry of the kind in all seven passes)
    bool isFound = false;
    for (u32 i = 0; i < 7; i++) {
        if (anims[kind].anim == m_Model.m_AnimIds[0]) {
            isFound = true;
            break;
        }
    }
    if (isFound) {
        if (isKind6) {
            const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::R_VCAR_OUT_1);
            const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
            m_Unknown858 = CalcClampedRatio(m_Model.GetAnimFrame(0), frameSize - 30.0f, frameSize - 1.0f);
            if (m_Unknown858 == 0.0f) {
                m_Unknown858 = 0.01f;
            }
        }
        if (m_Model.GetAnimSpeed(0) != 0.0f && m_Model.IsAnimFinished(0)) {
            if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
                m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
                m_Model.SetBrightness(1.0f);
                return;
            }
            const SvPlayerOutfit* outfit = GetOutfitOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
            UpdateFossilDigTourScore();
            // (the original tests the bit 1 and clears the bit 0)
            if (g_PlayerWork.unkFlags.Test(PlayerWork::UNK_FLAG_1)) {
                g_PlayerWork.unkFlags.Clear(PlayerWork::UNK_FLAG_0);
                if (DoEmoticonAction(EMOTICON_SLEEPY, 3, 0, 0, 0, 0, 2, 0)) {
                    return;
                }
            }
            if (g_PlayerWork.unkFlags.Test(PlayerWork::UNK_FLAG_0)) {
                g_PlayerWork.unkFlags.Clear(PlayerWork::UNK_FLAG_0);
                if (Func67FAF8(&g_PlayerWork.own.announcement, 0)) {
                    return;
                }
            }
            if (IsDreamNetgame()) {
                Func6741B4(true);
                return;
            }
            if (!g_PlayerWork.unkFlags.Test(PlayerWork::UNK_FLAG_2)) {
                g_PlayerWork.unkFlags.On(PlayerWork::UNK_FLAG_2);
                if (GetRandom(4) == 0) {
                    const bool isSnow = weather::IsSnowCoverSeason();
                    bool isHatEmpty;
                    const SvFgName* tops;
                    if (outfit == NULL) {
                        tops = &SvFgName::s_Empty;
                        isHatEmpty = false;
                    } else {
                        isHatEmpty = outfit->GetShoes()->IsEmpty();
                        tops = outfit->GetTopWear();
                    }
                    SvFgName item = *tops;
                    const item::ParamKind topsKind = GetItemParamKind(&item);
                    if (isSnow) {
                        if (topsKind == item::PARAM_KIND_DRESS_SLEEVELESS || topsKind == item::PARAM_KIND_TOPS_SLEEVELESS) {
                            if (DoEmoticonAction(EMOTICON_SNEEZING, 3, 0, 0, 0, 0, 0, 0)) {
                                return;
                            }
                        } else if (isHatEmpty) {
                            if (DoEmoticonAction(EMOTICON_FEARFUL, 3, 0, 0, 0, 0, 0, 0)) {
                                return;
                            }
                        }
                    } else if (time::GetCurrentSeason() == time::SEASON_SUMMER && IsWeatherClearOrLightClouds() &&
                               (topsKind == item::PARAM_KIND_DRESS_LONG_SLEEVES ||
                                topsKind == item::PARAM_KIND_TOPS_LONG_SLEEVES)) {
                        if (DoEmoticonAction(EMOTICON_HOT, 3, 0, 0, 0, 0, 0, 0)) {
                            return;
                        }
                    }
                }
            }
            Func6741B4(true);
        }
    } else if (isKind6) {
        m_Unknown858 = 0.01f;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_41) && m_Unknown1518 != 0) {
        m_Unknown1518 = m_Unknown1518 >= 1 ? m_Unknown1518 - 1 : 0;
    }
    m_Unknown85C = m_Position.y;
}

// 0x006590EC
void AcPlayer::UpdateNetSlip()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (m_Unknown5BA[4] == 0) {
        SetTargetSpeed(0.0f, PLAYER_CONST_8878C4);
        UpdateSpeed();
    } else {
        m_Unknown5BA[4] = m_Unknown5BA[4] >= 1 ? m_Unknown5BA[4] - 1 : 0;
        if (m_Unknown5BA[4] == 0) {
            PlaySe(SE_ACT_BRAKE, true);
        }
    }
    const math::Angle16Vec3 rotate = {{0}, {static_cast<u16>(m_Rotation.y.value + 0x8000)}, {0}};
    m_Model.GetBonePosition(&m_RightFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_R_FOOT_3], true);
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_32)) {
        m_FootMark.MoveLast(&m_RightFootPosition, &rotate);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        const math::Angle16Vec3 effectRotate = {{0}, m_Rotation.y, {0}};
        m_ParticleC34.SetTransform(&m_RightFootPosition, &effectRotate, true);
    }
    const bool isHit = m_MoveTest.IsHit(bgcheck::MoveTest::HIT_SIDES) || m_Body4FC.IsTouching(0x7FFFFFFF);
    bool isDone;
    if (m_Unknown5BA[3] == 0) {
        isDone = true;
    } else {
        m_Unknown5BA[3] = m_Unknown5BA[3] >= 1 ? m_Unknown5BA[3] - 1 : 0;
        isDone = m_Unknown5BA[3] == 0;
    }
    if (!isDone && !isHit) {
        return;
    }
    if (m_Stamps[2].unknown10[3] == 0 || m_Stamps[2].stamp.position.z == 0.0f || isHit) {
        DoAction(PlayerAction::NET_IDLE, NULL, false);
    } else {
        DoAction(PlayerAction::NET_WALK, NULL, false);
    }
}

// 0x00659338
void AcPlayer::UpdateThrowInsectfish()
{
    const ActionThrowInsectfish* data = m_State.GetActionData<ActionThrowInsectfish>();
    const u8 unknown9 = data->unknown9;
    SvFgNameWord item(&data->item);
    if (data->unknown8 != 0) {
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            if (unknown9 == 1) {
                PlayMenuThinkAnim(8.0f);
            } else {
                PlayWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
            }
            return;
        }
        if (m_Unknown844 >= 0) {
            const fgobj::PlaceRequest::State state = fgobj::GetPlaceRequestState(m_Unknown844);
            if (state == fgobj::PlaceRequest::STATE_IN_PROGRESS) {
                return;
            }
            if (state == fgobj::PlaceRequest::STATE_SUCCESS) {
                StartRest(8.0f);
                return;
            }
        }
        if (unknown9 == 1) {
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionFixed>()->Set(8.0f);
            DoAction(PlayerAction::THINK, state, false);
        } else {
            StartRest(8.0f);
        }
        return;
    }
    u8 isShown = 0;
    const nn::math::VEC3* position = BsShowMgr::GetShownPosition(m_PlayerNo, &isShown);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && static_cast<s8>(isShown) &&
        m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        if (position != NULL) {
            MarkShownPosition(position);
        }
    }
    if (position != NULL) {
        nn::math::VEC3 target = *position;
        target.y = PLAYER_CONST_8878BC + position->y;
        m_Model.m_HeadCtrl.SetTarget(&target, 20, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[1]);
        return;
    }
    const bool isSwimming = m_State.flags.Test(PlayerState::FLAG_SWIMMING);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (isSwimming) {
            DoAction(PlayerAction::SWIM_SLOW, NULL, false);
        } else if (unknown9 == 1) {
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionFixed>()->Set(8.0f);
            DoAction(PlayerAction::THINK, state, false);
        } else {
            StartIdleOrRetrieveTool(8.0f, false);
        }
    } else if (isSwimming) {
        PlayAnim(HumanAnimName::SWIM_WAIT_1, 0.0f, 1, 1.0f, 0, 16.0f, 16.0f, 16.0f, 1);
    } else if (unknown9 == 1) {
        PlayMenuThinkAnim(8.0f);
    } else {
        PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
    }
}

// 0x00659640
void AcPlayer::EndFtrBedStandup(PlayerAction::Name, PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        state->flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        state->flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        state->chairDist = 0;
        state->flags.Set(PlayerState::FLAG_SWIMMING, false);
    }

    const ActionFtrBedStandup* data = m_State.GetActionData<ActionFtrBedStandup>();
    nn::math::VEC3 bed;
    data->position.GetPositionOnUnit(&bed);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    const bool isRightSide = data->unknown5 != 0;
    const bool isPlace = data->unknown6 == 2;
    nn::math::VEC3 position;
    math::Angle16 sideAngle;
    sideAngle.value = 0;
    GetBedSidePosition(&position, &sideAngle, &bed, angle, isRightSide);

    const math::Angle16Vec3 rotation = {{0}, sideAngle, {0}};
    m_Rotation = rotation;
    m_BackupRotation = rotation;
    m_Position = position;
    m_BackupPosition = position;
    m_Unknown53C.Set(VEC3_ZERO);
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    ClearRootTranslation();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ftr::ReleaseSeat(this);
    } else {
        PlayNmlWaitAnim(0.0f);
    }
    if (stage::IsOutdoorField() && isPlace) {
        StartPlaceActionAtPosition(&position);
    }
}

// 0x00659810
void AcPlayer::EndDiveBegin(PlayerAction::Name, PlayerState*)
{
    StopMove();
}

// 0x0065981C
void AcPlayer::EndDoorEnter(PlayerAction::Name, PlayerState*)
{
    const ActionDoorEnter* data = m_State.GetActionData<ActionDoorEnter>();
    u32 kind = data->unknown0;
    if (kind >= 7) {
        kind = 0;
    }
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    m_Position = position;
    m_Rotation.y.value = static_cast<u16>(data->angle << 8);
    if (kind != 4) {
        m_Model.SetBrightness(0.0f);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // (the next stage went to a call that armlink removed)
        stage::GetNext();
    }
}

// 0x006598C4
void AcPlayer::EndPickUpMain(PlayerAction::Name, PlayerState*)
{
    ProcessPickUpPlace();
    ResetUnknown84C();
}

// 0x006598DC
void AcPlayer::EndRodFall(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x006598E0
void AcPlayer::EndTumble(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StopMove();
    }
    m_SpillEffect.Release();
    m_DownTrackEffect.Release();
    m_DownEffect.Release();
    m_Model.m_HeadCtrl.m_Timer = 0;
    ResetUnknown84C();
    const netgame::PlayerNo player = static_cast<netgame::PlayerNo>(m_PlayerNo);
    ClearSpilledDrink(player);
    ClearHeldBalloon(player);
    ApplyAppearance();
    m_ActionFlags.Clear(ACTION_FLAG_TUMBLE_BALLOON_RELEASED);
}

// 0x00659968
void AcPlayer::BeginNetWalk(const PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !IsNetAction(m_PreviousAction)) {
        AddMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_41);
    }
    // (the original falls through a nop into BeginWalk)
    BeginWalk(state);
}

// 0x006599B0
void AcPlayer::BeginWalk(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        SetRestStateFlags(false);
        m_ActionFlags.Clear(ACTION_FLAG_IS_GRASS_SOUND);
        m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_15);
        const f32 animSpeed = m_Speed / (PLAYER_CONST_887880 * 5.4f);
        const f32 frames = static_cast<f32>(PLAYER_CONST_887C50);
        PlayAnim(IsNetAction(m_CurrentAction) ? HumanAnimName::NET_POSE_WALK_1 : HumanAnimName::NML_WALK_1, 0.0f, 1,
                   animSpeed, 0, 8.0f, frames, frames, 1);
        m_Unknown1514 = 10;
        m_FgSitdownTimer = 10;
        m_FgSitdownUnitX = 0;
        m_FgSitdownUnitZ = 0;
        m_Unknown978 = 1;
    }
}

// 0x00659B20
void AcPlayer::BeginMenuShowOff(const PlayerState*)
{
    const PlayerActionMenuShowOff* data = m_State.GetActionData<PlayerActionMenuShowOff>();
    SvFgNameWord item(&data->item);
    const u32 kind = item.GetKind();
    u32 anim;
    if (kind == item::KIND_INSECT || kind == item::KIND_SNOW_CRYSTAL || kind == item::KIND_FEATHER) {
        anim = HumanAnimName::MENU_SHOW_2;
    } else {
        anim = HumanAnimName::MENU_SHOW_1;
    }
    if (data->isDone) {
        // (a player of another console: the animation at its end)
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, anim);
        const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
        PlayAnim(anim, frameSize - 1.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
        m_Rotation.y.value = static_cast<u16>(data->cameraAngle << 8);
    } else {
        PlayAnim(anim, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    }
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = 150;
    }
}

// 0x00659C60
void AcPlayer::BeginSwimFast(const PlayerState*)
{
    u32 kind = m_State.GetActionData<ActionSwimFast>()->unknown0;
    m_UnknownA00 = 0;
    if (kind >= 3) {
        kind = 0;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        SetRestStateFlags(true);
        // (the initialization image 0x008445A0)
        const f32 frames[3] = {static_cast<f32>(PLAYER_CONST_887960) * 0.5f, 16.0f, 16.0f};
        PlayAnim(HumanAnimName::SWIM_ADVANCE_1, 0.0f, 0, PLAYER_CONST_887954, 0, frames[kind], frames[kind],
                   frames[kind], 15);
    }
}

// 0x00659D94
void AcPlayer::BeginSlide(const PlayerState*)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const f32 frames = static_cast<f32>(PLAYER_CONST_887C50);
    PlayAnim(HumanAnimName::NML_SLIP_1, 0.0f, 0, 1.0f, 0, 8.0f, frames, frames, 15);
    m_Unknown1516 = PLAYER_CONST_8878A4 / 2;
    const math::Angle16 angle = {static_cast<u16>(m_PrevRotation.y.value + 0x8000)};
    TurnYTo(angle, static_cast<s16>(PLAYER_CONST_8878A8 * 2));
    SetTargetSpeed(0.0f, PLAYER_CONST_8878A0 * 2.0f * PLAYER_CONST_887880);
    PlaySe(SE_ACT_BRAKE, true);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_32);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        m_Model.GetBonePosition(&m_RightFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_R_FOOT_3], true);
        if (PutFootMark(&m_RightFootPosition, angle, 2)) {
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_32);
        }
        PutSlideEffect(&m_ParticleC34, &m_RightFootPosition, &angle);
    }
}

// 0x00659F28
void AcPlayer::BeginNetIdle(const PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !IsNetAction(m_PreviousAction)) {
        AddMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_41);
    }
    // (the original falls through a nop into BeginIdle)
    BeginIdle(state);
}

// 0x00659F70
void AcPlayer::BeginIdle(const PlayerState* state)
{
    ActionFixed* data = m_State.GetActionData<ActionFixed>();
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    if (state == NULL) {
        data->Set(0.0f);
    }
    const f32 frame = data->Get();
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_15);
    if (isControlled) {
        SetRestStateFlags(false);
        if (IsNetAction(m_CurrentAction)) {
            PlayAnim(HumanAnimName::NET_POSE_WAIT_1, m_Model.GetAnimFrame(0), 1, 1.0f, 0, 8.0f, 8.0f, 8.0f, 0);
        } else {
            StopMove();
            PlayNmlWaitAnim(frame);
        }
    }
    ResetItemNameLookup();
    {
        u16& frameCount = m_Unknown5AC[1];
        frameCount = 3;
    }
    {
        u16& frameCount = m_Unknown5B8;
        frameCount = 300;
    }
    HoldRodFloat();
}

// (inline)
inline void AcPlayer::SetUnknown870(u8 kind, s32 x, s32 z)
{
    m_Unknown870.unknown0 = kind;
    m_Unknown870.unknown4 = m_MapPosition.x;
    m_Unknown870.unknown8 = m_MapPosition.z;
    nn::math::VEC3 center;
    FdInfo::ToCenterWorld(&center, x, z);
    m_Unknown870.unknownC = center.x;
    m_Unknown870.unknown10 = center.z;
}

// 0x0065E890 (name is ours)
void AcPlayer::SetUnknown870Kind0(s32 x, s32 z)
{
    SetUnknown870(0, x, z);
}

// 0x0065E8D4 (name is ours)
void AcPlayer::SetUnknown870Kind1(s32 x, s32 z)
{
    SetUnknown870(1, x, z);
}

// 0x0065A108 (name is ours)
void AcPlayer::SetUnknown870Kind5(s32 x, s32 z)
{
    SetUnknown870(5, x, z);
}

// 0x006611B8 (name is ours)
void AcPlayer::SetUnknown870Kind3(s32 x, s32 z)
{
    SetUnknown870(3, x, z);
}

// 0x0066AD5C (name is ours)
void AcPlayer::SetUnknown870Kind6(s32 x, s32 z)
{
    SetUnknown870(6, x, z);
}

// 0x0066ACA8 (name is ours)
void AcPlayer::OnPullOut(s32 x, s32 z, SvFgName item)
{
    SetUnknown870(8, x, z);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || !item.IsWeed() || IsDreamNetgame()) {
        return;
    }
    if (IsNetPlayerSaveValid(static_cast<netgame::PlayerNo>(m_PlayerNo))) {
        SvPlayerInitiative* initiative = GetInitiativeOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if (initiative != NULL) {
            initiative->AddProgress(SvInitiative::GardenGrooming, 1);
        }
    }
    GetCensus()->AddWeedsPulled(1);
}

// 0x0067415C (name is ours)
void AcPlayer::OnCatchSnowflake(const SvFgName&)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || IsDreamNetgame()) {
        return;
    }
    SvPlayerInitiative* initiative = GetInitiativeOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (initiative != NULL) {
        initiative->AddProgress(SvInitiative::SnagASnowflake, 1);
    }
    GetCensus()->AddSnowflakesCaught(1);
}

// 0x00661240 (name is ours)
void AcPlayer::AddFestivaleFeatherCaught()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    SvCensus* census = GetCensus();
    if (Func309C6C(9, time::GetCurrentDate())) {
        census->AddFestivalFeathersCaught(1);
    }
}

// 0x00661288 (name is ours)
void AcPlayer::OnBeanLand(Actor* actor, const nn::math::VEC3* position, const void* owner, bool isSway)
{
    if (actor != NULL && (actor->m_Unk & 1) == 0) {
        actor->m_Unk |= 1;
        SoundMgr::SPlaySharedSound(SE_OBJ_MAME_LAND, position, owner, false);
    }
    if (isSway) {
        SwayFgAtPosition(position, true);
    }
}

// 0x006612E0 (name is ours)
void AcPlayer::SwayFgAtUnitOf(const nn::math::VEC3* position, bool isMarked)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    nn::math::VEC3 center;
    FdInfo::ToCenterWorldWithUnitHeight(&center, x, z);
    fgobj::SwayFgAtPosition(&center);
    if (isMarked) {
        g_PlayerWork.stage.unitMarks[0].SetUnit(x, z);
        g_PlayerWork.stage.unitMarks[1].Set(x, z);
    }
}

// 0x006613B0 (name is ours)
void AcPlayer::SwayFgAtUnit(s32 x, s32 z, bool isMarked)
{
    nn::math::VEC3 center;
    FdInfo::ToCenterWorldWithUnitHeight(&center, x, z);
    fgobj::SwayFgAtPosition(&center);
    if (isMarked) {
        g_PlayerWork.stage.unitMarks[0].SetUnit(x, z);
        g_PlayerWork.stage.unitMarks[1].Set(x, z);
    }
}

// 0x00661468 (name is ours)
void AcPlayer::FadeFieldMusicKind17(s32 time)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        audio::bgm::GetFieldMusic()->FadeKind17(time);
    }
}

// 0x00661524 (name is ours)
bool AcPlayer::RequestPickUpAt(s32 x, s32 z, u8 layer, u8 unknown8, bool isTest)
{
    if (x < 0 || z < 0) {
        nn::math::VEC3 front;
        GetFrontPosition(&front);
        FdInfo::ToUnit(x, z, front);
    }
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    const SvFgName* fg = field->GetFg(x, z, layer);
    if (fg == NULL) {
        return false;
    }
    // a flower or a lucky clover on attribute 0xAC stays
    if ((fg->IsFlower() || fg->GetFgNameId() == SvFgName::NAME_LUCKY_CLOVERS_00C9) &&
        FdInfo::GetAttribute(x, z, FIELD_NAME_CURRENT) == FIELD_ATTRIBUTE_SOIL_AC) {
        return false;
    }
    if (isTest) {
        return true;
    }
    const s32 handle = fgobj::RequestPickUp(x, z);
    if (handle == -1) {
        return false;
    }
    m_Unknown844 = handle;
    return StartPickUpWait(fg, x, z, layer, fgobj::GetPlaceRequestType(handle),
                           &static_cast<const nn::math::VEC3&>(m_Position), unknown8);
}

// 0x00661640 (name is ours)
bool AcPlayer::HoldRodFloat()
{
    ToolBank* bank = m_Model.GetToolBank();
    if (bank == NULL) {
        return false;
    }
    nn::math::MTX34 matrix;
    m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false);
    bank->HoldFloat(this, &matrix, 0);
    return true;
}

// 0x00661924 (name is ours)
void AcPlayer::CreateDiveShadow()
{
    if (m_DiveShadow.GetContainer() != NULL) {
        return;
    }
    if (!g3d::modelEffect::Create(&m_DiveShadow, g3d::modelEffect::RESOURCE_PLY_DIVESHADOW, m_Position,
                                  &ANGLE16_VEC3_ZERO.x, VEC3_ONE, true, NULL, NULL)) {
        return;
    }
    if (m_DiveShadow.GetContainer() == NULL) {
        return;
    }
    nn::math::VEC3 position = m_Position;
    if (GetAttribute95E93EAt(position, FIELD_NAME_CURRENT) == 1) {
        position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT) - 16.0f;
    } else {
        position.y = FdInfo::GetHeight95E93E(position, FIELD_NAME_CURRENT);
    }
    position.y += 1.0f;
    g3d::modelEffect::ModelEffectContainer* container = m_DiveShadow.GetContainer();
    if (container == NULL) {
        return;
    }
    const nn::math::VEC3 scale(0.0f, 0.0f, 0.0f);
    nn::math::MTX34 matrix;
    MakeWorldCurveMatrix(&matrix, &position, m_Rotation.y);
    container->SetModelMatrix(matrix);
    container->SetModelScale(scale);
}

// 0x00666038 (name is ours)
void AcPlayer::StartDiveSplash()
{
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        return;
    }
    if (GetAttribute95E93EAt(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT) == 0) {
        return;
    }
    if (m_Particle9BC.GetEmitterSet() != NULL) {
        m_Particle9BC.Release();
    }
    const nn::math::VEC3 position(m_Position.x, FdInfo::GetSurfaceHeight(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT),
                                  m_Position.z);
    if (SeadParticle::Start(&m_Particle9BC, PARTICLE_CG_PLY_DIVESPLASH, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true,
                            SeadParticle::GROUP_DEFAULT)) {
        m_Particle9BC.SetPtclCallback(SlideWaterLandCallback, -1);
    }
    g3d::modelEffect::Create(&m_ModelEffect9D4, g3d::modelEffect::RESOURCE_PLY_DIVEWATER, position,
                             &ANGLE16_VEC3_ZERO.x, VEC3_ONE, true, NULL, NULL);
}

// 0x0066ADA0 (name is ours)
void AcPlayer::UpdateDiveWater()
{
    if (m_ModelEffect9D4.GetContainer() == NULL) {
        return;
    }
    const nn::math::VEC3 position(m_Position.x, FdInfo::GetSurfaceHeight(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT),
                                  m_Position.z);
    g3d::modelEffect::ModelEffectContainer* container = m_ModelEffect9D4.GetContainer();
    if (container == NULL) {
        return;
    }
    nn::math::MTX34 matrix;
    const math::Angle16 rotateY = {0};
    MakeWorldCurveMatrix(&matrix, &position, rotateY);
    container->SetModelMatrix(matrix);
}

// 0x0068D94C (name is ours)
void AcPlayer::CancelCreditsByStick()
{
    const u8 direction = m_Stamps[2].unknown10[1];
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_35)) {
        if (direction == 0) {
            m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_35);
        }
        return;
    }
    if (direction == 0) {
        return;
    }
    const nn::math::VEC3* position = &static_cast<const nn::math::VEC3&>(m_Position);
    const math::Angle16 angle = m_Rotation.y;
    if (direction == 1) {
        if (ftr::CheckStandupFrontEntry(this, position, angle) == STANDUP_CHECK_OK) {
            m_CreditsStandupSide = ActionFtrChairSitdown::SIDE_FRONT;
        } else if (m_CreditsStandupSide == ActionFtrChairSitdown::SIDE_NUM) {
            return;
        }
    } else if (direction == 2) {
        if (CheckStandupLeft(position, angle) == STANDUP_CHECK_OK) {
            m_CreditsStandupSide = ActionFtrChairSitdown::SIDE_LEFT;
        } else if (m_CreditsStandupSide == ActionFtrChairSitdown::SIDE_NUM) {
            return;
        }
    } else if (direction == 4) {
        if (CheckStandupRight(position, angle) == STANDUP_CHECK_OK) {
            m_CreditsStandupSide = ActionFtrChairSitdown::SIDE_RIGHT;
        } else if (m_CreditsStandupSide == ActionFtrChairSitdown::SIDE_NUM) {
            return;
        }
    } else if (m_CreditsStandupSide == ActionFtrChairSitdown::SIDE_NUM) {
        return;
    }
    m_CreditsState = CREDITS_STATE_FADE;
    audio::bgm::FadeSubToMix17();
    BsMenuMgr::s_IsCreditsEnd = true;
}

// 0x0068DB3C (name is ours)
bool AcPlayer::IsUnderWater(const nn::math::VEC3* position)
{
    if (GetAttribute95E93EAt(*position, FIELD_NAME_CURRENT) == 2) {
        const f32 height = FdInfo::GetSurfaceHeight(*position, FIELD_NAME_CURRENT);
        if (position->y < height) {
            return true;
        }
    }
    return false;
}

// 0x00665600 (name is ours)
bool AcPlayer::TryHookFish()
{
    ToolBank* bank = m_Model.GetToolBank();
    if (bank != NULL && bank->m_FloatHandle.m_pFish != NULL && bank->m_FloatHandle.Hook()) {
        return true;
    }
    return false;
}

// 0x006656BC (name is ours)
void AcPlayer::SetUnknown870Kind4(const nn::math::VEC3* position)
{
    m_Unknown870.unknown0 = 4;
    m_Unknown870.unknown4 = m_MapPosition.x;
    m_Unknown870.unknown8 = m_MapPosition.z;
    m_Unknown870.unknownC = position->x;
    m_Unknown870.unknown10 = position->z;
}

// 0x006656EC (name is ours)
void AcPlayer::UpdateDiveShadow(f32 scale)
{
    if (m_DiveShadow.GetContainer() == NULL) {
        return;
    }
    nn::math::VEC3 position = m_Position;
    if (GetAttribute95E93EAt(position, FIELD_NAME_CURRENT) == 1) {
        position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT) - 16.0f;
    } else {
        position.y = FdInfo::GetHeight95E93E(position, FIELD_NAME_CURRENT);
    }
    position.y += 1.0f;
    g3d::modelEffect::ModelEffectContainer* container = m_DiveShadow.GetContainer();
    if (container == NULL) {
        return;
    }
    const nn::math::VEC3 scales(scale, scale, scale);
    nn::math::MTX34 matrix;
    MakeWorldCurveMatrix(&matrix, &position, m_Rotation.y);
    container->SetModelMatrix(matrix);
    container->SetModelScale(scales);
}

// 0x006657D0 (name is ours)
void AcPlayer::UpdateSwimRipple()
{
    if (m_SwimRippleEffect.GetEmitterSet() == NULL) {
        return;
    }
    const nn::math::VEC3* head = static_cast<const nn::math::VEC3*>(vf_0x5C());
    if (head == NULL) {
        return;
    }
    nn::math::VEC3 position = *head;
    position.y = FdInfo::GetSurfaceHeight(position, FIELD_NAME_CURRENT);
    const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
    const f32 ratio = m_Speed / Func67C968();
    const f32 interval = SWIM_RIPPLE_INTERVAL_SLOW +
                         ratio * static_cast<f32>(SWIM_RIPPLE_INTERVAL_FAST - SWIM_RIPPLE_INTERVAL_SLOW);
    m_SwimRippleEffect.SetTransform(&position, &rotate, true);
    m_SwimRippleEffect.SetEmitInterval(interval * 0.05f);
}

// 0x006658C0 (name is ours)
void AcPlayer::RequestFanfareComplete(bool fadeHornet)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (fadeHornet) {
        m_ActionFlags.On(ACTION_FLAG_HORNET_FADED);
        audio::bgm::GetFieldMusic()->FadeHornetNow(5);
    }
    if (!TestAndOnFlag(m_ActionFlags, ACTION_FLAG_COMPLETE_REQUESTED)) {
        audio::bgm::GetFieldMusic()->RequestComplete();
    }
}

// 0x00665928 (name is ours)
void AcPlayer::SetFanfareCompleteDelay()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        audio::bgm::GetFieldMusic()->SetCompleteDelay(PLAYER_CONST_887B68);
    }
}

// 0x00665958 (name is ours)
void AcPlayer::StartCameraState13()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        camera::StartState13();
        m_ActionFlags.On(ACTION_FLAG_CAMERA_CHANGED);
    }
}

// 0x00665988 (name is ours)
void AcPlayer::StartDiveBegin()
{
    DoAction(PlayerAction::DIVE_BEGIN, NULL, false);
}

// 0x00665C08 (name is ours)
bool AcPlayer::StartRoomEditEnd()
{
    return DoAction(PlayerAction::ROOM_EDIT_END, NULL, false);
}

// 0x00665C8C (name is ours)
bool AcPlayer::StartFaint(u8 kind)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR) || stage::IsKind(stage::KIND_EXHIBITION, stage::GetCurrent())) {
        return StartIdleOrRetrieveTool(8.0f, false);
    }
    const nn::math::VEC3 position = GetFaintPosition();
    const math::Angle16 angle = {0};
    PlayerState* state = GetScratchState();
    ActionFaint* data = state->GetActionData<ActionFaint>();
    data->position.Set(position);
    data->angle = static_cast<s16>(angle.value) >> 8;
    data->kind = kind;
    return DoAction(PlayerAction::FAINT, state, false);
}

// 0x00666134 (name is ours)
void AcPlayer::UpdateAnimEffects()
{
    // 0x0094EEF0 (guard 0x0094EEEC)
    static const f32 s_FootMarkMaxHeight = FdInfo::UNIT_WORLD_SIZE_XF * 0.125f;
    // the turn of the right foot mark in the pose of the net (name is ours)
    // 0x0094EEB2 (guard 0x0094EEE8)
    static const math::Angle16 s_NetPoseFootMarkAngle = {0xD800};

    const u16 anim = m_Model.m_AnimIds[0];
    const HumanAnimInfo* info = Func6E6268(anim);
    const bool isFootMark = m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR);
    bool isLeftStep = false;
    bool isRightStep = false;
    if (info->flags & HumanAnimInfo::FLAG_SWIM_EFFECTS) {
        if (m_MapPositionF.y - FdInfo::GetHeight(m_MapPositionF, FIELD_NAME_CURRENT) < 4.0f) {
            if (anim == HumanAnimName::SWIM_ADVANCE_1 && m_Model.IsAnimFramePassed(17.0f, 0)) {
                if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
                    nn::math::MTX34 left;
                    nn::math::MTX34 right;
                    m_Model.GetBoneMatrix(&left, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], false);
                    m_Model.GetBoneMatrix(&right, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false);
                    const math::Angle16 quarter = {0x4000};
                    ssys::ma::RotateX(&left, quarter);
                    ssys::ma::RotateX(&right, quarter);
                    SeadParticle::StartMatrix(PARTICLE_CG_PLY_SWIMSPLASH, &left, SeadParticle::GROUP_DEFAULT);
                    SeadParticle::StartMatrix(PARTICLE_CG_PLY_SWIMSPLASH, &right, SeadParticle::GROUP_DEFAULT);
                }
                PlaySe(SE_ACT_SEA_STROKE, true);
            }
            if (FdInfo::GetSurfaceHeight(m_Position, FIELD_NAME_CURRENT) - m_Position.y > SWIM_RIPPLE_MIN_DEPTH) {
                PutSwimRipple();
                UpdateSwimRipple();
            }
            switch (m_CurrentAction) {
            case PlayerAction::JELLY_STING_BEGIN:
            case PlayerAction::JELLY_STING:
            case PlayerAction::JELLY_STING_END:
                if (m_SwimLeftHandEffect.GetEmitterSet() != NULL) {
                    m_SwimLeftHandEffect.Release();
                }
                if (m_SwimRightHandEffect.GetEmitterSet() != NULL) {
                    m_SwimRightHandEffect.Release();
                }
                break;
            default: {
                math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
                if (m_SwimLeftHandEffect.GetEmitterSet() == NULL) {
                    m_Model.GetBonePosition(&m_LeftHandPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], true);
                    SeadParticle::Start(&m_SwimLeftHandEffect, PARTICLE_CG_PLY_SWIMHAND, &m_LeftHandPosition, &rotate,
                                        &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT);
                }
                if (m_SwimRightHandEffect.GetEmitterSet() == NULL) {
                    SeadParticle::Start(&m_SwimRightHandEffect, PARTICLE_CG_PLY_SWIMHAND, &m_RightHandPosition, &rotate,
                                        &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT);
                }
                rotate.x.value = 0;
                rotate.y = m_Rotation.y;
                rotate.z.value = 0;
                if (m_SwimLeftHandEffect.GetEmitterSet() != NULL) {
                    m_Model.GetBonePosition(&m_LeftHandPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], true);
                    m_SwimLeftHandEffect.SetTransform(&m_LeftHandPosition, &rotate, true);
                }
                if (m_SwimRightHandEffect.GetEmitterSet() != NULL) {
                    m_SwimRightHandEffect.SetTransform(&m_RightHandPosition, &rotate, true);
                }
                break;
            }
            }
            StartSwimFootEffects();
            UpdateSwimFootEffects();
        }
        if (m_DiveBubbleEffect.GetEmitterSet() != NULL) {
            m_DiveBubbleEffect.Release();
        }
        if (m_DiveLeftFootEffect.GetEmitterSet() != NULL) {
            m_DiveLeftFootEffect.Release();
        }
        if (m_DiveRightFootEffect.GetEmitterSet() != NULL) {
            m_DiveRightFootEffect.Release();
        }
    } else if (anim == HumanAnimName::SWIM_DOWN_1) {
        if (m_SwimRippleEffect.GetEmitterSet() != NULL) {
            m_SwimRippleEffect.Release();
        }
        if (m_SwimLeftHandEffect.GetEmitterSet() != NULL) {
            m_SwimLeftHandEffect.Release();
        }
        if (m_SwimRightHandEffect.GetEmitterSet() != NULL) {
            m_SwimRightHandEffect.Release();
        }
        if (m_SwimLeftFootEffect.GetEmitterSet() != NULL) {
            m_SwimLeftFootEffect.Release();
        }
        if (m_SwimRightFootEffect.GetEmitterSet() != NULL) {
            m_SwimRightFootEffect.Release();
        }
        StartDiveEffects();
        UpdateDiveEffects();
    } else if (anim == HumanAnimName::SWIM_UP_1) {
        if (m_SwimRippleEffect.GetEmitterSet() != NULL) {
            m_SwimRippleEffect.Release();
        }
        if (m_SwimLeftHandEffect.GetEmitterSet() != NULL) {
            m_SwimLeftHandEffect.Release();
        }
        if (m_SwimRightHandEffect.GetEmitterSet() != NULL) {
            m_SwimRightHandEffect.Release();
        }
        StartSwimFootEffects();
        UpdateSwimFootEffects();
        if (m_DiveBubbleEffect.GetEmitterSet() != NULL) {
            m_DiveBubbleEffect.Release();
        }
        if (m_DiveLeftFootEffect.GetEmitterSet() != NULL) {
            m_DiveLeftFootEffect.Release();
        }
        if (m_DiveRightFootEffect.GetEmitterSet() != NULL) {
            m_DiveRightFootEffect.Release();
        }
    } else {
        if (m_SwimRippleEffect.GetEmitterSet() != NULL) {
            m_SwimRippleEffect.Release();
        }
        if (m_SwimLeftHandEffect.GetEmitterSet() != NULL) {
            m_SwimLeftHandEffect.Release();
        }
        if (m_SwimRightHandEffect.GetEmitterSet() != NULL) {
            m_SwimRightHandEffect.Release();
        }
        if (m_SwimLeftFootEffect.GetEmitterSet() != NULL) {
            m_SwimLeftFootEffect.Release();
        }
        if (m_SwimRightFootEffect.GetEmitterSet() != NULL) {
            m_SwimRightFootEffect.Release();
        }
        if (m_DiveBubbleEffect.GetEmitterSet() != NULL) {
            m_DiveBubbleEffect.Release();
        }
        if (m_DiveLeftFootEffect.GetEmitterSet() != NULL) {
            m_DiveLeftFootEffect.Release();
        }
        if (m_DiveRightFootEffect.GetEmitterSet() != NULL) {
            m_DiveRightFootEffect.Release();
        }
        if (IsMovingAnim(anim)) {
            // the steps: the left foot at the start of the cycle, the right one in its middle
            const bool isRoll = anim == HumanAnimName::SNOWBALL_ROLL_1;
            const f32 rightFrame = isRoll ? 9.0f : 8.0f;
            const f32 leftFrame = isRoll ? 21.0f : 0.0f;
            if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_29)) {
                if (m_Model.IsAnimFramePassed(leftFrame, 0)) {
                    m_Model.GetBonePosition(&m_LeftFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_FOOT_3], true);
                    if (isRoll || fabsf(m_MapPositionF.y - m_LeftFootPosition.y) <= s_FootMarkMaxHeight) {
                        PlayStepSound(&m_LeftFootPosition, false);
                        if (isFootMark) {
                            PutFootMark(&m_LeftFootPosition, m_Rotation.y, 0);
                            if (m_Speed > Func651E94()) {
                                if (IsDashAnim(m_Model.m_AnimIds[0])) {
                                    PutRunSmoke(&m_LeftFootPosition, &m_Rotation.y, true);
                                } else if (IsRunAnim(m_Model.m_AnimIds[0])) {
                                    PutRunSmoke(&m_LeftFootPosition, &m_Rotation.y, false);
                                }
                            }
                            isLeftStep = true;
                        }
                    }
                } else if (m_Model.IsAnimFramePassed(rightFrame, 0)) {
                    m_Model.GetBonePosition(&m_RightFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_R_FOOT_3], true);
                    if (isRoll || fabsf(m_MapPositionF.y - m_RightFootPosition.y) <= s_FootMarkMaxHeight) {
                        PlayStepSound(&m_RightFootPosition, false);
                        if (isFootMark) {
                            math::Angle16 angle = m_Rotation.y;
                            if (m_Model.m_AnimIds[0] == HumanAnimName::NET_POSE_WALK_1) {
                                angle.value += s_NetPoseFootMarkAngle.value;
                            }
                            PutFootMark(&m_RightFootPosition, angle, 1);
                            if (Func651E94() < m_Speed) {
                                if (IsDashAnim(m_Model.m_AnimIds[0])) {
                                    PutRunSmoke(&m_RightFootPosition, &m_Rotation.y, true);
                                } else if (IsRunAnim(m_Model.m_AnimIds[0])) {
                                    PutRunSmoke(&m_RightFootPosition, &m_Rotation.y, false);
                                }
                            }
                            isRightStep = true;
                        }
                    }
                }
            }
        } else if (IsDoorAnim(anim)) {
            // the steps of the animations of the doors and entrances at the frames of the steps
            bool isStep = false;
            switch (anim) {
            case HumanAnimName::DOOR_IN_1:
                isStep = m_Model.IsAnimFramePassed(10.0f, 0) || m_Model.IsAnimFramePassed(16.0f, 0) ||
                         m_Model.IsAnimFramePassed(30.0f, 0) || m_Model.IsAnimFramePassed(36.0f, 0);
                break;
            case HumanAnimName::DOOR_IN_2:
                isStep = m_Model.IsAnimFramePassed(15.0f, 0) || m_Model.IsAnimFramePassed(17.0f, 0) ||
                         m_Model.IsAnimFramePassed(42.0f, 0) || m_Model.IsAnimFramePassed(55.0f, 0) ||
                         m_Model.IsAnimFramePassed(65.0f, 0) || m_Model.IsAnimFramePassed(75.0f, 0);
                break;
            case HumanAnimName::DOOR_OUT_1:
                isStep = m_Model.IsAnimFramePassed(9.0f, 0) || m_Model.IsAnimFramePassed(15.0f, 0) ||
                         m_Model.IsAnimFramePassed(25.0f, 0) || m_Model.IsAnimFramePassed(40.0f, 0) ||
                         m_Model.IsAnimFramePassed(53.0f, 0) || m_Model.IsAnimFramePassed(57.0f, 0);
                break;
            case HumanAnimName::NODOOR_IN_1:
                isStep = m_Model.IsAnimFramePassed(12.0f, 0) || m_Model.IsAnimFramePassed(24.0f, 0) ||
                         m_Model.IsAnimFramePassed(36.0f, 0) || m_Model.IsAnimFramePassed(45.5f, 0);
                break;
            case HumanAnimName::NODOOR_OUT_1:
                isStep = m_Model.IsAnimFramePassed(5.0f, 0) || m_Model.IsAnimFramePassed(12.0f, 0) ||
                         m_Model.IsAnimFramePassed(18.0f, 0) || m_Model.IsAnimFramePassed(26.0f, 0);
                break;
            case HumanAnimName::NODOOR_TENT_IN_1:
                isStep = m_Model.IsAnimFramePassed(15.0f, 0) || m_Model.IsAnimFramePassed(22.0f, 0) ||
                         m_Model.IsAnimFramePassed(34.0f, 0) || m_Model.IsAnimFramePassed(42.0f, 0) ||
                         m_Model.IsAnimFramePassed(52.0f, 0) || m_Model.IsAnimFramePassed(64.5f, 0);
                break;
            case HumanAnimName::NODOOR_TENT_OUT_1:
                isStep = m_Model.IsAnimFramePassed(1.0f, 0) || m_Model.IsAnimFramePassed(5.0f, 0) ||
                         m_Model.IsAnimFramePassed(12.0f, 0) || m_Model.IsAnimFramePassed(19.0f, 0) ||
                         m_Model.IsAnimFramePassed(27.0f, 0) || m_Model.IsAnimFramePassed(30.0f, 0);
                break;
            case HumanAnimName::RESET_IN_1:
                // into the manhole of the Reset Center
                if (m_Model.IsAnimFramePassed(25.0f, 0)) {
                    PlaySe(SE_ACT_RESET_MANHOLE_IN, false);
                    PlayJumpSoundAt(FIELD_ATTRIBUTE_NUM);
                }
                break;
            case HumanAnimName::DEPART_IN_1:
                isStep = m_Model.IsAnimFramePassed(12.0f, 0) || m_Model.IsAnimFramePassed(24.0f, 0) ||
                         m_Model.IsAnimFramePassed(38.0f, 0) || m_Model.IsAnimFramePassed(63.0f, 0) ||
                         m_Model.IsAnimFramePassed(75.0f, 0) || m_Model.IsAnimFramePassed(85.5f, 0);
                break;
            case HumanAnimName::DEPART_OUT_1:
                isStep = m_Model.IsAnimFramePassed(12.0f, 0) || m_Model.IsAnimFramePassed(24.0f, 0) ||
                         m_Model.IsAnimFramePassed(35.0f, 0) || m_Model.IsAnimFramePassed(48.0f, 0) ||
                         m_Model.IsAnimFramePassed(60.0f, 0) || m_Model.IsAnimFramePassed(72.0f, 0);
                break;
            case HumanAnimName::PHOTOBOX_IN_1:
                isStep = m_Model.IsAnimFramePassed(12.0f, 0) || m_Model.IsAnimFramePassed(24.0f, 0) ||
                         m_Model.IsAnimFramePassed(32.0f, 0) || m_Model.IsAnimFramePassed(42.0f, 0);
                break;
            case HumanAnimName::PHOTOBOX_OUT_1:
                isStep = m_Model.IsAnimFramePassed(20.0f, 0) || m_Model.IsAnimFramePassed(27.0f, 0) ||
                         m_Model.IsAnimFramePassed(35.0f, 0) || m_Model.IsAnimFramePassed(38.0f, 0);
                break;
            default:
                break;
            }
            if (isStep) {
                PlayStepSound(&m_BasePosition, false);
            }
        }
    }
    // the player starts to walk: the foot marks of the feet that did not step in this frame
    if (IsWaitAnim(m_FrameStartAnimId) && IsMovingAnim(anim) && isFootMark) {
        if (!isLeftStep) {
            m_Model.GetBonePosition(&m_LeftFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_FOOT_3], true);
            if (fabsf(m_MapPositionF.y - m_LeftFootPosition.y) <= s_FootMarkMaxHeight) {
                m_Model.GetBonePosition(&m_LeftFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_FOOT_3], true);
                PutFootMark(&m_LeftFootPosition, m_Rotation.y, 0);
            }
        }
        if (!isRightStep) {
            m_Model.GetBonePosition(&m_RightFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_R_FOOT_3], true);
            if (fabsf(m_MapPositionF.y - m_RightFootPosition.y) <= s_FootMarkMaxHeight) {
                m_Model.GetBonePosition(&m_RightFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_R_FOOT_3], true);
                math::Angle16 angle = m_Rotation.y;
                if (m_FrameStartAnimId == HumanAnimName::NET_POSE_WAIT_1) {
                    angle.value += s_NetPoseFootMarkAngle.value;
                }
                PutFootMark(&m_RightFootPosition, angle, 1);
            }
        }
    }
}

// 0x00678FB4 (name is ours)
void AcPlayer::StartSwimFootEffects()
{
    const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
    if (m_SwimLeftFootEffect.GetEmitterSet() == NULL) {
        m_Model.GetBonePosition(&m_LeftFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_FOOT_3], true);
        SeadParticle::Start(&m_SwimLeftFootEffect, PARTICLE_CG_PLY_SWIMFOOT, &m_LeftFootPosition, &rotate, &VEC3_ONE,
                            true, SeadParticle::GROUP_DEFAULT);
    }
    if (m_SwimRightFootEffect.GetEmitterSet() == NULL) {
        m_Model.GetBonePosition(&m_RightFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_R_FOOT_3], true);
        SeadParticle::Start(&m_SwimRightFootEffect, PARTICLE_CG_PLY_SWIMFOOT, &m_RightFootPosition, &rotate, &VEC3_ONE,
                            true, SeadParticle::GROUP_DEFAULT);
    }
}

// 0x0067C880 (name is ours)
void AcPlayer::UpdateSwimFootEffects()
{
    const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
    if (m_SwimLeftFootEffect.GetEmitterSet() != NULL) {
        m_Model.GetBonePosition(&m_LeftFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_FOOT_3], true);
        m_SwimLeftFootEffect.SetTransform(&m_LeftFootPosition, &rotate, true);
    }
    if (m_SwimRightFootEffect.GetEmitterSet() != NULL) {
        m_Model.GetBonePosition(&m_RightFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_R_FOOT_3], true);
        m_SwimRightFootEffect.SetTransform(&m_RightFootPosition, &rotate, true);
    }
}

// 0x0066741C (name is ours)
void AcPlayer::UpdateSlingshotShots()
{
    bool isFlying = false;
    for (u32 i = 0; i < SLINGSHOT_SHOT_MAX; i++) {
        if (!m_SlingshotShotFlags.Test(i)) {
            continue;
        }
        SlingshotShot& shot = m_SlingshotShots[i];
        if (shot.body.IsTouching(0x200)) {
            m_SlingshotShotFlags.Clear(i);
            shot.trail.Release();
            continue;
        }
        const f32 dx = shot.position.x - m_Position.x;
        const f32 dy = shot.position.y - m_Position.y;
        const f32 dz = shot.position.z - m_Position.z;
        if (sqrtf(dx * dx + dy * dy + dz * dz) > SLINGSHOT_RANGE) {
            m_SlingshotShotFlags.Clear(i);
            shot.trail.Release();
            continue;
        }
        shot.position.x += shot.velocity.x;
        shot.position.y += shot.velocity.y;
        shot.position.z += shot.velocity.z;
        shot.cylinder.m_Center = shot.position;
        shot.cylinder.m_Center.y -= static_cast<f32>(SLINGSHOT_SHOT_RADIUS);
        shot.body.Update();
        shot.trail.SetTransform(&shot.position, &ANGLE16_VEC3_ZERO, true);
        isFlying = true;
    }
    if (isFlying) {
        if (m_IsSlingshotSoundOn != 0) {
            m_SlingshotPosition.x += m_SlingshotShots[0].velocity.x;
            m_SlingshotPosition.y += m_SlingshotShots[0].velocity.y;
            m_SlingshotPosition.z += m_SlingshotShots[0].velocity.z;
            m_SlingshotAudio.SetPosition(&m_SlingshotPosition);
            const u16 id = GetHeldTool()->GetFgNameId();
            if (id == SvFgName::NAME_SILVER_SLINGSHOT) {
                m_SlingshotAudio.HoldSound(SE_ACT_SLING_SHOT_FLY_SILV);
            } else if (id == SvFgName::NAME_GOLDEN_SLINGSHOT) {
                m_SlingshotAudio.HoldSound(SE_ACT_SLING_SHOT_FLY_GOLD);
            } else {
                m_SlingshotAudio.HoldSound(SE_ACT_SLING_SHOT_FLY);
            }
        }
        ToolBank* bank = m_Model.GetToolBank();
        if (bank != NULL) {
            bank->SetSubModelPositions(&m_SlingshotShots[0].position, &m_SlingshotShots[1].position,
                                       &m_SlingshotShots[2].position);
        }
    } else if (m_IsSlingshotSoundOn != 0) {
        m_SlingshotAudio.Stop();
        m_IsSlingshotSoundOn = 0;
    }
}

// 0x0066AC64 (name is ours)
void AcPlayer::SetUnknown870Kind7(s32 x, s32 z)
{
    SetUnknown870(7, x, z);
}

// 0x0066AF58 (name is ours)
void AcPlayer::StartDiveEndAtSpot(bool isAtSpot, bool unknown8, f32 unknown4)
{
    if (isAtSpot) {
        const s32 index = FindDiveSpot(&m_Position, NULL);
        if (index >= 0) {
            SvFgName item;
            nn::math::VEC3 position;
            if (BsFishFieldMgr::s_pInstance != NULL &&
                BsFishFieldMgr::s_pInstance->GetActiveWaterItem(index, &position, &item)) {
                StartDiveEnd(item, unknown4, unknown8);
                if (BsFishFieldMgr::s_pInstance != NULL) {
                    BsFishFieldMgr::s_pInstance->EndWaterItem(index, true);
                }
                return;
            }
        }
    }
    StartDiveEnd(SvFgName::s_Empty, unknown4, unknown8);
}

// 0x00764804 (name is ours)
inline bool AcPlayer::IsMovingFtr() const
{
    return m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && ftr::g_Touch.Get(0) != NULL;
}

// 0x007664C4 (name is ours)
inline void AcPlayer::OnPressMagicLamp(void* ftr)
{
    if (ftr == NULL) {
        return;
    }
    const SvFgName item(*static_cast<AcFtr*>(ftr)->GetItem());
    if (item.GetFgNameId() == SvFgName::NAME_MAGIC_LAMP && BsNpcMgr::s_pInstance != NULL) {
        AcNpc* npc = BsNpcMgr::s_pInstance->FindNpcByModel("gst");
        if (npc != NULL) {
            Func150460(npc, ftr);
        }
    }
}

// 0x00763E78 (name is ours)
inline void AcPlayer::OnPressFtr()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        AcFtr* switched = ftr::g_Touch.Switch();
        if (switched != NULL) {
            OnPressMagicLamp(switched);
        }
    }
}

// 0x0066B02C (name is ours)
bool AcPlayer::TryStartMoveFtr(bool isCheckOnly)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || !m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR) || !ftr::CanMoveFtr() ||
        !IsMovingFtr()) {
        return false;
    }
    if (m_Unknown5AC[1] != 0) {
        if (ftr::g_Touch.IsInstrument()) {
            OnPressFtr();
        }
        return false;
    }
    nn::math::VEC3_ position;
    const ftr::Touch::Entry* entry =
        m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) ? ftr::g_Touch.Get(0) : NULL;
    if (entry != NULL) {
        position = entry->target;
    } else {
        position = m_Position;
    }
    entry = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) ? ftr::g_Touch.Get(0) : NULL;
    math::Angle16 angle;
    angle.value = 0;
    if (entry != NULL) {
        angle.value = entry->angle;
    }
    if (isCheckOnly) {
        return true;
    }
    const math::Angle16 startAngle = angle;
    return StartMoveFtr(static_cast<const nn::math::VEC3*>(&position), &startAngle);
}

// 0x0066B1A0 (name is ours)
bool AcPlayer::StartUseItem(const SvFgName* item, bool isCheckOnly)
{
    if (!Func76BA8C(item)) {
        return false;
    }
    switch (GetItemParamKind(item)) {
    case item::PARAM_KIND_AXE:
        return StartToolAction(PlayerAction::AXE_READY, item::PARAM_KIND_AXE, isCheckOnly);
    case item::PARAM_KIND_SHOVEL:
        return StartToolAction(PlayerAction::SCOOP_READY, item::PARAM_KIND_SHOVEL, isCheckOnly);
    case item::PARAM_KIND_WATERING_CAN: {
        const SvFgName* tool =
            m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem();
        if (GetItemParamKind(tool) != item::PARAM_KIND_WATERING_CAN) {
            return false;
        }
        if (isCheckOnly) {
            return true;
        }
        return DoAction(PlayerAction::RAISE_WATERING_CAN, NULL, false);
    }
    case item::PARAM_KIND_DANDELION_PUFFS:
        return StartToolAction(PlayerAction::BLOW_DANDELION_1, item::PARAM_KIND_DANDELION_PUFFS, isCheckOnly);
    case item::PARAM_KIND_UMBRELLA:
        return TryStartUmbrellaRotate(isCheckOnly);
    case item::PARAM_KIND_TOY_HAMMER:
        return TryStartHammer(isCheckOnly);
    case item::PARAM_KIND_SLINGSHOT:
        return StartToolAction(PlayerAction::SLINGSHOT_BEGIN, item::PARAM_KIND_SLINGSHOT, isCheckOnly);
    case item::PARAM_KIND_SPARKLER: {
        const SvFgName tool(
            *(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem()));
        if (GetItemParamKind(&tool) != item::PARAM_KIND_SPARKLER) {
            return false;
        }
        if (isCheckOnly) {
            return true;
        }
        return StartFireSetoff(&tool);
    }
    case item::PARAM_KIND_PARTY_POPPER: {
        const SvFgName tool(
            *(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem()));
        if (GetItemParamKind(&tool) != item::PARAM_KIND_PARTY_POPPER) {
            return false;
        }
        if (isCheckOnly) {
            return true;
        }
        return StartCrackerSetoff(0);
    }
    case item::PARAM_KIND_BUBBLE_WAND:
        return StartToolAction(PlayerAction::BLOW_BUBBLE, item::PARAM_KIND_BUBBLE_WAND, isCheckOnly);
    case item::PARAM_KIND_MEGAPHONE:
        return StartToolAction(PlayerAction::USE_MEGAPHONE, item::PARAM_KIND_MEGAPHONE, isCheckOnly);
    case item::PARAM_KIND_DRINK:
        return StartToolAction(PlayerAction::DRINK, item::PARAM_KIND_DRINK, isCheckOnly);
    case item::PARAM_KIND_PINWHEEL:
        return StartToolAction(PlayerAction::BLOW_DANDELION_2, item::PARAM_KIND_PINWHEEL, isCheckOnly);
    case item::PARAM_KIND_BEANS:
        return StartToolAction(PlayerAction::BEANS, item::PARAM_KIND_BEANS, isCheckOnly);
    case item::PARAM_KIND_ICE_CREAM:
        return StartToolAction(PlayerAction::HANDTOOL_EAT, item::PARAM_KIND_ICE_CREAM, isCheckOnly);
    case item::PARAM_KIND_TWEETER:
        return StartToolAction(PlayerAction::HANDTOOL_BLOW, item::PARAM_KIND_TWEETER, isCheckOnly);
    default:
        return false;
    }
}

// 0x0066BC8C (name is ours)
bool AcPlayer::StartGoSwim(const nn::math::VEC3& target, math::Angle16 angle)
{
    PlayerState* state = GetScratchState();
    ActionGoSwim* data = state->GetActionData<ActionGoSwim>();
    data->target.Set(target);
    data->angle = static_cast<s16>(angle.value) >> 8;
    return DoAction(PlayerAction::GO_SWIM, state, false);
}

// 0x0066BCD4 (name is ours)
bool AcPlayer::StartLeaveWater(const nn::math::VEC3& target, math::Angle16 angle)
{
    PlayerState* state = GetScratchState();
    ActionLeaveWater* data = state->GetActionData<ActionLeaveWater>();
    data->target.Set(target);
    data->angle = static_cast<s16>(angle.value) >> 8;
    return DoAction(PlayerAction::LEAVE_WATER, state, false);
}

// 0x0066BD1C (name is ours)
bool AcPlayer::StartBeginFallInHole(s32 x, s32 z)
{
    PlayerState* state = GetScratchState();
    ActionFallInHole* data = state->GetActionData<ActionFallInHole>();
    data->x = x;
    data->z = z;
    data->unknown2 = false;
    return DoAction(PlayerAction::BEGIN_FALL_IN_HOLE, state, false);
}

// 0x0066BD58 (name is ours)
bool AcPlayer::StartEnterConnectionWalk(const nn::math::VEC3& position, const nn::math::VEC3& remotePosition,
                                        const math::Angle16* angle, u8 unknown9, bool isWalk2, bool isAutocamp)
{
    PlayerState* state = GetScratchState();
    ActionEnterConnectionWalk* data = state->GetActionData<ActionEnterConnectionWalk>();
    data->position.Set(position);
    data->remotePosition.Set(remotePosition);
    data->angle = static_cast<s16>(angle->value) >> 8;
    data->unknown9 = unknown9;
    if (!isWalk2) {
        return DoAction(PlayerAction::ENTER_CONNECTION_WALK, state, false);
    }
    if (isAutocamp) {
        return DoAction(PlayerAction::ENTER_AUTOCAMP, state, false);
    }
    return DoAction(PlayerAction::ENTER_CONNECTION_WALK_2, state, false);
}

// 0x0066C3BC (name is ours)
bool AcPlayer::TryStartFgSitdown()
{
    if (ftr::CanSitOnFg()) {
        // 0x0094EF88 (guard 0x0094EF84)
        static const f32 s_SeatDistance = FdInfo::UNIT_WORLD_SIZE_XF + 0.5f;
        // 0x0094EF8C (guard 0x0094EF80)
        static const f32 s_SeatDistanceSq = s_SeatDistance * s_SeatDistance;
        if (m_Stamps[2].unknown10[3] != 0 && m_Stamps[2].stamp.position.z != 0.0f) {
            for (s32 dz = -1; dz <= 1; dz++) {
                for (s32 dx = -1; dx <= 1; dx++) {
                    if (dx == 0 && dz == 0) {
                        continue;
                    }
                    const s32 x = m_MapPosition.x + dx;
                    const s32 z = m_MapPosition.z + dz;
                    const SvFgName* fg = GetCurrentFieldFg(x, z, 0);
                    if (fg == NULL || !fg->Func769DE0(true)) {
                        continue;
                    }
                    nn::math::VEC3 center;
                    FdInfo::ToCenterWorld(&center, x, z);
                    const f32 distX = center.x - m_Position.x;
                    const f32 distZ = center.z - m_Position.z;
                    if (!(distX * distX + distZ * distZ <= s_SeatDistanceSq)) {
                        continue;
                    }
                    const math::Angle16 angle = Actor::CalcAngleY(&m_Position, &center);
                    if (ssys::ma::GetAngleDistance(m_Rotation.y.value, angle.value) >= 0x1800) {
                        continue;
                    }
                    if (m_FgSitdownUnitX != x || m_FgSitdownUnitZ != z) {
                        m_FgSitdownTimer = 10;
                        m_FgSitdownUnitX = x;
                        m_FgSitdownUnitZ = z;
                        return false;
                    }
                    if (m_FgSitdownTimer != 0) {
                        m_FgSitdownTimer = m_FgSitdownTimer < 1 ? 0 : m_FgSitdownTimer - 1;
                        if (m_FgSitdownTimer != 0) {
                            return false;
                        }
                    }
                    FdInfo::ToCenterWorld(&center, x, z);
                    // (the player faces the direction of the four that it walks to and turns around on the seat)
                    const math::Angle16 seatAngle = {static_cast<u16>((m_Rotation.y.value + 0xA000) & 0xC000)};
                    PlayerState* state = GetScratchState();
                    ActionFgSitdown* data = state->GetActionData<ActionFgSitdown>();
                    data->position.Set(center);
                    data->angle = static_cast<s16>(seatAngle.value) >> 8;
                    DoAction(PlayerAction::FG_SITDOWN_PREPARE, state, false);
                    return true;
                }
            }
        }
    }
    m_FgSitdownTimer = 10;
    m_FgSitdownUnitX = 0;
    m_FgSitdownUnitZ = 0;
    return false;
}

// 0x0066BE04 (name is ours)
void AcPlayer::InitializeActionFlags()
{
    if (netgame::GetMyPlayerNo() == m_PlayerNo) {
        m_ActionFlags.On(ACTION_FLAG_IS_CONTROLLED);
    }
    if (!(m_Unknown1B0 & 1)) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_6);
    }
    const SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player != NULL) {
        m_ActionFlags.Set(ACTION_FLAG_IS_MALE, !(player->playerInfo.playerData.gender & 1));
    }
    m_ActionFlags.Set(ACTION_FLAG_IS_CLUB_DJKK, stage::GetCurrent() == stage::NAME_CLUB444_DJKK);
    m_ActionFlags.Set(ACTION_FLAG_IS_INDOOR, stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()));
    m_ActionFlags.Set(ACTION_FLAG_IS_OUTDOOR, stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()));
    m_ActionFlags.Set(ACTION_FLAG_IS_VILLAGE, stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()));
    m_ActionFlags.Set(ACTION_FLAG_IS_AUTO_CAMP, stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent()));
}

// 0x0067456C (name is ours)
bool AcPlayer::StartFireSetoff(const SvFgName* tool)
{
    PlayerState* state = GetScratchState();
    memcpy(&state->GetActionData<ActionFireSetoff>()->item, tool, sizeof(u32));
    return DoAction(PlayerAction::FIRE_SETOFF, state, false);
}

// 0x00682D74 (name is ours)
bool AcPlayer::StartToolAction(PlayerAction::Name action, item::ParamKind kind, bool isCheckOnly)
{
    const SvFgName* tool =
        m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem();
    if (GetItemParamKind(tool) != kind) {
        return false;
    }
    if (isCheckOnly) {
        return true;
    }
    return DoAction(action, NULL, false);
}

// 0x00665D40 (name is ours)
bool AcPlayer::StartFtrHoldWait(const nn::math::VEC3* position, const math::Angle16* angle)
{
    PlayerState* state = GetScratchState();
    ActionFtrHoldWait* data = state->GetActionData<ActionFtrHoldWait>();
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle->value) >> 8;
    return DoAction(PlayerAction::FTR_HOLD_WAIT, state, false);
}

// 0x00665D8C (name is ours)
bool AcPlayer::StartJump(const nn::math::VEC3* target, math::Angle16 angle)
{
    PlayerState* state = GetScratchState();
    ActionJump* data = state->GetActionData<ActionJump>();
    data->target.Set(*target);
    data->angle = static_cast<s16>(angle.value) >> 8;
    const f32 height = FdInfo::GetHeightOrBgHeight(*target, FIELD_NAME_CURRENT);
    data->isLong = FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f < std::fabs(m_Position.y - height);
    return DoAction(PlayerAction::JUMP, state, false);
}

// 0x00665E1C (name is ours)
bool AcPlayer::StartFallInHole(s32 x, s32 z, bool unknown)
{
    PlayerState* state = GetScratchState();
    ActionFallInHole* data = state->GetActionData<ActionFallInHole>();
    data->x = x;
    data->z = z;
    data->unknown2 = unknown;
    return DoAction(PlayerAction::FALL_IN_HOLE, state, false);
}

// 0x00665E58 (name is ours)
bool AcPlayer::StartPutawayHeldItemTalk(u8 isTalk, u8 isToolLight, u8 emoticon)
{
    if (m_CurrentAction == PlayerAction::PUTAWAY_HELD_ITEM_TALK) {
        return true;
    }
    PlayerState* state = GetScratchState();
    ActionPutawayHeldItemTalk* data = state->GetActionData<ActionPutawayHeldItemTalk>();
    data->isToolLight = isToolLight;
    data->emoticon = emoticon;
    data->isTalk = isTalk;
    return DoAction(PlayerAction::PUTAWAY_HELD_ITEM_TALK, state, false);
}

// 0x00661F58 (name is ours)
void AcPlayer::PutSwimRipple()
{
    if (m_SwimRippleEffect.GetEmitterSet() != NULL) {
        return;
    }
    const nn::math::VEC3* head = static_cast<const nn::math::VEC3*>(vf_0x5C());
    if (head == NULL) {
        return;
    }
    nn::math::VEC3 position = *head;
    position.y = FdInfo::GetSurfaceHeight(position, FIELD_NAME_CURRENT);
    const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
    const f32 ratio = m_Speed / Func67C968();
    const f32 interval = SWIM_RIPPLE_INTERVAL_SLOW +
                         ratio * static_cast<f32>(SWIM_RIPPLE_INTERVAL_FAST - SWIM_RIPPLE_INTERVAL_SLOW);
    if (SeadParticle::Start(&m_SwimRippleEffect, PARTICLE_CG_PLY_SWIMRIPPLE, &position, &rotate, &VEC3_ONE, true,
                            SeadParticle::GROUP_DEFAULT)) {
        m_SwimRippleEffect.SetEmitInterval(interval * 0.05f);
    }
}

// 0x00661C18 (name is ours)
void AcPlayer::ShootSlingshot()
{
    const nn::math::VEC3 velocity(0.0f, static_cast<f32>(SLINGSHOT_SPEED), 0.0f);
    nn::math::VEC3 start;
    const math::Angle16 pitch = GetSlingshotAim(&start);
    const SvFgName tool(*GetHeldTool());
    u32 count = 1;
    u32 kind = 0;
    const u16 id = tool.GetFgNameId();
    if (id == SvFgName::NAME_SILVER_SLINGSHOT) {
        kind = 1;
        count = 2;
    } else if (id == SvFgName::NAME_GOLDEN_SLINGSHOT) {
        kind = 2;
        count = 3;
    }
    // the turn and the sideways offset of each shot (plain, silver, golden)
    const u16 fan = (SLINGSHOT_FAN_DEGREES << 16) / 360;
    const u16 turns[SLINGSHOT_SHOT_MAX][SLINGSHOT_SHOT_MAX] = {
        {0, 0, 0},
        {0, 0, 0},
        {0, fan, static_cast<u16>(-fan)},
    };
    const f32 offsets[SLINGSHOT_SHOT_MAX][SLINGSHOT_SHOT_MAX] = {
        {0.0f, 0.0f, 0.0f},
        {-SLINGSHOT_SILVER_SPACING * 0.5f, SLINGSHOT_SILVER_SPACING * 0.5f, 0.0f},
        {0.0f, 0.0f, 0.0f},
    };
    for (u32 i = 0; i < count; i++) {
        if (i == 0) {
            m_SlingshotPosition = start;
        }
        SlingshotShot& shot = m_SlingshotShots[i];
        shot.position = start;
        shot.position.x += offsets[kind][i];
        shot.velocity = velocity;
        ssys::ma::RotateZ(&shot.velocity, math::Angle16::Make(static_cast<u16>(turns[kind][i])));
        ssys::ma::RotateX(&shot.velocity, math::Angle16::Make(static_cast<u16>(-pitch.value)));
        m_SlingshotShotFlags.On(i);
        shot.cylinder.m_Center = shot.position;
        shot.cylinder.m_Center.y -= static_cast<f32>(SLINGSHOT_SHOT_RADIUS);
        shot.cylinder.m_Radius = static_cast<f32>(SLINGSHOT_SHOT_RADIUS);
        shot.cylinder.m_Height = static_cast<f32>(SLINGSHOT_SHOT_RADIUS) * 2.0f;
        shot.body.Initialize(&shot.cylinder, 0x100, 0x200, 2, NULL, NULL);
        shot.trail.Release();
        SeadParticle::Start(&shot.trail, PARTICLE_CGU_ITM_SLING_TAIL, &shot.position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true,
                            SeadParticle::GROUP_DEFAULT);
    }
    m_SlingshotAudio.Start(&m_SlingshotPosition);
    m_SlingshotAudio.SetIsIgnoreMaster(m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED));
    m_IsSlingshotSoundOn = 1;
}

// 0x00661A5C (name is ours)
void AcPlayer::UpdateInsectZoom(const SvFgName* item)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (item->IsName(SvFgName::NAME_ANT) || item->IsName(SvFgName::NAME_MOSQUITO) ||
        item->IsName(SvFgName::NAME_FLEA) || item->IsName(SvFgName::NAME_FLY)) {
        nn::math::VEC3 hand;
        m_Model.GetBonePosition(&hand, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], true);
        nn::math::MTX34 matrix;
        const math::Angle16 none = {0};
        MakeWorldCurveMatrixNoCamera(&matrix, &hand, none);
        ssys::ma::RotateX(&matrix, math::Angle16::Make(static_cast<u16>(INSECT_ZOOM_ROTATE_X * math::DEG_TO_ANGLE16)));
        ssys::ma::RotateY(&matrix, math::Angle16::Make(static_cast<u16>(INSECT_ZOOM_ROTATE_Y * math::DEG_TO_ANGLE16)));
        ssys::ma::RotateZ(&matrix, math::Angle16::Make(static_cast<u16>(INSECT_ZOOM_ROTATE_Z * math::DEG_TO_ANGLE16)));
        if (m_InsectZoomEffect.GetEmitterSet() != NULL) {
            m_InsectZoomEffect.SetMatrixRT(&matrix);
        } else {
            SeadParticle::StartMatrix(&m_InsectZoomEffect, PARTICLE_CGU_INS_ZOOM, &matrix, SeadParticle::GROUP_DEFAULT);
        }
    } else if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_InsectZoomEffect.Release();
    }
}

// 0x006616E8 (name is ours)
bool AcPlayer::StartAxeBounce(u8 x, u8 z, bool isHard, SvFgName item, bool isAxeWorn, bool isBreakRock,
                              bool isPlaceAction)
{
    PlayerState* state = GetScratchState();
    ActionAxeBounce* data = state->GetActionData<ActionAxeBounce>();
    data->x = x;
    data->z = z;
    data->item = item.GetWord();
    data->isPlaceAction = isPlaceAction;
    data->isHard = isHard;
    data->isAxeWorn = isAxeWorn;
    data->isBreakRock = isBreakRock;
    data->stepBackPosition.Set(VEC3_ZERO);
    return DoAction(PlayerAction::AXE_BOUNCE, state, false);
}

// 0x00661770 (name is ours)
bool AcPlayer::StartFtrBedLiedownPrepare(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown5)
{
    PlayerState* state = GetScratchState();
    ActionFtrBedPrepare* data = GetScratchState()->GetActionData<ActionFtrBedPrepare>();
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle.value) >> 8;
    state->GetActionData<ActionFtrBedPrepare>()->unknown5 = unknown5;
    return DoAction(PlayerAction::FTR_BED_LIEDOWN_PREPARE, state, false);
}

// 0x006617C0 (name is ours)
bool AcPlayer::StartCoffeeServe2(u8 unknown0)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionByte>()->unknown0 = unknown0;
    return DoAction(PlayerAction::COFFEE_SERVE_2, state, false);
}

// 0x006617EC (name is ours)
bool AcPlayer::StartChangeTool(const SvFgName* item, u8 unknown4)
{
    PlayerState* state = GetScratchState();
    ActionChangeTool* data = state->GetActionData<ActionChangeTool>();
    data->item = item->GetWord();
    data->unknown4 = unknown4;
    return DoAction(PlayerAction::CHANGE_TOOL, state, false);
}

// 0x00661824 (name is ours)
bool AcPlayer::StartChestClose(u8 unknown0)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionByte>()->unknown0 = unknown0;
    return DoAction(PlayerAction::CHEST_CLOSE, state, false);
}

// 0x00661850 (name is ours)
bool AcPlayer::StartPickUpWait(const SvFgName* item, s32 x, s32 z, u8 layer, u8 placeType,
                               const nn::math::VEC3* position, u8 unknown8)
{
    PlayerState* state = GetScratchState();
    ActionPickUpMain* data = state->GetActionData<ActionPickUpMain>();
    SvFgName converted(*item);
    fgobj::ConvertLuckyClover(&converted);
    data->item = converted.GetWord();
    data->x = x;
    GetScratchState()->GetActionData<ActionPickUpMain>()->z = z;
    GetScratchState()->GetActionData<ActionPickUpMain>()->layer = layer;
    data->unknown7 = placeType;
    data->unknown8 = unknown8;
    data->position.Set(*position);
    return DoAction(PlayerAction::PICK_UP_WAIT, state, false);
}

inline bool AcPlayer::StartRodOutImpl(const nn::math::VEC3* position, u8 next)
{
    PlayerState* state = GetScratchState();
    ActionRodOut* data = state->GetActionData<ActionRodOut>();
    data->position.Set(*position);
    data->next = next;
    return DoAction(PlayerAction::ROD_OUT, state, false);
}

// 0x006618E0 (name is ours)
bool AcPlayer::StartRodOut(const nn::math::VEC3* position, u8 next)
{
    return StartRodOutImpl(position, next);
}

// 0x0065A14C (name is ours)
void AcPlayer::SwayFgAtPosition(const nn::math::VEC3* position, bool isMarked)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    fgobj::SwayFgAt(x, z);
    if (isMarked) {
        g_PlayerWork.stage.unitMarks[0].SetUnit(x, z);
        g_PlayerWork.stage.unitMarks[1].Set(x, z);
    }
}

// 0x0065A210 (name is ours)
SvPlayerInventory* AcPlayer::GetInventoryOf(netgame::PlayerNo player)
{
    SvPlayer* sv = SvGetNetPlayer(player);
    return sv != NULL ? &sv->inventory : NULL;
}

// 0x0065A228 (name is ours)
bool AcPlayer::ChaseRotationY(s16 target, f32 scale, s16 maxStep, s16 minStep)
{
    s16 rotation = m_Rotation.y.value;
    const s16 diff = target - rotation;
    if (rotation != target) {
        s16 step = static_cast<s16>(static_cast<s32>(diff * scale));
        if (step > minStep || step < -minStep) {
            if (step > maxStep) {
                step = maxStep;
            } else if (step < -maxStep) {
                step = -maxStep;
            }
            rotation += step;
        } else if (diff >= 0) {
            rotation += minStep;
            if (static_cast<s16>(target - rotation) <= 0) {
                rotation = target;
            }
        } else {
            rotation -= minStep;
            if (static_cast<s16>(target - rotation) >= 0) {
                rotation = target;
            }
        }
    }
    m_Rotation.y.value = rotation;
    ResetTurn();
    return static_cast<s16>(m_Rotation.y.value) == target;
}

// 0x0065A308 (name is ours)
void AcPlayer::RequestCoffeeMusic()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_ActionFlags.Clear(ACTION_FLAG_COFFEE_MUSIC);
        audio::bgm::GetFieldMusic()->RequestCoffee(PLAYER_CONST_887D04);
    }
}

// 0x0065A344 (name is ours)
void AcPlayer::StartCoffeeMusic()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !TestAndOnFlag(m_ActionFlags, ACTION_FLAG_COFFEE_MUSIC)) {
        audio::bgm::GetFieldMusic()->StartCoffee();
    }
}

// 0x0065A380 (name is ours)
void AcPlayer::StartFanfareGet2(bool fadeHornet)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (fadeHornet) {
        m_ActionFlags.On(ACTION_FLAG_HORNET_FADED);
        audio::bgm::GetFieldMusic()->FadeHornetNow(5);
    }
    if (!TestAndOnFlag(m_ActionFlags, ACTION_FLAG_FANFARE_GET_2_REQUESTED)) {
        // (armlink removed two instructions between the calls)
        audio::bgm::GetFieldMusic()->RequestFanfareGet();
    }
    m_Fanfare = FANFARE_GET_2;
}

// 0x0065A3F4 (name is ours)
bool AcPlayer::CheckStartActions()
{
    if (m_Stamps[2].unknown10[3] == 0) {
        return false;
    }
    const u8 action = m_CurrentAction;
    if (action == PlayerAction::SLEEP || action == PlayerAction::CHAIR_SLEEP_WAIT ||
        action == PlayerAction::CHAIR_SLEEP_2 || action == PlayerAction::SWIM_SLEEP) {
        if ((m_Stamps[2].stamp.position.z != 0.0f || Controller::IsHold(Controller::A) ||
             Controller::IsHold(Controller::B) || Controller::IsHold(Controller::Y) ||
             (m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR) &&
              (Controller::IsHold(Controller::DPAD_DOWN) || Controller::IsHold(Controller::DPAD_LEFT) ||
               Controller::IsHold(Controller::DPAD_RIGHT))) ||
             Func4DED78(PLAYER_CONST_887AE0)) &&
            PlayerWakeUp()) {
            return true;
        }
    }
    if (!m_State.flags.Test(PlayerState::FLAG_SITTING_BOAT) && PlayerCanStartSitTalk() && TryStartSitToolAction()) {
        return true;
    }
    if (m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_A) && PlayerCanStartStandTalk() && DemoActor::FindNearestInReach(this) != NULL) {
        demo::MakeOrderInteract(this);
        return true;
    }
    if (m_Unknown5D8[1] != 0) {
        return false;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CLUB_DJKK) && !m_State.flags2.Test(PlayerState::FLAG2_SITTING) &&
        PlayerIsDanceDone() && m_ActionFlags.Test(ACTION_FLAG_IS_CLUB_DJKK)) {
        for (u32 i = 0; i < 4; i++) {
            if (m_Stamps[2].stamp.unknownE.Test(s_StartActionBits[i].bit)) {
                if (DoAction(PlayerAction::UNKNOWN_228, NULL, false)) {
                    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_59);
                    return true;
                }
                break;
            }
        }
    }
    if (!PlayerCanStartStandTalk()) {
        return false;
    }
    if (CheckStartButtonActions(false) || TryStartToolSwap(true)) {
        return true;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        const s32 x = m_MapPosition.x;
        const s32 z = m_MapPosition.z;
        const s32 pitfall = fgobj::RequestPitfall(x, z);
        if (pitfall != -1) {
            m_Unknown844 = pitfall;
            if (StartBeginFallInHole(x, z)) {
                return true;
            }
        }
    }
    return false;
}

// 0x0065A6E0 (name is ours)
bool AcPlayer::StartRest(f32 frame)
{
    if (m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return DoAction(PlayerAction::SWIM_SLOW, NULL, false);
    }
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        if (m_State.flags.Test(PlayerState::FLAG_SITTING_BOAT)) {
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionFixed>()->Set(frame);
            return DoAction(PlayerAction::BOAT_SITTING, state, false);
        } else if (m_State.flags2.Test(PlayerState::FLAG2_SITTING_OTHER)) {
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionFixed>()->Set(frame);
            return DoAction(PlayerAction::FG_SITTING, state, false);
        } else {
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionFixed>()->Set(frame);
            return DoAction(PlayerAction::FTR_CHAIR_SITTING, state, false);
        }
    }
    return StartIdleOrRetrieveTool(frame, false);
}

// 0x0065A7EC (name is ours)
bool AcPlayer::StartNetCatchPutaway(const SvFgName* item, u8 unknown4, u8 unknown5, const nn::math::VEC3* position)
{
    PlayerState* state = GetScratchState();
    ActionNetCatchPutaway* data = state->GetActionData<ActionNetCatchPutaway>();
    data->item = item->GetWord();
    data->unknown4 = unknown4;
    data->unknown5 = unknown5;
    data->position.Set(*position);
    data->unknown10 = 0;
    return DoAction(PlayerAction::NET_CATCH_PUTAWAY, state, false);
}

// 0x0065A874 (name is ours)
bool AcPlayer::StartApproachDoor(const nn::math::VEC3* position, const math::Angle16* angle, u8 next, f32 frame,
                                 u8 walkKind)
{
    PlayerState* state = GetScratchState();
    ActionApproachDoor* data = state->GetActionData<ActionApproachDoor>();
    data->position.Set(*position);
    if (angle != NULL) {
        data->angle = *angle;
    }
    data->walkKind = walkKind;
    data->next = next;
    data->frame.Set(frame);
    data->hasAngle = angle != NULL;
    return DoAction(PlayerAction::APPROACH_DOOR, state, false);
}

// 0x0065A90C (name is ours)
bool AcPlayer::StartWaitNpc(const math::Angle16* angle, u8 unknown3, u8 turnDivisor, u8 unknown4)
{
    PlayerState* state = GetScratchState();
    ActionWaitNpc* data = state->GetActionData<ActionWaitNpc>();
    data->angle = *angle;
    data->turnDivisor = turnDivisor;
    data->unknown3 = unknown3;
    data->unknown4 = unknown4;
    data->unknown5 = 0;
    return DoAction(PlayerAction::WAIT_NPC, state, false);
}

// 0x0065A964 (name is ours)
bool AcPlayer::StartThink(f32 frame)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionFixed>()->Set(frame);
    return DoAction(PlayerAction::THINK, state, false);
}

// 0x00665F84 (name is ours)
bool AcPlayer::StartPutawayHeldItem(u8 next, const nn::math::VEC3* position, math::Angle16 angle)
{
    PlayerState* state = GetScratchState();
    ActionPutawayHeldItem* data = state->GetActionData<ActionPutawayHeldItem>();
    data->next = next;
    if (position != NULL) {
        data->position.Set(*position);
    } else {
        data->position.Set(VEC3_ZERO);
    }
    data->angle = static_cast<u8>(angle.value >> 8);
    return DoAction(PlayerAction::PUTAWAY_HELD_ITEM, state, false);
}

// 0x00665FF8 (name is ours)
bool AcPlayer::StartSleep(f32 frame)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionFixed>()->Set(frame);
    return DoAction(PlayerAction::SLEEP, state, false);
}

// 0x00684640 (name is ours)
bool AcPlayer::StartChairSleepWait(f32 frame)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionFixed>()->Set(frame);
    return DoAction(PlayerAction::CHAIR_SLEEP_WAIT, state, false);
}

// 0x00684680 (name is ours)
bool AcPlayer::StartChairSleep2(f32 frame)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionFixed>()->Set(frame);
    return DoAction(PlayerAction::CHAIR_SLEEP_2, state, false);
}

// 0x00678F74 (name is ours)
bool AcPlayer::StartSwimSleep(f32 frame)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionFixed>()->Set(frame);
    return DoAction(PlayerAction::SWIM_SLEEP, state, false);
}

// 0x0065A9A4 (name is ours)
bool AcPlayer::StartPostOpen(const nn::math::VEC3* position, math::Angle16 angle)
{
    PlayerState* state = GetScratchState();
    ActionPostOpen* data = state->GetActionData<ActionPostOpen>();
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle.value) >> 8;
    return DoAction(PlayerAction::POST_OPEN, state, false);
}

// 0x0065A9EC (name is ours)
bool AcPlayer::StartRodBegin(const nn::math::VEC3* position, const nn::math::VEC3* target)
{
    PlayerState* state = GetScratchState();
    ActionRodBegin* data = state->GetActionData<ActionRodBegin>();
    data->position.Set(*position);
    data->target[0] = static_cast<s16>(target->x * 4.0f);
    data->target[1] = static_cast<s16>(target->y * 4.0f);
    data->target[2] = static_cast<s16>(target->z * 4.0f);
    return DoAction(PlayerAction::ROD_BEGIN, state, false);
}

// 0x0065AA80
void AcPlayer::UpdateAxeBreak()
{
    const ActionAxeBreak* data = m_State.GetActionData<ActionAxeBreak>();
    const s32 x = data->x;
    const s32 z = data->z;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (m_Model.IsAnimFinished(0)) {
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                StartAnnouncement(ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_AXE_BROKE, HumanAnimName::AXE_BROKE_2, 1,
                                  &SvFgName::s_Empty, 0, 1, 1, 1, 0);
            } else {
                PlayAnim(HumanAnimName::AXE_BROKE_2, 0.0f, 1, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(),
                           GetPlayerConst887C50(), 1);
            }
            return;
        }
        if (m_Model.IsAnimFramePassed(10.0f, 0)) {
            SvFgName axe(*GetHeldItem());
            const bool isSilver = IsSilverTool(&axe);
            m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
            m_Outfit.heldItem = SvFgName::s_Empty;
            ApplyAppearance();
            SvPlayer* sv = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
            if (sv != NULL) {
                sv->playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
            }
            PlaySe(SE_ACT_AXE_BREAK_3, true);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
            const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
            if (isSilver) {
                SeadParticle::Start(PARTICLE_CGU_ITM_AXEBREAK_SLV, &m_RightHandPosition, &rotate, &VEC3_ONE, true, 0);
            } else {
                SeadParticle::Start(PARTICLE_CGU_ITM_AXEBREAK, &m_RightHandPosition, &rotate, &VEC3_ONE, true, 0);
            }
            StartFanfareShobon(false);
            SetUnknown870Kind2(x, z);
        }
    }
    if (m_Model.GetAnimFrame(0) >= 10.0f) {
        TurnTo(0, 9, 4096, 256);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
    }
}

// 0x00681CEC (name is ours)
const nn::math::VEC3* AcPlayer::GetShowItemOffset()
{
    // 0x0098670C (guard 0x0094EF60)
    static nn::math::VEC3 s_ShowItemOffset;
    s_ShowItemOffset = nn::math::VEC3(0.0f, PLAYER_CONST_887A2C, 0.0f);
    return &s_ShowItemOffset;
}

// 0x00681D6C (name is ours)
const nn::math::VEC3* AcPlayer::GetHandItemOffset()
{
    // 0x00986718 (guard 0x0094EF64)
    static nn::math::VEC3 s_Offset;
    s_Offset = nn::math::VEC3(PLAYER_CONST_887A30, PLAYER_CONST_887A34, PLAYER_CONST_887A38);
    return &s_Offset;
}

// 0x0017D834 (name is ours)
bool AcPlayer::IsAxeTarget(const SvFgName* fg)
{
    return fg->IsGrownTreeOfSize1() || fg->GetFgKind() == SvFgName::FG_KIND_ROCK;
}

// 0x00763BF8 (name is ours)
bool AcPlayer::FindFgInFront(s32* outX, s32* outZ, nn::math::VEC3* outPosition, f32 distance,
                             bool (*filter)(const SvFgName* fg), s32 spread)
{
    const s16 offsets[3] = {0, static_cast<s16>(-spread), static_cast<s16>(spread)};
    for (const s16* offset = offsets; offset < offsets + 3; offset++) {
        nn::math::VEC3 position;
        CalcPositionAtAngle(&position, &m_Position, math::Angle16::Make(m_Rotation.y.value + *offset), distance);
        position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
        if (outPosition != NULL) {
            *outPosition = position;
            outPosition->y = FdInfo::GetHeight(*outPosition, FIELD_NAME_CURRENT);
        }
        s32 x;
        s32 z;
        FdInfo::ToUnit(x, z, position);
        const Field* field = FdInfo::GetCurrentField();
        if (field == NULL) {
            continue;
        }
        const SvFgName* fg = field->GetFg(x, z, 0);
        if (fg == NULL || !filter(fg)) {
            continue;
        }
        FdInfo::ToUnit(*outX, *outZ, position);
        if (Func614B90(*outX, *outZ, static_cast<const nn::math::VEC3*>(&m_Position))) {
            return true;
        }
    }
    return false;
}

// 0x0065AD14
void AcPlayer::UpdateAxeReady()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        TurnToward(NULL);
        return;
    }
    const f32 distance = FdInfo::UNIT_WORLD_SIZE_ZF * 0.65f;
    s32 x;
    s32 z;
    nn::math::VEC3 position;
    nn::math::VEC3 lastPosition;
    if (FindFgInFront(&x, &z, &lastPosition, distance, IsAxeTarget, 0x1600)) {
        FdInfo::ToCenterWorld(&position, x, z);
        position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
    } else {
        GetPositionTo(position, m_Rotation.y, distance, true);
        FdInfo::ToUnit(x, z, position);
    }
    const SvFgName* current = GetCurrentFieldFg(x, z, 0);
    SvFgName fg(current != NULL ? *current : SvFgName::s_Empty);
    if (m_AxeWork.nextAction == PlayerAction::AXE_MISS && m_ActionFrames != 0) {
        m_Unknown844 = -1;
        m_AxeWork.x = x;
        m_AxeWork.z = z;
        m_AxeWork.position = position;
        const u32 hitGroup = m_ToolFunctor.m_HitGroup;
        if (hitGroup != 0) {
            if (hitGroup & ToolFunctor::GROUP_1000) {
                m_AxeWork.nextAction = PlayerAction::AXE_BOUNCE;
                m_AxeWork.isHitGroup1000 = true;
            } else {
                m_AxeWork.nextAction = PlayerAction::AXE_DESTROY_SNOWBALL;
            }
        } else {
            const bool isTarget = IsAxeTarget(&fg);
            const f32 height = FdInfo::Func6C8C4C(position, FIELD_NAME_CURRENT);
            const f32 limit = FdInfo::UNIT_WORLD_SIZE_HALF_XF + 1.0f;
            const FieldAttribute attributeHere = FdInfo::GetPartAttribute(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
            const FieldAttribute attributeThere = FdInfo::GetPartAttribute(position, FIELD_NAME_CURRENT);
            if (isTarget && Func614B8C(x, z, static_cast<const nn::math::VEC3*>(&m_Position))) {
                if (!stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) &&
                    !stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent()) &&
                    !stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
                    m_AxeWork.nextAction = PlayerAction::AXE_MISS;
                } else if (m_AxeWork.axe.IsWornOutAxe()) {
                    m_AxeWork.nextAction = PlayerAction::AXE_BREAK;
                } else {
                    const s32 action = fgobj::RequestUnitAction(m_AxeWork.x, m_AxeWork.z, fgobj::UNIT_ACTION_AXE);
                    if (action == -1) {
                        StartIdleOrRetrieveTool(8.0f, false);
                        return;
                    }
                    m_Unknown844 = action;
                    m_AxeWork.nextAction = PlayerAction::AXE_WAIT;
                }
            } else if (!stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) &&
                       !stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent()) &&
                       !stage::IsKind(stage::KIND_TOUR, stage::GetCurrent()) && fg.IsFg()) {
                m_AxeWork.nextAction = PlayerAction::AXE_MISS;
            } else if (height - m_Position.y >= limit) {
                // (a wall of the field)
                m_AxeWork.nextAction = m_AxeWork.axe.IsWornOutAxe() ? PlayerAction::AXE_BREAK : PlayerAction::AXE_BOUNCE;
            } else if (ToolBank::GetFieldItemKind(static_cast<const nn::math::VEC3*>(&m_Position)) != 2) {
                m_AxeWork.nextAction = PlayerAction::AXE_MISS;
            } else if ((attributeThere == FIELD_ATTRIBUTE_STONE_17 || attributeThere == FIELD_ATTRIBUTE_WOOD_18) &&
                       attributeHere != FIELD_ATTRIBUTE_STONE_17 && attributeHere != FIELD_ATTRIBUTE_WOOD_18) {
                m_AxeWork.nextAction = PlayerAction::AXE_BOUNCE;
            } else if (FdInfo::HasPart95E93E(position, FIELD_NAME_CURRENT) &&
                       (attributeHere == FIELD_ATTRIBUTE_STONE_17 || attributeHere == FIELD_ATTRIBUTE_WOOD_18)) {
                m_AxeWork.nextAction = PlayerAction::AXE_BOUNCE;
            } else {
                m_AxeWork.nextAction = PlayerAction::AXE_MISS;
            }
        }
        PlayAnim(HumanAnimName::AXE_SWING_1, 0.0f, 0, 1.0f, 0, 5.0f, PLAYER_CONST_887C50, PLAYER_CONST_887C50, 1);
        SwayFgAtPosition(&m_MapPositionF, true);
    }
    if (m_AxeWork.nextAction == PlayerAction::AXE_WAIT || m_AxeWork.nextAction == PlayerAction::AXE_BREAK) {
        const nn::math::VEC3 target = m_AxeWork.position;
        StepRotationYTo(Actor::CalcAngleY(&m_Position, &target));
    }
    if (m_Model.IsAnimFinished(0)) {
        const u8 next = m_AxeWork.nextAction;
        const u8 unitX = m_AxeWork.x;
        const u8 unitZ = m_AxeWork.z;
        switch (next) {
        case PlayerAction::AXE_WAIT: {
            const bool isAxeWorn = m_AxeWork.isAxeWorn;
            PlayerState* state = GetScratchState();
            ActionAxeWait* data = state->GetActionData<ActionAxeWait>();
            data->x = unitX;
            data->z = unitZ;
            data->item = m_AxeWork.axe.GetWord();
            data->isAxeWorn = isAxeWorn;
            DoAction(PlayerAction::AXE_WAIT, state, false);
            break;
        }
        case PlayerAction::AXE_BOUNCE:
            StartAxeBounce(unitX, unitZ, m_AxeWork.isHitGroup1000 ? true : !fg.IsBush(), m_AxeWork.axe,
                           m_AxeWork.isAxeWorn, false, false);
            break;
        case PlayerAction::AXE_DESTROY_SNOWBALL: {
            switch (m_ToolFunctor.m_HitGroup) {
            case ToolFunctor::GROUP_1:
                m_AxeWork.hitKind = 1;
                break;
            case ToolFunctor::GROUP_2:
                m_AxeWork.hitKind = 2;
                break;
            case ToolFunctor::GROUP_40:
                m_AxeWork.hitKind = 3;
                break;
            default:
                m_AxeWork.hitKind = 0;
                break;
            }
            const u32 hitValue = m_ToolFunctor.m_HitValue;
            m_AxeWork.hitValue = hitValue;
            const u8 hitKind = m_AxeWork.hitKind;
            PlayerState* state = GetScratchState();
            ActionAxeDestroySnowball* data = state->GetActionData<ActionAxeDestroySnowball>();
            data->hitKind = hitKind;
            data->hitValue = hitValue;
            DoAction(PlayerAction::AXE_DESTROY_SNOWBALL, state, false);
            break;
        }
        case PlayerAction::AXE_BREAK: {
            PlayerState* state = GetScratchState();
            ActionAxeBreak* data = state->GetActionData<ActionAxeBreak>();
            data->x = unitX;
            data->z = unitZ;
            DoAction(PlayerAction::AXE_BREAK, state, false);
            break;
        }
        default:
            DoAction(static_cast<PlayerAction::Name>(next), NULL, false);
            break;
        }
    }
    UpdateToolBody(NULL);
}

// 0x0065B380
void AcPlayer::UpdateNetCatchPutaway()
{
    ActionNetCatchPutaway* data = m_State.GetActionData<ActionNetCatchPutaway>();
    SvFgNameWord item(&data->item);
    const bool unknown4 = data->unknown4 != 0;
    const bool unknown5 = data->unknown5 != 0;
    nn::math::VEC3 position(data->position.x * 0.25f, 0.0f, data->position.z * 0.25f);
    position.y = FdInfo::GetSurfaceHeight(position, FIELD_NAME_CURRENT);
    const u32 slot = m_Model.IsArmAnimPlaying();
    SetItem88CAtHand(item, item.IsInsectOrFish() ? &VEC3_ZERO : GetHandItemOffset(), 0, 1.0f);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (m_Model.GetAnimPlayMode(slot) == 0) {
            data->unknown10 = m_Model.IsAnimFinished(slot);
        }
        FinishCatchMessage(&item, unknown4, unknown5, &position);
    } else {
        ChasePosition(NULL, 0.2f);
    }
}

// 0x0065B4DC
void AcPlayer::UpdateApproachDoor()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const ActionApproachDoor* data = m_State.GetActionData<ActionApproachDoor>();
    const math::Angle16 angle = data->angle;
    const math::Angle16* target = data->hasAngle ? &angle : NULL;
    const f32 speed = data->frame.Get();
    bool isDone;
    if (m_Unknown5D8[2] == 0) {
        isDone = true;
    } else {
        ToolBank::CountDown(&m_Unknown5D8[2]);
        isDone = m_Unknown5D8[2] == 0;
    }
    const u8 kind = data->walkKind;
    if (!isDone) {
        nn::math::VEC3 position;
        data->position.GetPosition(&position);
        if (!WalkTo(&position, target, kind, speed, 0)) {
            LeanBySpeed(m_Speed);
            return;
        }
    }
    const math::Angle16 back = {static_cast<u16>(0x8000)};
    switch (data->next) {
    case ActionApproachDoor::NEXT_TALK:
        DoAction(PlayerAction::TALK, NULL, false);
        break;
    case ActionApproachDoor::NEXT_UNKNOWN_2:
        StartDoorEnter(0, &m_Position, &back, 0, 1);
        break;
    case ActionApproachDoor::NEXT_UNKNOWN_3:
        StartDoorEnter(1, &m_Position, &back, 0, 1);
        // (no break in the original)
    case ActionApproachDoor::NEXT_UNKNOWN_4:
        StartDoorEnter(1, &m_Position, &back, 0, 0);
        break;
    default:
        DoAction(PlayerAction::WAIT, NULL, false);
        break;
    }
}

// (a nop entry that falls into UpdateTalk)
// 0x0065B6C4
void AcPlayer::UpdateSwimTalk()
{
    UpdateTalk();
}

// 0x0065B6C8
void AcPlayer::UpdateTalk()
{
    ActionTalk* data = m_State.GetActionData<ActionTalk>();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.25f);
        TurnToward(NULL);
        return;
    }
    if (m_State.flags.Test(PlayerState::FLAG_UNKNOWN_9)) {
        if (data->isPositionSet == 0) {
            data->isPositionSet = 1;
            if (demo::CheckOrder(demo::INTERACT, false)) {
                data->position.Set(GetPositionAwayFromTalkNpc());
            }
        }
        if (m_Unknown5AC[2] != 0) {
            nn::math::VEC3 position;
            data->position.GetPosition(&position);
            StepTo(&position);
            m_Position.y = FdInfo::GetHeightOrBgHeight(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
        }
    }
    bool isTalking = false;
    const PlayerActionInfo* info = m_NextAction < PLAYER_ACTION_NUM ? GetPlayerActionInfo(m_NextAction) : NULL;
    if (info != NULL) {
        const u32 kind = info->unknown5 >> 4;
        if (kind < 7 && (kind == PlayerActionInfo::TALK_POSE_STAND || kind == PlayerActionInfo::TALK_POSE_SWIM || kind == PlayerActionInfo::TALK_POSE_SIT)) {
            isTalking = true;
        }
    }
    DemoActor* actor = demo::GetTalkActor();
    if (!isTalking || actor == NULL || actor->IsFlag3()) {
        return;
    }
    if (m_CurrentAction != PlayerAction::SIT_TALK && m_CurrentAction != PlayerAction::LIE_TALK) {
        const nn::math::VEC3_* position = actor->vf_0x54();
        if (position != NULL) {
            TurnTo(Actor::CalcAngleY(&m_Position, position).value, 4, 0x2000, 0x200);
        }
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        const nn::math::VEC3_* head = actor->vf_0x60();
        if (head != NULL) {
            nn::math::VEC3 target(head->x, PLAYER_CONST_8878BC + head->y, head->z);
            m_Model.m_HeadCtrl.SetTarget(&target, 20, static_cast<s16>(PLAYER_CONST_887D18),
                                         static_cast<s16>(PLAYER_CONST_887D1C));
        }
    }
    m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
}

// 0x0065B924
void AcPlayer::UpdateWaitNpc()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const ActionWaitNpc* data = m_State.GetActionData<ActionWaitNpc>();
    const math::Angle16 angle = data->angle;
    const s16 target = angle.value;
    TurnTo(target, data->turnDivisor, 0x1000, 0x100);
    if (static_cast<s16>(m_Rotation.y.value) == target) {
        if (data->unknown3 != 0) {
            DoAction(PlayerAction::WAIT, NULL, false);
        } else {
            DoAction(PlayerAction::TALK, NULL, false);
        }
    }
}

// 0x0065B9C4
void AcPlayer::UpdateWait()
{
    // empty (in the original too)
}

// 0x0065B9C8
void AcPlayer::UpdateDive()
{
    f32 speedLow = PLAYER_CONST_887980;
    f32 speedHigh = PLAYER_CONST_887988;
    u32 riseFrames = PLAYER_CONST_887990;
    u32 fallFrames = PLAYER_CONST_887998;
    u32 strokeFrames = PLAYER_CONST_8879A0;
    if (m_UnknownA92 <= PLAYER_CONST_887A64) {
        riseFrames = PLAYER_CONST_887994;
        fallFrames = PLAYER_CONST_88799C;
        strokeFrames = PLAYER_CONST_8879A4;
        speedHigh = PLAYER_CONST_88798C;
        speedLow = PLAYER_CONST_887984;
    }
    UpdateSwimLimitEffects();
    ToolBank::CountDown(&m_UnknownA92);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        nn::math::VEC3 position;
        m_State.position.GetPosition(&position);
        const math::Angle16 angle = {m_State.rotation};
        MoveTo(&position, &angle, true, false);
        UpdateDiveShadow(1.0f);
        return;
    }
    bool isNoticed = false;
    nn::math::VEC3 spot;
    const s32 index = FindDiveSpot(&m_Position, &spot);
    if (index < 0) {
        m_DiveSpotIndex = -1;
    } else if (m_DiveSpotIndex == -1) {
        isNoticed = true;
        g3d::modelEffect::ModelEffectHandle effect;
        spot.y = FdInfo::GetHeight(spot, FIELD_NAME_CURRENT) + FdInfo::UNIT_WORLD_SIZE_XF * 0.7f;
        g3d::modelEffect::Create(&effect, g3d::modelEffect::RESOURCE_MP_A, spot, &ANGLE16_VEC3_ZERO.x, VEC3_ONE, true,
                                 NULL, NULL);
        PlaySe(SE_ACT_SEA_NOTICE, false);
        m_DiveSpotIndex = index;
    }
    UpdateDiveShadow(1.0f);
    const bool hasInput = m_Stamps[2].unknown10[3] != 0;
    if ((hasInput && m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_Y)) || m_UnknownA92 == 0 || isNoticed ||
        GetAttribute95E93EAt(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT) != 2) {
        StartDiveEndAtSpot(true, m_UnknownA92 == 0, 1.0f);
        return;
    }
    f32 speed = speedHigh;
    if (m_IsDiveStroke) {
        const u16 frame = m_DiveStrokeFrame;
        if (frame < riseFrames) {
            speed = speedLow + (static_cast<f32>(frame) / static_cast<f32>(riseFrames)) * (speedHigh - speedLow);
        } else if (fallFrames < frame) {
            speed = speedHigh + ((static_cast<f32>(frame) - static_cast<f32>(fallFrames)) /
                                 (static_cast<f32>(strokeFrames) - static_cast<f32>(fallFrames))) *
                                    (speedLow - speedHigh);
        }
        m_DiveStrokeFrame = frame + 1;
        if (strokeFrames <= static_cast<u16>(frame + 1)) {
            m_DiveStrokeFrame = 0;
            m_IsDiveStroke = false;
        }
    } else {
        if (hasInput && m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_A)) {
            m_IsDiveStroke = true;
            m_DiveStrokeFrame = 0;
        }
        speed = (hasInput ? m_Stamps[2].stamp.position.z : 0.0f) * speedLow;
    }
    SetTargetSpeed(speed, PLAYER_CONST_8879A8);
    if (m_Stamps[2].unknown10[3] != 0 && m_Stamps[2].stamp.position.z != 0.0f) {
        TurnTo(static_cast<s16>(m_Stamps[2].stamp.unknownC.value), 11, 0x1000, 0x100);
    }
    UpdateSpeed();
}

// 0x0065BD98
void AcPlayer::UpdateFillHoleMain()
{
    const ActionFillHoleMain* data = m_State.GetActionData<ActionFillHoleMain>();
    const s32 x = data->x;
    const s32 z = data->z;
    nn::math::VEC3 hole;
    FdInfo::ToCenterWorldWithUnitHeight(&hole, x, z);
    const math::Angle16 angle = Actor::CalcAngleY(&m_Position, &hole);
    if (IsRemoteActionDone()) {
        return;
    }
    StepRotationYTo(angle);
    if (m_Model.IsAnimFramePassed(7.0f, 0) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
        if (data->isPattern != 0) {
            SeadParticle::Start(PARTICLE_CG_PLY_TEAROFF, &m_MapPositionF, &rotate, &VEC3_ONE, true, 0);
        } else {
            const GroundKind ground = GetGroundKind(x, z, FIELD_NAME_CURRENT);
            if (ground == GROUND_KIND_SOIL) {
                SeadParticle::Start(PARTICLE_CGU_FG_HOLESOIL_BURY, &m_MapPositionF, &rotate, &VEC3_ONE, true, 0);
            } else if (ground == GROUND_KIND_SAND) {
                SeadParticle::Start(PARTICLE_CGU_FG_HOLESAND_BURY, &m_MapPositionF, &rotate, &VEC3_ONE, true, 0);
            }
        }
        SwayFgAtPosition(&m_MapPositionF, true);
    }
    if (m_Model.IsAnimFramePassed(0.0f, 0) && m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        StartPlaceActionAt(data->x, data->z);
    }
    if (m_Model.GetAnimFrame(0) > 33.0f && TryInterruptByInput(false)) {
        return;
    }
    if (m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            StartIdleOrRetrieveTool(8.0f, false);
        } else {
            PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        }
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
    }
}

// 0x0065C010
void AcPlayer::UpdateAtchPose()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    if (m_Model.m_AnimIds[0] == HumanAnimName::ATCH_POSE_1 && m_Model.IsAnimFinished(0)) {
        PlayAnim(HumanAnimName::ATCH_POSE_2, 0.0f, 1, 1.0f, 0, 6.0f, 6.0f, 6.0f, 1);
    }
    HoldSoundUnlessFinalizing(SE_ACT_ATCH_POSE, false);
}

// 0x0065C0C4
void AcPlayer::UpdateThink()
{
    const bool isThink2 = m_State.flags.Test(PlayerState::FLAG_THINK_2);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (!isThink2) {
            ToolBank::CountDown(&m_Unknown5BA[3]);
            return;
        }
        if (m_Unknown5BA[3] == 0) {
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionFixed>()->Set(10.0f);
            DoAction(PlayerAction::THINK, state, false);
            return;
        }
    } else {
        ChasePosition(NULL, 0.2f);
        if (!isThink2) {
            ToolBank::CountDown(&m_Unknown5BA[3]);
            return;
        }
    }
    nn::math::MTX34 matrix;
    if (m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_FEEL], false)) {
        if (m_Particle143C.GetEmitterSet() != NULL) {
            m_Particle143C.SetMatrixRT(&matrix);
        } else {
            SeadParticle::StartMatrix(&m_Particle143C, PARTICLE_CGU_MP_MENU_THINK, &matrix, 0);
        }
    }
    HoldSoundUnlessFinalizing(SE_MR_03_HAPPY_LV, false);
    ToolBank::CountDown(&m_Unknown5BA[3]);
}

// (inline) the splash of the net in the water at position (the surface at height), when the water is wide enough
inline void AcPlayer::StartNetSplash(const nn::math::VEC3* position, f32 height, f32 radius)
{
    if (IsPart95E93EAround(position, radius)) {
        const nn::math::VEC3 splash(position->x, height, position->z);
        if (SeadParticle::Start(&m_Particle13A8, PARTICLE_CGU_ITM_NETWATER, &splash, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true,
                                SeadParticle::GROUP_DEFAULT)) {
            m_Particle13A8.SetPtclCallback(Func6889B4, -1);
        }
    }
}

// (inline) PlayerAction::NET_CATCH with item, when it is an insect, a feather or a snow crystal
inline void AcPlayer::StartNetCatch(const SvFgName* item)
{
    const bool isPocketsFull = IsPocketsFull();
    PlayerState* state = GetScratchState();
    ActionNetCatch* data = state->GetActionData<ActionNetCatch>();
    const u8 kind = item->GetKind();
    if (kind == item::KIND_INSECT || kind == item::KIND_SNOW_CRYSTAL || kind == item::KIND_FEATHER) {
        data->item = item->GetWord();
        data->isPocketsFull = isPocketsFull;
        data->isAllBugsCaught = 0;
        data->isEncyclopedia = 0;
        data->isAnimFinished = 0;
        DoAction(PlayerAction::NET_CATCH, state, false);
    }
}

// 0x0065C228
void AcPlayer::UpdateNetSwing()
{
    ToolBank* bank = m_Model.GetToolBank();
    const bool isNet = m_Model.GetToolItem()->GetKind() == item::KIND_NET;
    const bool isSitting = m_State.flags2.Test(PlayerState::FLAG2_SITTING);
    const u32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    const bool isFront =
        static_cast<s32>(PLAYER_CONST_8878CC * 182.044f) > ssys::ma::GetAngleDistance(m_Rotation.y.value, 0);
    if (bank == NULL) {
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && anim == HumanAnimName::NET_SWING_1 &&
        m_Model.GetAnimSpeed(slot) != 0.0f) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && anim != HumanAnimName::NET_SWING_1) {
        return;
    }
    if (anim == HumanAnimName::NET_SWING_1) {
        if (m_Model.IsAnimFramePassed(0.0f, slot)) {
            PlaySe(SE_ACT_NET_SWING, false);
        }
        if (m_Model.IsAnimFramePassed(3.0f, slot) && !isSitting) {
            nn::math::VEC3 net = m_Position;
            ToolBank::GetNetPosition(&net, &m_Model);
            SetupToolBody(&net, PLAYER_CONST_887900, PLAYER_CONST_8878FC);
        }
    }

    const f32 splashRadius = FdInfo::UNIT_WORLD_SIZE_ZF * 0.39f;
    bool isGroundHit = false;
    bool isBodyHit = false;
    s32 groundHit = -1;
    if (anim == HumanAnimName::NET_SWING_1 && m_Model.GetAnimSpeed(slot) != 0.0f &&
        bank->m_AnimIds[bank->GetCurrentSlot()] != HumanAnimName::TS_NET_INERTIA_1 &&
        m_Model.GetAnimFrame(slot) > 3.0f) {
        nn::math::VEC3 ground;
        if (m_Model.GetAnimSpeed(slot) != 0.0f && (groundHit = ToolBank::FindGroundHitOfPlayer(&ground, this)) >= 0) {
            m_Model.SetAnimSpeed(slot, 0.0f);
            isGroundHit = true;
        } else if (m_Model.GetAnimSpeed(slot) != 0.0f && m_ToolFunctor.m_HitGroup != 0) {
            m_Model.SetAnimSpeed(slot, 0.0f);
            isBodyHit = true;
        }
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_InsectCatcher.pInsect == NULL) {
            nn::math::VEC3 point0;
            nn::math::VEC3 point1;
            nn::math::VEC3 point2;
            nn::math::VEC3 point3;
            if (GetToolPoints(&point0, &point1, &point2, &point3)) {
                const f32 radius = PLAYER_CONST_8878C8 * 0.8f;
                AcInsectFieldBase* insect = FindInsectInCapsule(&point0, &point1, radius);
                if (insect != NULL || (insect = FindInsectInCapsule(&point2, &point3, radius)) != NULL) {
                    m_InsectCatcher.Catch(insect, isFront);
                }
            }
        }
        if (isGroundHit) {
            nn::math::VEC3 position = m_Position;
            ToolBank::GetScoopPosition(&position, &m_Model);
            const f32 height = FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT);
            if ((FdInfo::GetPartAttribute(position, FIELD_NAME_CURRENT) == FIELD_ATTRIBUTE_WATER ||
                 FdInfo::IsPart95E93ENonZero(position, FIELD_NAME_CURRENT)) &&
                position.y <= height) {
                if (!TestAndOnFlag(m_ActionFlags, ACTION_FLAG_NET_HIT_WATER)) {
                    PlaySe(SE_ACT_NET_HIT_WATER, true);
                    StartNetSplash(&position, height, splashRadius);
                }
            } else {
                SwayFgAtUnitOf(&position, true);
                SwayFgAtUnitOf(&ground, true);
                SwingLargeFgAtPosition(&ground, true);
                if (m_Model.GetAnimFrame(0) < 8.0f || static_cast<u32>(groundHit) < 6) {
                    PlaySe(SE_ACT_NET_HIT_CMN, true);
                }
            }
            SetUnknown870Kind4(&position);
            return;
        }
        if (isBodyHit) {
            if (m_ToolFunctor.m_HitGroup & 2) {
                PlaySe(SE_ACT_NET_HIT_CHAR, true);
            }
            PlaySe(SE_ACT_NET_HIT_CMN, true);
            if (m_ToolFunctor.m_HitGroup & 2) {
                SvFgName item;
                if (GetItemParamKind(GetHeldTool()) == item::PARAM_KIND_NET) {
                    item = *GetHeldTool();
                } else {
                    item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_NET));
                }
                if (BsNpcMgr::s_pInstance->PassToNpc(m_ToolFunctor.m_HitValue, &item) == 1) {
                    // the net hit a villager: a flea jumps into it
                    SvFgName flea = MakeFleaItem();
                    StartNetCatch(&flea);
                    return;
                }
            }
            SetUnknown870Kind4(&VEC3_ZERO);
        }
    }

    if (isNet && bank->m_AnimIds[bank->GetCurrentSlot()] != HumanAnimName::TS_NET_INERTIA_1 &&
        anim == HumanAnimName::NET_SWING_1 && (m_Model.GetAnimSpeed(slot) == 0.0f || m_Model.IsAnimFinished(slot))) {
        PlayToolBankAnim(HumanAnimName::TS_NET_INERTIA_1, 0, 0.0f, 1.0f, PLAYER_CONST_887C50);
        nn::math::VEC3 position = m_Position;
        ToolBank::GetScoopPosition(&position, &m_Model);
        if (!TestAndOnFlag(m_ActionFlags, ACTION_FLAG_NET_HIT_WATER)) {
            const f32 height = FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT);
            f32 distance;
            if (FdInfo::GetPartAttribute(position, FIELD_NAME_CURRENT) == FIELD_ATTRIBUTE_WATER ||
                GetAttribute95E93EAt(position, FIELD_NAME_CURRENT) != 0) {
                distance = std::fabs(height - position.y);
            } else {
                distance = FdInfo::BLOCK_WORLD_SIZE_ZF;
            }
            if (distance < 3.0f) {
                PlaySe(SE_ACT_NET_HIT_WATER, true);
                StartNetSplash(&position, height, splashRadius);
            }
        }
        if (!isBodyHit) {
            nn::math::VEC3 middle(position.x + m_Position.x, position.y + m_Position.y, position.z + m_Position.z);
            middle.x *= 0.5f;
            middle.y *= 0.5f;
            middle.z *= 0.5f;
            s32 x;
            s32 z;
            FdInfo::ToUnit(x, z, middle);
            if (m_MapPosition.x != x || m_MapPosition.z != z) {
                SwayFgAtUnitOf(&middle, true);
            }
        }
    }

    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) &&
        (m_Model.GetAnimSpeed(slot) == 0.0f || m_Model.IsAnimFinished(slot)) && m_InsectCatcher.pInsect != NULL) {
        switch (m_InsectCatcher.GetShowStep()) {
        case BsShowMgr::InsectPacket::STEP_ACCEPT: {
            SvFgName item = m_InsectCatcher.GetItem();
            StartNetCatch(&item);
            break;
        }
        case BsShowMgr::InsectPacket::STEP_REFUSE:
            StartRest(8.0f);
            break;
        }
    }

    if ((!isNet && m_Model.GetAnimSpeed(slot) == 0.0f) ||
        (bank->m_AnimIds[bank->GetCurrentSlot()] == HumanAnimName::TS_NET_INERTIA_1 && bank->IsAnimFinished())) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            if (m_InsectCatcher.pInsect == NULL) {
                StartRest(8.0f);
            }
        } else {
            PlayWaitAnim(PLAYER_CONST_887C4C);
        }
    }

    if (anim == HumanAnimName::NET_SWING_1 && m_Model.GetAnimFrame(slot) >= 3.0f && !isSitting) {
        nn::math::VEC3 net;
        if (ToolBank::GetNetPosition(&net, &m_Model)) {
            nn::math::MTX34 inverse = m_Model.m_Model.GetLocalTransform().m_TransformMatrix;
            sead::Matrix34CalcCtr<f32>::inverse(inverse, inverse);
            nn::math::VEC3 curved;
            GetWorldCurvePositionFromCamera(&curved, net);
            nn::math::VEC3 local;
            sead::Vector3CalcCtr<f32>::mul(local, inverse, curved);
            local.x = 0.0f;
            nn::math::VEC3 world;
            sead::Vector3CalcCtr<f32>::mul(world, m_Model.m_Model.GetLocalTransform().m_TransformMatrix, local);
            nn::math::VEC3 center;
            Func52EA98(&center, &world);
            center.y = net.y + PLAYER_CONST_8878F8;
            UpdateToolBody(&center);
        }
    }
}

void AcPlayer::UpdatePostOpenCommon()
{
    ActionPostOpen* data = m_State.GetActionData<ActionPostOpen>();
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    StepTo(&position);
    StepRotationYTo(angle);
    if (m_Model.GetAnimPlayMode(0) == 0 && m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            data->isAnimDone = true;
        }
        PlayAnim(HumanAnimName::POST_WAIT_1, 0.0f, 1, 1.0f, 0, 4.0f, 4.0f, 4.0f, 1);
    }
}

// 0x0065CDE4
void AcPlayer::UpdatePostOpen()
{
    UpdatePostOpenCommon();
}

// 0x0065CEAC
void AcPlayer::UpdateRodBegin()
{
    const u32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    if (anim != HumanAnimName::POLE_SWING_1) {
        ToolBank* bank = m_Model.GetToolBank();
        if (bank != NULL && bank->m_FloatState == ToolBank::FLOAT_STATE_FLOAT &&
            m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            AddMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_40);
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionPosition>()->Set(bank->m_FloatPosition);
            DoAction(PlayerAction::ROD_WAIT, state, false);
        }
        return;
    }
    if (m_Model.IsAnimFramePassed(22.0f, slot)) {
        PlaySe(SE_ACT_ROD_SWING, false);
    }
    if (m_Model.IsAnimFinished(slot)) {
        PlayAnim(HumanAnimName::POLE_WAIT_NIBBLE_1, 0.0f, 1, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(),
                   GetPlayerConst887C50(), 1);
    }
}

// 0x0065D074
void AcPlayer::UpdateScoopMiss()
{
    if (IsRemoteActionDone()) {
        return;
    }
    Func65234C();
    if (m_Model.IsAnimFramePassed(5.0f, 0)) {
        PlaySe(SE_ACT_SCOOP_SWING, false);
        SwayFgAtPosition(&m_MapPositionF, true);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (m_Model.IsAnimFinished(0)) {
            StartIdleOrRetrieveTool(8.0f, false);
        }
        return;
    }
    ChasePosition(NULL, 0.2f);
    TurnToward(NULL);
    if (m_Model.IsAnimFinished(0)) {
        PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
    }
}

// 0x0065D184
void AcPlayer::UpdateDigHole()
{
    const ActionDigHole* data = m_State.GetActionData<ActionDigHole>();
    const s32 x = data->x;
    const s32 z = data->z;
    const bool isStump = data->isStump != 0;
    const bool isBuryAsk = data->isBuryAsk != 0;
    const f32 digFrame = isStump ? 30.0f : 10.0f;
    if (IsRemoteActionDone()) {
        return;
    }
    switch (m_Model.m_AnimIds[0]) {
    case HumanAnimName::SCOOP_DIG_1:
        if (m_Model.IsAnimFramePassed(5.0f, 0)) {
            StartDigEffect(x, z, false);
            nn::math::VEC3 position;
            FdInfo::ToCenterWorldWithUnitOrBgHeight(&position, x, z);
            StartScoopEffect(&position, m_Rotation.y, 0);
        }
        if (m_Model.IsAnimFramePassed(7.0f, 0)) {
            PlaySe(SE_ACT_SCOOP_DIG_IN, true);
        }
        break;
    case HumanAnimName::SCOOP_STUMP_1:
        if (m_Model.IsAnimFramePassed(25.0f, 0)) {
            StartDigEffect(x, z, false);
            nn::math::VEC3 position;
            FdInfo::ToCenterWorldWithUnitOrBgHeight(&position, x, z);
            StartScoopEffect(&position, m_Rotation.y, 2);
        }
        if (m_Model.IsAnimFramePassed(7.0f, 0)) {
            PlaySe(SE_ACT_SCOOP_DIG_IN, true);
        }
        if (m_Model.IsAnimFramePassed(16.0f, 0)) {
            StartDigStumpEffect(x, z);
            SwayFgAtPosition(&m_MapPositionF, true);
        }
        if (m_Model.IsAnimFramePassed(30.0f, 0)) {
            PlaySe(SE_ACT_SCOOP_DIG_OUT_CMN, true);
        }
        break;
    }
    StepTo(&m_ScoopPosition);
    StepRotationXTo(m_ScoopAngleX);
    StepRotationYTo(m_ScoopAngleY);
    if (m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            if (isBuryAsk) {
                DoAction(PlayerAction::BURY_ASK, NULL, false);
                return;
            }
            StartIdleOrRetrieveTool(8.0f, false);
            return;
        }
        PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        return;
    }
    if (isStump && m_Model.IsAnimFramePassed(0.0f, 0)) {
        ProcessScoopAtUnit(&SvFgName::s_Empty);
    }
    if (m_Model.IsAnimFramePassed(digFrame, 0)) {
        if (!isStump) {
            ProcessScoopAtUnit(&SvFgName::s_Empty);
        }
        m_ScoopAngleX.value = 0;
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::SCOOP_DIG_1);
        const f32 frames = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
        {
            u16& frameCount = m_Unknown5AC[4];
            frameCount = static_cast<u16>(frames - m_Model.GetAnimFrame(0));
        }
    }
}

// 0x0065D54C
void AcPlayer::UpdateSwimSlow()
{
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_85);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (!Func64E7D8(static_cast<const nn::math::VEC3&>(m_Position)) && GetAttribute95E93EAt(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT) == 0) {
        StartIdleOrRetrieveTool(8.0f, false);
        return;
    }
    if (TryStartJellySting()) {
        return;
    }
    if (TryStartLeaveWater(1)) {
        return;
    }

    const bool isInput = m_Stamps[2].unknown10[3] != 0 && m_Stamps[2].stamp.position.z != 0.0f;
    // 0x0094EF34 (guard 0x0094EF38)
    static const s16 s_TurnStep = static_cast<s16>(PLAYER_CONST_887C68);
    if (!isInput) {
        m_TargetRotationY = m_Rotation.y.value;
    } else {
        TurnYTo(m_Stamps[2].stamp.unknownC, s_TurnStep);
        UpdateRotationY();
    }
    const s32 distance =
        ssys::ma::GetAngleDistance(m_Rotation.y.value, static_cast<s16>(m_Stamps[2].stamp.unknownC.value));
    const s16 leanStep = static_cast<s16>(PLAYER_CONST_887C64);
    const u32 anim = m_Model.m_AnimIds[0];
    if (isInput && distance < 0xB00) {
        // swim towards the stick: a stroke, faster in its first frames
        if (anim != HumanAnimName::SWIM_ADVANCE_3) {
            PlayAnim(HumanAnimName::SWIM_ADVANCE_3, m_Model.GetAnimFrame(0), 1, 1.0f, 0, 9.0f, 9.0f, 9.0f, 0);
            m_Model.vf_0x08();
        }
        const f32 speed = nn::math::CosIdx(static_cast<u16>(distance)) * PLAYER_CONST_887C6C;
        if (m_Model.GetAnimFrame(0) >= static_cast<f32>(PLAYER_CONST_887C74) &&
            m_Model.GetAnimFrame(0) <= static_cast<f32>(PLAYER_CONST_887C78)) {
            SetTargetSpeed(speed, PLAYER_CONST_887C70);
        } else {
            SetTargetSpeed(speed * PLAYER_CONST_887C7C, PLAYER_CONST_887C80);
        }
        UpdateSpeed();
        const f32 strength = m_Stamps[2].unknown10[3] != 0 ? m_Stamps[2].stamp.position.z : 0.0f;
        const math::Angle16 lean = {static_cast<u16>(static_cast<s32>(strength * static_cast<f32>(PLAYER_CONST_887C60)))};
        RotateXTo(lean, leanStep);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_62);
        if (TryStartLeaveWater(0)) {
            return;
        }
    } else {
        // turn on the spot
        const s32 turn = static_cast<s16>(m_Rotation.y.value) - static_cast<s16>(m_Unknown86C);
        u32 nextAnim = HumanAnimName::SWIM_WAIT_1;
        if (turn > 20) {
            nextAnim = HumanAnimName::SWIM_TURN_R_1;
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_62);
        } else if (turn < -20) {
            nextAnim = HumanAnimName::SWIM_TURN_L_1;
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_62);
        }
        if (anim != nextAnim) {
            PlayAnim(nextAnim, m_Model.GetAnimFrame(0), 1, 1.0f, 0, 9.0f, 9.0f, 9.0f, 0);
            m_Model.vf_0x08();
        }
        SetTargetSpeed(0.0f, 0.15f);
        UpdateSpeed();
        const math::Angle16 level = {0};
        RotateXTo(level, leanStep);
    }
    DriftWithCurrent();
    TryStartSwimFastOrDive(false);
}

// 0x0065D930
void AcPlayer::UpdateRaiseWateringCan()
{
    const f32 waterBegin = PLAYER_CONST_887914;
    const s32 slot = m_Model.IsArmAnimPlaying();
    const u32 anim = m_Model.m_AnimIds[slot];
    const bool isNormal = anim == HumanAnimName::JYORO_RAISE_1;
    const f32 frame = m_Model.GetAnimFrame(slot);
    const ActionRaiseWateringCan* data = m_State.GetActionData<ActionRaiseWateringCan>();
    math::Angle16 angle = data->angle;
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, anim);
    const f32 waterEnd = (entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f) - 40.0f;
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT); // (the result is unused)
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && anim != HumanAnimName::JYORO_RAISE_1 &&
        anim != HumanAnimName::JYORO_RAISE_SP_1) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnTo(angle.value, 9, 0x1000, 0x100);
    } else {
        ChasePosition(NULL, 0.2f);
        TurnToward(reinterpret_cast<const s16*>(&angle));
    }
    if (m_Model.IsAnimFinished(slot)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            StartRest(8.0f);
        } else {
            PlayWaitAnim(PLAYER_CONST_887C4C);
        }
        return;
    }

    // the water from the bone "eff" of the can
    if (m_ParticleC4C.GetEmitterSet() != NULL) {
        ToolBank* bank = m_Model.GetToolBank();
        nn::math::MTX34 matrix;
        if (bank != NULL && bank->GetBoneMatrix(&matrix, bank->m_EffectBoneIndex)) {
            m_ParticleC4C.SetMatrixRT(&matrix);
        }
    } else if (m_Model.IsAnimFramePassed(10.0f, slot)) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
        ToolBank* bank = m_Model.GetToolBank();
        nn::math::MTX34 matrix;
        if (bank != NULL && bank->GetBoneMatrix(&matrix, bank->m_EffectBoneIndex)) {
            SeadParticle::StartMatrix(&m_ParticleC4C, PARTICLE_CG_JORO_WATER, &matrix, 0);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_17);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_18);
        }
    }
    if (m_Model.IsAnimFramePassed(waterEnd, slot)) {
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        s32 x;
        s32 z;
        FdInfo::ToUnit(x, z, position);
        StartWaterEffectsAt(x, z);
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            WaterAt(x, z);
        }
    }
    if (frame >= waterBegin && static_cast<u32>(frame - waterBegin) % PLAYER_CONST_887918 == 0) {
        ToolBank* bank = m_Model.GetToolBank();
        nn::math::VEC3 water;
        if (bank != NULL && bank->GetBonePosition(&water, bank->m_EffectBoneIndex, true)) {
            const s16 waterAngle = static_cast<s16>(Actor::CalcAngleY(&m_Position, &water).value + 0x400);
            f32 distance = 0.95f;
            if (!isNormal) {
                const f32 t = frame < 66.0f ? CalcClampedRatio(frame, waterBegin, 66.0f) : CalcClampedRatio(frame, 76.0f, 66.0f);
                distance += t * 0.4f;
            }
            nn::math::VEC3 front;
            GetPositionTo(front, math::Angle16::Make(waterAngle), FdInfo::UNIT_WORLD_SIZE_ZF * distance, true);
            if (FdInfo::GetHeightOrBgHeight(front, FIELD_NAME_CURRENT) - m_Position.y < 8.1f) {
                PutWaterHitEffect(&front, waterAngle);
            }
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && isNormal && frame > 48.0f &&
        !m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        TryInterruptByInput(false);
    }
}

// 0x0065DE88
void AcPlayer::EndFtrBedSleep(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0065DE8C
void AcPlayer::EndDiveEnd(PlayerAction::Name, PlayerState*)
{
    m_Model.SetBrightness(1.0f);
    StopMove();
    FadeDiveShadow();
}

// 0x0065DEB8
void AcPlayer::EndDoorExit(PlayerAction::Name, PlayerState*)
{
    m_Model.SetBrightness(1.0f);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // (the previous stage went to a call that armlink removed)
        stage::GetPrevious();
    }
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_41);
    g_PlayerWork.unkFlags.On(PlayerWork::UNK_FLAG_3);
    m_Unknown154C = 0.0f;
}

// 0x0065DF2C
void AcPlayer::EndNetSlip(PlayerAction::Name next, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !IsNetAction(next)) {
        RemoveMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_41);
    }
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_32);
    m_ParticleC34.Release();
    if (next != PlayerAction::NET_WALK) {
        StopMove();
    }
}

// 0x0065DF94
void AcPlayer::EndNetIdle(PlayerAction::Name next, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        HideItemName();
        {
            u16& frameCount = m_Unknown5B8;
            frameCount = 300;
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !IsNetAction(next)) {
        RemoveMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_41);
    }
}

// 0x0065E008
void AcPlayer::EndNetWalk(PlayerAction::Name next, PlayerState* state)
{
    EndWalk(next, state);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !IsNetAction(next)) {
        RemoveMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_41);
    }
}

// 0x0065E04C
void AcPlayer::EndThrowInsectfish(PlayerAction::Name, PlayerState*)
{
    m_Model.m_HeadCtrl.m_Timer = 0;
    if (m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    }
}

namespace {

// an entry of the table of SetMoveTargetSpeed (name is ours)
struct MoveSpeedRow
{
    f32 speed;
    f32 step;
};

} // namespace

// 0x0065E334 (name is ours)
f32 AcPlayer::SetMoveTargetSpeed(u32 kind, u32 isBlocked, u32 checkSlope, f32 speed, f32 strength, f32 factor,
                                 f32 customSpeed)
{
    const f32 walkStep = PLAYER_CONST_887894 * 2.0f * PLAYER_CONST_887880;
    const f32 slow = PLAYER_CONST_887880 * 3.2f;
    const f32 run = PLAYER_CONST_887880 * 5.4f;
    const f32 runStep = PLAYER_CONST_887898 * 2.0f * PLAYER_CONST_887880;
    const MoveSpeedRow speeds[8] = {
        {PLAYER_CONST_887880 * 4.0f, walkStep},
        {slow * 0.5f, walkStep * 0.5f},
        {slow, walkStep},
        {run, runStep},
        {run * 1.2f, runStep * 1.5f},
        {slow * PLAYER_CONST_8878F4, walkStep},
        {slow * PLAYER_CONST_887910, walkStep},
        {customSpeed, walkStep},
    };
    if (customSpeed > 0.01f) {
        kind = MOVE_SPEED_CUSTOM;
    }
    f32 target = strength * speeds[kind].speed * factor;
    const f32 step = speeds[kind].step;
    if (std::fabs(strength) >= 0.05f) {
        const f32 least = PLAYER_CONST_88788C * 2.0f;
        if (target < least) {
            target = least;
        }
    }
    if (isBlocked) {
        target *= 0.7037037f;
    }
    if (checkSlope && target > 0.1f) {
        const FieldAttribute attribute = FdInfo::GetPartAttribute(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
        if (attribute != FIELD_ATTRIBUTE_STONE_17 && attribute != FIELD_ATTRIBUTE_WOOD_18) {
            nn::math::VEC3 normal;
            FdInfo::GetNormal(&normal, static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
            if (normal.y < 0.9f) {
                const f32 sloped = target + CalcSlopeAhead(&normal) * PLAYER_CONST_887D34;
                if (0.0f < sloped) {
                    target = sloped;
                }
            }
        }
    }
    SetTargetSpeed(target, target > speed ? step : PLAYER_CONST_88789C * 2.0f * PLAYER_CONST_887880);
    return target;
}

// 0x0065E0AC (name is ours)
void AcPlayer::ResetStruggle()
{
    m_StruggleSpeed = 1.0f;
    m_StruggleLeft = 300;
    m_StruggleCooldown = 0;
    m_Unknown18C[0] = 0;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.GetActionData<ActionFixed>()->m_Value = 4096;
    }
}

// 0x00665690 (name is ours)
void AcPlayer::FadeDiveShadow()
{
    if (m_DiveShadow.GetContainer() != NULL) {
        m_DiveShadow.Fade();
    }
}

// 0x00316A44 (name is ours)
void AcPlayer::RemoveMixOnce(u32 mix)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || !m_AddedMixes.Test(mix)) {
        return;
    }
    audio::bgm::GetTrackMixer()->RemoveMix(mix);
    m_AddedMixes.Clear(mix);
}

// 0x0065E0F4
void AcPlayer::BeginFtrBedLiedown(const PlayerState*)
{
    const bool isRight = m_State.GetActionData<ActionFtrBedLiedown>()->unknown5 != 0;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, true);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.chairDist = 0;
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
    }
    const u16 anim = isRight ? HumanAnimName::BED_SLEEP_R_1 : HumanAnimName::BED_SLEEP_L_1;
    m_UnknownCBE = anim;
    PlayAnimByConst(this, anim, 0.0f, 0, 1.0f, 15);
    m_Unknown5AC[2] = 12;
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = 12;
    }
    PlayJumpSoundAt(FIELD_ATTRIBUTE_NUM);
}

// 0x0065E220
void AcPlayer::BeginUnknown4(const PlayerState*)
{
    // empty (in the original too)
}

// 0x0065E224
void AcPlayer::EndRodFail(PlayerAction::Name, PlayerState*)
{
    // (the first instruction is a nop; the bank is not tested for NULL)
    ToolBank* bank = m_Model.GetToolBank();
    nn::math::MTX34 matrix;
    m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false);
    bank->HoldFloat(this, &matrix, 0);
}

// 0x0065E2C4 (name is ours)
void AcPlayer::FadeEmoticonEffects()
{
    m_Emoticon.m_Effects.FadeAll();
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_30);
}

// 0x0065E2E4 (name is ours)
void AcPlayer::PlayModuleIndoorAnim(u32 index)
{
    if (index >= 3) {
        index = 0;
    }
    PlayAnim(g_ModuleIndoorAnims61EFC[index], 0.0f, 1, 1.0f, 0, 8.0f, 8.0f, 8.0f, 1);
}

// 0x0065EB18
void AcPlayer::ApplySvTumble(netgame::PlayerNo player, const PlayerState*)
{
    // (the original falls into ClearHeldBalloon)
    ClearSpilledDrink(player);
    ClearHeldBalloon(player);
}

// 0x0065F2AC
void AcPlayer::UpdateStingBee()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (GetHeldTool()->GetKind() == item::KIND_BALLOON) {
        // the balloon flies away when the count down of m_Unknown5BA[3] ends
        const bool wasZero = m_Unknown5BA[3] == 0;
        ToolBank::CountDown(&m_Unknown5BA[3]);
        if (!wasZero && m_Unknown5BA[3] == 0) {
            ToolBank* bank = m_Model.GetToolBank();
            if (bank != NULL) {
                bank->ReleaseBalloon(&m_Rotation.y);
            }
            m_Model.StopToolAnim(0.0f);
        }
    }
    switch (m_Model.m_AnimIds[0]) {
    case HumanAnimName::STING_BEE_1:
        if (m_Model.IsAnimFinished(0)) {
            PlayAnim(HumanAnimName::STING_BEE_2, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
        }
        break;
    case HumanAnimName::STING_BEE_2: {
        // turns to the camera, then the face with the sting
        const bool isTurned = TurnTo(-0x8000, 7, 4096, 256);
        if (m_Model.IsAnimFinished(0) & isTurned) {
            PlayAnim(HumanAnimName::STING_BEE_3, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
            m_HasBeeSting = true;
            ApplyAppearance();
            m_Rotation.y.value = 0x7FFF;
        }
        break;
    }
    case HumanAnimName::STING_BEE_3:
        if (m_Model.IsAnimFinished(0)) {
            PlayAnim(HumanAnimName::STING_BEE_4, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
        }
        break;
    case HumanAnimName::STING_BEE_4:
        if (m_Model.IsAnimFinished(0)) {
            PlayAnim(HumanAnimName::STING_BEE_5, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
            StartCameraState3();
            Request(true, "SYS_Player", SYS_PLAYER_STUNG_BY_BEES, -1, -1, -1, -1, 0, SvFgName::s_Empty, 0, -1, -1, -1,
                    -1);
        } else if (m_Model.IsAnimFramePassed(16.0f, 0)) {
            PlaySe(SE_ACT_LOOK_AROUND, false);
        }
        break;
    default:
        TurnTo(0, 7, 4096, 256);
        if (m_Model.IsAnimFinished(0) && CanRequest()) {
            StartIdleOrRetrieveTool(8.0f, false);
        }
        break;
    }
}

// 0x0065F664
void AcPlayer::UpdateDoorKnock()
{
    const ActionDoorKnock* data = m_State.GetActionData<ActionDoorKnock>();
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    StepTo(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    StepRotationYTo(angle);
    const bool hasSound = data->sound >= 0;
    if (IsRemoteActionDone()) {
        return;
    }
    if (hasSound && (m_Model.IsAnimFramePassed(10.0f, 0) || m_Model.IsAnimFramePassed(17.0f, 0)) && data->sound >= 0) {
        PlaySe(data->sound, false);
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (data->isTalk) {
            DoAction(PlayerAction::TALK, NULL, false);
            return;
        }
        const math::Angle16 doorAngle = {static_cast<u16>(data->angle << 8)};
        nn::math::VEC3 door;
        data->position.GetPosition(&door);
        StartDoorEnter(stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent()) ? 6 : 0, &door, &doorAngle,
                       data->enterUnknown1, 1);
    } else {
        PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
    }
}

// 0x0065F80C
void AcPlayer::UpdateInterruption()
{
    UpdateIdle();
}

// 0x0065F810
void AcPlayer::UpdateNetCatch()
{
    ActionNetCatch* data = m_State.GetActionData<ActionNetCatch>();
    const bool isAllBugsCaught = data->isAllBugsCaught != 0;
    const bool isEncyclopedia = data->isEncyclopedia != 0;
    bool isPocketsFull = data->isPocketsFull != 0;
    SvFgNameWord item(&data->item);
    const u8 kind = item.GetKind();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
    }
    s32 number = SYS_GET_INSECT_DREAM;
    if (!IsDreamNetgame()) {
        if (IsCurrentTour(isfactory::TOUR_TYPE_INSECT_CATCHING, TourData::TOUR_ANY)) {
            const u8 result = GetTourUnknown1D();
            if (result == 1) {
                number = SYS_GET_INSECT_TOUR_WORTH;
            } else if (result == 2 && !Func658244(&item)) {
                number = SYS_GET_INSECT_TOUR_NOT_TARGET;
            } else {
                number = SYS_GET_INSECT_TOUR_CAUGHT;
            }
        } else if (kind == item::KIND_SNOW_CRYSTAL) {
            number = SYS_GET_INSECT_SNOWFLAKE;
        } else if (kind == item::KIND_FEATHER) {
            number = item::GetIndex(item) + SYS_GET_INSECT_FEATHER_0;
        } else if (kind == item::KIND_INSECT) {
            number = item::GetIndex(item) + SYS_GET_INSECT_INSECT_0;
        }
    }
    TurnTo(0, 9, 4096, 256);
    nn::math::VEC3 position;
    MoveItemToHand(&position, item, &s_NetCatchFrames, m_Model.GetAnimFrame(0), GetShowItemOffset(), &VEC3_ZERO, 0);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        s32 noRoomNumber;
        if (kind == item::KIND_FEATHER) {
            noRoomNumber = SYS_GET_INSECT_NO_ROOM_SWAP_OR_DROP;
        } else if (item.IsName(SvFgName::NAME_CICADA_SHELL) || kind == item::KIND_SNOW_CRYSTAL) {
            noRoomNumber = SYS_GET_INSECT_NO_ROOM_SWAP_OR_FORGET;
        } else {
            noRoomNumber = SYS_GET_INSECT_NO_ROOM_SWAP_OR_LET_GO;
        }
        data->isAnimFinished = m_Model.IsAnimFinished(0);
        if (m_Model.IsAnimFramePassed(50.0f, 0)) {
            const s32 value = GetQuarterPrice(&item);
            if (kind == item::KIND_INSECT) {
                Func68894C(&item);
            }
            if (isPocketsFull && !IsCurrentTour(isfactory::TOUR_TYPE_INSECT_CATCHING, TourData::TOUR_ANY)) {
                if (!fgobj::CanPutItemAroundPlayer()) {
                    noRoomNumber = kind == item::KIND_SNOW_CRYSTAL || kind == item::KIND_FEATHER
                                       ? SYS_GET_INSECT_NO_ROOM_FORGET
                                       : SYS_GET_INSECT_NO_ROOM_LET_GO;
                    m_IsNetCatchNoRoom = true;
                }
                if (isAllBugsCaught) {
                    if (isEncyclopedia) {
                        Request(true, "SYS_Get_Insect", number, SYS_GET_INSECT_ENCYCLOPEDIA,
                                SYS_GET_INSECT_ALL_BUGS_CAUGHT_1, SYS_GET_INSECT_ALL_BUGS_CAUGHT_2, noRoomNumber, 0,
                                item, value, -1, -1, -1, -1);
                    } else {
                        Request(true, "SYS_Get_Insect", number, SYS_GET_INSECT_ALL_BUGS_CAUGHT_1,
                                SYS_GET_INSECT_ALL_BUGS_CAUGHT_2, noRoomNumber, -1, 0, item, value, -1, -1, -1, -1);
                    }
                } else if (isEncyclopedia) {
                    Request(true, "SYS_Get_Insect", number, SYS_GET_INSECT_ENCYCLOPEDIA, noRoomNumber, -1, -1, 0,
                            item, value, -1, -1, -1, -1);
                } else {
                    Request(true, "SYS_Get_Insect", number, noRoomNumber, -1, -1, -1, 0, item, value, -1, -1, -1,
                            -1);
                }
            } else if (isAllBugsCaught) {
                if (isEncyclopedia) {
                    Request(true, "SYS_Get_Insect", number, SYS_GET_INSECT_ENCYCLOPEDIA,
                            SYS_GET_INSECT_ALL_BUGS_CAUGHT_1, SYS_GET_INSECT_ALL_BUGS_CAUGHT_2, -1, 0, item, value, -1,
                            -1, -1, -1);
                } else {
                    Request(true, "SYS_Get_Insect", number, SYS_GET_INSECT_ALL_BUGS_CAUGHT_1,
                            SYS_GET_INSECT_ALL_BUGS_CAUGHT_2, -1, -1, 0, item, value, -1, -1, -1, -1);
                }
            } else if (isEncyclopedia) {
                Request(true, "SYS_Get_Insect", number, SYS_GET_INSECT_ENCYCLOPEDIA, -1, -1, -1, 0, item, value, -1,
                        -1, -1, -1);
            } else {
                Request(true, "SYS_Get_Insect", number, -1, -1, -1, -1, 0, item, value, -1, -1, -1, -1);
            }
        }
        if (m_Unknown79_3) {
            bool isNoRoom = m_IsNetCatchNoRoom;
            if (IsCurrentTour(isfactory::TOUR_TYPE_INSECT_CATCHING, TourData::TOUR_ANY)) {
                isPocketsFull = true;
                isNoRoom = true;
            }
            if (isAllBugsCaught) {
                const s32 current = GetBeginNumber();
                if (current == SYS_GET_INSECT_ALL_BUGS_CAUGHT_1) {
                    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_UNKNOWN_2)) {
                        EndFanfares(-1);
                        StartFanfareComplete(false, false);
                    }
                } else if (current == SYS_GET_INSECT_ALL_BUGS_CAUGHT_2) {
                    StartNetCatchPutaway(&item, isPocketsFull, isNoRoom, &VEC3_ZERO);
                }
            } else {
                FinishCatchMessage(&item, isPocketsFull, isNoRoom, &VEC3_ZERO);
            }
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Model.GetAnimFrame(0) >= 59.0f) {
        UpdateInsectZoom(&item);
    }
}

// 0x0065FF5C
void AcPlayer::UpdateJankenHoi()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    if (m_Model.m_AnimIds[0] == HumanAnimName::JANKEN_HOI_1 && m_Model.IsAnimFinished(0)) {
        PlayAnim(HumanAnimName::JANKEN_HOI_2, 0.0f, 1, 1.0f, 0, 6.0f, 6.0f, 6.0f, 1);
    }
}

// (a nop entry that falls into UpdatePostClose)
// 0x00660004
void AcPlayer::UpdatePostClose2()
{
    UpdatePostClose();
}

// 0x00660008
void AcPlayer::UpdatePostClose()
{
    const ActionPostClose* data = m_State.GetActionData<ActionPostClose>();
    const bool isTalk = data->unknown5 != 0;
    if (IsRemoteActionDone()) {
        return;
    }
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    StepTo(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    StepRotationYTo(angle);
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (isTalk) {
            DoAction(PlayerAction::TALK, NULL, false);
            return;
        }
        StartIdleOrRetrieveTool(8.0f, false);
        return;
    }
    PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
}

// (a nop entry that falls into UpdateScoopFillHole)
// 0x00660104
void AcPlayer::UpdateBuryItem()
{
    UpdateScoopFillHole();
}

// 0x00660108
void AcPlayer::UpdateScoopFillHole()
{
    const ActionScoopFillHole* data = m_State.GetActionData<ActionScoopFillHole>();
    const s32 x = data->x;
    const s32 z = data->z;
    StepTo(&m_ScoopPosition);
    StepRotationXTo(m_ScoopAngleX);
    StepRotationYTo(m_ScoopAngleY);
    if (m_Model.m_AnimIds[0] != HumanAnimName::SCOOP_BURY_1) {
        // (BURY_ITEM: the first animation buries the item, then the hole is closed)
        if (m_Model.IsAnimFinished(0)) {
            PlayAnim(HumanAnimName::SCOOP_BURY_1, 0.0f, 0, 1.0f, 0, 5.0f, GetPlayerConst887C50(),
                     GetPlayerConst887C50(), 15);
            nn::math::VEC3 position;
            FdInfo::ToCenterWorldWithUnitOrBgHeight(&position, x, z);
            StartScoopEffect(&position, m_Rotation.y, 3);
            SwayFgAtPosition(&m_MapPositionF, true);
        }
        return;
    }
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.IsAnimFramePassed(4.0f, 0)) {
        StartBuryEffect(x, z);
        SwayFgAtPosition(&m_MapPositionF, true);
    }
    if (m_Model.IsAnimFramePassed(33.0f, 0)) {
        StartPatEffects(&m_ParticleC00, &m_ParticleC18, x, z);
    }
    if (m_Model.IsAnimFramePassed(1.0f, 0) && m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        StartBuryAction(data->x, data->z);
    }
    if (m_Model.IsAnimFramePassed(10.0f, 0)) {
        PlaySe(SE_ACT_SCOOP_CLOSE_HOLE, true);
    }
    if (m_Model.IsAnimFramePassed(33.0f, 0)) {
        PlaySe(SE_ACT_SCOOP_CLOSE_HOLE_F, true);
        SwayFgAtPosition(&m_MapPositionF, true);
        m_ScoopAngleX.value = 0;
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::SCOOP_BURY_1);
        const f32 frames = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
        m_Unknown5AC[4] = static_cast<u16>(frames - m_Model.GetAnimFrame(0));
        return;
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        switch (data->unknown3) {
        case 1: {
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionFixed>()->Set(8.0f);
            DoAction(PlayerAction::THINK, state, false);
            return;
        }
        case 2:
            DoAction(PlayerAction::TALK, NULL, false);
            return;
        default:
            StartIdleOrRetrieveTool(8.0f, false);
            return;
        }
    }
    PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
}

inline f32 AcPlayer::GetShakeTreeDistance()
{
    // 0x0094EF94 (guard 0x0094EF90)
    static const f32 s_ShakeTreeDistance = FdInfo::UNIT_WORLD_SIZE_HALF_ZF + PLAYER_CONST_8439E8;
    return s_ShakeTreeDistance;
}

// 0x006604B8
void AcPlayer::UpdateShakeTreeMain()
{
    const ActionShakeTree* data = m_State.GetActionData<ActionShakeTree>();
    const s32 x = data->x;
    const s32 z = data->z;
    const bool hasBees = data->hasBees != 0;
    const u32 anim = m_Model.m_AnimIds[0];
    if (IsRemoteActionDone()) {
        return;
    }
    nn::math::VEC3 tree;
    FdInfo::ToCenterWorldWithUnitHeight(&tree, x, z);
    nn::math::VEC3 target;
    CalcPositionTowards(&target, &tree, &m_Position, GetShakeTreeDistance());
    ChasePositionXZ(static_cast<nn::math::VEC3*>(&m_Position), &target, 0.15f);
    TurnTo(CalcAngleY(&m_Position, &tree).value, 4, 4096, 256);
    if (anim != HumanAnimName::TREE_SHAKE_WAIT_1) {
        if (!m_Model.IsAnimFinished(0)) {
            return;
        }
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            if (hasBees) {
                DoAction(PlayerAction::INTERRUPTION, NULL, false);
                return;
            }
            StartIdleOrRetrieveTool(8.0f, false);
            return;
        }
        PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        return;
    }
    if (m_Model.IsAnimFramePassed(PLAYER_CONST_8878B4, 0)) {
        SwingTreeAt(x, z);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_17);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_18);
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    PlayAnim(HumanAnimName::TREE_SHAKE_1, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        SetUnknown870Kind0(data->x, data->z);
        StartPlaceActionAt(data->x, data->z);
    }
}

// 0x006607E0
void AcPlayer::EndAxeBreak(PlayerAction::Name next, PlayerState* state)
{
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        m_Outfit.heldItem = SvFgName::s_Empty;
        ApplyAppearance();
        SvPlayer* player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if (player != NULL) {
            player->playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
        }
    }
}

// 0x0066083C
void AcPlayer::EndAxeReady(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00660840
void AcPlayer::EndNetCatchPutaway(PlayerAction::Name next, PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        EndCameraState();
        EndFanfares(-1);
    }
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
}

// 0x00660884
void AcPlayer::EndApproachDoor(PlayerAction::Name next, PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        const math::Angle16 zero = {0};
        RotateXTo(zero, 240);
        StopMove();
    }
}

// 0x006608C0
void AcPlayer::EndTalk(PlayerAction::Name next, PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_Model.m_HeadCtrl.m_Timer = 0;
    }
}

// 0x006608E0
void AcPlayer::EndWaitNpc(PlayerAction::Name next, PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayNmlWaitAnim(8.0f);
    }
}

// 0x00660900
void AcPlayer::EndWait(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00660904
void AcPlayer::EndDive(PlayerAction::Name next, PlayerState* state)
{
    m_Model.SetBrightness(1.0f);
    ReleaseDiveParticles();
}

// 0x00660928
void AcPlayer::EndFillHoleMain(PlayerAction::Name next, PlayerState* state)
{
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        const ActionFillHoleMain* data = m_State.GetActionData<ActionFillHoleMain>();
        StartPlaceActionAt(data->x, data->z);
    }
}

// 0x0066095C
void AcPlayer::EndAtchPose(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00660960
void AcPlayer::EndThink(PlayerAction::Name next, PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        state->flags.Clear(PlayerState::FLAG_THINK_2);
    }
    m_Particle143C.Release();
}

// 0x0066098C
void AcPlayer::EndNetSwing(PlayerAction::Name next, PlayerState* state)
{
    m_Particle13A8.Release();
    m_ActionFlags.Clear(ACTION_FLAG_NET_HIT_WATER);
}

// 0x006609B0
void AcPlayer::EndPostOpen(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x006609B4
void AcPlayer::EndRodBegin(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x006609B8
void AcPlayer::EndScoopMiss(PlayerAction::Name next, PlayerState* state)
{
    ResetUnknown84C();
}

// 0x006609BC
void AcPlayer::EndDigHole(PlayerAction::Name next, PlayerState* state)
{
    const math::Angle16 zero = {0};
    RotateXTo(zero, 240);
    ProcessScoopAtUnit(&SvFgName::s_Empty);
    ResetUnknown84C();
}

// 0x006609F8
void AcPlayer::EndSwimSlow(PlayerAction::Name next, PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (next != PlayerAction::WALK && next != PlayerAction::SWIM_FAST) {
            StopMove();
        }
        const math::Angle16 zero = {0};
        RotateXTo(zero, 120);
    }
}

// 0x00660A40
void AcPlayer::EndRaiseWateringCan(PlayerAction::Name next, PlayerState* state)
{
    if (TestAndClearFlagByte(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        nn::math::VEC3 position;
        m_State.GetActionData<ActionRaiseWateringCan>()->position.GetPosition(&position);
        s32 x;
        s32 z;
        FdInfo::ToUnit(x, z, position);
        StartWaterEffectsAt(x, z);
    }
    m_ParticleC4C.Release();
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
    m_ParticleC4C.Release();
    m_WaterMarkEffect.Release();
    m_WaterRippleEffect.Release();
}

// 0x00660AE4
void AcPlayer::BeginAxeMiss(const PlayerState*)
{
    PlayAnim(HumanAnimName::AXE_SUKA_1, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
    Func65234C();
}

// 0x00660B30
void AcPlayer::BeginFtrBedStandup(const PlayerState*)
{
    const ActionFtrBedStandup* data = m_State.GetActionData<ActionFtrBedStandup>();
    m_UnknownCC0 = data->unknown5 != 0 ? HumanAnimName::BED_WAKEUP_R_1 : HumanAnimName::BED_WAKEUP_L_1;
    PlayAnim(m_UnknownCC0, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(), GetPlayerConst887C50(),
             15);
    u16 frames = PLAYER_CONST_887A90 - (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) ? 0 : 4);
    if (data->unknown6 != 2) {
        frames -= 2;
    }
    m_Unknown5AC[2] = frames;
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = frames;
    }
    m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
}

// 0x00660C08
void AcPlayer::BeginDiveBegin(const PlayerState*)
{
    PlayAnim(HumanAnimName::SWIM_DOWN_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(),
               GetPlayerConst887C50(), 15);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_34);
    PlaySe(SE_ACT_SEA_SUBMERGE, true);
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::SWIM_DOWN_1);
    const f32 frames = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    m_UnknownB28 = m_Speed / frames;
    {
        u16& frameCount = m_Unknown5AC[3];
        frameCount = 6;
    }
}

// 0x00660CD8
void AcPlayer::BeginDoorEnter(const PlayerState*)
{
    ActionDoorEnter* data = m_State.GetActionData<ActionDoorEnter>();
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    u32 kind = data->unknown0;
    const u8 unknown1 = data->unknown1;
    if (kind >= 7) {
        kind = 0;
    }
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    if (isControlled && kind == 3) {
        GetCensus()->AddResetSurveillanceCenterVisits(1);
    }
    m_Unknown1518 = unknown1;
    if (isControlled) {
        {
            u16& frameCount = m_Unknown5AC[2];
            frameCount = 10;
        }
        {
            u16& frameCount = m_Unknown5AC[5];
            frameCount = 10;
        }
        PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
        if (kind == 3) {
            SvPlayerInitiative* initiative = GetInitiativeOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
            if (initiative != NULL) {
                initiative->AddProgress(SvInitiative::ResettiOutreach, 1);
            }
        }
    } else {
        {
            u16& frameCount = m_Unknown5AC[2];
            frameCount = 8;
        }
        {
            u16& frameCount = m_Unknown5AC[5];
            frameCount = 8;
        }
        // (a door on another height: the player walks to it)
        const f32 height = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
        if (__fabsf(height - m_Position.y) > FdInfo::UNIT_WORLD_SIZE_HALF_ZF) {
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_65);
        } else {
            m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_65);
        }
    }
    if (kind != 4) {
        m_Model.SetBrightness(1.0f);
    }
    if (isControlled && SetGuardFollowGoal(&position, kind) && kind == 0) {
        data->unknown7 = 1;
    }
}

// 0x00660E50
void AcPlayer::BeginPickUpMain(const PlayerState*)
{
    const ActionPickUpMain* data = m_State.GetActionData<ActionPickUpMain>();
    const u8 layer = data->layer;
    u32 anim = layer != 0 ? HumanAnimName::KAGU_PUTAWAY_1 : HumanAnimName::PICKUP_1;
    if (data->unknown8 != 0) {
        anim = HumanAnimName::KAGU_PUTAWAY_2;
    }
    PlayAnim(anim, 0.0f, 0, 1.0f, 0, 6.0f, GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    GetFgPosition(&m_PickUpItemPosition, data->x, data->z, layer);
    if (layer != 0) {
        m_Unknown9A8 = CalcAngleY(&m_Position, &m_PickUpItemPosition).value;
    } else {
        m_Unknown9A8 = m_Rotation.y.value;
    }
    Func65234C();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        {
            u16& frameCount = m_Unknown5AC[2];
            frameCount = 15;
        }
    }
}

// 0x00660F38
void AcPlayer::BeginRodFall(const PlayerState*)
{
    PlayAnim(HumanAnimName::POLE_HIT_1, 0.0f, 1, 1.0f, 0, PLAYER_CONST_887C4C, PLAYER_CONST_887C50,
               PLAYER_CONST_887C50, 1);
    ToolBank* bank = m_Model.GetToolBank();
    if (bank != NULL) {
        nn::math::MTX34 matrix;
        m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false);
        nn::math::VEC3 position;
        m_State.GetActionData<ActionPosition>()->GetPosition(&position);
        bank->HookFloat(this, &matrix, &position);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartFanfareGet(false);
    }
}

// 0x0066105C
void AcPlayer::BeginTumble(const PlayerState*)
{
    const item::ParamKind kind = GetItemParamKind(GetHeldTool());
    if (kind == item::PARAM_KIND_FISHING_ROD || kind == item::PARAM_KIND_NET || kind == item::PARAM_KIND_UMBRELLA) {
        PlayAnim(HumanAnimName::TUMBLE_DOWN_B_1, 0.0f, 0, 1.0f, 0, 5.0f, 5.0f, 5.0f, 15);
    } else if (kind == item::PARAM_KIND_BAG) {
        PlayAnim(HumanAnimName::TUMBLE_DOWN_C_1, 0.0f, 0, 1.0f, 0, 5.0f, 5.0f, 5.0f, 15);
    } else {
        PlayAnim(HumanAnimName::TUMBLE_DOWN_A_1, 0.0f, 0, 1.0f, 0, 5.0f, 5.0f, 5.0f, 15);
    }
    if (kind == item::PARAM_KIND_DRINK || kind == item::PARAM_KIND_BALLOON) {
        // (the held item is lost)
        m_Outfit.heldItem = SvFgName::s_Empty;
    }
    m_ActionFlags.Clear(ACTION_FLAG_TUMBLE_BALLOON_RELEASED);
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = 0;
    }
    Func65234C();
}

// 0x00662064
void AcPlayer::EndMenuShowOff(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_InsectZoomEffect.Release();
    }
}

// 0x00662088
void AcPlayer::UpdateAxeHit()
{
    const ActionAxeHit* data = m_State.GetActionData<ActionAxeHit>();
    const bool isAxeWorn = data->isAxeWorn;
    const bool hasBees = data->hasBees;
    const s32 x = data->x;
    const s32 z = data->z;
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.IsAnimFramePassed(9.0f, 0)) {
        SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if (player != NULL) {
            SvFgNameWord axe(&data->item);
            player->playerAppearance.playerOutfit.heldItem = axe;
        }
        ProcessAxeHit();
        SwayFgAtPosition(&m_MapPositionF, true);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
        if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
            nn::math::VEC3 position;
            FdInfo::ToCenterWorld(&position, x, z);
            position.y = m_RightHandPosition.y;
            const math::Angle16Vec3 rotate = {{0}, {static_cast<u16>(m_Rotation.y.value + 0x8A00)}, {0}};
            const SvFgName* fg = GetCurrentFieldFg(x, z, 0);
            if (fg != NULL) {
                SeadParticle::Start(fg->GetFgKind() == SvFgName::FG_KIND_BAMBOO ? PARTICLE_CGU_ITM_BAMBOOCHIP
                                                                                 : PARTICLE_CGU_ITM_WOODCHIP,
                                    &position, &rotate, &VEC3_ONE, true, 0);
            }
        }
        SvFgNameWord axe(&data->item);
        const SvFgName held(*m_Model.GetToolItem());
        const f32 heldFrame = ToolBank::GetVisibilityFrame(&held);
        const f32 axeFrame = ToolBank::GetVisibilityFrame(&axe);
        if (isAxeWorn && heldFrame != axeFrame) {
            if (axeFrame == 1.0f) {
                PlaySe(SE_ACT_AXE_BREAK_1, true);
            } else {
                PlaySe(SE_ACT_AXE_BREAK_2, true);
            }
        } else {
            PlaySe(SE_ACT_AXE_MAUL, true);
        }
    }
    if (!netgame::IsMultiplePlayer() && m_Model.GetAnimFrame(0) > AXE_HIT_INTERRUPT_FRAME && !hasBees &&
        TryInterruptByInput(false)) {
        return;
    }
    if (m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            if (hasBees) {
                DoAction(PlayerAction::INTERRUPTION, NULL, false);
            } else {
                StartIdleOrRetrieveTool(8.0f, false);
            }
        } else {
            PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        }
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        TurnToward(NULL);
    }
}

// 0x006623EC
void AcPlayer::UpdateAxeBounce()
{
    const ActionAxeBounce* data = m_State.GetActionData<ActionAxeBounce>();
    const s32 x = data->x;
    const s32 z = data->z;
    const bool isHard = data->isHard;
    const bool isAxeWorn = data->isAxeWorn;
    const bool isBreakRock = data->isBreakRock;
    nn::math::VEC3 stepBack;
    data->stepBackPosition.GetPosition(&stepBack);
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.GetAnimFrame(0) > 9.0f) {
        StepTo(&stepBack);
    } else if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        const math::Angle16 rotation = {m_State.rotation};
        StepRotationYTo(rotation);
    }
    if (m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            if (isBreakRock && !IsCurrentTour(isfactory::TOUR_TYPE_MINING, TourData::TOUR_ANY)) {
                SvPlayer* player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
                if (player != NULL && !player->playerFlags.unk_0x25_0) {
                    player->playerFlags.unk_0x25_0 = 1;
                    StartAnnouncement(ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_ROCK_BROKE_SOMETHING_INSIDE,
                                      HumanAnimName::NML_WAIT_1, 1, &SvFgName::s_Empty, 0, 1, 1, 1, 0);
                    return;
                }
            }
            StartIdleOrRetrieveTool(8.0f, false);
        } else {
            PlayNmlWaitAnim(GetPlayerConst887C4C());
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        }
        return;
    }
    if (m_Model.IsAnimFramePassed(6.0f, 0)) {
        if (!isHard && SwingLargeFgAt(x, z, true)) {
            SetUnknown870Kind1(x, z);
        }
        SwayFgAtPosition(&m_MapPositionF, true);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
    }
    if (m_Model.IsAnimFramePassed(10.0f, 0) && isHard) {
        const nn::math::VEC3 offset(AXE_SPARK_OFFSET_X, AXE_SPARK_OFFSET_Y, AXE_SPARK_OFFSET_Z);
        nn::math::VEC3 position;
        AddRotatedOffset(&position, &m_MapPositionF, m_Rotation.y, &offset);
        const math::Angle16Vec3 rotate = {
            {static_cast<u16>(static_cast<s32>(AXE_SPARK_ROTATE_X * math::DEG_TO_ANGLE16))},
            {static_cast<u16>(static_cast<s32>(static_cast<s16>(m_Rotation.y.value) +
                                               AXE_SPARK_ROTATE_Y * math::DEG_TO_ANGLE16))},
            {static_cast<u16>(static_cast<s32>(AXE_SPARK_ROTATE_Z * math::DEG_TO_ANGLE16))},
        };
        SeadParticle::Start(PARTICLE_CG_SCP_SPARKSTAR, &position, &rotate, &VEC3_ONE, true, 0);
    }
    if (!m_Model.IsAnimFramePassed(9.0f, 0)) {
        return;
    }
    SvFgNameWord axe(&data->item);
    const SvFgName held(*m_Model.GetToolItem());
    const f32 heldFrame = ToolBank::GetVisibilityFrame(&held);
    const f32 axeFrame = ToolBank::GetVisibilityFrame(&axe);
    if (isAxeWorn && heldFrame != axeFrame) {
        if (axeFrame == 1.0f) {
            PlaySe(SE_ACT_AXE_BREAK_1, true);
        } else {
            PlaySe(SE_ACT_AXE_BREAK_2, true);
        }
    } else if (isHard) {
        PlaySe(SE_ACT_AXE_HIT_HARD, true);
    } else {
        PlaySe(SE_ACT_AXE_HIT_SOFT, true);
    }
    ProcessAxeBounce();
}

// 0x00662860
void AcPlayer::UpdateFtrBedLiedownPrepare()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
        return;
    }
    const ftr::SeatPermission state = ftr::GetSeatPermission(this);
    const ActionFtrBedPrepare* data = m_State.GetActionData<ActionFtrBedPrepare>();
    nn::math::VEC3 position;
    data->position.GetPositionOnUnit(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    const bool isRightSide = data->unknown5 != 0;
    switch (state) {
    case ftr::SEAT_PERMISSION_WAIT:
        break;
    case ftr::SEAT_PERMISSION_ALLOWED: {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
            PlayerRequestBedLiedown(&position, angle, isRightSide, true);
            break;
        }
        PlayerState* next = GetScratchState();
        ActionFtrBedLiedown* liedown = next->GetActionData<ActionFtrBedLiedown>();
        liedown->position.Set(position);
        liedown->angle = static_cast<u8>(angle.value >> 8);
        liedown->unknown5 = isRightSide;
        liedown->unknown6 = 0;
        DoAction(PlayerAction::FTR_BED_LIEDOWN, next, false);
        break;
    }
    case ftr::SEAT_PERMISSION_DENIED:
        StartIdleOrRetrieveTool(8.0f, false);
        break;
    }
}

// 0x006629A0
void AcPlayer::UpdateBirthdayBlowout()
{
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.IsAnimFramePassed(24.0f, 0) && m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
        Func1502B0();
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        DoAction(PlayerAction::TALK, NULL, false);
    } else {
        PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
    }
}

// 0x00662A4C
void AcPlayer::UpdateChangeTool()
{
    const ActionChangeTool* data = m_State.GetActionData<ActionChangeTool>();
    // the change runs in the arms when they play their own animation
    const u32 slot = m_Model.IsArmAnimPlaying();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
        EndByMode(data->endMode, 8.0f);
        return;
    }
    if (IsRemoteActionDone()) {
        return;
    }
    SvFgNameWord tool(&data->item);
    if (m_Model.IsAnimFramePassed(10.0f, slot)) {
        m_Outfit.heldItem = SvFgName::s_Empty;
        ApplyAppearance();
    } else {
        if (m_Model.IsAnimFramePassed(15.0f, slot)) {
            m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_1);
            SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
            if (player != NULL) {
                SvFgNameWord item(&data->item);
                player->playerAppearance.playerOutfit.heldItem = item;
            }
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                m_ActionFlags.On(ACTION_FLAG_UNKNOWN_51);
            }
        }
        if (!tool.IsEmpty()) {
            if (m_Model.IsAnimFramePassed(15.0f, slot)) {
                m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
                SetToolScale(1.0f);
                m_Outfit.heldItem = tool;
                ApplyAppearance();
            }
            if (m_Model.IsAnimFramePassed(16.0f, slot)) {
                m_Model.PlayToolAnim(&tool, true, true, 15.0f, false, false, false);
            }
            if (!m_ActionFlags.Test(ACTION_FLAG_SANTA_SACK_EQUIPPED) && m_Model.GetAnimFrame(0) > 15.0f &&
                GetHeldTool()->GetKind() == item::KIND_SANTA_SACK) {
                m_ActionFlags.On(ACTION_FLAG_SANTA_SACK_EQUIPPED);
                PlayToolBankAnim(HumanAnimName::TS_SANTA_BAG_EQUIP_1, 0, m_Model.GetAnimFrame(0) - 16.0f, 1.0f, 0.0f);
            }
            if (!m_ActionFlags.Test(ACTION_FLAG_IS_TOOL_LIGHT_PUT) && m_Model.GetAnimFrame(0) > 15.0f &&
                Func2FE704(GetHeldTool(), m_Outfit.GetHeldItem())) {
                m_ActionFlags.On(ACTION_FLAG_IS_TOOL_LIGHT_PUT);
                PutToolLightEffect(GetHeldTool(), 0);
            }
        }
    }
    if (!m_Model.IsAnimFinished(slot)) {
        return;
    }
    if (data->unknown4 == 0) {
        EndByMode(data->endMode, 8.0f);
    } else if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartRest(8.0f);
    } else {
        PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
    }
}

// 0x00662E10
void AcPlayer::UpdateHandtoolEat()
{
    const s32 slot = m_Model.IsArmAnimPlaying();
    const u32 anim = m_Model.m_AnimIds[slot];
    const f32 frame = m_Model.GetAnimFrame(slot);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && anim != HumanAnimName::HANDTOOL_EAT_1) {
        return;
    }
    nn::math::MTX34 mtx;
    if (m_Model.IsAnimFramePassed(54.0f, slot) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23) &&
        m_Model.GetBoneMatrix(&mtx, m_Model.m_BoneIndices[HumanModel::BONE_FEEL], false)) {
        const math::Angle16 turn = {0x8000};
        ssys::ma::RotateY(&mtx, turn);
        SeadParticle::StartMatrix(&m_ParticleCE4, PARTICLE_CGU_PLY_MENU_EAT, &mtx, 0);
    }
    // the item grows to its size and shrinks while it is eaten
    f32 scale;
    if (frame < 33.0f) {
        scale = 0.8f + CalcClampedRatio(frame, 33.0f, 20.0f) * 0.2f;
    } else {
        scale = CalcClampedRatio(frame, 44.0f, 33.0f) * 0.8f;
    }
    SetToolScale(scale);
    if (!m_Model.IsAnimFinished(slot)) {
        return;
    }
    SvFgName item(*m_Outfit.GetHeldItem());
    m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
    m_Outfit.heldItem = SvFgName::s_Empty;
    ApplyAppearance();
    SvPlayer* sv = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (sv != NULL) {
        sv->playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayMenuThinkAnim(8.0f);
        return;
    }
    // outside, ice cream or a candy cane gives joy in summer and makes the player shiver in winter
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        const u32 kind = item.GetKind();
        if (kind == item::KIND_SOFT_CREAM || kind == item::KIND_CANDY_CANE) {
            const time::Season season = time::GetCurrentSeason();
            if (season == time::SEASON_SUMMER) {
                DoEmoticonAction(EMOTICON_JOY, 1, 0, 0, 0, 0, 2, 0);
                return;
            }
            if (season == time::SEASON_WINTER) {
                DoEmoticonAction(EMOTICON_FEARFUL, 1, 0, 0, 0, 0, 2, 0);
                return;
            }
        }
    }
    StartRest(8.0f);
}

inline void AcPlayer::StartPickUpShowOff(const SvFgName* item, s32 x, s32 z, u8 placeType,
                                                       const nn::math::VEC3* position)
{
    PlayerState* state = GetScratchState();
    ActionPickUpShowOff* data = state->GetActionData<ActionPickUpShowOff>();
    const SvFgName picked = item->GetPickedItem();
    data->item = picked.GetWord();
    data->x = x;
    data->z = z;
    data->placeType = placeType;
    data->position.Set(*position);
    DoAction(PlayerAction::PICK_UP_SHOW_OFF, state, false);
}

// 0x0066311C
void AcPlayer::UpdatePickUpWait()
{
    const ActionPickUpMain* data = m_State.GetActionData<ActionPickUpMain>();
    SvFgNameWord item(&data->item);
    const s8 x = data->x;
    const s8 z = data->z;
    const u8 layer = data->layer;
    const u8 placeType = data->unknown7;
    const bool unknown8 = data->unknown8 != 0;
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StepTo(&position);
        TurnToward(NULL);
        return;
    }
    switch (fgobj::GetPlaceRequestState(m_Unknown844)) {
    case fgobj::PlaceRequest::STATE_IN_PROGRESS:
        return;
    case fgobj::PlaceRequest::STATE_SUCCESS:
        switch (placeType) {
        case fgobj::PLACE_TYPE_PICK_UP:
        case fgobj::PLACE_TYPE_PICK_UP_FULL: {
            SvPlayer* sv = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
            if (item.IsName(SvFgName::NAME_GOLDEN_SLINGSHOT) && sv != NULL && !sv->playerFlags.unk_0x15_0) {
                // the first golden slingshot is shown off
                if (placeType == fgobj::PLACE_TYPE_PICK_UP_FULL) {
                    StartPickUpShowOff(&item, x, z, fgobj::PLACE_TYPE_PICK_UP_SPECIAL_FULL, &position);
                } else {
                    StartPickUpShowOff(&item, x, z, fgobj::PLACE_TYPE_PICK_UP_SPECIAL, &position);
                }
                sv->playerFlags.unk_0x15_0 = 1;
                return;
            }
            PlayerState* state = GetScratchState();
            ActionPickUpMain* main = state->GetActionData<ActionPickUpMain>();
            main->item = item.GetWord();
            main->x = x;
            main->z = z;
            main->layer = layer;
            main->unknown7 = placeType;
            main->unknown8 = unknown8;
            main->position.Set(position);
            DoAction(PlayerAction::PICK_UP_MAIN, state, false);
            return;
        }
        case fgobj::PLACE_TYPE_PICK_UP_SPECIAL:
        case fgobj::PLACE_TYPE_PICK_UP_SPECIAL_FULL:
        case fgobj::PLACE_TYPE_PICK_UP_SPECIAL_RELEASE:
            StartPickUpShowOff(&item, x, z, placeType, &position);
            return;
        case fgobj::PLACE_TYPE_PULL: {
            PlayerState* state = GetScratchState();
            ActionPullMain* pull = state->GetActionData<ActionPullMain>();
            pull->item = item.GetWord();
            pull->x = x;
            pull->z = z;
            pull->position.Set(position);
            DoAction(PlayerAction::PULL_MAIN, state, false);
            return;
        }
        }
        break;
    case fgobj::PlaceRequest::STATE_FAIL:
        // a failed request is tried again while the counter lasts
        if (m_PickUpRetries != 0) {
            const s32 handle = fgobj::RequestPickUp(x, z);
            if (handle != -1) {
                m_Unknown844 = handle;
                m_PickUpRetries--;
                return;
            }
        }
        break;
    }
    StartIdleOrRetrieveTool(8.0f, false);
}

// 0x006634BC
void AcPlayer::UpdateExitHole()
{
    nn::math::VEC3 position;
    m_State.position.GetPosition(&position);
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, position);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        TurnToward(NULL);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_3)) {
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            SyncWithState(NULL, false, false);
        }
        return;
    }
    if (m_Model.IsAnimFramePassed(8.0f, 0) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        // the sand or soil of the hole flies up
        nn::math::VEC3 center;
        FdInfo::ToCenterWorld(&center, x, z);
        center.y = FdInfo::GetHeight(center, FIELD_NAME_CURRENT);
        const u32 particle = GetGroundKind(x, z, FIELD_NAME_CURRENT) == GROUND_KIND_SAND ? PARTICLE_CGU_FG_HOLESAND_OUT
                                                                             : PARTICLE_CGU_FG_HOLESOIL_OUT;
        SeadParticle::Start(particle, &center, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartIdleOrRetrieveTool(8.0f, false);
        return;
    }
    PlayNmlWaitAnim(0.0f);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
}

// 0x0066365C
void AcPlayer::UpdateRodCaught()
{
    ActionRodCaught* data = m_State.GetActionData<ActionRodCaught>();
    const bool isAllFishCaught = data->isAllFishCaught != 0;
    bool isEncyclopedia = data->isEncyclopedia != 0;
    bool isPocketsFull = data->isPocketsFull != 0;
    SvFgName item;
    item.SetWord(data->item);
    const u8 kind = item.GetKind();
    const bool isNotFish = kind != item::KIND_FISH;
    const s32 fishNumber = item.GetFgNameId() - SvFgName::NAME_BITTERLING;
    if (isNotFish) {
        isEncyclopedia = false;
    }
    s32 number = SYS_GET_FISH_DREAM;
    if (!IsDreamNetgame()) {
        if (IsCurrentTour(isfactory::TOUR_TYPE_FISHING, TourData::TOUR_ANY)) {
            const u8 result = GetTourUnknown1D();
            if (result == 1) {
                number = SYS_GET_FISH_TOUR_WORTH;
            } else if (result == 2 && !Func658244(&item)) {
                number = SYS_GET_FISH_TOUR_NOT_TARGET;
            } else {
                number = SYS_GET_FISH_TOUR_CAUGHT;
            }
        } else if (kind == item::KIND_FISH_EGG) {
            number = SYS_GET_FISH_FISH_EGG;
            isEncyclopedia = false;
        } else {
            number = fishNumber + SYS_GET_FISH_FISH_0;
            // a sea bass that is not new has its own message
            if (item.GetFgNameId() == SvFgName::NAME_SEA_BASS && !isEncyclopedia) {
                number = SYS_GET_FISH_SEA_BASS_AGAIN;
            }
        }
    }
    TurnTo(0, 6, 4096, 256);
    if (item.GetKind() == item::KIND_FISH) {
        SetItem88CAtHand(item, &VEC3_ZERO, 0, 1.0f);
    } else {
        SetItem88CAtHand(item, GetHandItemOffset(), 0, 1.0f);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    s32 noRoomNumber = SYS_GET_FISH_NO_ROOM_SWAP_OR_LET_GO;
    data->isAnimFinished = m_Model.IsAnimFinished(0);
    if (m_Model.IsAnimFramePassed(20.0f, 0)) {
        const s32 value = GetQuarterPrice(&item);
        if (!isNotFish) {
            Func685ED4(&item);
        }
        if (isPocketsFull && !IsCurrentTour(isfactory::TOUR_TYPE_FISHING, TourData::TOUR_ANY)) {
            if (isNotFish) {
                noRoomNumber = SYS_GET_FISH_NO_ROOM_SWAP_OR_DROP;
            } else {
                // no room around the player and no bug or fish in the pockets to swap
                SvPlayerInventory* inventory = GetInventoryOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
                if (!fgobj::CanPutItemAroundPlayer() &&
                    (inventory == NULL ||
                     (!inventory->ContainsKind(item::KIND_FISH, SvPlayerInventory::ITEM_APPEARANCE_DEFAULT) &&
                      !inventory->ContainsKind(item::KIND_INSECT, SvPlayerInventory::ITEM_APPEARANCE_DEFAULT) &&
                      !inventory->ContainsKind(item::KIND_DIVE_FISH, SvPlayerInventory::ITEM_APPEARANCE_DEFAULT)))) {
                    m_IsRodCaughtNoRoom = true;
                    noRoomNumber = SYS_GET_FISH_NO_ROOM_LET_GO;
                }
            }
            if (isAllFishCaught) {
                if (isEncyclopedia) {
                    Request(true, "SYS_Get_Fish", number, SYS_GET_FISH_ENCYCLOPEDIA, SYS_GET_FISH_ALL_FISH_CAUGHT_1,
                            SYS_GET_FISH_ALL_FISH_CAUGHT_2, noRoomNumber, 0, item, value, -1, -1, -1, -1);
                } else {
                    Request(true, "SYS_Get_Fish", number, SYS_GET_FISH_ALL_FISH_CAUGHT_1, SYS_GET_FISH_ALL_FISH_CAUGHT_2,
                            noRoomNumber, -1, 0, item, value, -1, -1, -1, -1);
                }
            } else if (isEncyclopedia) {
                Request(true, "SYS_Get_Fish", number, SYS_GET_FISH_ENCYCLOPEDIA, noRoomNumber, -1, -1, 0, item, value,
                        -1, -1, -1, -1);
            } else {
                Request(true, "SYS_Get_Fish", number, noRoomNumber, -1, -1, -1, 0, item, value, -1, -1, -1, -1);
            }
        } else if (isAllFishCaught) {
            if (isEncyclopedia) {
                Request(true, "SYS_Get_Fish", number, SYS_GET_FISH_ENCYCLOPEDIA, SYS_GET_FISH_ALL_FISH_CAUGHT_1,
                        SYS_GET_FISH_ALL_FISH_CAUGHT_2, -1, 0, item, value, -1, -1, -1, -1);
            } else {
                Request(true, "SYS_Get_Fish", number, SYS_GET_FISH_ALL_FISH_CAUGHT_1, SYS_GET_FISH_ALL_FISH_CAUGHT_2, -1,
                        -1, 0, item, value, -1, -1, -1, -1);
            }
        } else if (isEncyclopedia) {
            Request(true, "SYS_Get_Fish", number, SYS_GET_FISH_ENCYCLOPEDIA, -1, -1, -1, 0, item, value, -1, -1, -1,
                    -1);
        } else {
            Request(true, "SYS_Get_Fish", number, -1, -1, -1, -1, 0, item, value, -1, -1, -1, -1);
        }
    }
    if (m_Unknown79_3) {
        bool isNoRoom = m_IsRodCaughtNoRoom;
        nn::math::VEC3 position;
        data->position.GetPosition(&position);
        if (IsCurrentTour(isfactory::TOUR_TYPE_FISHING, TourData::TOUR_ANY)) {
            isPocketsFull = true;
            isNoRoom = true;
        }
        if (isAllFishCaught) {
            const s32 current = GetBeginNumber();
            if (current == SYS_GET_FISH_ALL_FISH_CAUGHT_1) {
                if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_UNKNOWN_2)) {
                    EndFanfares(-1);
                    StartFanfareComplete(false, false);
                }
            } else if (current == SYS_GET_FISH_ALL_FISH_CAUGHT_2) {
                StartNetCatchPutaway(&item, isPocketsFull, isNoRoom, &position);
            }
        } else {
            FinishCatchMessage(&item, isPocketsFull, isNoRoom, &position);
        }
    }
}

// 0x00663DCC
void AcPlayer::UpdateRodCatchFall()
{
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.m_AnimIds[0] == HumanAnimName::POLE_FAIL_1) {
        if (m_Model.IsAnimFramePassed(12.0f, 0)) {
            PlaySe(SE_ACT_TUMBLE_BACK, true);
        }
        SwayFgAtUnitOf(&m_MapPositionF, true);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (m_Model.IsAnimFinished(0)) {
            PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        }
        ChasePosition(NULL, 0.2f);
        TurnToward(NULL);
        return;
    }
    if (m_Model.IsAnimFinished(0)) {
        PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
    }
    if (m_Model.m_AnimIds[0] != HumanAnimName::POLE_FAIL_1 && IsFloatHeld()) {
        StartIdleOrRetrieveTool(8.0f, false);
    }
}

// 0x00663F08
void AcPlayer::UpdateRodOut()
{
    const ActionRodOut* data = m_State.GetActionData<ActionRodOut>();
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.m_AnimIds[0] == HumanAnimName::POLE_PUTBACK_1) {
        if (m_Model.IsAnimFinished(0)) {
            PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        }
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    // waits while the float is pulled out of the water
    ToolBank* bank = m_Model.GetToolBank();
    if (bank != NULL && bank->m_FloatState == ToolBank::FLOAT_STATE_PULL_OUT) {
        return;
    }
    switch (data->next) {
    case ActionRodOut::NEXT_STING_MOSQUITO:
        DoAction(PlayerAction::STING_MOSQUITO, NULL, false);
        break;
    case ActionRodOut::NEXT_STING_BEE:
        DoAction(PlayerAction::STING_BEE, NULL, false);
        break;
    case ActionRodOut::NEXT_FAINT_SCORPION:
        StartFaint(ActionFaint::KIND_SCORPION);
        break;
    case ActionRodOut::NEXT_FAINT_TARANTULA:
        StartFaint(ActionFaint::KIND_TARANTULA);
        break;
    default:
        StartIdleOrRetrieveTool(8.0f, false);
        break;
    }
}

// 0x00664080
void AcPlayer::UpdateRodWait()
{
    ActionPosition* data = m_State.GetActionData<ActionPosition>();
    ToolBank* bank = m_Model.GetToolBank();
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_36);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (bank != NULL) {
            data->Set(bank->m_FloatPosition);
        }
        const bool isHooked = IsFloatHooked();
        if (m_Stamps[2].unknown10[3] != 0 &&
            (m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_A) || m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_Y))) {
            if (bank == NULL) {
                // (without the rod model the rod is pulled out at the player)
                StartRodOutImpl(static_cast<const nn::math::VEC3*>(&m_Position), ActionRodOut::NEXT_NONE);
                return;
            }
            if (!isHooked) {
                StartRodOutImpl(&bank->m_FloatPosition, ActionRodOut::NEXT_NONE);
            } else if (TryHookFish()) {
                PlayerState* state = GetScratchState();
                state->GetActionData<ActionPosition>()->Set(bank->m_FloatPosition);
                DoAction(PlayerAction::ROD_FALL, state, false);
            } else {
                StartRodOutImpl(&bank->m_FloatPosition, ActionRodOut::NEXT_NONE);
                m_ActionFlags.On(ACTION_FLAG_UNKNOWN_36);
            }
        }
    } else {
        ChasePosition(NULL, 0.2f);
        TurnToward(NULL);
    }
    if (bank == NULL) {
        return;
    }
    {
        // the player looks at the float and turns towards it
        const nn::math::VEC3& position = bank->m_FloatPosition;
        nn::math::VEC3 target;
        target.x = position.x;
        target.y = PLAYER_CONST_8878BC + FdInfo::UNIT_WORLD_SIZE_XF + position.y;
        target.z = position.z;
        m_Model.m_HeadCtrl.SetTarget(&target, 20, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[1]);
        TurnTo(Actor::CalcAngleY(&m_Position, &position).value, 10, 0x1000, 0x80);
    }
}

// 0x0076379C (name is ours)
bool AcPlayer::GetFrontUnit(nn::math::VEC3* center, s32* x, s32* z, nn::math::VEC3* position, bool isFar)
{
    const f32 distance = isFar ? FdInfo::UNIT_WORLD_SIZE_XF * 2.0f : FdInfo::UNIT_WORLD_SIZE_XF;
    nn::math::VEC3 front;
    GetPositionTo(front, m_Rotation.y, distance, true);
    s32 frontX;
    s32 frontZ;
    FdInfo::ToUnit(frontX, frontZ, front);
    s32 unitX;
    s32 unitZ;
    FdInfo::ToUnit(unitX, unitZ, static_cast<const nn::math::VEC3&>(m_Position));
    bool isFarther = false;
    if (frontX == unitX && frontZ == unitZ) {
        isFarther = true;
        GetPositionTo(front, m_Rotation.y, distance * 1.5f, true);
        FdInfo::ToUnit(frontX, frontZ, front);
    }
    if (position != NULL) {
        front.y = FdInfo::GetHeight(front, FIELD_NAME_CURRENT);
        *position = front;
    }
    FdInfo::ToCenterWorldWithUnitHeight(center, front);
    center->y = m_Position.y;
    if (x != NULL) {
        *x = frontX;
    }
    if (z != NULL) {
        *z = frontZ;
    }
    return isFarther;
}

// 0x00764B1C (name is ours)
nn::math::VEC3 AcPlayer::GetUnitApproachPosition(const nn::math::VEC3* position, s32 x, s32 z, bool* isInReach) const
{
    nn::math::VEC3 center;
    FdInfo::ToCenterWorldWithUnitHeight(&center, x, z);
    const f32 distanceSquared = GetDistanceSquaredXZ(&center, position);
    const f32 reach = s_Unknown94EF14;
    if (isInReach != NULL) {
        *isInReach = reach * reach >= distanceSquared;
    }
    nn::math::VEC3 result;
    CalcPositionTowards(&result, &center, position, reach);
    return result;
}

// 0x00765624 (name is ours)
void AcPlayer::RequestSeat(const nn::math::VEC3* position)
{
    ftr::RequestSeatEntry(position);
}

// 0x007657D4 (name is ours)
math::Angle16 AcPlayer::GetUnitTiltAngle(const nn::math::VEC3* position, s32 x, s32 z) const
{
    math::Angle16 angle = {static_cast<u16>(static_cast<s32>(PLAYER_CONST_887C48 * (1.0f / 45.0f) * 8192.0f))};
    nn::math::VEC3 center;
    FdInfo::ToCenterWorldWithUnitHeight(&center, x, z);
    const nn::math::VEC3 zero(0.0f, 0.0f, 0.0f);
    const nn::math::VEC3 offset(center.x - position->x, center.y - position->y, center.z - position->z);
    nn::math::VEC3 curvedZero;
    GetWorldCurvePosition(&curvedZero, zero);
    nn::math::VEC3 curvedOffset;
    GetWorldCurvePosition(&curvedOffset, offset);
    if (curvedZero.y != curvedOffset.y) {
        const f32 distance = std::sqrt(GetDistanceSquaredXZ(&center, position));
        const math::Angle16 slope = math::Angle16::Atan2(curvedZero.y - curvedOffset.y, distance);
        angle.value += slope.value * 5 / 6;
    }
    return angle;
}

namespace {

// the sound of the first new item that has one (Func5C5004), else SE_ACT_CLOTHES_CMN_CHANGE
inline void PlayChangeOutfitSe(AcPlayer* player, const AcPlayer::ActionChangeOutfit* data)
{
    const u32 num = data->itemNum;
    for (u32 i = 0; i < num; i++) {
        SvFgName item;
        // (the packed item is copied as a word)
        memcpy(static_cast<void*>(&item), &data->items[i].item, sizeof(item));
        const s32 se = Func5C5004(item);
        if (se >= 0) {
            player->PlaySe(se, false);
            return;
        }
    }
    player->PlaySe(SE_ACT_CLOTHES_CMN_CHANGE, false);
}

// the item of layer at position (SvFgName::s_Empty without a field)
inline const SvFgName* GetSeatFgAt(const nn::math::VEC3* position, u32 layer)
{
    const nn::math::VEC3 at = *position;
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return &SvFgName::s_Empty;
    }
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, at);
    return ftr::GetFgAt(x, z, layer, field, 0);
}

// the chair distance without a seat (and the seat height of a seat without a height)
const s32 DEFAULT_SEAT_HEIGHT = 16;

} // namespace

// 0x0066ABCC (name is ours)
void AcPlayer::OnOutfitChanged(bool isUncounted)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || isUncounted) {
        return;
    }
    SvAddActivity(SV_ACTIVITY_OUTFIT_CHANGED, 1);
    if (IsDreamNetgame()) {
        return;
    }
    SvPlayer* player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if ((player != NULL && Func23DF58(player)) || Func23E810(player) || Func23E79C(player)) {
        player->AddInitiativeProgress(SvInitiative::LuckyItem, 1);
    }
}

// 0x0067D14C (name is ours)
bool AcPlayer::StartIdleOrRetrieveTool(f32 frame, bool emoticon)
{
    const bool needRetrieve = m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && Func76BA8C(GetNetPlayerTool(m_PlayerNo)) &&
        !m_Model.GetToolItem()->IsEmpty() && needRetrieve) {
        if (GetItemParamKind(m_Model.m_Outfit.GetHeldItem()) == item::PARAM_KIND_UMBRELLA) {
            if (Func5C2244()) {
                StartIdle(frame);
            } else {
                StartUmbrellaOpen(0);
            }
            if (g_PlayerWork.flags.flags0 & UnknownAAEAD4::FLAG0_UNKNOWN_6) {
                g_PlayerWork.flags.flags0 &= ~UnknownAAEAD4::FLAG0_UNKNOWN_6;
            }
            return true;
        }
        if (g_PlayerWork.flags.flags0 & UnknownAAEAD4::FLAG0_UNKNOWN_6) {
            g_PlayerWork.flags.flags0 &= ~UnknownAAEAD4::FLAG0_UNKNOWN_6;
        } else if (!Func5C2834() && !Func5C2244()) {
            StartPutawayHeldItemTalk(false, true, emoticon);
            return true;
        }
    }
    StartIdle(frame);
    return true;
}

// 0x0067D2AC (name is ours)
void AcPlayer::PutChangeEffect()
{
    SeadParticleHandle& handle = m_ChangeEffect;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR) || m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        return;
    }
    if (handle.GetEmitterSet() != NULL) {
        handle.Release();
    }
    SwayFgAtPosition(&m_MapPositionF, true);
    nn::math::MTX34 matrix;
    if (!m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_ROOT], false)) {
        return;
    }
    const GroundEffect* effect = &s_ChangeEffects[GetEffectGround(&static_cast<const nn::math::VEC3&>(m_Position))];
    if (effect->effectId < 0) {
        return;
    }
    if (SeadParticle::StartMatrix(&handle, effect->effectId, &matrix, SeadParticle::GROUP_DEFAULT) &&
        effect->callback != NULL) {
        handle.SetMatrixRT(&matrix);
        handle.SetPtclCallback(effect->callback, -1);
    }
}

// 0x00683C74 (name is ours)
void AcPlayer::SetChairDistAt(const nn::math::VEC3* position)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    const SvFgName* fg = NULL;
    Field* field = FdInfo::GetCurrentField();
    if (field != NULL) {
        fg = field->GetFg(x, z, 0);
    }
    s32 dist;
    if (fg != NULL && fg->GetFgKind() == SvFgName::FG_KIND_ROCK) {
        // the heights of the rocks A to E
        const s32 rockHeights[] = {18, 18, 18, 18, 16};
        const u32 index = fg->GetFgNameId() - SvFgName::NAME_ROCK_A;
        dist = index < sizeof(rockHeights) / sizeof(rockHeights[0]) ? rockHeights[index] : 18;
    } else {
        const SvFgName* lower = GetSeatFgAt(position, 0);
        const SvFgName* upper = &SvFgName::s_Empty;
        if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
            upper = GetSeatFgAt(position, 1);
        }
        if ((GetSeatHeight(lower) | GetSeatHeight(upper)) == 0) {
            dist = DEFAULT_SEAT_HEIGHT;
        } else {
            dist = GetSeatHeight(lower) + GetSeatHeight(upper);
        }
    }
    m_State.chairDist = dist;
    m_Unknown1544 = m_State.flags2.Test(PlayerState::FLAG2_SITTING) ? m_State.chairDist : 0;
}

// 0x00769D04 (name is ours)
s32 AcPlayer::GetSeatHeight(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    const u8* roomParam = Func5360C8(item);
    if (entry == NULL || roomParam == NULL) {
        return 0;
    }
    if (!IsSeatFurniture(entry)) {
        return 0;
    }
    const s32 height = static_cast<s8>(roomParam[3]);
    return height <= 0 ? DEFAULT_SEAT_HEIGHT : height;
}

// 0x006E61F4 (name is ours)
f32 GetSitdownOffset()
{
    if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        return 0.0f;
    }
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return 7.0f;
    }
    return PLAYER_CONST_887CB8;
}

// (a nop entry that falls into SvFgName::IsFlowerOrWilted)
// 0x0076A934 (name is ours)
bool AcPlayer::IsWateringTarget(const SvFgName* fg)
{
    return fg->IsFlowerOrWilted();
}

// 0x007660C8 (name is ours)
s32 AcPlayer::RequestUnknown1DAt(const nn::math::VEC3* position)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    return fgobj::RequestUnknown1D(x, z);
}

// 0x007660F0 (name is ours)
s32 AcPlayer::RequestPitfallOrUnknown1EAt(const nn::math::VEC3* position)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    s32 handle = fgobj::RequestPitfall(x, z);
    if (handle < 0) {
        handle = fgobj::RequestUnknown1E(x, z);
    }
    return handle;
}

// 0x00765E4C (name is ours)
f32 AcPlayer::GetHighestGroundAround(s32 x, s32 z, bool isOther, f32 base) const
{
    nn::math::VEC3 center;
    FdInfo::ToCenterWorldWithUnitHeight(&center, x, z);
    // 0x0094EF70 (guard 0x0094EF6C)
    static const f32 s_GroundDistance = FdInfo::UNIT_WORLD_SIZE_ZF * 0.25f;
    // 0x00986724 (guard 0x0094EF68)
    static const nn::math::VEC3 s_GroundOffsets[4] = {
        nn::math::VEC3(s_GroundDistance, 0.0f, 0.0f),
        nn::math::VEC3(-s_GroundDistance, 0.0f, 0.0f),
        nn::math::VEC3(0.0f, 0.0f, s_GroundDistance),
        nn::math::VEC3(0.0f, 0.0f, -s_GroundDistance),
    };
    f32 highest = -FdInfo::BLOCK_WORLD_SIZE_ZF;
    nn::math::VEC3 halfway((center.x + m_Position.x) * 0.5f, (center.y + m_Position.y) * 0.5f,
                           (center.z + m_Position.z) * 0.5f);
    halfway.y = FdInfo::GetHeight(halfway, FIELD_NAME_CURRENT);
    const nn::math::VEC3 points[2] = {center, halfway};
    for (u32 i = 0; i < 2; i++) {
        for (const nn::math::VEC3* offset = s_GroundOffsets; offset < s_GroundOffsets + 4; offset++) {
            const nn::math::VEC3 point(points[i].x + offset->x, points[i].y + offset->y, points[i].z + offset->z);
            const f32 height = isOther ? FdInfo::Func6C8C4C(point, FIELD_NAME_CURRENT)
                                       : FdInfo::GetHeight(point, FIELD_NAME_CURRENT);
            const f32 rise = height - base;
            if (highest < rise) {
                highest = rise;
            }
        }
    }
    return highest;
}

// 0x00664370
void AcPlayer::UpdateScoopReady()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        TurnToward(NULL);
        if (m_Model.IsAnimFinished(0)) {
            PlayAnim(HumanAnimName::SCOOP_SWING_WAIT_1, 0.0f, 1, 1.0f, 0, PLAYER_CONST_887C4C, PLAYER_CONST_887C50,
                       PLAYER_CONST_887C50, 1);
        }
        return;
    }
    nn::math::VEC3 center;
    s32 x;
    s32 z;
    nn::math::VEC3 position;
    GetFrontUnit(&center, &x, &z, &position, false);
    if (m_Unknown5BA[3] != 0) {
        m_Unknown5BA[3] = m_Unknown5BA[3] >= 1 ? m_Unknown5BA[3] - 1 : 0;
        position.y = m_Position.y;
        UpdateToolBody(&position);
        return;
    }
    // Func614B8C holds for the unit in front: the item there decides (else the attributes of the ground)
    bool isItemUnit = false;
    if (Func614B8C(x, z, static_cast<const nn::math::VEC3*>(&m_Position))) {
        const SvFgName* fg = GetCurrentFieldFg(x, z, 0);
        if (fg == NULL || !fg->IsEmpty()) {
            isItemUnit = true;
        } else {
            const nn::math::VEC3 approach =
                GetUnitApproachPosition(static_cast<const nn::math::VEC3*>(&m_Position), x, z, NULL);
            if (FdInfo::HasEqualHeights(approach, FIELD_NAME_CURRENT)) {
                isItemUnit = true;
            } else {
                // an empty unit: the swing reaches the unit behind it
                nn::math::VEC3 unitCenter;
                FdInfo::ToCenterWorld(&unitCenter, x, z);
                unitCenter.y = FdInfo::GetHeight(unitCenter, FIELD_NAME_CURRENT);
                GetFrontUnit(&center, &x, &z, &position, true);
                if (Func614B8C(x, z, &unitCenter)) {
                    isItemUnit = true;
                }
            }
        }
    }
    const SvFgName* fg = GetCurrentFieldFg(x, z, 0);
    SvFgName item(fg != NULL ? *fg : SvFgName::s_Empty);
    if (m_ScoopWork.nextAction == PlayerAction::COUNT) {
        const GroundKind ground = GetGroundKind(x, z, FIELD_NAME_CURRENT);
        const f32 rise = GetHighestGroundAround(x, z, true, m_Position.y);
        m_ScoopWork.x = x;
        m_ScoopWork.z = z;
        const u32 hitGroup = m_ToolFunctor.m_HitGroup;
        if (hitGroup != 0) {
            m_ScoopWork.nextAction = (hitGroup & ToolFunctor::GROUP_1000) ? PlayerAction::SCOOP_HIT
                                                                          : PlayerAction::SCOOP_DESTROY_SNOWBALL;
        } else if (isItemUnit) {
            const bool isBuried = fg != NULL && fg->IsBuried();
            if (fg != NULL && !isBuried && (fg->IsUsual() || !fg->Func769190())) {
                m_ScoopWork.nextAction = PlayerAction::SCOOP_DESTROY_SNOWBALL;
            } else if (!isBuried && ground == GROUND_KIND_UNKNOWN_2) {
                m_ScoopWork.nextAction = rise < 0.0f ? PlayerAction::SCOOP_MISS : PlayerAction::SCOOP_HIT;
            } else if (!isBuried && ground == GROUND_KIND_UNKNOWN_3) {
                m_ScoopWork.nextAction =
                    rise > FdInfo::UNIT_WORLD_SIZE_ZF ? PlayerAction::SCOOP_HIT : PlayerAction::SCOOP_MISS;
            } else if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) ||
                       stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent()) ||
                       stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
                m_ScoopWork.nextAction = PlayerAction::SCOOP_WAIT;
                // the frames left of the swing
                const HumanAnimEntry* swing = Func770970(&g_HumanAnimTable, HumanAnimName::SCOOP_SWING_1);
                const f32 frames = swing->anim0.IsValid() ? swing->anim0.GetFrameSize() : 0.0f;
                m_Unknown5AC[5] = static_cast<u16>(frames - m_Model.GetAnimFrame(0));
            } else {
                m_ScoopWork.nextAction = PlayerAction::SCOOP_MISS;
            }
        } else {
            const FieldAttribute attributeHere =
                FdInfo::GetPartAttribute(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
            const FieldAttribute attributeThere = FdInfo::GetPartAttribute(center, FIELD_NAME_CURRENT);
            if (ToolBank::GetFieldItemKind(static_cast<const nn::math::VEC3*>(&m_Position)) == 2 &&
                (((attributeThere == FIELD_ATTRIBUTE_STONE_17 || attributeThere == FIELD_ATTRIBUTE_WOOD_18) &&
                  attributeHere != FIELD_ATTRIBUTE_STONE_17 && attributeHere != FIELD_ATTRIBUTE_WOOD_18) ||
                 (FdInfo::HasPart95E93E(center, FIELD_NAME_CURRENT) &&
                  (attributeHere == FIELD_ATTRIBUTE_STONE_17 || attributeHere == FIELD_ATTRIBUTE_WOOD_18)))) {
                m_ScoopWork.nextAction = PlayerAction::SCOOP_HIT;
            } else {
                m_ScoopWork.nextAction = rise > 0.0f ? PlayerAction::SCOOP_HIT : PlayerAction::SCOOP_MISS;
            }
        }
    }
    if (m_ScoopWork.nextAction == PlayerAction::SCOOP_WAIT) {
        StepRotationYTo(Actor::CalcAngleY(&m_Position, &center));
    }
    if (m_Model.IsAnimFinished(0)) {
        if (m_ToolFunctor.m_HitGroup != 0 && m_ScoopWork.nextAction != PlayerAction::SCOOP_DESTROY_SNOWBALL &&
            m_ScoopWork.nextAction != PlayerAction::SCOOP_HIT) {
            m_ScoopWork.nextAction = PlayerAction::SCOOP_DESTROY_SNOWBALL;
        }
        const u8 unitX = m_ScoopWork.x;
        const u8 unitZ = m_ScoopWork.z;
        switch (m_ScoopWork.nextAction) {
        case PlayerAction::SCOOP_WAIT: {
            PlayerState* state = GetScratchState();
            ActionScoopWait* data = state->GetActionData<ActionScoopWait>();
            data->x = unitX;
            data->z = unitZ;
            DoAction(PlayerAction::SCOOP_WAIT, state, false);
            break;
        }
        case PlayerAction::SCOOP_HIT: {
            PlayerState* state = GetScratchState();
            ActionScoopHit* data = state->GetActionData<ActionScoopHit>();
            data->x = unitX;
            data->z = unitZ;
            data->isPlaceAction = false;
            data->isHard = true;
            data->isBreakRock = false;
            data->stepBackPosition.Set(VEC3_ZERO);
            DoAction(PlayerAction::SCOOP_HIT, state, false);
            break;
        }
        case PlayerAction::SCOOP_DESTROY_SNOWBALL: {
            switch (m_ToolFunctor.m_HitGroup) {
            case ToolFunctor::GROUP_1:
            case ToolFunctor::GROUP_2:
                m_ScoopWork.hitKind = m_ToolFunctor.m_HitGroup;
                break;
            case ToolFunctor::GROUP_40:
                m_ScoopWork.hitKind = 3;
                break;
            default:
                m_ScoopWork.hitKind = 0;
                break;
            }
            const u32 hitValue = m_ToolFunctor.m_HitValue;
            m_ScoopWork.hitValue = hitValue;
            const u8 hitKind = m_ScoopWork.hitKind;
            PlayerState* state = GetScratchState();
            ActionScoopDestroySnowball* data = state->GetActionData<ActionScoopDestroySnowball>();
            data->hitKind = hitKind;
            data->hitValue = hitValue;
            DoAction(PlayerAction::SCOOP_DESTROY_SNOWBALL, state, false);
            break;
        }
        default:
            DoAction(static_cast<PlayerAction::Name>(m_ScoopWork.nextAction), NULL, false);
            break;
        }
    }
    position.y = m_Position.y;
    UpdateToolBody(&position);
}

// 0x00664970
void AcPlayer::UpdateBeans()
{
    const u32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    if (!isControlled) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
        if (anim != HumanAnimName::HANDTOOL_MAMEMAKI_1) {
            return;
        }
    }
    if (m_Model.IsAnimFramePassed(5.0f, slot)) {
        SwayFgAtPosition(&m_MapPositionF, false);
    }
    if (m_Model.IsAnimFinished(slot)) {
        if (isControlled) {
            StartRest(8.0f);
        } else {
            PlayMenuThinkAnim(8.0f);
        }
    }
}

// 0x00664A40
void AcPlayer::EndStingBee(PlayerAction::Name, PlayerState*)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    EndCameraState();
    EndFanfares(-1);
    // a held balloon flies away
    SvPlayerOutfit* outfit = GetOutfitOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (outfit != NULL && outfit->GetHeldItem()->GetKind() == item::KIND_BALLOON) {
        outfit->heldItem = SvFgName::s_Empty;
        m_Outfit.heldItem = SvFgName::s_Empty;
        ApplyAppearance();
    }
    SvPlayer* player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player != NULL) {
        player->playerFlags.hasBeeSting = true;
    }
}

// 0x00664ADC
void AcPlayer::EndDoorKnock(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00664AE0
void AcPlayer::EndInterruption(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        HideItemName();
        {
            u16& frameCount = m_Unknown5B8;
            frameCount = 300;
        }
    }
}

// 0x00664B14
void AcPlayer::EndNetCatch(PlayerAction::Name next, PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && next != PlayerAction::NET_CATCH_PUTAWAY) {
        EndCameraState();
        EndFanfares(-1);
    }
    // (the original jumps behind the nop at the start of EndMenuShowOff)
    EndMenuShowOff(next, state);
}

// 0x00664B50
void AcPlayer::EndJankenHoi(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00664B54
void AcPlayer::EndPostClose(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00664B58
void AcPlayer::EndScoopFillHole(PlayerAction::Name, PlayerState*)
{
    const math::Angle16 level = {0};
    RotateXTo(level, 240);
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        const ActionScoopFillHole* data = m_State.GetActionData<ActionScoopFillHole>();
        StartBuryAction(data->x, data->z);
    }
}

// 0x00664BB4
void AcPlayer::EndShakeTreeMain(PlayerAction::Name, PlayerState*)
{
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        const ActionShakeTree* data = m_State.GetActionData<ActionShakeTree>();
        const s32 x = data->x;
        const s32 z = data->z;
        SetUnknown870Kind0(x, z);
        StartPlaceActionAt(x, z);
    }
}

// 0x00664C08
void AcPlayer::BeginFtrBedSleep(const PlayerState* state)
{
    ActionFixed* frame = m_State.GetActionData<ActionFixed>();
    if (state != NULL) {
        // (with a state the player is put at its position and rotation; the sleep goes on at the frame of the data)
        MoveToStatePosition();
    } else {
        frame->Set(0.0f);
    }
    const f32 start = frame->Get();
    PlayAnim(HumanAnimName::BED_SLEEP_WAIT_1, 0.0f, 1, 1.0f, 0, start, start, start, 1);
}

// 0x00664D48
void AcPlayer::BeginDiveEnd(const PlayerState* state)
{
    ActionDiveEnd* data = m_State.GetActionData<ActionDiveEnd>();
    if (state == NULL) {
        data->unknown4.Set(1.0f);
        memcpy(&data->item, &SvFgName::s_Empty, sizeof(data->item));
        data->unknown8 = 0;
    }
    SvFgNameWord item(&data->item);
    const u16 riseFrames = PLAYER_CONST_8879B0;
    if (m_PreviousAction == PlayerAction::DIVE_BEGIN) {
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::SWIM_UP_1);
        const f32 frames = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
        PlayAnim(HumanAnimName::SWIM_UP_1, 0.0f, 0, 1.0f, 0, frames, frames, frames, 15);
        m_UnknownB2E = riseFrames;
        m_UnknownB30 = 0;
    } else {
        m_UnknownB30 = PLAYER_CONST_8879B4;
        m_UnknownB2E = riseFrames;
    }
    if (data->unknown8 != 0) {
        if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
            // the bubbles where the player comes up
            nn::math::VEC3 position = m_Position;
            GetPositionTo(position, m_Rotation.y, FdInfo::UNIT_WORLD_SIZE_HALF_XF * 0.4f, true);
            f32 height;
            if (GetAttribute95E93EAt(position, FIELD_NAME_CURRENT) == 1) {
                height = FdInfo::GetHeight(position, FIELD_NAME_CURRENT) - 16.0f;
            } else {
                height = FdInfo::GetHeight95E93E(position, FIELD_NAME_CURRENT);
            }
            position.y = height + 1.0f;
            SeadParticle::Start(PARTICLE_CG_PLY_SWIMUP, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
        }
        PlaySe(SE_ACT_SEA_SWIM_BUBBLE_LAST, false);
    }
    m_UnknownB2C = 0;
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_53);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !item.IsEmpty()) {
        if (item.IsName(SvFgName::NAME_SCALLOP) && !IsLastMissingOfKind(item::KIND_DIVE_FISH, &item)) {
            SvPlayerInventory* inventory = GetInventoryOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
            if (inventory != NULL && inventory->FindEmptySlot() >= 0 && Func1502B8()) {
                m_ActionFlags.On(ACTION_FLAG_UNKNOWN_53);
                m_IsEndCallRequested = true;
                StartFanfareGet2(false);
                return;
            }
        }
        StartFanfareGet(false);
    }
    m_Model.SetBrightness(0.0f);
}

// 0x00665034
void AcPlayer::BeginDoorExit(const PlayerState*)
{
    const ActionDoorExit* data = m_State.GetActionData<ActionDoorExit>();
    u32 kind = data->unknown0;
    if (kind >= 7) {
        kind = 0;
    }
    const bool isKind0 = kind == 0;
    if (!isKind0 && kind == 6) {
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayerSetArrivalType(PLAYER_ARRIVAL_NONE);
        stage::GetTransitionMgr()->ClearReturnPoint();
    }
    m_Unknown1518 = data->unknown1;
    if (kind == 4) {
        m_Model.SetBrightness(1.0f);
    } else {
        m_Model.SetBrightness(0.0f);
    }
    if (isKind0) {
        PlayAnim(HumanAnimName::DOOR_OUT_1, 0.0f, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, 15);
    } else if (kind != 5) {
        PlayAnim(HumanAnimName::NODOOR_OUT_WAIT_1, 0.0f, 1, 1.0f, 0, 0.0f, 0.0f, 0.0f, 1);
    }
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_41);
    u8 result;
    if (Func76573C(static_cast<const nn::math::VEC3*>(&m_Position), &result)) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_41);
    }
}

// 0x006651D0
void AcPlayer::BeginNetSlip(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !IsNetAction(m_PreviousAction)) {
        AddMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_41);
    }
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_32);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    PlayAnim(HumanAnimName::NET_SLIP_1, 0.0f, 1, 1.0f, 0, 4.0f, 4.0f, 4.0f, 1);
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = PLAYER_CONST_8878C0;
    }
    {
        u16& frameCount = m_Unknown5BA[4];
        frameCount = 3;
    }
    m_Model.GetBonePosition(&m_RightFootPosition, m_Model.m_BoneIndices[HumanModel::BONE_R_FOOT_3], true);
    if (PutFootMark(&m_RightFootPosition, Angle16Temporary(m_Rotation.y.value + 0x8000), 2)) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_32);
    }
    PutSlideEffect(&m_ParticleC34, &m_RightFootPosition, &m_Rotation.y);
}

// 0x006652FC
void AcPlayer::BeginThrowInsectfish(const PlayerState* state)
{
    ActionThrowInsectfish* data = m_State.GetActionData<ActionThrowInsectfish>();
    const u8 unknown9 = data->unknown9;
    SvFgNameWord item(&data->item);
    const item::Kind kind = item.GetKind();
    m_Unknown844 = -1;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // insects and fish are released, any other item is put on the ground
        data->unknown8 = 0;
        if (kind != item::KIND_INSECT && kind != item::KIND_SNOW_CRYSTAL && kind != item::KIND_FISH &&
            kind != item::KIND_DIVE_FISH && kind != item::KIND_FISH_EGG && kind != item::KIND_DIVE_FISH_EGG) {
            if (netgame::IsMultiplePlayer()) {
                data->unknown8 = 0;
            } else {
                m_Unknown844 = RequestThrow(&item);
                if (m_Unknown844 < 0) {
                    data->unknown8 = 0;
                } else {
                    data->unknown8 = 1;
                    BsShowMgr::End(&item, m_PlayerNo);
                }
            }
        }
    }
    if (data->unknown8 == 0) {
        nn::math::VEC3 target(data->position.x * 0.25f, 0.0f, data->position.z * 0.25f);
        target.y = FdInfo::GetSurfaceHeight(target, FIELD_NAME_CURRENT);
        nn::math::VEC3 position = m_Position;
        m_Model.GetBonePosition(&position, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], true);
        BsShowMgr::Release(&item, &position, m_PlayerNo, &target, data->unknown10 != 0);
    }
    if (m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        PlayAnim(HumanAnimName::SWIM_WAIT_1, 0.0f, 1, 1.0f, 0, 16.0f, 16.0f, 16.0f, 1);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
    } else if (unknown9 != 1) {
        PlayNmlWaitAnim(8.0f);
    } else {
        PlayMenuThinkAnim(8.0f);
    }
}

// 0x00667718
void AcPlayer::UpdateAxeDestroySnowball()
{
    const ActionAxeDestroySnowball* data = m_State.GetActionData<ActionAxeDestroySnowball>();
    const u8 hitKind = data->hitKind;
    const u32 hitValue = data->hitValue;
    nn::math::VEC3 target;
    data->stepPosition.GetPosition(&target);
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.GetAnimFrame(0) >= 9.0f) {
        StepTo(&target);
    } else if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        const math::Angle16 rotation = {m_State.rotation};
        StepRotationYTo(rotation);
    }
    if (m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            StartIdleOrRetrieveTool(8.0f, false);
        } else {
            PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        }
        return;
    }
    if (hitKind != 3) {
        if (m_Model.IsAnimFramePassed(9.0f, 0)) {
            PlaySe(SE_ACT_AXE_HIT_SOFT, true);
            SwayFgAtPosition(&m_MapPositionF, true);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
        }
    } else if (m_Model.IsAnimFramePassed(13.0f, 0)) {
        BsSnowBallMgr::Func225F08Entry(hitValue);
    }
}

// 0x006678B8
void AcPlayer::UpdateFtrBedStandupPrepare()
{
    const ActionFtrBedPrepare* data = m_State.GetActionData<ActionFtrBedPrepare>();
    nn::math::VEC3 position;
    data->position.GetPositionOnUnit(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    const bool isRightSide = data->unknown5 != 0;
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (stage::IsOutdoorField()) {
        if (m_Unknown844 >= 0) {
            const fgobj::PlaceType type = fgobj::GetPlaceRequestType(m_Unknown844);
            const fgobj::PlaceRequest::State state = fgobj::GetPlaceRequestState(m_Unknown844);
            if (state == fgobj::PlaceRequest::STATE_IN_PROGRESS) {
                return;
            }
            if (state == fgobj::PlaceRequest::STATE_SUCCESS) {
                u8 kind;
                if (type == fgobj::PLACE_TYPE_UNKNOWN_1F) {
                    kind = 0;
                } else if (type == fgobj::PLACE_TYPE_PITFALL) {
                    kind = 1;
                } else {
                    kind = 2;
                }
                StartFtrBedStandup(&position, angle, isRightSide, kind, 0);
                return;
            }
        }
        DoAction(PlayerAction::FTR_BED_SLEEP, NULL, false);
        return;
    }
    switch (ftr::GetSeatPermission3(this)) {
    case ftr::SEAT_PERMISSION_WAIT:
        break;
    case ftr::SEAT_PERMISSION_ALLOWED:
        StartFtrBedStandup(&position, angle, isRightSide, 2, 0);
        break;
    case ftr::SEAT_PERMISSION_DENIED:
        DoAction(PlayerAction::FTR_BED_SLEEP, NULL, false);
        break;
    }
}

// 0x00667A48
void AcPlayer::UpdateFtrBedTurn()
{
    const ActionFtrBedPrepare* data = m_State.GetActionData<ActionFtrBedPrepare>();
    const bool isRightSide = data->unknown5 != 0;
    nn::math::VEC3 bed;
    data->position.GetPositionOnUnit(&bed);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    math::Angle16 side = angle;
    side.value += isRightSide ? 0x4000 : 0xC000;
    nn::math::VEC3 target;
    Func64F96C(&target, &bed, side, FdInfo::UNIT_WORLD_SIZE_XF, true);
    target.y = FdInfo::GetHeightOrBgHeight(target, FIELD_NAME_CURRENT);
    const nn::math::VEC3 position = target;
    if (m_Model.GetAnimFrame(0) >= 1.0f) {
        StepTo(&position);
        StepRotationYTo(angle);
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        DoAction(PlayerAction::FTR_BED_SLEEP, NULL, false);
    } else {
        PlayAnim(HumanAnimName::BED_SLEEP_WAIT_1, 0.0f, 1, 1.0f, 0, 0.0f, 0.0f, 0.0f, 1);
    }
}

// 0x00667B90
void AcPlayer::UpdateBlowBubble()
{
    const u32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && anim != HumanAnimName::HANDTOOL_FLY_1) {
        return;
    }
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING) && m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
        ftr::UpdateSitChair(this);
    }
    const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
    if (m_Model.IsAnimFramePassed(0.0f, slot)) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
        m_BlowEffect.Release();
        const nn::math::VEC3 position = GetToolEffectPosition(NULL);
        SeadParticle::Start(&m_BlowEffect, PARTICLE_CGU_ITM_SOAPBUBBLE, &position, &rotate, &VEC3_ONE, true,
                            SeadParticle::GROUP_DEFAULT);
        m_BlowEffect.SetPtclCallback(SoapBubbleLandCallback, -1);
        SwayFgAtPosition(&m_MapPositionF, true);
    }
    if (m_Model.GetAnimFrame(slot) > 0.0f && m_BlowEffect.GetEmitterSet() != NULL) {
        const nn::math::VEC3 position = GetToolEffectPosition(NULL);
        m_BlowEffect.SetTransform(&position, &rotate, true);
    }
    if (!m_Model.IsAnimFinished(slot)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartRest(6.0f);
        Func4DF194(45);
    } else {
        PlayWaitAnim(6.0f);
    }
}

// 0x00667D98
void AcPlayer::UpdateLieTalk()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    UpdateTalk();
}

// 0x00667DDC
void AcPlayer::UpdateDoorExitWait()
{
    if (m_CurrentAction == PlayerAction::DOOR_EXIT_WAIT) {
        m_Model.SetBrightness(0.0f);
    }
}

// 0x00667DFC
void AcPlayer::UpdateFaint()
{
    const u32 slot = m_Model.IsArmAnimPlaying();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_56)) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_85);
    }
    Func65234C();
    const ActionFaint* data = m_State.GetActionData<ActionFaint>();
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    if (m_Model.GetAnimFrame(slot) < 36.0f) {
        HoldSoundUnlessFinalizing(SE_ACT_PIYO, false);
    }
    if (m_Model.IsAnimFramePassed(18.0f, slot)) {
        PlaySe(SE_ACT_DIZZY, false);
    }
    if (m_Model.IsAnimFramePassed(54.0f, slot)) {
        PlaySe(SE_ACT_DIZZY_DOWN, true);
    }
    UpdateSwing(54.0f);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || !m_Model.IsAnimFinished(slot)) {
        return;
    }
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_6);
    if (m_Unknown5BA[3] != 0) {
        {
            u16& frameCount = m_Unknown5BA[3];
            frameCount = m_Unknown5BA[3] >= 1 ? m_Unknown5BA[3] - 1 : 0;
        }
    }
    if (m_ExitIndex == -1 && m_Unknown5BA[3] == 0) {
        // the player wakes up at the same place
        const math::Angle16Vec3 rotation = {{0}, angle, {0}};
        const stage::Name stage = stage::GetCurrent();
        stage::GetTransitionMgr()->TransitionTo(stage, &position, &rotation, PlayerAction::FAINT_WAKE, 0, 0, 1, 1);
        m_ExitIndex = 0;
    }
}

// 0x0066800C
void AcPlayer::UpdateJankenPose()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    // after the first pose the second one loops
    if (m_Model.m_AnimIds[0] == HumanAnimName::JANKEN_POSE_1 && m_Model.IsAnimFinished(0)) {
        PlayAnim(HumanAnimName::JANKEN_POSE_2, 0.0f, 1, 1.0f, 0, 3.0f, 3.0f, 3.0f, 1);
    }
    HoldSoundUnlessFinalizing(SE_ACT_JANKEN_POSE, false);
}

// 0x006680C0
void AcPlayer::UpdateJump()
{
    const ActionJump* data = m_State.GetActionData<ActionJump>();
    const math::Angle16 angle = {m_JumpAngle};
    StepRotationYTo(angle);
    // the run-up: the jump starts when the wait ends
    const bool isStart = m_Unknown5BA[3] != 0;
    if (isStart) {
        {
            u16& frameCount = m_Unknown5BA[3];
            frameCount = m_Unknown5BA[3] >= 1 ? m_Unknown5BA[3] - 1 : 0;
        }
        if (m_Unknown5BA[3] != 0) {
            ssys::ma::ChaseScale(&m_Speed, 0.0f, 0.4f, FdInfo::UNIT_WORLD_SIZE_HALF_XF);
            return;
        }
    }
    const f32 gravity = PLAYER_CONST_887930 * 2.0f;
    const u32 longFrames = PLAYER_CONST_887938 / 2;
    const u32 frames = PLAYER_CONST_887934 / 2;
    if (isStart) {
        nn::math::VEC3 target;
        data->target.GetPosition(&target);
        target.y = FdInfo::GetSurfaceHeight(target, FIELD_NAME_CURRENT);
        nn::math::VEC3 speed;
        CalcThrowSpeed(&speed, static_cast<const nn::math::VEC3*>(&m_Position), &target,
                       m_CurrentAction == PlayerAction::JUMP && data->isLong != 0 ? longFrames : frames, gravity);
        m_JumpSpeedXZ = std::sqrt(speed.x * speed.x + speed.z * speed.z);
        m_JumpSpeedY = speed.y;
        m_JumpAngle = Actor::CalcAngleY(&m_Position, &target).value;
        StopMove();
        PlaySe(SE_ACT_SEA_DIVE_JUMP, true);
        PlayJumpSoundAt(FIELD_ATTRIBUTE_NUM);
    }
    const bool wasUnderWater = IsUnderWater(static_cast<const nn::math::VEC3*>(&m_BackupPosition));
    nn::math::VEC3 target;
    data->target.GetPosition(&target);
    bool isInWater = false;
    bool isSlowing = false;
    if (m_ActionFlags.Test(ACTION_FLAG_JUMP_IN_WATER)) {
        // in the water: the player comes up to the surface
        isSlowing = true;
        UpdateDiveWater();
        ssys::ma::ChaseScale(&m_Position.y, 1.0f, PLAYER_CONST_887940, FdInfo::UNIT_WORLD_SIZE_HALF_XF);
        if (m_Position.y >= 0.0f) {
            m_Position.y = 0.0f;
            DoAction(PlayerAction::SWIM_SLOW, NULL, false);
            return;
        }
        if (m_Position.y < FdInfo::UNIT_WORLD_SIZE_HALF_XF) {
            isInWater = true;
        } else {
            HumanFaceAnimControl* face = m_Model.GetFaceCtrl();
            if (face != NULL) {
                face->PlayAnimA(face->GetDefaultAnimIdA(), 2, false, 0.0f, 1.0f);
            }
        }
        if (TryStartSwimFastOrDive(false)) {
            return;
        }
    } else {
        if (wasUnderWater) {
            // under the water: the fall slows down
            UpdateDiveWater();
            ssys::ma::ChaseScale(&m_JumpSpeedY, 0.0f, PLAYER_CONST_88793C, FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.01f);
            PlayAnim(HumanAnimName::SWIM_WAIT_1, 0.0f, 1, 1.0f, 0, GetPlayerConst887C4C(),
                       GetPlayerConst887C50(), GetPlayerConst887C50(), 1);
            if (m_JumpSpeedY == 0.0f) {
                m_ActionFlags.On(ACTION_FLAG_JUMP_IN_WATER);
            }
            isInWater = true;
            isSlowing = true;
        } else {
            m_JumpSpeedY += gravity;
        }
        m_Position.y += m_JumpSpeedY;
        if (m_Position.y < 0.0f && TryStartSwimFastOrDive(false)) {
            return;
        }
    }
    if (isInWater) {
        // the player closes the eyes unless a diving mask, a space helmet, goggles or a snorkel mask protect them
        const SvPlayerOutfit* outfit = GetOutfitOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if (outfit == NULL ||
            (!outfit->GetHat()->IsDivingMaskOrSpaceHelmet() && !outfit->GetAccessory()->IsGogglesOrSnorkelMask())) {
            HumanFaceAnimControl* face = m_Model.GetFaceCtrl();
            if (face != NULL && face->GetAnimIdA() != HumanAnimName::MR_NAKU_2) {
                face->PlayAnimA(HumanAnimName::MR_NAKU_2, 2, false, 0.0f, 1.0f);
            }
        }
    }
    if (isSlowing) {
        ssys::ma::ChaseScale(&m_JumpSpeedXZ, 0.0f, 0.12f, FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.01f);
    }
    m_Position.x += nn::math::SinIdx(m_JumpAngle) * m_JumpSpeedXZ;
    m_Position.z += nn::math::CosIdx(m_JumpAngle) * m_JumpSpeedXZ;
    if (!IsUnderWater(static_cast<const nn::math::VEC3*>(&m_Position)) || wasUnderWater) {
        return;
    }
    // the player enters the water at the target
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_JumpSpeedXZ = 0.0f;
    }
    nn::math::VEC3 speed;
    CalcThrowSpeed(&speed, static_cast<const nn::math::VEC3*>(&m_Position),
                   static_cast<const nn::math::VEC3*>(&m_Position),
                   m_CurrentAction == PlayerAction::JUMP && data->isLong != 0 ? longFrames : frames, gravity);
    f32 speedY = gravity + speed.y;
    for (u32 i = 0; i < (m_CurrentAction == PlayerAction::JUMP && data->isLong != 0 ? longFrames : frames); i++) {
        speedY = gravity + speedY;
    }
    m_JumpSpeedY = speedY;
    m_BackupPosition.x = target.x;
    m_BackupPosition.z = target.z;
    m_Position.x = target.x;
    m_Position.z = target.z;
    StartDiveSplash();
    PlaySe(SE_ACT_SEA_DIVE_LAND, true);
}

// 0x0066866C
void AcPlayer::UpdateUnknown228()
{
    // empty (in the original too)
}

// 0x00668670
void AcPlayer::UpdateFallInHole()
{
    const ActionFallInHole* data = m_State.GetActionData<ActionFallInHole>();
    const s32 x = data->x;
    const s32 z = data->z;
    SvFgName tool(*GetHeldTool());
    const item::ParamKind kind = GetItemParamKind(&tool);
    // (these tools are held up while falling: PITFALL_FALL_2B)
    const bool isToolHeldUp = kind == item::PARAM_KIND_MEGAPHONE || kind == item::PARAM_KIND_WATERING_CAN ||
                              kind == item::PARAM_KIND_TOY_HAMMER;
    nn::math::VEC3 position;
    FdInfo::ToCenterWorld(&position, x, z);
    position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
    const u16 anim = m_Model.m_AnimIds[0];
    if (anim == HumanAnimName::PITFALL_FALL_3B || anim == HumanAnimName::PITFALL_FALL_3) {
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            SyncWithState(NULL, false, false);
            return;
        }
    } else if (anim == HumanAnimName::PITFALL_FALL_1) {
        if (m_Model.IsAnimFinished(0)) {
            if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
                PlaceHole(data->x, data->z);
            }
            m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
            if (isToolHeldUp) {
                PlayAnim(HumanAnimName::PITFALL_FALL_2B, 2.0f, 0, 1.0f, 0, 2.0f, 2.0f, 2.0f, 15);
            } else {
                PlayAnim(HumanAnimName::PITFALL_FALL_2, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
            }
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                NotifyFallToPitfall();
            }
            PlaySe(SE_ACT_HOLE_FALL_IN, true);
            if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
                if (GetGroundKind(x, z, FIELD_NAME_CURRENT) == GROUND_KIND_SAND) {
                    SeadParticle::Start(PARTICLE_CGU_FG_HOLESAND_IN, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
                } else {
                    SeadParticle::Start(PARTICLE_CGU_FG_HOLESOIL_IN, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
                }
            }
        }
    } else if (m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            DoAction(PlayerAction::IN_HOLE, NULL, false);
        } else if (SyncWithState(NULL, false, false)) {
            return;
        }
    }
    StepTo(&position);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
    }
}

// 0x00668940
void AcPlayer::UpdatePutawayHeldItemTalk()
{
    ActionPutawayHeldItemTalk* data = m_State.GetActionData<ActionPutawayHeldItemTalk>();
    if (m_Model.m_AnimIds[0] == HumanAnimName::TOOL_PUTAWAY_1) {
        if (m_Model.IsAnimFramePassed(18.0f, 0)) {
            PlaySe(SE_ACT_ITEM_CMN_PUT_OUT, false);
        }
        if (m_Model.IsAnimFramePassed(9.0f, 0)) {
            SetToolScale(0.0f);
            PlayNmlWaitAnim(9.0f);
            {
                u16& frameCount = m_Unknown5BA[3];
                frameCount = 9;
            }
            m_Model.PlayToolAnim(m_Outfit.GetHeldItem(), false, true, 9.0f, false, false, false);
        }
        return;
    }
    if (m_Model.IsAnimFramePassed(6.0f, 0) && data->isToolLight != 0 && m_Model.IsAnimFramePassed(6.0f, 0)) {
        PutToolLightEffect(m_Model.GetToolItem(), 1);
    }
    if (m_Unknown5BA[3] != 0) {
        // the tool grows back over PLAYER_CONST_887C08 frames
        const f32 frames = static_cast<f32>(PLAYER_CONST_887C08);
        f32 elapsed = static_cast<f32>(m_Unknown5BA[3]) - static_cast<f32>(PLAYER_CONST_887C04);
        if (elapsed > frames) {
            elapsed = frames;
        }
        f32 scale = (frames - elapsed) / frames;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        SetToolScale(scale);
        ToolBank::CountDown(&m_Unknown5BA[3]);
        return;
    }
    SetToolScale(1.0f);
    if (data->emoticon != 0) {
        if (data->isTalk == 1) {
            DoEmoticonAction(static_cast<EmoticonId>(data->emoticon), false, 0, 0, 0, 0, 2, 0);
        } else {
            DoEmoticonAction(static_cast<EmoticonId>(data->emoticon), true, 0, 0, 0, 0, 2, 0);
        }
    } else if (data->isTalk == 1) {
        DoAction(PlayerAction::TALK, NULL, false);
    } else {
        DoAction(PlayerAction::IDLE, NULL, false);
    }
}

// 0x00668BC4
void AcPlayer::UpdatePutawayHeldItem()
{
    const ActionPutawayHeldItem* data = m_State.GetActionData<ActionPutawayHeldItem>();
    if (IsRemoteActionDone()) {
        return;
    }
    // the tool shrinks over the first 9 frames
    const f32 frame = m_Model.GetAnimFrame(0);
    SetToolScale(frame >= 9.0f ? 0.0f : 1.0f - (frame + 1.0f) * (1.0f / 9.0f));
    if (m_Model.IsAnimFramePassed(9.0f, 0)) {
        PlaySe(SE_ACT_ITEM_CMN_PUT_IN, false);
        return;
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        return;
    }
    switch (data->next) {
    case ActionPutawayHeldItem::NEXT_JUMP: {
        nn::math::VEC3 target;
        data->position.GetPosition(&target);
        const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
        PlayerState* next = GetScratchState();
        ActionJump* jump = next->GetActionData<ActionJump>();
        jump->target.Set(target);
        jump->angle = static_cast<s16>(angle.value) >> 8;
        jump->isLong = FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f <
                       std::fabs(m_Position.y - FdInfo::GetHeightOrBgHeight(target, FIELD_NAME_CURRENT));
        DoAction(PlayerAction::JUMP, next, false);
        break;
    }
    case ActionPutawayHeldItem::NEXT_GO_SWIM: {
        nn::math::VEC3 target;
        data->position.GetPosition(&target);
        const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
        PlayerState* next = GetScratchState();
        ActionGoSwim* swim = next->GetActionData<ActionGoSwim>();
        swim->target.Set(target);
        swim->angle = static_cast<s16>(angle.value) >> 8;
        DoAction(PlayerAction::GO_SWIM, next, false);
        break;
    }
    case ActionPutawayHeldItem::NEXT_FTR_BED_LIEDOWN: {
        nn::math::VEC3 position;
        data->position.GetPositionOnUnit(&position);
        const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
        const bool isRightSide = data->isRightSide != 0;
        const u8 unknown7 = data->unknown7;
        PlayerState* next = GetScratchState();
        ActionFtrBedLiedown* liedown = next->GetActionData<ActionFtrBedLiedown>();
        liedown->position.Set(position);
        liedown->angle = static_cast<s16>(angle.value) >> 8;
        liedown->unknown5 = isRightSide;
        liedown->unknown6 = unknown7;
        DoAction(PlayerAction::FTR_BED_LIEDOWN, next, false);
        break;
    }
    case ActionPutawayHeldItem::NEXT_IDLE:
        StartIdle(8.0f);
        break;
    case ActionPutawayHeldItem::NEXT_BOAT_SIT_PREPARE:
        DoAction(PlayerAction::BOAT_SIT_PREPARE, NULL, false);
        break;
    default:
        DoAction(static_cast<PlayerAction::Name>(m_PreviousAction), NULL, false);
        break;
    }
}

// 0x00668F18
void AcPlayer::UpdateTransactionMail()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || m_Model.m_AnimIds[0] != HumanAnimName::MAIL_PASS_1) {
        return;
    }
    if (m_Model.IsAnimFramePassed(20.0f, 0)) {
        PlaySe(SE_ACT_ITEM_CMN_PUT_IN, false);
    }
    if (m_Model.IsAnimFinished(0)) {
        DoAction(PlayerAction::TALK, NULL, false);
    }
}

// 0x00668FA4
void AcPlayer::UpdateScoopCancel()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (m_Model.IsAnimFinished(0)) {
            StartIdleOrRetrieveTool(8.0f, false);
        }
        return;
    }
    if (IsRemoteActionDone()) {
        return;
    }
    ChasePosition(NULL, 0.2f);
    TurnToward(NULL);
    if (m_Model.IsAnimFinished(0)) {
        PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
    }
}

// 0x00669064
void AcPlayer::UpdateChairSitTurn()
{
    const ActionChairSitTurn* data = m_State.GetActionData<ActionChairSitTurn>();
    const bool isLeft = data->isLeft != 0;
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    s16 chairAngle = static_cast<s16>(angle.value);
    // the angle of the player when sitting
    const math::Angle16 sitAngle = {static_cast<u16>(isLeft ? angle.value - 0x4000 : angle.value + 0x4000)};
    if (m_Model.m_AnimIds[0] == HumanAnimName::CHAIR_SITDOWN_WAIT_1) {
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            SyncWithState(NULL, false, false);
        }
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(&chairAngle);
        ChasePosition(&position, 0.2f);
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlaySitWaitAnim(0.0f);
        m_Rotation.y = sitAngle;
        return;
    }
    if (data->isFgSitting == 1) {
        PlayerState* next = GetScratchState();
        next->GetActionData<ActionFixed>()->Set(10.0f);
        DoAction(PlayerAction::FG_SITTING, next, false);
    } else {
        PlayerState* next = GetScratchState();
        next->GetActionData<ActionFixed>()->Set(10.0f);
        DoAction(PlayerAction::FTR_CHAIR_SITTING, next, false);
    }
}

// (a nop entry that falls into UpdateSleep)
// 0x00669214
void AcPlayer::UpdateSwimSleep()
{
    UpdateSleep();
}

// 0x00669218
void AcPlayer::UpdateSleep()
{
    if (m_Unknown5BA[3] == 0) {
        nn::math::MTX34 matrix;
        m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_FEEL], false);
        if (m_SleepEffect.GetEmitterSet() != NULL) {
            m_SleepEffect.SetMatrixRT(&matrix);
        } else {
            SeadParticle::StartMatrix(&m_SleepEffect, PARTICLE_CG_NPC_SLEEP, &matrix, SeadParticle::GROUP_DEFAULT);
        }
    }
    ToolBank::CountDown(&m_Unknown5BA[3]);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    TurnToward(NULL);
    ChasePosition(NULL, 0.2f);
}

// (a nop entry that falls into UpdateExitConnectionWalk)
// 0x006692FC
void AcPlayer::UpdateExitConnectionWalkSlow()
{
    UpdateExitConnectionWalk();
}

// 0x00669300
void AcPlayer::UpdateExitConnectionWalk()
{
    const ActionExitConnectionWalk* data = m_State.GetActionData<ActionExitConnectionWalk>();
    const bool isOutdoor = data->isOutdoor != 0;
    const bool isKnock = !(data->isOwnHouseRoom != 0);
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    ToolBank::CountDown(&m_Unknown5BA[3]);
    if (static_cast<u32>(camera::GetUnknown100()) < m_ActionFrames) {
        EndAutoCampCamera();
    }
    if (isControlled && stage::GetCurrent() == stage::NAME_DOWNTOWN && stage::GetPrevious() == stage::NAME_VILLAGE &&
        !IsUnknown976400Busy()) {
        if (m_Unknown5BA[5] == 0) {
            g_PlayerWork.flags.flags1 |= UnknownAAEAD4::FLAG1_UNKNOWN_3;
        }
        ToolBank::CountDown(&m_Unknown5BA[5]);
    }
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_ENABLE_INDOOR_SE)) {
        BsIndoorDoorSE::PlayKnockAndOpen(static_cast<const nn::math::VEC3*>(&m_Position), isKnock, false);
    }
    if (m_Unknown5BA[3] != 0) {
        if (!isOutdoor) {
            m_Model.SetBrightness(0.0f);
            m_Brightness = 0.0f;
        }
    } else {
        ToolBank::CountDown(&m_Unknown5BA[4]);
        if (!isOutdoor) {
            if (m_Unknown5BA[4] != 0) {
                m_Model.SetBrightness(0.0f);
                m_Brightness = 0.0f;
            } else {
                m_EatLerp.Step();
                const f32 brightness = m_EatLerp.GetValue();
                m_Model.SetBrightness(Func1AC174(static_cast<const nn::math::VEC3*>(&m_Position)) * brightness);
                m_Brightness = brightness;
            }
        }
        nn::math::VEC3 target;
        data->position.GetPosition(&target);
        const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
        bool isArrived;
        if (m_CurrentAction == PlayerAction::EXIT_CONNECTION_RUN) {
            const f32 distance = std::sqrt(GetDistanceSquaredXZ(&m_Position, &target));
            m_Model.ChangeScale(1.0f, static_cast<u32>(distance / PLAYER_CONST_887D14 * 90.0f));
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                isArrived = WalkTo(&target, &angle, WALK_KIND_RUN, 0.0f, 0);
            } else {
                isArrived = WalkTo(&target, &angle, WALK_KIND_RUN_FAST, 0.0f, 0);
            }
        } else {
            isArrived = WalkTo(&target, &angle, WALK_KIND_DEFAULT, 0.0f, 0);
        }
        if (isArrived) {
            m_Position.x = target.x;
            m_Position.z = target.z;
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                if ((g_PlayerWork.flags.flags0 & UnknownAAEAD4::FLAG0_SHOCKED) != 0 && DoEmoticonAction(EMOTICON_SHOCKED, 1, 0, 0, 0, 0, 2, 0)) {
                    g_PlayerWork.flags.flags0 &= ~UnknownAAEAD4::FLAG0_SHOCKED;
                    return;
                }
                g_PlayerWork.flags.flags0 &= ~UnknownAAEAD4::FLAG0_SHOCKED;
                if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent()) && Func1502C0(this)) {
                    return;
                }
                StartIdleOrRetrieveTool(8.0f, false);
                return;
            }
            if (SyncWithState(NULL, false, false)) {
                return;
            }
        }
    }
    if (stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage::GetCurrent())) {
        m_Unknown85C = m_MapPositionF.y;
    }
}

// 0x0066972C
void AcPlayer::EndFtrBedLiedownPrepare(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00669730
void AcPlayer::EndBirthdayBlowout(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00669734
void AcPlayer::EndChangeTool(PlayerAction::Name next, PlayerState* state)
{
    const ActionChangeTool* data = m_State.GetActionData<ActionChangeTool>();
    SvFgNameWord tool(&data->item);
    if (TestAndClearFlagByte(m_ActionFlags, ACTION_FLAG_UNKNOWN_1)) {
        SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if (player != NULL) {
            SvFgNameWord item(&data->item);
            player->playerAppearance.playerOutfit.heldItem = item;
        }
    }
    if (TestAndClearFlagByte(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        SetToolScale(1.0f);
        m_Outfit.heldItem = tool;
        ApplyAppearance();
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        Func5C7230();
    }
    m_ActionFlags.Clear(ACTION_FLAG_IS_TOOL_LIGHT_PUT);
    m_ActionFlags.Clear(ACTION_FLAG_SANTA_SACK_EQUIPPED);
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_51);
    }
}

// 0x00669850
void AcPlayer::EndEatEventItem(PlayerAction::Name next, PlayerState* state)
{
    const PlayerActionEatItem* data = m_State.GetActionData<PlayerActionEatItem>();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && data->kind == PlayerActionEatItem::KIND_EVENT_ITEM) {
        EndCameraState();
        EndFanfares(-1);
    }
    m_ParticleCE4.Release();
}

// 0x00669898
void AcPlayer::EndHandtoolEat(PlayerAction::Name next, PlayerState* state)
{
    BitFlag96& flags = m_ActionFlags;
    if (TestAndClearFlagByte(flags, ACTION_FLAG_NEED_PROCESS)) {
        m_Outfit.heldItem = SvFgName::s_Empty;
        ApplyAppearance();
        SvPlayer* player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if (player != NULL) {
            player->playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
        }
    }
    flags.Clear(ACTION_FLAG_WALK_DONE);
    flags.Clear(ACTION_FLAG_UNKNOWN_83);
}

// 0x00669910
void AcPlayer::EndPickUpWait(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00669914
void AcPlayer::EndExitHole(PlayerAction::Name next, PlayerState* state)
{
    nn::math::VEC3 position;
    m_State.position.GetPosition(&position);
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, position);
    if (TestAndClearFlagByte(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        nn::math::VEC3 holePosition;
        m_State.position.GetPosition(&holePosition);
        s32 holeX;
        s32 holeZ;
        FdInfo::ToUnit(holeX, holeZ, holePosition);
        fgobj::FillHole(holeX, holeZ, static_cast<stage::Name>(m_State.stage));
    }
    StartPlaceActionAt(x, z);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        EndCameraState();
    }
}

// 0x006699B4
void AcPlayer::EndRodCaught(PlayerAction::Name next, PlayerState* state)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || next == PlayerAction::NET_CATCH_PUTAWAY) {
        return;
    }
    EndCameraState();
    EndFanfares(-1);
}

// 0x006699EC
void AcPlayer::EndRodCatchFall(PlayerAction::Name next, PlayerState* state)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (stage::GetCurrent() != stage::NAME_DOWNTOWN) {
        EndCameraState();
    }
    EndFanfares(0);
    RemoveMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_40);
}

// 0x00669A34
void AcPlayer::EndRodOut(PlayerAction::Name next, PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        RemoveMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_40);
    }
}

// 0x00669A50
void AcPlayer::EndRodWait(PlayerAction::Name next, PlayerState* state)
{
    m_Model.m_HeadCtrl.m_Timer = 0;
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_36);
}

// 0x00669A74
void AcPlayer::EndScoopReady(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00669A78
void AcPlayer::EndBeans(PlayerAction::Name next, PlayerState* state)
{
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
}

// 0x00669ACC
void AcPlayer::BeginAxeBreak(const PlayerState* state)
{
    PlayAnim(HumanAnimName::AXE_BROKE_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(),
               GetPlayerConst887C50(), 15);
}

// 0x00669B24
void AcPlayer::BeginAxeReady(const PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        nn::math::VEC3 position;
        GetPositionTo(position, m_Rotation.y, FdInfo::UNIT_WORLD_SIZE_HALF_XF, true);
        position.y = m_Position.y;
        SetupToolBody(&position, FdInfo::UNIT_WORLD_SIZE_HALF_XF * 0.8f, FdInfo::UNIT_WORLD_SIZE_XF);
        UpdateToolBody(NULL);
        m_AxeWork.nextAction = PlayerAction::AXE_MISS;
        const HumanAnimEntry* swing = Func770970(&g_HumanAnimTable, HumanAnimName::AXE_SWING_1);
        const f32 frames = swing->anim0.IsValid() ? swing->anim0.GetFrameSize() : 0.0f;
        m_Unknown5AC[5] = static_cast<u32>(frames * 0.7f);
        m_AxeWork.isAxeWorn = false;
        m_AxeWork.hitKind = 0;
        m_AxeWork.hitValue = 0;
        m_AxeWork.axe = *GetHeldItem();
        const u32 damage = GetAxeDamage(&m_AxeWork.axe);
        m_AxeWork.axe.UseBreakableAxe();
        m_AxeWork.isAxeWorn = damage != GetAxeDamage(&m_AxeWork.axe);
    }
    m_AxeWork.isHitGroup1000 = false;
    SwayFgAtPosition(&m_MapPositionF, true);
}

// 0x00669C64
void AcPlayer::BeginNetCatchPutaway(const PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartFanfareComplete(true, false);
    }
    const ActionNetCatchPutaway* data = m_State.GetActionData<ActionNetCatchPutaway>();
    SvFgNameWord item(&data->item);
    const item::Kind kind = item.GetKind();
    u16 anim;
    if (kind == item::KIND_INSECT || kind == item::KIND_FEATHER || kind == item::KIND_SNOW_CRYSTAL) {
        anim = HumanAnimName::NET_COMPLETE_1;
    } else if (kind == item::KIND_FISH) {
        anim = HumanAnimName::POLE_COMPLETE_1;
    } else {
        anim = HumanAnimName::NET_COMPLETE_1;
    }
    if (m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        if (m_Model.GetAnimPlayMode(0) == 1) {
            PlayAnim(HumanAnimName::SWIM_GET_WAIT_1, m_Model.GetAnimFrame(0), 1, 1.0f, 0, 2.0f,
                       GetPlayerConst887C50(), GetPlayerConst887C50(), 1);
        } else {
            PlayAnim(HumanAnimName::SWIM_GET_WAIT_1, 0.0f, 1, 1.0f, 0, 7.0f, GetPlayerConst887C50(),
                       GetPlayerConst887C50(), 1);
        }
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && data->unknown10 != 0) {
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, anim);
        const f32 frames = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
        PlayAnim(anim, frames - 1.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
        m_Rotation.y.value = 0;
    } else {
        PlayAnim(anim, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    }
    HoldRodFloat();
}

// 0x00669E88
void AcPlayer::BeginApproachDoor(const PlayerState* state)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const ActionApproachDoor* data = m_State.GetActionData<ActionApproachDoor>();
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    const f32 distance = std::sqrt(GetDistanceSquaredXZ(&m_Position, &position));
    m_Unknown5D8[2] = static_cast<u32>(distance / FdInfo::UNIT_WORLD_SIZE_XF * 50.0f * 0.5f) + 30;
}

// 0x00669F0C
void AcPlayer::BeginTalk(const PlayerState* state)
{
    ActionTalk* data = m_State.GetActionData<ActionTalk>();
    f32 frame = 8.0f;
    if (m_PreviousAction == PlayerAction::NET_SWING) {
        frame = 16.0f;
    }
    if (m_State.flags.Test(PlayerState::FLAG_UNKNOWN_9) && m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        data->position.Set(static_cast<const nn::math::VEC3&>(m_Position));
        data->isPositionSet = 0;
        {
            u16& frameCount = m_Unknown5AC[2];
            frameCount = 9;
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        UnknownAAEAD4& playerFlags = g_PlayerWork.flags;
        if ((playerFlags.flags0 & UnknownAAEAD4::FLAG0_UNKNOWN_0) != 0) {
            playerFlags.flags0 &= ~UnknownAAEAD4::FLAG0_UNKNOWN_0;
            return;
        }
        StopMove();
    }
    PlayNmlWaitAnim(frame);
}

// 0x00669FD0
void AcPlayer::BeginWaitNpc(const PlayerState* state)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    StopMove();
    const ActionWaitNpc* data = m_State.GetActionData<ActionWaitNpc>();
    if (data->unknown4 != 0) {
        const u32 anim = GetWalkAnim(0.0f, IsNetAction(m_CurrentAction));
        const f32 speed = GetWalkAnimSpeed(PLAYER_CONST_8878AC, false);
        PlayAnim(anim, 0.0f, 1, speed, 0, 8.0f, GetPlayerConst887C50(), GetPlayerConst887C50(), 0);
    } else {
        PlayNmlWaitAnim(8.0f);
    }
}

// 0x0066A0A8
void AcPlayer::BeginWait(const PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StopMove();
        PlayNmlWaitAnim(8.0f);
    }
}

// 0x0066A0E0
void AcPlayer::BeginDive(const PlayerState* state)
{
    m_Model.SetBrightness(0.0f);
    m_DiveStrokeFrame = 0;
    m_DiveSpotIndex = -1;
    m_IsDiveStroke = false;
    m_UnknownA92 = PLAYER_CONST_887A58;
    StartSwimLimitParticle();
}

// 0x0066A130
void AcPlayer::BeginFillHoleMain(const PlayerState* state)
{
    ActionFillHoleMain* data = m_State.GetActionData<ActionFillHoleMain>();
    const s32 x = data->x;
    const s32 z = data->z;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        data->isPattern = 0;
        const SvFgName* fg = GetCurrentFieldFg(x, z, 0);
        if (fg != NULL && fg->IsName(SvFgName::NAME_PATTERN)) {
            data->isPattern = 1;
        }
    }
    PlayAnim(HumanAnimName::HOLE_BURY_1, 0.0f, 0, 1.0f, 0, 2.0f, GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    const HumanAnimEntry* bury = Func770970(&g_HumanAnimTable, HumanAnimName::HOLE_BURY_1);
    m_Unknown5AC[5] = static_cast<u32>(bury->anim0.IsValid() ? bury->anim0.GetFrameSize() : 0.0f);
    if (data->isPattern != 0) {
        PlaySe(SE_ACT_FOOT_ERASE, true);
    } else {
        PlaySe(SE_ACT_HOLE_CLOSE, true);
    }
}

// 0x0066A264
void AcPlayer::BeginAtchPose(const PlayerState* state)
{
    PlayAnim(HumanAnimName::ATCH_POSE_1, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
}

// 0x0066A2A4
void AcPlayer::BeginThink(const PlayerState* state)
{
    PlayMenuThinkAnim(m_State.GetActionData<ActionFixed>()->Get());
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = PLAYER_CONST_887B60;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        camera::RevertUpwardTilt();
        {
            u16& frameCount = m_Unknown5B8;
            frameCount = 300;
        }
    }
}

// 0x0066A320
void AcPlayer::BeginNetSwing(const PlayerState* state)
{
    PlayAnim(HumanAnimName::NET_SWING_1, 0.0f, 0, 1.0f, 0, 2.0f, 5.0f, GetPlayerConst887C50(), 15);
    StopMove();
    SwayFgAtPosition(&m_MapPositionF, true);
    m_ActionFlags.Clear(ACTION_FLAG_NET_HIT_WATER);
}

// (a nop entry that falls into BeginPostOpen)
// 0x0066A39C
void AcPlayer::BeginPostOpen2(const PlayerState* state)
{
    BeginPostOpen(state);
}

// 0x0066A3A0
void AcPlayer::BeginPostOpen(const PlayerState* state)
{
    ActionPostOpen* data = m_State.GetActionData<ActionPostOpen>();
    const HumanAnimEntry* open = Func770970(&g_HumanAnimTable, HumanAnimName::POST_OPEN_1);
    const f32 frames = open->anim0.IsValid() ? open->anim0.GetFrameSize() : 0.0f;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        const f32 toolDuration = static_cast<f32>(PLAYER_CONST_887C50);
        const f32& toolMorphFrames = GetPlayerConst887C50();
        const f32 duration = static_cast<f32>(PLAYER_CONST_887C4C);
        PlayAnim(HumanAnimName::POST_OPEN_1, 0.0f, 0, 1.0f, 0, duration, toolDuration, toolMorphFrames, 15);
        data->isAnimDone = 0;
    } else if (data->isAnimDone != 0) {
        PlayAnim(HumanAnimName::POST_WAIT_1, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
    } else {
        PlayAnim(HumanAnimName::POST_OPEN_1, 0.0f, 0, 1.0f, 0, 4.0f, 4.0f, 4.0f, 15);
    }
    const u16 half = static_cast<u32>(frames * 0.5f);
    m_Unknown5AC[2] = half;
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = half;
    }
}

// 0x0066A4E0
void AcPlayer::BeginRodBegin(const PlayerState* state)
{
    const ActionRodBegin* data = m_State.GetActionData<ActionRodBegin>();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && stage::GetCurrent() != stage::NAME_DOWNTOWN) {
        StartCameraState12();
    }
    PlayAnim(HumanAnimName::POLE_SWING_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(),
               GetPlayerConst887C50(), 15);
    ToolBank* bank = m_Model.GetToolBank();
    if (bank != NULL) {
        nn::math::MTX34 hand;
        m_Model.GetBoneMatrix(&hand, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false);
        nn::math::VEC3 landing;
        data->position.GetPosition(&landing);
        const nn::math::VEC3 from(data->target[0] * 0.25f, data->target[1] * 0.25f, data->target[2] * 0.25f);
        bank->ThrowFloatToWater(this, &hand, &from, &landing);
    }
    SwayFgAtPosition(&m_MapPositionF, false);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
}

// 0x0066A68C
void AcPlayer::BeginScoopMiss(const PlayerState* state)
{
    PlayAnim(HumanAnimName::SCOOP_SUKA_1, 0.0f, 0, 1.0f, 0, 5.0f, GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    Func65234C();
}

// 0x0066A6E8
void AcPlayer::BeginDigHole(const PlayerState* state)
{
    const ActionDigHole* data = m_State.GetActionData<ActionDigHole>();
    const s32 x = data->x;
    const s32 z = data->z;
    PlayAnim(data->isStump != 0 ? HumanAnimName::SCOOP_STUMP_1 : HumanAnimName::SCOOP_DIG_1, 0.0f, 0, 1.0f, 0, 5.0f,
               PLAYER_CONST_887C50, PLAYER_CONST_887C50, 15);
    m_Unknown5AC[4] = 10;
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 10;
    }
    m_Unknown5AC[5] = 10;
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    m_ScoopPosition = GetUnitApproachPosition(&position, x, z, NULL);
    m_ScoopAngleX = GetUnitTiltAngle(&m_ScoopPosition, x, z);
    nn::math::VEC3 center;
    FdInfo::ToCenterWorldWithUnitOrBgHeight(&center, x, z);
    m_ScoopAngleY = CalcAngleY(&m_ScoopPosition, &center);
}

// 0x0066A81C
void AcPlayer::BeginSwimSlow(const PlayerState* state)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    SetRestStateFlags(true);
    const bool isSwimWait = m_Model.m_AnimIds[0] == HumanAnimName::SWIM_WAIT_1 ||
                            m_Model.m_AnimIds[0] == HumanAnimName::SWIM_GET_WAIT_1;
    const f32 frame = isSwimWait ? m_Model.GetAnimFrame(0) : 0.0f;
    const f32 morphFrames = (m_Model.m_AnimIds[0] == HumanAnimName::SWIM_UP_1 || isSwimWait) ?
                                2.0f :
                                static_cast<f32>(PLAYER_CONST_887C4C);
    PlayAnim(HumanAnimName::SWIM_WAIT_1, frame, 1, 1.0f, 0, morphFrames, morphFrames, morphFrames, 1);
}

// 0x0066A94C
void AcPlayer::BeginRaiseWateringCan(const PlayerState* state)
{
    ActionRaiseWateringCan* data = m_State.GetActionData<ActionRaiseWateringCan>();
    const SvFgName tool(*GetHeldTool());
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        PlaySitWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
    }
    if (IsGoldenTool(&tool)) {
        PlayAnim(HumanAnimName::JYORO_RAISE_SP_1, 0.0f, 0, 1.0f, 0, 10.0f, 10.0f, 10.0f, 15);
        PlaySe(SE_ACT_WATER_POT_POUR_LONG, false);
    } else {
        PlayAnim(HumanAnimName::JYORO_RAISE_1, 0.0f, 0, 1.0f, 0, 10.0f, 10.0f, 10.0f, 15);
        PlaySe(SE_ACT_WATER_POT_POUR, false);
    }
    m_WateringTarget.x = -1;
    m_WateringTarget.z = -1;
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (FindFgInFront(&m_WateringTarget.x, &m_WateringTarget.z, NULL, FdInfo::UNIT_WORLD_SIZE_ZF * 0.65f,
                      IsWateringTarget, 0x1555) &&
        (m_WateringTarget.x != m_MapPosition.x || m_WateringTarget.z != m_MapPosition.z)) {
        nn::math::VEC3 center;
        FdInfo::ToCenterWorld(&center, m_WateringTarget.x, m_WateringTarget.z);
        data->angle = CalcAngleY(&m_Position, &center);
    } else {
        data->angle = m_Rotation.y;
    }
    nn::math::VEC3 position;
    GetPositionTo(position, data->angle, FdInfo::UNIT_WORLD_SIZE_ZF * 0.95f, true);
    data->position.Set(position);
}

// 0x0066B554 (name is ours)
void AcPlayer::StartTalkAction()
{
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        DoAction(PlayerAction::SIT_TALK, NULL, false);
    } else if (m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        DoAction(PlayerAction::SWIM_TALK, NULL, false);
    } else {
        DoAction(PlayerAction::TALK, NULL, false);
    }
}

// 0x0066B598 (name is ours)
bool AcPlayer::StartFtrChairSitdown(const nn::math::VEC3* position, math::Angle16 angle, u8 side, u8 isStrc)
{
    PlayerState* state = GetScratchState();
    ActionFtrChairSitdown* data = state->GetActionData<ActionFtrChairSitdown>();
    data->position.Set(*position);
    data->angle = angle.value >> 8;
    data->side = side;
    data->isStrc = isStrc;
    nn::math::VEC3 seat;
    data->position.GetPosition(&seat);
    const math::Angle16 seatAngle = {static_cast<u16>(data->angle << 8)};
    nn::math::VEC3 front;
    Func64F96C(&front, &seat, seatAngle, s_Unknown94EF14, true);
    SetChairDistAt(&front);
    data->unknown7 = 0;
    if (IsTownState(7)) {
        u32 chance = 25;
        if (PlayerIsOwnSaveValid()) {
            const hha::FengShuiCounts* counts = hha::GetFengShuiCounts(4);
            chance = 75 - static_cast<u32>(static_cast<f32>(counts->counts[1] + counts->counts[2]) * 0.05f);
        }
        if (GetRandom(100) < chance) {
            data->unknown7 = 1;
        }
    }
    if (data->unknown7 != 0) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_15);
    } else {
        m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_15);
    }
    return DoAction(PlayerAction::FTR_CHAIR_SITDOWN, state, false);
}

// 0x0066B764 (name is ours)
bool AcPlayer::StartChangeOutfit(const ActionChangeOutfitItem* items, u32 itemNum, u8 isUncounted, u8 isAnimated,
                                 u8 isQuick)
{
    if (itemNum > 3) {
        itemNum = 3;
    }
    PlayerState* state = GetScratchState();
    ActionChangeOutfit* data = state->GetActionData<ActionChangeOutfit>();
    data->isCameraAngle = 1;
    data->itemNum = itemNum;
    data->isUncounted = isUncounted;
    data->isAnimated = isAnimated;
    data->isQuick = isQuick;
    for (u32 i = 0; i < itemNum; i++) {
        const u8 slot = items[i].slot;
        SvFgName item;
        item.SetWord(items[i].item.GetWord());
        std::memcpy(static_cast<void*>(&data->items[i]), &items[i], sizeof(ActionChangeOutfitItem));
        if (slot != SvPlayerOutfit::SLOT_HAT || !IsMiiMask(&item)) {
            continue;
        }
        SvPlayerAppearance* appearance = GetNetPlayerAppearance(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if (appearance == NULL) {
            continue;
        }
        const u32 mii = GetMiiMaskMii(&item);
        if (mii < 100) {
            SvPlayerUnk0* player = reinterpret_cast<SvPlayerUnk0*>(reinterpret_cast<uptr>(appearance) -
                                                                   offsetof(SvPlayerUnk0, playerAppearance));
            Func583784(&player->playerMii, mii);
        }
    }
    return DoAction(PlayerAction::CHANGE_OUTFIT, state, false);
}

namespace {

// a part of the outfit next that differs from current is added to items (at most three)
inline void AddChangedOutfitPart(AcPlayer::ActionChangeOutfitItem* items, u32* itemNum,
                                               const SvPlayerOutfit* next, const SvPlayerOutfit* current,
                                               const SvFgName* (SvPlayerOutfit::*get)() const, u8 slot)
{
    const SvFgName* nextItem = (next->*get)();
    if (!Func76BA20((current->*get)(), nextItem) && *itemNum < 3) {
        AcPlayer::ActionChangeOutfitItem* entry = &items[*itemNum];
        entry->item.SetWord((next->*get)()->GetWord());
        entry->slot = slot;
        (*itemNum)++;
    }
}

} // namespace

// 0x0066B890 (name is ours)
bool AcPlayer::StartChangeOutfitTo(const SvPlayerOutfit* outfit, u8 isUncounted, u8 isAnimated, u8 isQuick)
{
    const SvPlayer* player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return false;
    }
    const SvPlayerOutfit current = player->playerAppearance.playerOutfit;
    ActionChangeOutfitItem items[3];
    u32 itemNum = 0;
    AddChangedOutfitPart(items, &itemNum, outfit, &current, &SvPlayerOutfit::GetAccessory,
                         SvPlayerOutfit::SLOT_ACCESSORY);
    AddChangedOutfitPart(items, &itemNum, outfit, &current, &SvPlayerOutfit::GetHat, SvPlayerOutfit::SLOT_HAT);
    AddChangedOutfitPart(items, &itemNum, outfit, &current, &SvPlayerOutfit::GetTopWear,
                         SvPlayerOutfit::SLOT_TOP_WEAR);
    AddChangedOutfitPart(items, &itemNum, outfit, &current, &SvPlayerOutfit::GetUnderTopWear,
                         SvPlayerOutfit::SLOT_UNDER_TOP_WEAR);
    AddChangedOutfitPart(items, &itemNum, outfit, &current, &SvPlayerOutfit::GetBottomWear,
                         SvPlayerOutfit::SLOT_BOTTOM_WEAR);
    AddChangedOutfitPart(items, &itemNum, outfit, &current, &SvPlayerOutfit::GetSocks, SvPlayerOutfit::SLOT_SOCKS);
    AddChangedOutfitPart(items, &itemNum, outfit, &current, &SvPlayerOutfit::GetShoes, SvPlayerOutfit::SLOT_SHOES);
    return StartChangeOutfit(items, itemNum, isUncounted, isAnimated, isQuick);
}

// 0x0066B6F8 (name is ours)
bool AcPlayer::StartFtrChairStandup(const nn::math::VEC3* position, math::Angle16 angle, u8 side, u8 unknown6,
                                    u8 next)
{
    PlayerState* state = GetScratchState();
    ActionFtrChairStandup* data = state->GetActionData<ActionFtrChairStandup>();
    data->position.Set(*position);
    data->angle = angle.value >> 8;
    data->side = side;
    data->unknown6 = unknown6;
    data->next = next;
    data->unknown7 = m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_15);
    return DoAction(PlayerAction::FTR_CHAIR_STANDUP, state, false);
}

// 0x0066BF40 (name is ours)
void AcPlayer::StartSwimLimitParticle()
{
    if (m_SwimLimitEffect.GetEmitterSet() != NULL) {
        return;
    }
    nn::math::VEC3 position = m_Position;
    CalcPositionAtAngle(&position, &m_Position, m_Rotation.y, FdInfo::UNIT_WORLD_SIZE_HALF_XF * 0.4f);
    position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
    position.y = FdInfo::GetHeight95E93E(position, FIELD_NAME_CURRENT) + 0.01f;
    const f32 ratio = static_cast<f32>(PLAYER_CONST_887A58 - m_UnknownA92) / static_cast<f32>(PLAYER_CONST_887A58);
    const f32 interval = static_cast<f32>(PLAYER_CONST_887A60) +
                         ratio * static_cast<f32>(PLAYER_CONST_887A5C - PLAYER_CONST_887A60);
    const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
    if (SeadParticle::Start(&m_SwimLimitEffect, PARTICLE_CG_PLY_SWIMLIMIT, &position, &rotate, &VEC3_ONE, true,
                            SeadParticle::GROUP_DEFAULT)) {
        m_SwimLimitEffect.SetEmitInterval(interval * 0.05f);
    }
}

inline void AcPlayer::StartFtrChairStandupWait(u8 side, const nn::math::VEC3* position, math::Angle16 angle,
                                               u8 waitFrames)
{
    PlayerState* state = GetScratchState();
    ActionFtrChairStandupWait* data = state->GetActionData<ActionFtrChairStandupWait>();
    data->position.Set(*position);
    data->angle = angle.value >> 8;
    data->side = side;
    data->waitFrames = waitFrames;
    DoAction(PlayerAction::FTR_CHAIR_STANDUP_WAIT, state, false);
}

inline void AcPlayer::StartChairSitTurn(const nn::math::VEC3* position, math::Angle16 angle, u8 isLeft)
{
    PlayerState* state = GetScratchState();
    ActionChairSitTurn* data = state->GetActionData<ActionChairSitTurn>();
    data->position.Set(*position);
    data->angle = angle.value >> 8;
    data->isLeft = isLeft;
    data->isFgSitting = 0;
    DoAction(PlayerAction::CHAIR_SIT_TURN, state, false);
}

inline void AcPlayer::StartFtrChairSitFail(u8 waitFrames)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionFtrChairSitFail>()->waitFrames = waitFrames;
    DoAction(PlayerAction::FTR_CHAIR_SIT_FAIL, state, false);
}

// 0x0066C0AC (name is ours)
bool AcPlayer::StartFtrChairStandupByStick(u8 waitFrames, bool isStandupOnly)
{
    const u8 direction = m_Stamps[2].unknown10[1];
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_35)) {
        if (direction == 0) {
            m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_35);
        }
        return false;
    }
    if (direction == 0) {
        return false;
    }
    const nn::math::VEC3* position = &static_cast<const nn::math::VEC3&>(m_Position);
    const math::Angle16 angle = m_Rotation.y;
    if (direction == 1) {
        const s32 result = ftr::CheckStandupFrontEntry(this, position, angle);
        if (result == STANDUP_CHECK_OK) {
            StartFtrChairStandupWait(ActionFtrChairSitdown::SIDE_FRONT, position, angle, waitFrames);
            return true;
        }
        if (result == STANDUP_CHECK_BLOCKED && !isStandupOnly) {
            StartFtrChairSitFail(waitFrames);
        }
    } else if (direction == 2) {
        const s32 result = CheckStandupLeft(position, angle);
        if (result == STANDUP_CHECK_OK) {
            StartFtrChairStandupWait(ActionFtrChairSitdown::SIDE_LEFT, position, angle, waitFrames);
            return true;
        }
        if (result == STANDUP_CHECK_TURN) {
            if (!isStandupOnly) {
                StartChairSitTurn(position, angle, 0);
            }
        } else if (result == STANDUP_CHECK_BLOCKED && !isStandupOnly) {
            StartFtrChairSitFail(waitFrames);
        }
    } else if (direction == 4) {
        const s32 result = CheckStandupRight(position, angle);
        if (result == STANDUP_CHECK_OK) {
            StartFtrChairStandupWait(ActionFtrChairSitdown::SIDE_RIGHT, position, angle, waitFrames);
            return true;
        }
        if (result == STANDUP_CHECK_TURN) {
            if (!isStandupOnly) {
                StartChairSitTurn(position, angle, 1);
            }
        } else if (result == STANDUP_CHECK_BLOCKED && !isStandupOnly) {
            StartFtrChairSitFail(waitFrames);
        }
    }
    return false;
}

// 0x0066C640
void AcPlayer::UpdateAxeWait()
{
    const ActionAxeWait* data = m_State.GetActionData<ActionAxeWait>();
    const s32 x = static_cast<s8>(data->x);
    const s32 z = static_cast<s8>(data->z);
    SvFgNameWord axe(&data->item);
    const bool isAxeWorn = data->isAxeWorn;
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        TurnToward(NULL);
        return;
    }
    if (m_Unknown844 < 0) {
        StartIdleOrRetrieveTool(8.0f, false);
        return;
    }
    if (!m_Model.IsAnimFramePassed(0.0f, 0)) {
        return;
    }
    const u8 placeType = data->placeType;
    switch (fgobj::GetPlaceRequestState(m_Unknown844)) {
    case fgobj::PlaceRequest::STATE_IN_PROGRESS:
        break;
    case fgobj::PlaceRequest::STATE_SUCCESS:
        switch (placeType) {
        case fgobj::PLACE_TYPE_CUT_TREE: {
            PlayerState* state = GetScratchState();
            ActionAxeHit* hit = state->GetActionData<ActionAxeHit>();
            hit->x = x;
            hit->z = z;
            hit->hasBees = false;
            hit->item = axe.GetWord();
            hit->isAxeWorn = isAxeWorn;
            DoAction(PlayerAction::AXE_HIT, state, false);
            break;
        }
        case fgobj::PLACE_TYPE_CUT_TREE_BEES: {
            PlayerState* state = GetScratchState();
            ActionAxeHit* hit = state->GetActionData<ActionAxeHit>();
            hit->x = x;
            hit->z = z;
            hit->hasBees = true;
            hit->item = axe.GetWord();
            hit->isAxeWorn = isAxeWorn;
            DoAction(PlayerAction::AXE_HIT, state, false);
            break;
        }
        case fgobj::PLACE_TYPE_HIT_ITEM: {
            const SvFgName* fg = GetCurrentFieldFg(x, z, 0);
            const bool isTarget = fg != NULL && IsAxeTarget(fg);
            if (axe.IsWornOutAxe()) {
                PlayerState* state = GetScratchState();
                ActionAxeBreak* broken = state->GetActionData<ActionAxeBreak>();
                broken->x = x;
                broken->z = z;
                DoAction(PlayerAction::AXE_BREAK, state, false);
            } else {
                StartAxeBounce(x, z, isTarget, isTarget ? axe : SvFgName::s_Empty, isTarget ? isAxeWorn : false,
                               false, false);
            }
            break;
        }
        case fgobj::PLACE_TYPE_HIT_COIN_STONE:
        case fgobj::PLACE_TYPE_BREAK_ROCK:
            StartAxeBounce(x, z, true, SvFgName::s_Empty, false, placeType == fgobj::PLACE_TYPE_BREAK_ROCK, true);
            break;
        }
        break;
    case fgobj::PlaceRequest::STATE_FAIL:
        StartAxeBounce(x, z, false, SvFgName::s_Empty, false, false, false);
        break;
    default:
        StartIdleOrRetrieveTool(8.0f, false);
        break;
    }
}

// 0x0066C988
void AcPlayer::UpdateBlowDandelion2()
{
    const u32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && anim != HumanAnimName::HANDTOOL_FLY_1) {
        return;
    }
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING) && m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
        ftr::UpdateSitChair(this);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    if (m_Model.IsAnimFramePassed(21.0f, slot)) {
        ToolBank* bank = m_Model.GetToolBank();
        if (bank != NULL) {
            bank->SetWindmillTargetSpeed(1.0f);
        }
        SwayFgAtPosition(&m_MapPositionF, true);
    }
    if (!m_Model.IsAnimFinished(slot)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartRest(6.0f);
        Func4DF194(45);
    } else {
        PlayWaitAnim(6.0f);
    }
}

// 0x0066CAFC
void AcPlayer::UpdateFtrChairSitdown()
{
    const ActionFtrChairSitdown* data = m_State.GetActionData<ActionFtrChairSitdown>();
    const bool isSittingStrc = m_State.flags2.Test(PlayerState::FLAG2_SITTING_STRC);
    const bool isUnknown7 = data->unknown7 != 0;
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, m_SitdownAnimId);
    const f32 endFrame = (entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f) - 9.0f;
    if (m_Model.m_AnimIds[0] == HumanAnimName::CHAIR_SITDOWN_WAIT_1) {
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            SyncWithState(NULL, false, false);
        }
        return;
    }
    math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    if (data->side >= ActionFtrChairSitdown::SIDE_NUM || data->side == ActionFtrChairSitdown::SIDE_FRONT) {
        angle.value += 0x8000;
    } else if (data->side == ActionFtrChairSitdown::SIDE_LEFT) {
        angle.value += 0x4000;
    } else {
        angle.value += -0x4000;
    }
    nn::math::VEC3 seat;
    data->position.GetPosition(&seat);
    nn::math::VEC3 target;
    const math::Angle16 seatAngle = {static_cast<u16>(data->angle << 8)};
    Func64F96C(&target, &seat, seatAngle, s_Unknown94EF14, true);
    if (m_Model.GetAnimFrame(0) >= 2.0f) {
        if (!isSittingStrc) {
            Func64F96C(&target, &target, angle, GetSitdownOffset(), true);
        }
        StepTo(&target);
        const math::Angle16 rotation = {static_cast<u16>(data->angle << 8)};
        StepRotationYTo(rotation);
    }
    if (m_Model.IsAnimFramePassed(endFrame, 0)) {
        nn::math::VEC3 seat2;
        data->position.GetPosition(&seat2);
        nn::math::VEC3 front;
        const math::Angle16 frontAngle = {static_cast<u16>(data->angle << 8)};
        Func64F96C(&front, &seat2, frontAngle, s_Unknown94EF14, true);
        BsFtrMgr::Func691D34(&front, isUnknown7, m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED));
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayerState* next = GetScratchState();
        next->GetActionData<ActionFixed>()->Set(0.0f);
        DoAction(PlayerAction::FTR_CHAIR_SITTING, next, false);
    } else {
        PlaySitWaitAnim(0.0f);
        m_Position.x = target.x;
        m_Position.y = target.y;
        m_Position.z = target.z;
        m_Rotation.y = angle;
    }
}

// 0x0066CDA0
void AcPlayer::UpdateFtrChairStandup()
{
    const ActionFtrChairStandup* data = m_State.GetActionData<ActionFtrChairStandup>();
    const bool isUnknown7 = data->unknown7 != 0;
    const bool isSittingStrc = m_State.flags2.Test(PlayerState::FLAG2_SITTING_STRC);
    u32 side = data->side;
    const u8 next = data->next;
    if (side >= ActionFtrChairSitdown::SIDE_NUM) {
        side = ActionFtrChairSitdown::SIDE_FRONT;
    }
    const bool isUnknown6Zero = data->unknown6 == 0;
    const bool isUnknown6One = data->unknown6 == 1;
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::CHAIR_STANDUP_F_1);
    const f32 landFrame = (entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f) - 10.0f;
    const f32 endFrame = landFrame - 2.0f;
    if ((m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_3) || m_Model.m_AnimIds[0] == HumanAnimName::PITFALL_FALL_2B ||
         m_Model.m_AnimIds[0] == HumanAnimName::PITFALL_FALL_2) &&
        !m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        SyncWithState(NULL, false, false);
        return;
    }
    if (side == ActionFtrChairSitdown::SIDE_FRONT || m_Model.m_AnimIds[0] != HumanAnimName::CHAIR_STANDUP_F_1) {
        const math::Angle16 seatAngle = {static_cast<u16>(data->angle << 8)};
        StepRotationYTo(seatAngle);
    }
    // the player stands up to the front of the seat, or to its left or right side
    u16 turn;
    if (data->side >= ActionFtrChairSitdown::SIDE_NUM || data->side == ActionFtrChairSitdown::SIDE_FRONT) {
        turn = 0;
    } else if (data->side == ActionFtrChairSitdown::SIDE_LEFT) {
        turn = 0x4000;
    } else {
        turn = -0x4000;
    }
    math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    angle.value += turn;
    nn::math::VEC3 seat;
    data->position.GetPositionOnUnit(&seat);
    if (!isSittingStrc) {
        const f32 offset = -GetSitdownOffset();
        const math::Angle16 seatAngle = {static_cast<u16>(data->angle << 8)};
        nn::math::VEC3 unit;
        data->position.GetPositionOnUnit(&unit);
        Func64F96C(&seat, &unit, seatAngle, offset, true);
    }
    nn::math::VEC3 target;
    Func64F96C(&target, &seat, angle, s_Unknown94EF14, true);
    target.y = FdInfo::GetHeightOrBgHeight(target, FIELD_NAME_CURRENT);
    if (isSittingStrc) {
        nn::math::VEC3 stand;
        data->position2.GetPositionOnUnit(&stand);
        target = stand;
        target.y = FdInfo::GetHeightOrBgHeight(target, FIELD_NAME_CURRENT);
    }
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, target);
    if (m_Model.m_AnimIds[0] != HumanAnimName::CHAIR_STANDUP_F_1) {
        if (m_Model.GetAnimFrame(0) >= 2.0f) {
            nn::math::VEC3 step = seat;
            if (!isSittingStrc) {
                Func64F96C(&step, &seat, angle, GetSitdownOffset(), true);
            }
            StepTo(&step);
        }
    }
    if (m_Model.m_AnimIds[0] == HumanAnimName::CHAIR_STANDUP_F_1) {
        m_State.chairDist = 0;
        m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            switch (m_ToolFunctor.m_HitGroup) {
            case 0:
                UpdateToolBody(&target);
                break;
            case ToolFunctor::GROUP_40:
                if (m_Model.IsAnimFramePassed(8.0f, 0)) {
                    BsSnowBallMgr::Func225F08Entry(m_ToolFunctor.m_HitValue);
                }
                break;
            }
        }
        if (m_Model.GetAnimFrame(0) >= 2.0f) {
            if (side != ActionFtrChairSitdown::SIDE_FRONT && !stage::IsCampingCar(stage::GetCurrent())) {
                FdInfo::ToCenterWorld(&target, target);
            }
            StepTo(&target);
        }
        if (m_Model.IsAnimFramePassed(0.0f, 0)) {
            BsFtrMgr::Func692088(&static_cast<const nn::math::VEC3&>(m_Position), isUnknown7,
                                 m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED));
        }
        if (isUnknown6Zero) {
            if (m_Model.IsAnimFramePassed(endFrame, 0)) {
                if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                    StartFallInHole(x, z, true);
                    return;
                }
                SvFgName tool = *GetHeldTool();
                const item::ParamKind kind = GetItemParamKind(&tool);
                const u32 anim = kind == item::PARAM_KIND_MEGAPHONE || kind == item::PARAM_KIND_WATERING_CAN ||
                                         kind == item::PARAM_KIND_TOY_HAMMER
                                     ? HumanAnimName::PITFALL_FALL_2B
                                     : HumanAnimName::PITFALL_FALL_2;
                PlayAnim(anim, 2.0f, 1, 0.0f, 0, 0.0f, 0.0f, 0.0f, 15);
                m_Position = target;
                m_Rotation.y = angle;
                return;
            }
        } else if (m_Model.IsAnimFramePassed(landFrame, 0)) {
            PlayLandSoundAt(255);
        }
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_Model.m_AnimIds[0] != HumanAnimName::CHAIR_STANDUP_F_1) {
        // the side turn is done: the player stands up to the front
        ClearRootRotation();
        m_Rotation.x.value = 0;
        m_Rotation.y = angle;
        m_Rotation.z.value = 0;
        PlayAnim(HumanAnimName::CHAIR_STANDUP_F_1, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
        const HumanAnimEntry* standup = Func770970(&g_HumanAnimTable, HumanAnimName::CHAIR_STANDUP_F_1);
        const u16 frames = static_cast<u16>((standup->anim0.IsValid() ? standup->anim0.GetFrameSize() : 0.0f) - 1.0f);
        m_Unknown5AC[2] = static_cast<u16>(static_cast<f32>(frames) - 9.0f);
        if (m_Model.IsAnimFramePassed(0.0f, 0)) {
            BsFtrMgr::Func692088(&static_cast<const nn::math::VEC3&>(m_Position), isUnknown7,
                                 m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED));
        }
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayNmlWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        m_Position = target;
        m_Rotation.y = angle;
        return;
    }
    if (next == 0) {
        DoAction(PlayerAction::TALK, NULL, false);
    } else if (next == 2) {
        DoAction(PlayerAction::UNKNOWN_12, NULL, false);
    } else if (isUnknown6One) {
        StartFallInHole(x, z, true);
    } else {
        StartIdleOrRetrieveTool(8.0f, false);
    }
}

// 0x0066D44C
void AcPlayer::UpdateChangeOutfit()
{
    const ActionChangeOutfit* data = m_State.GetActionData<ActionChangeOutfit>();
    const u32 endMode = data->endMode;
    const bool isUncounted = data->isUncounted;
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Model.m_AnimIds[0] != HumanAnimName::MENU_CHANGE_1) {
        return;
    }
    if (!data->isAnimated) {
        EndByMode(endMode, 8.0f);
        return;
    }
    if (m_Model.IsAnimFramePassed(0.0f, 0) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        nn::math::MTX34 matrix;
        if (m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_ROOT], false)) {
            SeadParticle::StartMatrix(PARTICLE_CG_CHG_KIRA, &matrix, SeadParticle::GROUP_DEFAULT);
        }
    }
    if (m_Model.IsAnimFramePassed(19.0f, 0) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        PutChangeEffect();
    }
    if (m_Model.IsAnimFramePassed(PLAYER_CONST_887C2C, 0) && data->isAnimated) {
        PlayChangeOutfitSe(this, data);
    }
    if (m_Model.IsAnimFramePassed(data->isQuick ? 0.0f : PLAYER_CONST_887C30, 0)) {
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        ApplyAppearance();
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_51);
        }
    }
    if (isUncounted || endMode != END_MODE_THINK) {
        if (m_Model.GetAnimFrame(0) >= static_cast<f32>(PLAYER_CONST_887C58)) {
            EndByMode(endMode, static_cast<f32>(PLAYER_CONST_887C5C));
        }
    } else if (m_Model.IsAnimFinished(0)) {
        EndByMode(endMode, 8.0f);
    }
}

// 0x0066D738
void AcPlayer::UpdateGoSwim()
{
    nn::math::VEC3 target;
    m_State.GetActionData<ActionGoSwim>()->target.GetPosition(&target);
    target.y = FdInfo::GetHeight(target, FIELD_NAME_CURRENT);
    if (m_SplashEffect.GetEmitterSet() == NULL && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23) &&
        m_Model.IsAnimFramePassed(static_cast<f32>(PLAYER_CONST_8879BC), 0)) {
        nn::math::VEC3 position = static_cast<const nn::math::VEC3&>(m_Position);
        position.y = FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT);
        const math::Angle16Vec3 rotate = {{0}, {m_Rotation.y.value}, {0}};
        SeadParticle::Start(&m_SplashEffect, PARTICLE_CG_PLY_SWIM_IN, &position, &rotate, &VEC3_ONE, true,
                            SeadParticle::GROUP_DEFAULT);
        m_SplashEffect.SetPtclCallback(SplashLandCallback, -1);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_17);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_18);
    }
    MoveHeightTo(target.y);
    if (m_Unknown5AC[2] != 0) {
        // still on the way to the water
        if (StepTo(&target)) {
            m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
        }
    } else {
        ssys::ma::ChaseScale(&m_GoSwimSpeed, 0.2f, 0.1f, FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.05f);
        m_Position.x += nn::math::SinIdx(m_GoSwimAngle) * m_GoSwimSpeed;
        m_Position.z += nn::math::CosIdx(m_GoSwimAngle) * m_GoSwimSpeed;
        if (m_Stamps[2].unknown10[3] != 0 && m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_A)) {
            PlayerState* state = GetScratchState();
            ActionSwimFast* swimData = state->GetActionData<ActionSwimFast>();
            swimData->unknown0 = 2;
            swimData->frame.Set(1.0f);
            DoAction(PlayerAction::SWIM_FAST, state, false);
            return;
        }
    }
    const math::Angle16 angle = {m_GoSwimAngle};
    StepRotationYTo(angle);
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_Speed = m_GoSwimSpeed;
        DoAction(PlayerAction::SWIM_SLOW, NULL, false);
    } else {
        PlayAnim(HumanAnimName::SWIM_WAIT_1, 0.0f, 1, 1.0f, 0, 16.0f, 16.0f, 16.0f, 1);
    }
}

// 0x0066DA04
void AcPlayer::UpdateDrink()
{
    const u32 arm = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[arm];
    const bool isLast = m_State.GetActionData<ActionDrink>()->isLast != 0;
    const SvFgName item(*m_Outfit.GetHeldItem());
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && anim != HumanAnimName::TAKEOUT_DRINK_1 &&
        anim != HumanAnimName::TAKEOUT_DRINK_2) {
        return;
    }
    if (GetHeldTool()->GetKind() != item::KIND_COFFEE && !isLast && m_Model.IsAnimFramePassed(30.0f, arm)) {
        PlaySe(SE_ACT_SODA_POP, false);
    }
    const f32 frame = m_Model.GetAnimFrame(arm);
    if (isLast) {
        // the drink shrinks away
        if (frame >= 56.0f) {
            m_Model.SetToolScaleFactor(CalcClampedRatio(frame, 66.0f, 56.0f));
        }
    } else if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && frame >= 40.0f) {
        if (TryInterruptByInput(false)) {
            return;
        }
    }
    if (!m_Model.IsAnimFinished(arm)) {
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayWaitAnim(18.0f);
        return;
    }
    // a sparkling soda outdoors in summer is refreshing
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) && item.GetKind() == item::KIND_SPARKLING_SODA &&
        time::GetCurrentSeason() == time::SEASON_SUMMER) {
        DoEmoticonAction(EMOTICON_HAPPINESS, 1, 0, 0, 0, 0, 2, 0);
    } else {
        StartRest(18.0f);
    }
}

// 0x0066DC60
void AcPlayer::UpdateJellyStingEnd()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    const u32 arm = m_Model.IsArmAnimPlaying();
    if (m_Model.GetAnimPlayMode(0) != g3d::FrameController::PLAY_MODE_ONETIME || !m_Model.IsAnimFinished(arm)) {
        return;
    }
    PlayAnim(HumanAnimName::SWIM_WAIT_1, 0.0f, 1, 1.0f, 0, 7.0f, 7.0f, 7.0f, 1);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        DoAction(PlayerAction::SWIM_SLOW, NULL, false);
    }
}

// 0x0066DD48
void AcPlayer::UpdateLeaveWater()
{
    if (IsRemoteActionDone()) {
        return;
    }
    const ActionLeaveWater* data = m_State.GetActionData<ActionLeaveWater>();
    nn::math::VEC3 target;
    data->target.GetPosition(&target);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    if (WalkTo(&target, &angle, WALK_KIND_SLOW, 0.0f, WALK_FLAG_UNKNOWN_0)) {
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
            return;
        }
        if (stage::GetCurrent() == stage::NAME_LOBBY_ISLAND || GetRandom(10) < 5) {
            StartIdleOrRetrieveTool(8.0f, false);
            return;
        }
        // out of the water the player may sneeze or shiver
        const time::Season season = time::GetCurrentSeason();
        const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
        EmoticonId emoticon;
        switch (season) {
        case time::SEASON_SPRING:
        case time::SEASON_AUTUMN:
            emoticon = (date->hour >= 6 && date->hour < 19) ? EMOTICON_SNEEZING : EMOTICON_FEARFUL;
            break;
        case time::SEASON_SUMMER:
            StartIdleOrRetrieveTool(8.0f, false);
            return;
        default:
            emoticon = EMOTICON_FEARFUL;
            break;
        }
        DoEmoticonAction(emoticon, 1, 0, 0, 0, 0, 2, 0);
        return;
    }

    // 0x0094EF40 (guard 0x0094EF3C)
    static const f32 s_NearDistance = FdInfo::UNIT_WORLD_SIZE_ZF * 1.2f;
    if (std::sqrt(GetDistanceSquaredXZ(&m_Position, &target)) < s_NearDistance) {
        m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    }
    if (m_LeaveWaterSplash.GetEmitterSet() == NULL &&
        g_LeaveWaterSplashDistance > std::sqrt(GetDistanceSquaredXZ(&m_Position, &target))) {
        nn::math::VEC3 position = static_cast<const nn::math::VEC3&>(m_Position);
        position.y = FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT);
        const math::Angle16Vec3 rotate = {{0}, {m_Rotation.y.value}, {0}};
        SeadParticle::Start(&m_LeaveWaterSplash, PARTICLE_CG_PLY_SWIM_OUT, &position, &rotate, &VEC3_ONE, true,
                            SeadParticle::GROUP_DEFAULT);
        m_LeaveWaterSplash.SetPtclCallback(SplashLandCallback, -1);
    }

    // the player rises from the water towards the land
    // 0x0094EF4C (guard 0x0094EF48)
    static const f32 s_LandHeight = FdInfo::UNIT_WORLD_SIZE_XF;
    // 0x0094EF50 (guard 0x0094EF44)
    static const f32 s_MaxRiseDistance = FdInfo::UNIT_WORLD_SIZE_XF * 1.6f;
    const f32 distance = std::sqrt(GetDistanceSquaredXZ(&m_Position, &target));
    f32 riseDistance = static_cast<f32>(PLAYER_CONST_887944) - FdInfo::UNIT_WORLD_SIZE_HALF_XF;
    if (riseDistance > s_MaxRiseDistance) {
        riseDistance = s_MaxRiseDistance;
    }
    if (distance < FdInfo::UNIT_WORLD_SIZE_HALF_XF) {
        m_Position.y = s_LandHeight;
    } else if (riseDistance + FdInfo::UNIT_WORLD_SIZE_HALF_XF <= distance) {
        m_Position.y = 0.0f;
    } else {
        m_Position.y = (1.0f - (distance - FdInfo::UNIT_WORLD_SIZE_HALF_XF) / riseDistance) * s_LandHeight;
    }
}

// 0x0066E15C
void AcPlayer::UpdateMegaphoneFail()
{
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_30);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    const ActionMegaphoneFail* data = m_State.GetActionData<ActionMegaphoneFail>();
    switch (data->reason) {
    case ActionMegaphoneFail::REASON_FEEDBACK:
        HoldSoundUnlessFinalizing(SE_ACT_MEGAPHONE_NOISE, true);
        break;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const u32 unknown8 = stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent()) ? 2 : 0;
    if (m_Unknown5BA[3] != 0) {
        m_Unknown5BA[3] = m_Unknown5BA[3] >= 1 ? m_Unknown5BA[3] - 1 : 0;
    }
    switch (data->reason) {
    case ActionMegaphoneFail::REASON_WIRELESS:
        if (m_Unknown5BA[3] == 0) {
            StartAnnouncement(ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_MEGAPHONE_WIRELESS, HumanAnimName::MEGAPHONE_CANCEL_1,
                              1, &SvFgName::s_Empty, 20, 0, unknown8, 1, 0);
        }
        return;
    case ActionMegaphoneFail::REASON_FEEDBACK:
        if (m_Unknown5BA[3] == 0) {
            StartAnnouncement(ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_MEGAPHONE_FEEDBACK, HumanAnimName::MEGAPHONE_CANCEL_1,
                              1, &SvFgName::s_Empty, 20, 0, unknown8, 1, 0);
        }
        return;
    case ActionMegaphoneFail::REASON_MAIN_STREET:
        if (m_Unknown5BA[3] == 0) {
            StartAnnouncement(ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_MEGAPHONE_MAIN_STREET, HumanAnimName::NML_WAIT_1,
                              1, &SvFgName::s_Empty, 20, 0, unknown8, 1, 0);
        }
        return;
    }

    // the speech recognition listens
    const f32 frame = m_Model.GetAnimFrame(0);
    const s32 result = GetMicAsrResultIfActive();
    if (result != -1) {
        // a word was recognized: the message for it (BsNpcMgr), else nothing happens
        m_MegaphoneVoice.Release();
        if (BsNpcMgr::s_pInstance != NULL) {
            const u32 message = BsNpcMgr::s_pInstance->Func698894(result);
            if (message != static_cast<u32>(-1)) {
                const u16 anim = (message == SYS_PLAYER_MEGAPHONE_WIRELESS || message == SYS_PLAYER_MEGAPHONE_FEEDBACK)
                                     ? HumanAnimName::MEGAPHONE_CANCEL_1
                                     : HumanAnimName::NML_WAIT_1;
                StartAnnouncement(ANNOUNCEMENT_FILE_SYS_PLAYER, message, anim, 1, &SvFgName::s_Empty, 20, 0, unknown8, 1,
                                  0);
                return;
            }
        }
        StartIdleOrRetrieveTool(PLAYER_CONST_887AB8, false);
        return;
    }
    if (GetMicAsrProgressIfActive() == 1) {
        // a voice is heard
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
        PlayAnim(HumanAnimName::MEGAPHONE_TALK_1, frame, 1, 1.0f, 0, 6.0f, 6.0f, 6.0f, 1);
        HoldSoundUnlessFinalizing(SE_ACT_MEGAPHONE_SPEAKING, true);
        nn::math::MTX34 matrix;
        if (m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false)) {
            if (m_MegaphoneVoice.GetEmitterSet() != NULL) {
                m_MegaphoneVoice.SetMatrixRT(&matrix);
            } else {
                SeadParticle::StartMatrix(&m_MegaphoneVoice, PARTICLE_CGU_ITM_MEGAPHONEVOICE, &matrix,
                                          SeadParticle::GROUP_DEFAULT);
            }
        }
        m_ActionFlags.On(ACTION_FLAG_MEGAPHONE_VOICE);
        return;
    }
    m_MegaphoneVoice.Release();
    PlayAnim(HumanAnimName::MEGAPHONE_POSE_WAIT_1, frame, 1, 1.0f, 0, 6.0f, 6.0f, 6.0f, 1);
    if (m_Stamps[2].unknown10[3] != 0 && !m_Stamps[2].stamp.unknownF.Test(Stamp::INPUT_A)) {
        StartIdleOrRetrieveTool(PLAYER_CONST_887AB8, false);
    }
}

// 0x0066E534
void AcPlayer::UpdateSlingshotEnd()
{
    // the slingshot aims away from the camera
    ChaseRotationY(static_cast<s16>(0x8000), PLAYER_CONST_887AA8, 0x2800, 0x80);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Model.IsAnimFramePassed(2.0f, 0)) {
        ShootSlingshot();
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        DoAction(PlayerAction::SLINGSHOT_SHOOT_WAIT, NULL, false);
    } else {
        PlayAnim(HumanAnimName::SLING_SHOOT_WAIT_1, 0.0f, 1, 1.0f, 0, 4.0f, GetPlayerConst887C50(),
                   GetPlayerConst887C50(), 1);
    }
}

// 0x0066E648
void AcPlayer::UpdateSlingshotShoot()
{
    ChaseRotationY(static_cast<s16>(0x8000), PLAYER_CONST_887AA8, 0x2800, 0x80);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        return;
    }
    if (m_Stamps[2].unknown10[3] != 0 && !m_Stamps[2].stamp.unknownF.Test(Stamp::INPUT_A)) {
        DoAction(PlayerAction::SLINGSHOT_END, NULL, false);
    }
}

// 0x0066E6D0
void AcPlayer::UpdateBeginFallInHole()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        TurnToward(NULL);
        return;
    }
    const ActionFallInHole* data = m_State.GetActionData<ActionFallInHole>();
    const s32 z = data->z;
    const s32 x = data->x;
    if (m_Unknown844 >= 0) {
        switch (fgobj::GetPlaceRequestState(m_Unknown844)) {
        case fgobj::PlaceRequest::STATE_IN_PROGRESS:
            return;
        case fgobj::PlaceRequest::STATE_SUCCESS:
            StartFallInHole(x, z, false);
            return;
        case fgobj::PlaceRequest::STATE_FAIL:
            if (RecoverToNearbyUnit(true)) {
                return;
            }
            break;
        default:
            break;
        }
    }
    StartIdleOrRetrieveTool(8.0f, false);
}

// 0x0066E7AC
void AcPlayer::UpdatePullMain()
{
    const ActionPullMain* data = m_State.GetActionData<ActionPullMain>();
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (m_Model.GetAnimFrame(0) > 21.0f && TryInterruptByInput(false)) {
            return;
        }
    } else {
        StepTo(&position);
        TurnToward(NULL);
    }
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            StartIdleOrRetrieveTool(7.0f, false);
        } else {
            PlayNmlWaitAnim(7.0f);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        }
    }
    if (m_Model.m_AnimIds[0] != HumanAnimName::PICKUP_WEEDS_1 || !m_Model.IsAnimFramePassed(14.0f, 0)) {
        return;
    }
    PlayPickUpSound(data->x, data->z, 0, true);
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        SvFgNameWord item(&data->item);
        OnPullOut(data->x, data->z, item);
        StartPlaceActionAt(data->x, data->z);
    }
}

// 0x0066E960
void AcPlayer::UpdateScoopHit()
{
    const ActionScoopHit* data = m_State.GetActionData<ActionScoopHit>();
    const s32 x = data->x;
    const s32 z = data->z;
    const bool isHard = data->isHard;
    nn::math::VEC3 stepBack;
    data->stepBackPosition.GetPosition(&stepBack);
    const bool isBreakRock = data->isBreakRock;
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.GetAnimFrame(0) > 6.0f) {
        StepTo(&stepBack);
    } else if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        const math::Angle16 rotation = {m_State.rotation};
        StepRotationYTo(rotation);
    }
    if (m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            if (isBreakRock && !IsCurrentTour(isfactory::TOUR_TYPE_MINING, TourData::TOUR_ANY)) {
                SvPlayer* player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
                if (player != NULL && !player->playerFlags.unk_0x25_0) {
                    player->playerFlags.unk_0x25_0 = 1;
                    StartAnnouncement(ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_ROCK_BROKE_SOMETHING_INSIDE,
                                      HumanAnimName::NML_WAIT_1, 1, &SvFgName::s_Empty, 0, 1, 1, 1, 0);
                    return;
                }
            }
            StartIdleOrRetrieveTool(8.0f, false);
        } else {
            PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        }
        return;
    }
    if (m_Model.IsAnimFramePassed(3.0f, 0)) {
        if (isHard) {
            if (SwingLargeFgAt(x, z, true)) {
                SetUnknown870Kind1(x, z);
            }
        } else {
            SwayFgAtUnit(x, z, true);
        }
        SwayFgAtPosition(&m_MapPositionF, true);
    }
    if (m_Model.IsAnimFramePassed(7.0f, 0) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23) && isHard) {
        const nn::math::VEC3 offset(SCOOP_SPARK_OFFSET_X, SCOOP_SPARK_OFFSET_Y, SCOOP_SPARK_OFFSET_Z);
        nn::math::VEC3 position;
        AddRotatedOffset(&position, &m_MapPositionF, m_Rotation.y, &offset);
        const math::Angle16Vec3 rotate = {
            {static_cast<u16>(static_cast<s32>(SCOOP_SPARK_ROTATE_X * math::DEG_TO_ANGLE16))},
            {static_cast<u16>(static_cast<s32>(static_cast<s16>(m_Rotation.y.value) +
                                               SCOOP_SPARK_ROTATE_Y * math::DEG_TO_ANGLE16))},
            {static_cast<u16>(static_cast<s32>(SCOOP_SPARK_ROTATE_Z * math::DEG_TO_ANGLE16))},
        };
        SeadParticle::Start(PARTICLE_CG_SCP_SPARKSTAR, &position, &rotate, &VEC3_ONE, true, 0);
    }
    if (!m_Model.IsAnimFramePassed(6.0f, 0)) {
        return;
    }
    if (isHard) {
        PlaySe(SE_ACT_SCOOP_HIT_HARD, true);
    } else {
        PlaySe(SE_ACT_SCOOP_HIT_SOFT, true);
    }
    ProcessScoopHit();
}

// 0x0066ED9C
void AcPlayer::UpdateFgSitdown()
{
    const ActionFgSitdown* data = m_State.GetActionData<ActionFgSitdown>();
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::CHAIR_SITDOWN_F_1);
    const f32 endFrame = (entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f) - 9.0f;
    if (m_Model.m_AnimIds[0] == HumanAnimName::CHAIR_SITDOWN_WAIT_1) {
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            SyncWithState(NULL, false, false);
        }
        return;
    }
    nn::math::VEC3 target;
    data->position.GetPositionOnUnit(&target);
    StepTo(&target);
    nn::math::VEC3 position;
    data->position.GetPositionOnUnit(&position);
    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    const math::Angle16 back = {static_cast<u16>(angle.value + 0x8000)};
    StepRotationYTo(back);
    if (m_Model.IsAnimFramePassed(endFrame, 0)) {
        PlaySe(SE_FUR_CHAIR_WOOD_SIT, false);
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayerState* next = GetScratchState();
        next->GetActionData<ActionFixed>()->Set(0.0f);
        DoAction(PlayerAction::FG_SITTING, next, false);
        return;
    }
    PlaySitWaitAnim(0.0f);
    m_Position = position;
    m_Rotation.y = angle;
}

// 0x0066EF50
void AcPlayer::UpdateFgStandup()
{
    const ActionFgStandup* data = m_State.GetActionData<ActionFgStandup>();
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, m_Model.m_AnimIds[0]);
    const u16 frames = static_cast<u16>((entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f) - 1.0f);
    const f32 landFrame = static_cast<f32>(frames) - 10.0f;
    const f32 endFrame = landFrame - 2.0f;
    const bool isHole = data->kind == ActionFgStandup::KIND_HOLE;
    const bool isPitfall = data->kind == ActionFgStandup::KIND_PITFALL;
    nn::math::VEC3 position;
    data->target.GetPosition(&position);
    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, position);
    m_State.chairDist = 0;
    if ((m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_3) || m_Model.m_AnimIds[0] == HumanAnimName::PITFALL_FALL_2B ||
         m_Model.m_AnimIds[0] == HumanAnimName::PITFALL_FALL_2) &&
        !m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        SyncWithState(NULL, false, false);
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        switch (m_ToolFunctor.m_HitGroup) {
        case 0:
            UpdateToolBody(&position);
            break;
        case ToolFunctor::GROUP_40:
            if (m_Model.IsAnimFramePassed(8.0f, 0)) {
                BsSnowBallMgr::Func225F08Entry(m_ToolFunctor.m_HitValue);
            }
            break;
        }
    }
    if (m_Model.GetAnimFrame(0) >= 2.0f) {
        nn::math::VEC3 target;
        data->target.GetPosition(&target);
        StepTo(&target);
        const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
        StepRotationYTo(angle);
    }
    if (m_Model.IsAnimFramePassed(0.0f, 0)) {
        PlaySe(SE_FUR_CHAIR_CMN_STAND, false);
    }
    if (isHole) {
        if (m_Model.IsAnimFramePassed(endFrame, 0)) {
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                StartFallInHole(x, z, true);
                return;
            }
            SvFgName tool = *GetHeldTool();
            const item::ParamKind kind = GetItemParamKind(&tool);
            const u32 anim = kind == item::PARAM_KIND_MEGAPHONE || kind == item::PARAM_KIND_WATERING_CAN ||
                                     kind == item::PARAM_KIND_TOY_HAMMER
                                 ? HumanAnimName::PITFALL_FALL_2B
                                 : HumanAnimName::PITFALL_FALL_2;
            PlayAnim(anim, 2.0f, 1, 0.0f, 0, 0.0f, 0.0f, 0.0f, 15);
            m_Position = position;
            return;
        }
    } else if (m_Model.IsAnimFramePassed(landFrame, 0)) {
        PlayLandSoundAt(255);
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (isPitfall) {
            StartFallInHole(x, z, true);
        } else {
            StartIdleOrRetrieveTool(8.0f, false);
        }
        return;
    }
    PlayNmlWaitAnim(0.0f);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
    m_Position = position;
}

// (a nop entry that falls into UpdateEnterConnectionWalk)
// 0x0066F2D8
void AcPlayer::UpdateEnterConnectionWalk2()
{
    UpdateEnterConnectionWalk();
}

// 0x0066F2DC
void AcPlayer::UpdateEnterConnectionWalk()
{
    const ActionEnterConnectionWalk* data = m_State.GetActionData<ActionEnterConnectionWalk>();
    nn::math::VEC3 target;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        data->position.GetPosition(&target);
    } else {
        data->remotePosition.GetPosition(&target);
    }
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    ToolBank::CountDown(&m_Unknown5BA[3]);
    ToolBank::CountDown(&m_Unknown5BA[4]);
    if (m_Unknown5BA[4] == 0) {
        m_EatLerp.Step();
    }
    bool isArrived;
    if (m_CurrentAction == PlayerAction::ENTER_DOWNTOWN) {
        const f32 distance = std::sqrt(GetDistanceSquaredXZ(&m_Position, &target));
        m_Model.ChangeScale(0.82f, static_cast<u32>(distance / PLAYER_CONST_887D14 * 90.0f));
        isArrived = WalkTo(&target, &angle, WALK_KIND_RUN, 0.0f, 0);
    } else {
        isArrived = WalkTo(&target, &angle, WALK_KIND_DEFAULT, 0.0f, 0);
    }
    if (isArrived) {
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR) || data->unknown9 == 0) {
        const f32 brightness = m_EatLerp.GetValue();
        const f32 light = Func1AC174(static_cast<const nn::math::VEC3*>(&m_Position));
        m_Brightness = brightness;
        m_Model.SetBrightness(light * brightness);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_ENABLE_INDOOR_SE)) {
        if (m_Unknown5BA[3] == 0) {
            m_ActionFlags.Clear(ACTION_FLAG_ENABLE_INDOOR_SE);
            BsIndoorDoorSE::PlayOpen(static_cast<const nn::math::VEC3*>(&m_Position), false);
        }
    } else if (m_Unknown5BA[3] == 0) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            if (m_ExitIndex >= 0 && stage::GetTransitionMgr()->TransitionByEntrance(m_ExitIndex, 0, 0, 1, 1)) {
                m_ExitIndex = -1;
            }
            if (isArrived) {
                DoAction(PlayerAction::HIDE, NULL, false);
            }
        } else if (isArrived) {
            PlayerUpdateStateAt(m_PlayerNo, stage::GetCurrent(), &m_Position, m_Rotation.y.value, PlayerAction::HIDE);
            DoAction(PlayerAction::HIDE, NULL, false);
        }
    }
    if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        m_Unknown85C = m_MapPositionF.y;
    }
}

// 0x0066F5E8
void AcPlayer::UpdateStarPray()
{
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    ChaseRotationY(0, PLAYER_CONST_887AC0, 0x2800, 0x80);
    if (IsRemoteActionDone()) {
        return;
    }
    if (isControlled && m_Model.IsAnimFramePassed(19.0f, 0) && WishOnShootingStar()) {
        SvPlayer* player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if (player != NULL) {
            if (!player->playerFlags.unk_0x18_3) {
                // the first wish (until the flag is cleared again)
                m_ActionFlags.On(ACTION_FLAG_FIRST_STAR_WISH);
                GetCensus()->AddShootingStarWishes(1);
            }
            player->playerFlags.unk_0x18_3 = 1;
        }
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (isControlled) {
        StartIdleOrRetrieveTool(8.0f, false);
    } else {
        PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
    }
}

// 0x0066F710
void AcPlayer::EndAxeDestroySnowball(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0066F714
void AcPlayer::EndFtrBedStandupPrepare(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0066F718
void AcPlayer::EndFtrBedTurn(PlayerAction::Name, PlayerState*)
{
    const ActionFtrBedPrepare* data = m_State.GetActionData<ActionFtrBedPrepare>();
    const bool isRightSide = data->unknown5 != 0;
    nn::math::VEC3 bed;
    data->position.GetPositionOnUnit(&bed);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    math::Angle16 side = angle;
    side.value += isRightSide ? 0x4000 : 0xC000;
    nn::math::VEC3 position;
    Func64F96C(&position, &bed, side, FdInfo::UNIT_WORLD_SIZE_XF, true);
    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    m_Position = position;
    m_BackupPosition = position;
    m_Unknown53C.Set(VEC3_ZERO);
    const math::Angle16Vec3 rotation = {{0}, angle, {0}};
    m_Rotation = rotation;
    m_BackupRotation = rotation;
    ClearRootTranslation();
}

// 0x0066F810
void AcPlayer::EndBlowBubble(PlayerAction::Name, PlayerState*)
{
    m_BlowEffect.Release();
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
}

// 0x0066F83C
void AcPlayer::EndLieTalk(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_Model.m_HeadCtrl.m_Timer = 0;
    }
}

// 0x0066F85C
void AcPlayer::EndDoorExitWait(PlayerAction::Name next, PlayerState*)
{
    if (next != PlayerAction::DOOR_EXIT) {
        m_Model.SetBrightness(1.0f);
    }
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
}

// 0x0066F88C
void AcPlayer::EndFaint(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0066F890
void AcPlayer::EndJankenPose(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0066F894
void AcPlayer::EndJump(PlayerAction::Name next, PlayerState* state)
{
    const ActionJump* data = m_State.GetActionData<ActionJump>();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (next == PlayerAction::SWIM_FAST) {
            nn::math::VEC3 x;
            data->target.GetPosition(&x);
            nn::math::VEC3 z;
            data->target.GetPosition(&z);
            m_BackupPosition.x = x.x;
            m_Position.x = x.x;
            m_BackupPosition.z = z.z;
            m_Position.z = z.z;
        } else {
            nn::math::VEC3 position;
            data->target.GetPosition(&position);
            position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
            m_Position = position;
            m_BackupPosition = position;
            m_Unknown53C.Set(VEC3_ZERO);
        }
    }
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        state->flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        state->flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        state->chairDist = 0;
        state->flags.Set(PlayerState::FLAG_SWIMMING, true);
    }
    HumanFaceAnimControl* face = m_Model.GetFaceCtrl();
    if (face != NULL) {
        face->PlayAnimA(face->GetDefaultAnimIdA(), 2, false, 0.0f, 1.0f);
    }
}

// 0x0066FA38
void AcPlayer::EndUnknown228(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0066FA3C
void AcPlayer::EndFallInHole(PlayerAction::Name, PlayerState*)
{
    const ActionFallInHole* data = m_State.GetActionData<ActionFallInHole>();
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        PlaceHole(data->x, data->z);
    }
}

// 0x0066FA7C
void AcPlayer::EndPutawayHeldItemTalk(PlayerAction::Name, PlayerState*)
{
    SetToolScale(1.0f);
    Func5C7E8C(0);
}

// 0x0066FA98
void AcPlayer::EndPutawayHeldItem(PlayerAction::Name, PlayerState*)
{
    SetToolScale(0.0f);
}

// 0x0066FAA4
void AcPlayer::EndTransactionMail(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0066FAA8
void AcPlayer::EndScoopCancel(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0066FAAC
void AcPlayer::EndChairSitTurn(PlayerAction::Name, PlayerState*)
{
    const ActionChairSitTurn* data = m_State.GetActionData<ActionChairSitTurn>();
    const bool isLeft = data->isLeft != 0;
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    m_BackupPosition.x = position.x;
    m_BackupPosition.z = position.z;
    m_Position.x = position.x;
    m_Position.z = position.z;
    if (isLeft) {
        angle.value -= 0x4000;
    } else {
        angle.value += 0x4000;
    }
    m_Rotation.y = angle;
    ClearRootRotation();
}

// 0x0066FB24
void AcPlayer::EndSleep(PlayerAction::Name, PlayerState*)
{
    m_SleepEffect.Release();
}

// 0x0066FB30
void AcPlayer::EndExitConnectionWalk(PlayerAction::Name, PlayerState*)
{
    EndAutoCampCamera();
    m_Model.SetBrightness(Func1AC174(&static_cast<const nn::math::VEC3&>(m_Position)));
    m_Model.SetScale(1.0f);
    m_Brightness = 1.0f;
}

// 0x0066FB74
void AcPlayer::BeginStingBee(const PlayerState*)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    PlayAnim(HumanAnimName::STING_BEE_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    StartFanfareShobon(true);
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = 30;
    }
}

// 0x0066FBFC
void AcPlayer::BeginDoorKnock(const PlayerState*)
{
    const ActionDoorKnock* data = m_State.GetActionData<ActionDoorKnock>();
    TurnYTo(math::Angle16::Make(data->angle << 8), 0x800);
    PlayAnim(HumanAnimName::DOOR_KNOCK_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 10;
    }
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = 10;
    }
}

// 0x0066FC90
void AcPlayer::BeginInterruption(const PlayerState* state)
{
    BeginIdle(state);
}

// 0x0066FC94
void AcPlayer::BeginNetCatch(const PlayerState*)
{
    ActionNetCatch* data = m_State.GetActionData<ActionNetCatch>();
    SvFgNameWord item(&data->item);
    const item::Kind kind = item.GetKind();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && data->isAnimFinished != 0) {
        // a player of another console that already finished: the animation starts at its last frame
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::NET_GET_1);
        const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
        PlayAnim(HumanAnimName::NET_GET_1, frameSize - 1.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
        m_Rotation.y.value = 0;
    } else {
        PlayAnim(HumanAnimName::NET_GET_1, 0.0f, 0, 1.0f, 0, static_cast<f32>(PLAYER_CONST_887C4C),
                   static_cast<f32>(PLAYER_CONST_887C50), static_cast<f32>(PLAYER_CONST_887C50), 15);
    }
    m_IsNetCatchNoRoom = false;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartCameraState3();
        StartFanfareGet(item.IsName(SvFgName::NAME_BEE));
        m_Model.GetBonePosition(&m_LeftHandPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], true);
        m_PickUpItemPosition = m_LeftHandPosition;
        data->isAnimFinished = 0;
        if (kind == item::KIND_INSECT) {
            const bool wasInEncyclopedia = IsItemUnlocked(item);
            const bool hadAllInsects = HasCaughtAllInsects();
            OnCatchInsect(item);
            data->isAllBugsCaught = !hadAllInsects && HasCaughtAllInsects();
            data->isEncyclopedia = !wasInEncyclopedia && IsItemUnlocked(item);
        } else if (kind == item::KIND_SNOW_CRYSTAL) {
            OnCatchSnowflake(item);
            data->isAllBugsCaught = false;
            data->isEncyclopedia = false;
        } else {
            AddFestivaleFeatherCaught();
            data->isAllBugsCaught = false;
            data->isEncyclopedia = false;
        }
    } else {
        m_Model.GetBonePosition(&m_LeftHandPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], true);
        m_PickUpItemPosition = m_LeftHandPosition;
        if (kind == item::KIND_INSECT) {
            OnCatchInsect(item);
        } else if (kind == item::KIND_SNOW_CRYSTAL) {
            OnCatchSnowflake(item);
        } else {
            AddFestivaleFeatherCaught();
        }
    }
    PlaySe(SE_ACT_NET_CATCH_CMN, false);
    m_Unknown79_3 = false;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && BsDemoCancelMgr::s_pInstance != NULL) {
        BsDemoCancelMgr::s_pInstance->m_State = BsDemoCancelMgr::STATE_WAIT;
    }
}

// 0x0066FFC0
void AcPlayer::BeginJankenHoi(const PlayerState*)
{
    PlayAnim(HumanAnimName::JANKEN_HOI_1, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
    PlaySe(SE_ACT_JANKEN_HOI, false);
}

// 0x00670020
void AcPlayer::BeginPostClose(const PlayerState*)
{
    BeginPostCloseCommon();
}

void AcPlayer::BeginPostCloseCommon()
{
    // the opening animation backwards
    PlayAnim(HumanAnimName::POST_OPEN_1, 0.0f, 0, -1.0f, 0, static_cast<f32>(PLAYER_CONST_887C4C),
               static_cast<f32>(PLAYER_CONST_887C50), static_cast<f32>(PLAYER_CONST_887C50), 15);
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::POST_OPEN_1);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    const u16 frames = static_cast<u16>(frameSize * 0.5f);
    m_Unknown5AC[2] = frames;
    m_Unknown5AC[5] = frames;
}

// (a nop entry that falls into BeginScoopFillHole)
// 0x006700D8
void AcPlayer::BeginBuryItem(const PlayerState* state)
{
    BeginScoopFillHole(state);
}

// 0x006700DC
void AcPlayer::BeginScoopFillHole(const PlayerState*)
{
    ActionScoopFillHole* data = m_State.GetActionData<ActionScoopFillHole>();
    const s32 x = data->x;
    const s32 z = data->z;
    const bool isBury = data->isBury != 0;
    PlayAnim(isBury ? HumanAnimName::SCOOP_SWING_1 : HumanAnimName::SCOOP_BURY_1, 0.0f, 0, 1.0f, 0, 5.0f,
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    if (!isBury) {
        nn::math::VEC3 center;
        FdInfo::ToCenterWorldWithUnitOrBgHeight(&center, x, z);
        StartScoopEffect(&center, m_Rotation.y, 3);
        SwayFgAtPosition(&m_MapPositionF, true);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        data->position.Set(static_cast<const nn::math::VEC3&>(m_Position));
    }
    m_Unknown5AC[4] = 8;
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = 8;
    }
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 8;
    }
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    m_ScoopPosition = GetUnitApproachPosition(&position, x, z, NULL);
    m_ScoopAngleX = GetUnitTiltAngle(&m_ScoopPosition, x, z);
    nn::math::VEC3 center;
    FdInfo::ToCenterWorld(&center, x, z);
    m_ScoopAngleY = CalcAngleY(&m_ScoopPosition, &center);
}

// 0x00670278
void AcPlayer::BeginShakeTreeMain(const PlayerState*)
{
    PlayAnim(HumanAnimName::TREE_SHAKE_WAIT_1, 0.0f, 0, 1.0f, 0, PLAYER_CONST_8878B4, PLAYER_CONST_8878B4,
               PLAYER_CONST_8878B4, 15);
    m_Model.SetAnimPlayMode(0, 0);
}

// 0x0067055C (name is ours)
void AcPlayer::GetBedSidePosition(nn::math::VEC3* out, math::Angle16* outAngle, const nn::math::VEC3* bed,
                                  math::Angle16 angle, bool isRightSide)
{
    math::Angle16 side = angle;
    side.value += isRightSide ? 0x4000 : 0xC000;
    nn::math::VEC3 front;
    Func64F96C(&front, bed, angle, FdInfo::UNIT_WORLD_SIZE_HALF_XF - PLAYER_BED_SLEEP_OFFSET, true);
    nn::math::VEC3 position;
    Func64F96C(&position, &front, side, s_Unknown94EF14, true);
    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    *out = position;
    *outAngle = side;
}

// 0x00670EE0
void AcPlayer::UpdateBlowDandelion1()
{
    const u32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && anim != HumanAnimName::HANDTOOL_FLY_1) {
        return;
    }
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING) && m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
        ftr::UpdateSitChair(this);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    const nn::math::VEC3 position = GetToolEffectPosition(NULL);
    const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
    if (m_Model.IsAnimFramePassed(0.0f, slot)) {
        m_BlowEffect.Release();
        SeadParticle::Start(&m_BlowEffect, PARTICLE_CGU_ITM_DANDELION, &position, &rotate, &VEC3_ONE, true,
                            SeadParticle::GROUP_DEFAULT);
        SwayFgAtPosition(&m_MapPositionF, true);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
    }
    if (m_Model.GetAnimFrame(slot) > 0.0f && m_BlowEffect.GetEmitterSet() != NULL) {
        m_BlowEffect.SetTransform(&position, &rotate, true);
    }
    if (!m_Model.IsAnimFinished(slot)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartRest(6.0f);
        Func4DF194(45);
    } else {
        PlayWaitAnim(6.0f);
    }
}

// 0x006710CC
void AcPlayer::UpdateSitTalk()
{
    UpdateTalk();
    if (m_State.flags.Test(PlayerState::FLAG_SITTING_BOAT)) {
        const nn::math::VEC3 position = GetBoatSeatPosition();
        m_Position = position;
        m_BackupPosition = position;
        m_Unknown53C.Set(VEC3_ZERO);
        const math::Angle16 angle = GetBoatAngleY();
        m_Rotation.y = angle;
        m_BackupRotation.y = angle;
    }
    if (stage::GetCurrent() != stage::NAME_CLUB444_LIVE) {
        return;
    }
    // K.K.'s live show: the seated players move in the beat
    const u32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    if (!SoundMgr::SIsLivePlaying()) {
        m_Model.SetAnimSpeed(slot, 1.0f);
        return;
    }
    if (!IsChairWaitAnim(anim)) {
        return;
    }
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, anim);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    const f32 frame = SoundMgr::SGetLiveMeasurePhase() * frameSize;
    m_Model.SetAnimSpeed(slot, 0.0f);
    m_Model.SetAnimFrame(slot, frame);
}

// 0x0067122C
void AcPlayer::UpdateFillHoleWait()
{
    const ActionFillHoleWait* data = m_State.GetActionData<ActionFillHoleWait>();
    const s32 x = data->x;
    const s32 z = data->z;
    nn::math::VEC3 center;
    FdInfo::ToCenterWorldWithUnitHeight(&center, x, z);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // 0x0094EF5C (guard 0x0094EF58)
        static const f32 s_FillHoleDistance = FdInfo::UNIT_WORLD_SIZE_HALF_ZF + PLAYER_CONST_8439E8;
        nn::math::VEC3 target;
        CalcPositionTowards(&target, &center, &m_Position, s_FillHoleDistance);
        ChasePositionXZ(static_cast<nn::math::VEC3*>(&m_Position), &target, 0.1f);
    }
    if (!StepRotationYTo(CalcAngleY(&m_Position, &center))) {
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const fgobj::PlaceRequest::State state = fgobj::GetPlaceRequestState(m_Unknown844);
    if (state == fgobj::PlaceRequest::STATE_IN_PROGRESS) {
        return;
    }
    if (state == fgobj::PlaceRequest::STATE_SUCCESS) {
        PlayerState* next = GetScratchState();
        ActionFillHoleMain* main = next->GetActionData<ActionFillHoleMain>();
        main->x = x;
        main->z = z;
        DoAction(PlayerAction::FILL_HOLE_MAIN, next, false);
        return;
    }
    StartIdleOrRetrieveTool(8.0f, false);
}

// 0x00671380
void AcPlayer::UpdateSignboardWait()
{
    const ActionSignboardWait* data = m_State.GetActionData<ActionSignboardWait>();
    const u8 face = data->face;
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    s16 turnAngle = static_cast<s16>(angle.value);
    TurnToward(&turnAngle);
    ChasePosition(&position, 0.2f);
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (!TestAndOnFlag(m_ActionFlags, ACTION_FLAG_SIGNBOARD_FACE_SET)) {
        HumanFaceAnimControl* faceCtrl = m_Model.GetFaceCtrl();
        if (faceCtrl != NULL) {
            switch (face) {
            case 1:
                faceCtrl->PlayAnimA(HumanAnimName::ANIM_124, g3d::FrameController::PLAY_MODE_LOOP, true, 0.0f, 0.0f);
                faceCtrl->PlayAnimB(HumanAnimName::ANIM_125, g3d::FrameController::PLAY_MODE_LOOP, true, 0.0f, 0.0f);
                break;
            case 2:
                faceCtrl->PlayAnimA(HumanAnimName::ANIM_124, g3d::FrameController::PLAY_MODE_LOOP, true, 1.0f, 0.0f);
                faceCtrl->PlayAnimB(HumanAnimName::ANIM_125, g3d::FrameController::PLAY_MODE_LOOP, true, 1.0f, 0.0f);
                break;
            case 3:
                faceCtrl->PlayAnimA(HumanAnimName::ANIM_124, g3d::FrameController::PLAY_MODE_LOOP, true, 2.0f, 0.0f);
                faceCtrl->PlayAnimB(HumanAnimName::ANIM_125, g3d::FrameController::PLAY_MODE_LOOP, true, 2.0f, 0.0f);
                break;
            case 4:
                faceCtrl->PlayAnimA(HumanAnimName::ANIM_124, g3d::FrameController::PLAY_MODE_LOOP, true, 3.0f, 0.0f);
                faceCtrl->PlayAnimB(HumanAnimName::ANIM_125, g3d::FrameController::PLAY_MODE_LOOP, true, 3.0f, 0.0f);
                break;
            }
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Stamps[2].unknown10[3] != 0 &&
        (m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_A) || m_Stamps[2].stamp.position.z != 0.0f)) {
        StartIdleOrRetrieveTool(8.0f, false);
    }
}

// 0x006715C8
void AcPlayer::UpdateCrackerSetoff()
{
    const ActionCrackerSetoff* data = m_State.GetActionData<ActionCrackerSetoff>();
    const u32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && anim != HumanAnimName::CRACKER_SETOFF_1) {
        return;
    }
    if (m_Model.IsAnimFramePassed(17.0f, slot)) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
        PlaySe(SE_ACT_CRACKER_SHOOT, true);
        SwayFgAtPosition(&m_MapPositionF, true);
    }
    // the shot: the party popper is used up
    if (m_Model.IsAnimFramePassed(19.0f, slot)) {
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        m_Outfit.heldItem = SvFgName::s_Empty;
        ApplyAppearance();
        SvPlayer* sv = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if (sv != NULL) {
            sv->playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
        }
        ToolBank* bank = m_Model.GetToolBank();
        nn::math::VEC3 position;
        if (bank != NULL && bank->GetBonePosition(&position, bank->m_EffectBoneIndex, true)) {
            const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
            SeadParticle::Start(PARTICLE_CGU_ITM_CRACKER, &position, &rotate, &VEC3_ONE, true,
                                SeadParticle::GROUP_DEFAULT);
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) &&
        m_Model.IsAnimFramePassed(static_cast<f32>(PLAYER_CONST_887ACC) + 19.0f, 0)) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_16);
    }
    if (!m_Model.IsAnimFinished(slot)) {
        return;
    }
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_30);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
        return;
    }
    if (data->isTalk == 1) {
        DoAction(PlayerAction::TALK, NULL, false);
        return;
    }
    StartRest(8.0f);
}

// 0x00671890
void AcPlayer::UpdateStingMosquito()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (m_Model.m_AnimIds[0] == HumanAnimName::STING_MOSQUITO_1) {
        if (m_Model.IsAnimFinished(0)) {
            PlayAnim(HumanAnimName::STING_MOSQUITO_2, 0.0f, 1, 1.0f, 0, GetPlayerConst887C4C(),
                       GetPlayerConst887C50(), GetPlayerConst887C50(), 1);
            StartCameraState3();
            Request(true, "SYS_Player", SYS_PLAYER_BIT_BY_MOSQUITO, -1, -1, -1, -1, 0, SvFgName::s_Empty, 0, -1, -1, -1,
                    -1);
        }
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
        ChaseRotationY(GetCameraAngleY().value, PLAYER_CONST_887AC0, 0x2800, 0x80);
    } else {
        ChaseRotationY(0, PLAYER_CONST_887AC0, 0x2800, 0x80);
    }
    if (CanRequest()) {
        StartIdleOrRetrieveTool(8.0f, false);
    }
}

// 0x00671A2C
void AcPlayer::UpdateSlingshotBegin()
{
    ChaseRotationY(static_cast<s16>(0x8000), PLAYER_CONST_887AA8, 0x2800, 0x80);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
    }
    if (m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            DoAction(PlayerAction::SLINGSHOT_SHOOT, NULL, false);
            return;
        }
        PlayAnim(HumanAnimName::SLING_SHOOT_2, 0.0f, 1, 1.0f, 0, 4.0f, GetPlayerConst887C50(),
                   GetPlayerConst887C50(), 1);
    }
}

// 0x00671B10
void AcPlayer::UpdatePickUpShowOff()
{
    const ActionPickUpShowOff* data = m_State.GetActionData<ActionPickUpShowOff>();
    SvFgNameWord item(&data->item);
    const f32 frame = m_Model.GetAnimFrame(0);
    const u8 placeType = data->placeType;
    const bool isFull = placeType == fgobj::PLACE_TYPE_PICK_UP_SPECIAL_FULL;
    const bool isRelease = placeType == fgobj::PLACE_TYPE_PICK_UP_SPECIAL_RELEASE;
    nn::math::VEC3 target;
    data->position.GetPosition(&target);
    const s16 angle = data->angle << 8;
    const s32 x = data->x;
    const s32 z = data->z;
    Func65234C();
    // the item is raised from the hand while the animation plays
    nn::math::VEC3 offset = *GetHandItemOffset();
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::PICKUP_GET_1);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    const f32 ratio = frame / (frameSize - 1.0f);
    offset.x *= ratio;
    offset.y *= ratio;
    offset.z *= ratio;
    MoveItemToHand(&m_PickUpItemPosition, item, &s_PickUpShowOffFrames, frame, GetShowItemOffset(), &offset, 0);
    if (frame >= s_PickUpShowOffFrames.moveBegin) {
        TurnTo(angle, 9, 4096, 256);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StepTo(&target);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Model.IsAnimFramePassed(6.0f, 0)) {
        StartFanfareGet(false);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Model.IsAnimFramePassed(23.0f, 0)) {
        u32 label = SYS_PLAYER_FOUND_ITEM;
        u32 swapLabel = SYS_PLAYER_POCKETS_FULL_SWAP;
        const item::Kind kind = item.GetKind();
        if (item.IsName(SvFgName::NAME_GOLDEN_SLINGSHOT)) {
            label = SYS_PLAYER_GOT_GOLDEN_SLINGSHOT;
        } else if (kind == item::KIND_MUSH_FTR) {
            label = SYS_PLAYER_MUSHROOM_WAS_ITEM;
            SvPlayerInitiative* initiative = GetInitiativeOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
            if (initiative != NULL) {
                initiative->AddProgress(SvInitiative::Mushroom, 1);
            }
        } else if (kind == item::KIND_LOST_QUEST) {
            label = isRelease ? SYS_PLAYER_SOMEBODY_DROPPED_ITEM : SYS_PLAYER_PICKED_UP_LOST_ITEM;
        }
        if (isFull) {
            if (item.GetKind() == item::KIND_LOST_QUEST) {
                swapLabel = SYS_PLAYER_CANT_CARRY_SWAP;
            }
            Request(true, "SYS_Player", label, swapLabel, -1, -1, -1, 0, item, 0, -1, -1, -1, -1);
        } else {
            Request(true, "SYS_Player", label, -1, -1, -1, -1, 0, item, 0, -1, -1, -1, -1);
        }
    }
    if (m_Model.IsAnimFramePassed(s_PickUpShowOffFrames.moveBegin, 0)) {
        PlayPickUpSound(x, z, 0, false);
        ProcessPickUpPlace();
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Model.IsAnimFramePassed(6.0f, 0)) {
        StartCameraState3();
    }
    if (m_Model.IsAnimFinished(0) && m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayerState* state = GetScratchState();
        ActionPickUpShowOff* next = state->GetActionData<ActionPickUpShowOff>();
        const SvFgName picked = item.GetPickedItem();
        next->item = picked.GetWord();
        next->x = x;
        next->z = z;
        next->placeType = placeType;
        next->position.Set(target);
        DoAction(PlayerAction::PICK_UP_SHOW_OFF_2, state, false);
    }
}

// 0x00671FA4
void AcPlayer::UpdateRodCatch()
{
    const ActionRodCatch* data = m_State.GetActionData<ActionRodCatch>();
    SvFgNameWord item(&data->item);
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    if (m_Unknown5BA[3] != 0) {
        ToolBank::CountDown(&m_Unknown5BA[3]);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || !IsFloatHeld()) {
        return;
    }
    if (m_Unknown5BA[3] == 0) {
        StartIdleOrRetrieveTool(8.0f, false);
        return;
    }
    if (!IsShowState3()) {
        return;
    }
    const bool isPocketsFull = IsPocketsFull();
    PlayerState* state = GetScratchState();
    ActionRodCaught* next = state->GetActionData<ActionRodCaught>();
    next->item = item.GetWord();
    next->isPocketsFull = isPocketsFull;
    next->position.Set(position);
    next->isAllFishCaught = false;
    next->isAnimFinished = false;
    DoAction(PlayerAction::ROD_CAUGHT, state, false);
}

// 0x006720C4
void AcPlayer::UpdateScoopDestroySnowball()
{
    const ActionScoopDestroySnowball* data = m_State.GetActionData<ActionScoopDestroySnowball>();
    const u8 hitKind = data->hitKind;
    const u32 hitValue = data->hitValue;
    nn::math::VEC3 target;
    data->stepPosition.GetPosition(&target);
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.GetAnimFrame(0) > 6.0f) {
        StepTo(&target);
    } else if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        const math::Angle16 rotation = {m_State.rotation};
        StepRotationYTo(rotation);
    }
    if (m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            StartIdleOrRetrieveTool(8.0f, false);
        } else {
            PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        }
        return;
    }
    if (hitKind != 3) {
        if (m_Model.IsAnimFramePassed(3.0f, 0)) {
            PlaySe(SE_ACT_SCOOP_HIT_SOFT, true);
            SwayFgAtPosition(&m_MapPositionF, true);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
        }
    } else if (m_Model.IsAnimFramePassed(7.0f, 0)) {
        BsSnowBallMgr::Func225F08Entry(hitValue);
    }
}

// 0x00672264
void AcPlayer::UpdateSitStump()
{
    UpdateIdle();
}

// 0x00672268
void AcPlayer::EndAxeWait(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0067226C
void AcPlayer::EndBlowDandelion2(PlayerAction::Name, PlayerState*)
{
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
}

// 0x00672290
void AcPlayer::EndFtrChairSitdown(PlayerAction::Name, PlayerState*)
{
    const ActionFtrChairSitdown* data = m_State.GetActionData<ActionFtrChairSitdown>();
    const bool isSittingStrc = m_State.flags2.Test(PlayerState::FLAG2_SITTING_STRC);
    // the player ends on the seat, turned away from the side it sat down from
    math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    if (data->side >= ActionFtrChairSitdown::SIDE_NUM || data->side == ActionFtrChairSitdown::SIDE_FRONT) {
        angle.value += 0x8000;
    } else if (data->side == ActionFtrChairSitdown::SIDE_LEFT) {
        angle.value += 0x4000;
    } else {
        angle.value += -0x4000;
    }
    const math::Angle16Vec3 rotation = {{0}, angle, {0}};
    m_Rotation = rotation;
    const math::Angle16 seatAngle = {static_cast<u16>(data->angle << 8)};
    nn::math::VEC3 seat;
    data->position.GetPosition(&seat);
    nn::math::VEC3 position;
    Func64F96C(&position, &seat, seatAngle, s_Unknown94EF14, true);
    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    if (!isSittingStrc) {
        Func64F96C(&position, &position, angle, GetSitdownOffset(), true);
    }
    m_Position = position;
    m_BackupPosition = position;
    m_Unknown53C.Set(VEC3_ZERO);
    ClearRootTranslation();
}

// 0x006723EC
void AcPlayer::EndFtrChairStandup(PlayerAction::Name, PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        state->flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        state->flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        state->chairDist = 0;
        state->flags.Set(PlayerState::FLAG_SWIMMING, false);
    }
    const bool isSittingStrc = m_State.flags2.Test(PlayerState::FLAG2_SITTING_STRC);
    const ActionFtrChairStandup* data = m_State.GetActionData<ActionFtrChairStandup>();
    u32 side = data->side;
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    if (side >= ActionFtrChairSitdown::SIDE_NUM) {
        side = ActionFtrChairSitdown::SIDE_FRONT;
    }
    // the player ends beside the seat, on the side it stood up to
    u16 turn;
    if (side == ActionFtrChairSitdown::SIDE_FRONT) {
        turn = 0;
    } else if (side == ActionFtrChairSitdown::SIDE_LEFT) {
        turn = 0x4000;
    } else {
        turn = -0x4000;
    }
    math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    angle.value += turn;
    const math::Angle16Vec3 rotation = {{0}, angle, {0}};
    m_Rotation = rotation;
    nn::math::VEC3 seat;
    data->position.GetPositionOnUnit(&seat);
    if (!isSittingStrc) {
        const f32 offset = -GetSitdownOffset();
        const math::Angle16 seatAngle = {static_cast<u16>(data->angle << 8)};
        nn::math::VEC3 unit;
        data->position.GetPositionOnUnit(&unit);
        Func64F96C(&seat, &unit, seatAngle, offset, true);
    }
    nn::math::VEC3 position;
    Func64F96C(&position, &seat, angle, s_Unknown94EF14, true);
    if (side != ActionFtrChairSitdown::SIDE_FRONT) {
        FdInfo::ToCenterWorld(&position, position);
    }
    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    if (isSittingStrc) {
        nn::math::VEC3 stand;
        data->position2.GetPositionOnUnit(&stand);
        position = stand;
        position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    }
    m_Position = position;
    m_BackupPosition = position;
    m_Unknown53C.Set(VEC3_ZERO);
    ClearRootTranslation();
    ClearRootRotation();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ftr::ReleaseSeat2(this);
    }
    if (stage::IsOutdoorField() && data->unknown6 == 2) {
        StartPlaceActionAtPosition(&position);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        state->flags2.Set(PlayerState::FLAG2_SITTING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        state->flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        state->chairDist = 0;
    }
}

// 0x006726E4
void AcPlayer::EndChangeOutfit(PlayerAction::Name, PlayerState*)
{
    const ActionChangeOutfit* data = m_State.GetActionData<ActionChangeOutfit>();
    if (m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        // the action ended before the new appearance
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        ApplyAppearance();
        if (data->isAnimated) {
            PlayChangeOutfitSe(this, data);
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        Func5C7230();
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_51);
    }
}

// 0x00672810
void AcPlayer::EndSwimTalk(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_Model.m_HeadCtrl.m_Timer = 0;
    }
}

// 0x00672830
void AcPlayer::EndGoSwim(PlayerAction::Name, PlayerState* state)
{
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
    m_SplashEffect.Release();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        state->flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        state->flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        state->chairDist = 0;
        state->flags.Set(PlayerState::FLAG_SWIMMING, true);
    }
}

// 0x006728D8
void AcPlayer::EndDrink(PlayerAction::Name, PlayerState*)
{
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
    m_Model.SetToolScaleFactor(1.0f);
}

// 0x00672900
void AcPlayer::EndJellyStingEnd(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00672904
void AcPlayer::EndLeaveWater(PlayerAction::Name, PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        state->flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        state->flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        state->chairDist = 0;
        state->flags.Set(PlayerState::FLAG_SWIMMING, false);
    }
    nn::math::VEC3 target;
    m_State.GetActionData<ActionLeaveWater>()->target.GetPosition(&target);
    target.y = FdInfo::GetHeightOrBgHeight(target, FIELD_NAME_CURRENT);
    m_Position = target;
    m_BackupPosition = target;
    m_Unknown53C.Set(VEC3_ZERO);
    m_LeaveWaterSplash.Release();
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
}

// 0x00672A18
void AcPlayer::EndMegaphoneFail(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StopMicUser(0);
        RemoveMixOnce(audio::bgm::TrackMixer::MIX_MEGAPHONE);
    }
    m_MegaphoneVoice.Release();
    PlaySe(SE_ACT_MEGAPHONE_OFF, false);
}

// 0x00672A68
void AcPlayer::EndSlingshotEnd(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00672A6C
void AcPlayer::EndSlingshotShoot(PlayerAction::Name next, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && next != PlayerAction::SLINGSHOT_END) {
        EndCameraState();
    }
}

// 0x00672A88
void AcPlayer::EndBeginFallInHole(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00672A8C
void AcPlayer::EndPullMain(PlayerAction::Name, PlayerState*)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        return;
    }
    m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
    const ActionPullMain* data = m_State.GetActionData<ActionPullMain>();
    SvFgNameWord item(&data->item);
    OnPullOut(data->x, data->z, item);
    StartPlaceActionAt(data->x, data->z);
}

// 0x00672B00
void AcPlayer::EndScoopHit(PlayerAction::Name, PlayerState*)
{
    ProcessScoopHit();
}

// the place action of SCOOP_HIT, once (UpdateScoopHit at frame 6, else EndScoopHit; name is ours)
inline void AcPlayer::ProcessScoopHit()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        return;
    }
    m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
    const ActionScoopHit* data = m_State.GetActionData<ActionScoopHit>();
    const bool isPlaceAction = data->isPlaceAction;
    const s32 x = data->x;
    const s32 z = data->z;
    SetUnknown870Kind6(x, z);
    if (isPlaceAction) {
        StartPlaceActionAt(x, z);
    }
}

// 0x00672B74
void AcPlayer::EndFgSitdown(PlayerAction::Name, PlayerState*)
{
    const ActionFgSitdown* data = m_State.GetActionData<ActionFgSitdown>();
    nn::math::VEC3 position;
    data->position.GetPositionOnUnit(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    m_BackupPosition.x = position.x;
    m_BackupPosition.z = position.z;
    m_Position.x = position.x;
    m_Position.z = position.z;
    m_Rotation.y = angle;
    m_BackupRotation.y = angle;
}

// 0x00672BD4
void AcPlayer::EndFgStandup(PlayerAction::Name, PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        state->flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        state->flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        state->chairDist = 0;
        state->flags.Set(PlayerState::FLAG_SWIMMING, false);
    }
    const ActionFgStandup* data = m_State.GetActionData<ActionFgStandup>();
    if (data->kind == ActionFgStandup::KIND_OTHER) {
        nn::math::VEC3 target;
        data->target.GetPosition(&target);
        StartPlaceActionAtPosition(&target);
    }
    nn::math::VEC3 seat;
    data->seat.GetPositionOnUnit(&seat);
    StartPlaceActionAtPosition(&seat);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        state->flags2.Set(PlayerState::FLAG2_SITTING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        state->flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        state->chairDist = 0;
    }
}

// 0x00672D04
void AcPlayer::EndEnterConnectionWalk(PlayerAction::Name, PlayerState*)
{
    m_Model.SetBrightness(1.0f);
    m_Model.SetScale(1.0f);
    m_Brightness = 1.0f;
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
}

// 0x00672D4C
void AcPlayer::EndStarPray(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00672D50
void AcPlayer::BeginAxeHit(const PlayerState*)
{
    PlayAnim(HumanAnimName::AXE_HIT_1, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
}

// 0x00672D8C
void AcPlayer::BeginAxeBounce(const PlayerState*)
{
    PlayAnim(HumanAnimName::AXE_HANE_1, 0.0f, 0, 1.0f, 0, 5.0f, GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ActionAxeBounce* data = m_State.GetActionData<ActionAxeBounce>();
        nn::math::VEC3 position;
        GetPositionTo(position, m_Rotation.y, -8.0f, true);
        data->stepBackPosition.Set(position);
        data->playerPosition.Set(static_cast<const nn::math::VEC3&>(m_Position));
    }
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 4;
    }
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = 9;
    }
}

// 0x00672E58
void AcPlayer::BeginFtrBedLiedownPrepare(const PlayerState*)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
        return;
    }
    const ActionFtrBedPrepare* data = m_State.GetActionData<ActionFtrBedPrepare>();
    nn::math::VEC3 bed;
    data->position.GetPositionOnUnit(&bed);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    const bool isRightSide = data->unknown5 != 0;
    PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
    math::Angle16 side = angle;
    side.value += isRightSide ? 0x4000 : 0xC000;
    nn::math::VEC3 front;
    Func64F96C(&front, &bed, angle, s_Unknown94EF14, true);
    nn::math::VEC3 target;
    Func64F96C(&target, &front, side, PLAYER_BED_SLEEP_OFFSET, true);
    target.y = FdInfo::GetHeightOrBgHeight(target, FIELD_NAME_CURRENT);
    RequestSeat(&target);
}

// 0x00672F5C
void AcPlayer::BeginBirthdayBlowout(const PlayerState*)
{
    PlayAnim(HumanAnimName::BIRTHDAY_BLOWOUT_1, 0.0f, 0, 1.0f, 0, 12.0f, 12.0f, 12.0f, 15);
    PlaySe(SE_ACT_BLOW, false);
}

// 0x00672FB8
void AcPlayer::BeginChangeTool(const PlayerState*)
{
    ActionChangeTool* data = m_State.GetActionData<ActionChangeTool>();
    SvFgName tool;
    tool.SetWord(data->item);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (demo::CheckOrder(demo::PLAYER_THINK, false)) {
            data->endMode = END_MODE_THINK;
        } else {
            data->endMode = IsRemoteOrInDemo() ? END_MODE_TALK : END_MODE_REST;
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
        return;
    }
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        PlaySitWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
    } else {
        const math::Angle16 angle = {0};
        TurnYTo(angle, 5120);
    }
    PlayAnim(data->unknown4 != 0 ? HumanAnimName::NML_EQUIP_1 : HumanAnimName::MENU_EQUIP_1, 0.0f, 0, 1.0f, 0, 5.0f,
               5.0f, 5.0f, 15);
    if (!m_State.flags.Test(PlayerState::FLAG_RETRIEVE_TOOL)) {
        SetToolScale(1.0f);
    }
    m_ActionFlags.Clear(ACTION_FLAG_IS_TOOL_LIGHT_PUT);
    m_ActionFlags.Clear(ACTION_FLAG_SANTA_SACK_EQUIPPED);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_51);
    }
    if (data->unknown4 != 0 && m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !tool.IsEmpty()) {
        SoundMgr::PlaySound(SE_SYS_REQUEST_NEXT_ITEM, 0.0f);
    }
    if (tool.IsEmpty()) {
        PlaySe(SE_ACT_TOOL_CMN_TAKE_OFF, false);
    } else {
        PlaySe(SE_ACT_TOOL_CMN_TAKE_ON, false);
    }
}

// 0x006731B4
void AcPlayer::BeginEatEventItem(const PlayerState*)
{
    PlayAnim(s_EatAnims[m_State.GetActionData<PlayerActionEatItem>()->kind], 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    m_EatOffset.x = 0.0f;
    m_EatOffset.y = 0.0f;
}

// 0x00673244
void AcPlayer::BeginHandtoolEat(const PlayerState*)
{
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        PlaySitWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
    }
    PlayAnim(HumanAnimName::HANDTOOL_EAT_1, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
    PlaySe(SE_ACT_EAT_SOFT, false);
}

// 0x006732E4
void AcPlayer::BeginPickUpWait(const PlayerState*)
{
    SvFgName item;
    item.SetWord(m_State.GetActionData<ActionPickUpMain>()->item);
    PlayAnim(HumanAnimName::PICKUP_WAIT_1, 0.0f, 1, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(),
               GetPlayerConst887C50(), 1);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_PickUpRetries = 0;
        if (IsCurrentTour(isfactory::TOUR_TYPE_MINING, TourData::TOUR_ANY)) {
            const item::Kind kind = item.GetKind();
            if (kind == item::KIND_ORE || kind == item::KIND_RUDE_ORE) {
                m_PickUpRetries = 1;
            }
        }
    } else {
        {
            u16& frameCount = m_Unknown5AC[2];
            frameCount = 15;
        }
    }
}

// 0x006733BC
void AcPlayer::BeginExitHole(const PlayerState*)
{
    SvFgName tool = *GetHeldTool();
    const item::ParamKind kind = GetItemParamKind(&tool);
    // a long tool in the hand: the other animation
    if (kind == item::PARAM_KIND_FISHING_ROD || kind == item::PARAM_KIND_NET || kind == item::PARAM_KIND_UMBRELLA) {
        PlayAnim(HumanAnimName::PITFALL_OUT_B_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(),
                   GetPlayerConst887C50(), 15);
    } else {
        PlayAnim(HumanAnimName::PITFALL_OUT_A_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(),
                   GetPlayerConst887C50(), 15);
    }
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        nn::math::VEC3 position;
        m_State.position.GetPosition(&position);
        const u8 stage = m_State.stage;
        s32 x;
        s32 z;
        FdInfo::ToUnit(x, z, position);
        fgobj::FillHole(x, z, static_cast<stage::Name>(stage));
    }
    PlaySe(SE_ACT_HOLE_SUCCESS_ESCAPE, true);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        FadeFieldMusicKind17(PLAYER_CONST_887B48);
        NotifyMoveOutPitfall();
    }
}

// 0x00673520
void AcPlayer::BeginRodCaught(const PlayerState*)
{
    ActionRodCaught* data = m_State.GetActionData<ActionRodCaught>();
    SvFgNameWord item(&data->item);
    HideShow();
    SetItem88CAtHand(item, item.IsInsectOrFish() ? &VEC3_ZERO : GetHandItemOffset(), 0, 1.0f);
    m_IsRodCaughtNoRoom = false;
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && data->isAnimFinished != 0) {
        // a player of another console that already finished: the animation starts at its last frame
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::POLE_GET_2);
        const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
        PlayAnim(HumanAnimName::POLE_GET_2, frameSize - 1.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
        m_Rotation.y.value = 0;
    } else {
        PlayAnim(HumanAnimName::POLE_GET_2, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
                   GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartCameraState3();
        data->isAllFishCaught = false;
        data->isEncyclopedia = false;
        data->isAnimFinished = false;
        const item::Kind kind = item.GetKind();
        if (kind == item::KIND_FISH) {
            const bool wasInEncyclopedia = IsItemUnlocked(item);
            const bool hadAllFish = HasCaughtAllFish();
            OnCatchFish(item);
            data->isAllFishCaught = !hadAllFish && HasCaughtAllFish();
            data->isEncyclopedia = !wasInEncyclopedia && IsItemUnlocked(item);
        } else if (kind == item::KIND_DUST) {
            OnCatchJunk(item);
        }
    } else {
        const item::Kind kind = item.GetKind();
        if (kind == item::KIND_FISH) {
            OnCatchFish(item);
        } else if (kind == item::KIND_DUST) {
            OnCatchJunk(item);
        }
    }
    m_Unknown79_3 = false;
    HoldRodFloat();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && BsDemoCancelMgr::s_pInstance != NULL) {
        BsDemoCancelMgr::s_pInstance->m_State = BsDemoCancelMgr::STATE_WAIT;
    }
}

// 0x006737C8
void AcPlayer::BeginRodCatchFall(const PlayerState*)
{
    const ActionRodCatch* data = m_State.GetActionData<ActionRodCatch>();
    PlayAnim(HumanAnimName::POLE_FAIL_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    PlaySe(SE_ACT_ROD_BACK, false);
    SwayFgAtPosition(&m_MapPositionF, false);
    ToolBank* bank = m_Model.GetToolBank();
    if (bank != NULL) {
        nn::math::MTX34 hand;
        m_Model.GetBoneMatrix(&hand, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false);
        nn::math::VEC3 position;
        data->position.GetPosition(&position);
        bank->ReelFloat(this, &hand, &position);
    }
}

// 0x006738EC
void AcPlayer::BeginRodOut(const PlayerState*)
{
    ToolBank* bank = m_Model.GetToolBank();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && stage::GetCurrent() != stage::NAME_DOWNTOWN) {
        EndCameraState12();
    }
    PlayAnim(HumanAnimName::POLE_PUTBACK_1, 0.0f, 0, 1.0f, 0, 4.0f, static_cast<f32>(PLAYER_CONST_887C50),
               static_cast<f32>(PLAYER_CONST_887C50), 15);
    PlaySe(SE_ACT_ROD_BACK, false);
    SwayFgAtPosition(&m_MapPositionF, false);
    if (bank != NULL) {
        nn::math::MTX34 hand;
        m_Model.GetBoneMatrix(&hand, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false);
        bank->PullOutFloat(this, &hand, HumanAnimName::POLE_PUTBACK_1, true);
    }
}

// 0x00673A28
void AcPlayer::BeginRodWait(const PlayerState*)
{
    const ActionPosition* data = m_State.GetActionData<ActionPosition>();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ToolBank* bank = m_Model.GetToolBank();
        if (bank != NULL && bank->m_FloatState != ToolBank::FLOAT_STATE_FALL &&
            bank->m_FloatState != ToolBank::FLOAT_STATE_FLOAT) {
            nn::math::MTX34 hand;
            m_Model.GetBoneMatrix(&hand, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false);
            nn::math::VEC3 position;
            data->GetPosition(&position);
            bank->FloatFloat(this, &hand, &position);
        }
    }
    PlayAnim(HumanAnimName::POLE_WAIT_NIBBLE_1, 0.0f, 1, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 1);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_36);
}

// 0x00673B58
void AcPlayer::BeginScoopReady(const PlayerState* state)
{
    PlayAnim(HumanAnimName::SCOOP_SWING_1, 0.0f, 0, 1.0f, 0, 5.0f, GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        nn::math::VEC3 center;
        s32 x;
        s32 z;
        nn::math::VEC3 position;
        GetFrontUnit(&center, &x, &z, &position, false);
        position.y = m_Position.y;
        SetupToolBody(&position, FdInfo::UNIT_WORLD_SIZE_HALF_XF * 0.8f, FdInfo::UNIT_WORLD_SIZE_XF);
        UpdateToolBody(NULL);
        m_ScoopWork.hitKind = 0;
        m_ScoopWork.hitValue = 0;
        m_ScoopWork.x = 0;
        m_ScoopWork.z = 0;
        m_ScoopWork.nextAction = PlayerAction::COUNT;
    }
    SwayFgAtPosition(&m_MapPositionF, true);
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = 1;
    }
}

// 0x00673C5C
void AcPlayer::BeginBeans(const PlayerState*)
{
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        PlaySitWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
    }
    PlayAnim(HumanAnimName::HANDTOOL_MAMEMAKI_1, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
    const u16 rotateY = m_Rotation.y.value;
    math::Angle16Vec3 rotation;
    SetBeanRotation(rotation, 0, rotateY, 0);
    m_Model.GetBonePosition(&m_LeftHandPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], true);
    const bool isStarted = SeadParticle::Start(&m_BeanEffect, PARTICLE_CGU_ITM_BEAN_THROW, &m_LeftHandPosition,
                                               &rotation, &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT);
    if (isStarted) {
        m_Unk = 0;
    }
    if (isStarted) {
        const bool isAutoCamp = stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent());
        if (isAutoCamp) {
            m_BeanEffect.SetFigureVelocityScale(PLAYER_CONST_887870);
            m_BeanEffect.SetDirectionalVelocityScale(PLAYER_CONST_887874);
        }
        m_BeanEffect.SetUserData(this);
        m_Model.GetBonePosition(&m_LeftHandPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], true);
        m_BeanEffect.SetTransform(&m_LeftHandPosition, &rotation, true);
        if (isAutoCamp) {
            m_BeanEffect.SetPtclCallback(BeanCallbackAutoCamp, -1);
        } else {
            m_BeanEffect.SetPtclCallback(BeanCallback, -1);
        }
    }
    PlaySe(SE_ACT_MAME_THROW, false);
}

// 0x00674030 (name is ours)
void AcPlayer::OnCatchSeaCreature(const SvFgName& item)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || IsDreamNetgame() || IsCurrentTour(isfactory::TOUR_TYPE_DIVING, TourData::TOUR_ANY)) {
        return;
    }
    UnlockItem(item);
    SvAddActivity(SV_ACTIVITY_SEA_CREATURE_CAUGHT, 1);
    AddBadgeValue(SV_BADGE_VALUE_SEA_CREATURES, 1);
    UpdateCaughtSeaCreatureSize(item);
    SvPlayerInitiative* initiative = GetInitiativeOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (initiative != NULL) {
        initiative->AddProgress(SvInitiative::DiveDeep, 1);
        switch (item.GetFgNameId()) {
        case SvFgName::NAME_SPIDER_CRAB:
            initiative->AddProgress(SvInitiative::SpiderCrab, 1);
            break;
        case SvFgName::NAME_HORSESHOE_CRAB:
            initiative->AddProgress(SvInitiative::HorseshoeCrab, 1);
            break;
        case SvFgName::NAME_GIANT_ISOPOD:
            initiative->AddProgress(SvInitiative::GiantIsopod, 1);
            break;
        }
    }
    SvCensus* census = GetCensus();
    census->AddSeaCreaturesCaught(1);
    census->AddSeaCreatureCatch(item::GetIndex(item), 1);
}

// 0x006741B4
bool AcPlayer::Func6741B4(bool isUnknown)
{
    const bool wasUnknown7 = m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_7);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_7);
    if (m_NextAction >= PLAYER_ACTION_NUM) {
        // (no next action)
        if (m_CurrentAction != PlayerAction::IDLE && !DoAction(PlayerAction::IDLE, NULL, false)) {
            m_ActionFlags.Set(ACTION_FLAG_UNKNOWN_7, wasUnknown7);
            return false;
        }
        Func5C7E8C(0);
        return true;
    }
    const bool needRetrieveTool = m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL);
    UnknownAAEAD4& flags = g_PlayerWork.flags;
    bool isHeldItemKept = false;
    if (m_NextAction == PlayerAction::IDLE) {
        SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
        const SvFgName* held = player != NULL ? player->playerAppearance.playerOutfit.GetHeldItem() : &SvFgName::s_Empty;
        if (Func76BA8C(held) && !m_Model.m_Outfit.GetHeldItem()->IsEmpty() && needRetrieveTool) {
            if (GetItemParamKind(m_Model.m_Outfit.GetHeldItem()) == item::PARAM_KIND_UMBRELLA) {
                if (!Func5C2244()) {
                    m_NextAction = PlayerAction::UMBRELLA_OPEN;
                } else {
                    isHeldItemKept = true;
                }
                if (flags.flags0 & UnknownAAEAD4::FLAG0_UNKNOWN_6) {
                    flags.flags0 &= ~UnknownAAEAD4::FLAG0_UNKNOWN_6;
                }
            } else if (flags.flags0 & UnknownAAEAD4::FLAG0_UNKNOWN_6) {
                flags.flags0 &= ~UnknownAAEAD4::FLAG0_UNKNOWN_6;
            } else if (!Func5C2834() && !Func5C2244()) {
                m_NextAction = PlayerAction::PUTAWAY_HELD_ITEM_TALK;
            } else {
                isHeldItemKept = true;
            }
        }
    }
    if (!isHeldItemKept && (flags.flags0 & UnknownAAEAD4::FLAG0_STAGE_ANNOUNCEMENT)) {
        // (a waiting announcement)
        flags.flags0 &= ~UnknownAAEAD4::FLAG0_STAGE_ANNOUNCEMENT;
        if (!m_State.flags2.Test(PlayerState::FLAG2_SITTING) && !m_State.flags.Test(PlayerState::FLAG_SWIMMING) &&
            !m_State.flags2.Test(PlayerState::FLAG2_SLEEPING)) {
            if (!isUnknown) {
                m_ActionFlags.On(ACTION_FLAG_UNKNOWN_58);
            }
            if (Func67FAF8(&g_PlayerWork.stage.announcement, 0)) {
                return true;
            }
        }
    }
    switch (m_NextAction) {
    case PlayerAction::IDLE:
        Func5C7E8C(0);
        StartIdle(GetInterruptIdleFrame());
        return true;
    case PlayerAction::PUTAWAY_HELD_ITEM_TALK:
        if (!isUnknown) {
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_58);
        }
        StartPutawayHeldItemTalk(false, 1, 0);
        return true;
    case PlayerAction::UMBRELLA_OPEN:
        if (!isUnknown) {
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_58);
        }
        StartUmbrellaOpen(0);
        return true;
    default:
        if (m_CurrentAction == m_NextAction) {
            return true;
        }
        if (!isUnknown) {
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_58);
        }
        if (DoAction(static_cast<PlayerAction::Name>(m_NextAction), NULL, false)) {
            Func5C7E8C(0);
        }
        return true;
    }
}

// 0x00674490 (name is ours)
bool AcPlayer::DoEmoticonAction(EmoticonId emoticon, u32 endKind, u32 delay, u32 duration, u32 isCameraSet,
                                const math::Angle16* angle, u32 npcNotify, u32 isLoop)
{
    if (IsActive() || emoticon == EMOTICON_NONE || emoticon > EMOTICON_MAX) {
        return false;
    }
    PlayerState* state = GetScratchState();
    ActionEmoticon* data = state->GetActionData<ActionEmoticon>();
    data->emoticon = emoticon;
    data->endKind = endKind;
    data->delay = delay;
    data->duration = duration;
    data->npcNotify = npcNotify;
    data->isCameraSet = isCameraSet;
    if (angle != NULL) {
        data->angle = angle->value;
        data->hasAngle = true;
    } else {
        data->angle = m_Rotation.y.value;
        data->hasAngle = false;
    }
    data->isLoop = isLoop;
    return DoAction(PlayerAction::EMOTICON, state, false);
}

// 0x00674670 (name is ours)
bool AcPlayer::StartCeremonyTreeHold(const math::Angle16* angle, const nn::math::VEC3* position)
{
    PlayerState* state = GetScratchState();
    ActionCeremonyTreeHold* data = state->GetActionData<ActionCeremonyTreeHold>();
    data->position.Set(static_cast<const nn::math::VEC3&>(m_Position));
    s32 rotation = m_Rotation.y.value + angle->value;
    data->angle = static_cast<u8>(rotation >> 8);
    if (position != NULL) {
        data->position.Set(*position);
    }
    return DoAction(PlayerAction::CEREMONY_TREE_HOLD, state, false);
}

// 0x00682B58 (name is ours)
bool AcPlayer::TryStartSitToolAction()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return false;
    }
    if (m_Stamps[2].unknown10[3] == 0) {
        return false;
    }
    if (Func7636DC()) {
        if (GetItemParamKind(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty
                                                                                 : m_Model.GetToolItem()) ==
                item::PARAM_KIND_WATERING_CAN &&
            DoAction(PlayerAction::RAISE_WATERING_CAN, NULL, false)) {
            return true;
        }
        if (StartToolAction(PlayerAction::DRINK, item::PARAM_KIND_DRINK, false)) {
            return true;
        }
        if (TryStartUmbrellaRotate(false)) {
            return true;
        }
        if (StartToolAction(PlayerAction::BEANS, item::PARAM_KIND_BEANS, false)) {
            return true;
        }
        if (StartToolAction(PlayerAction::HANDTOOL_EAT, item::PARAM_KIND_ICE_CREAM, false)) {
            return true;
        }
        SvFgName tool(*(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem()));
        if (GetItemParamKind(&tool) == item::PARAM_KIND_SPARKLER && StartFireSetoff(&tool)) {
            return true;
        }
    } else if (!Func4DED78(PLAYER_CONST_887AE0)) {
        return false;
    }
    // the blowing tools
    if (StartToolAction(PlayerAction::BLOW_BUBBLE, item::PARAM_KIND_BUBBLE_WAND, false)) {
        return true;
    }
    if (StartToolAction(PlayerAction::BLOW_DANDELION_1, item::PARAM_KIND_DANDELION_PUFFS, false)) {
        return true;
    }
    if (StartToolAction(PlayerAction::BLOW_DANDELION_2, item::PARAM_KIND_PINWHEEL, false)) {
        return true;
    }
    if (StartToolAction(PlayerAction::HANDTOOL_BLOW, item::PARAM_KIND_TWEETER, false)) {
        return true;
    }
    return false;
}

// 0x006787F4 (name is ours)
bool AcPlayer::CheckStartButtonActions(bool isCheckOnly)
{
    if (m_State.flags2.m_Bits & (1 << PlayerState::FLAG2_SITTING)) {
        return false;
    }
    if (m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    // the blowing tools in the hand
    if (GetItemParamKind(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem()) !=
            item::PARAM_KIND_NONE &&
        Func4DED78(PLAYER_CONST_887AE0)) {
        switch (GetItemParamKind(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty
                                                                                     : m_Model.GetToolItem())) {
        case item::PARAM_KIND_BUBBLE_WAND:
            if (StartToolAction(PlayerAction::BLOW_BUBBLE, item::PARAM_KIND_BUBBLE_WAND, isCheckOnly)) {
                return true;
            }
            break;
        case item::PARAM_KIND_DANDELION_PUFFS:
            if (StartToolAction(PlayerAction::BLOW_DANDELION_1, item::PARAM_KIND_DANDELION_PUFFS, isCheckOnly)) {
                return true;
            }
            break;
        case item::PARAM_KIND_PINWHEEL:
            if (StartToolAction(PlayerAction::BLOW_DANDELION_2, item::PARAM_KIND_PINWHEEL, isCheckOnly)) {
                return true;
            }
            break;
        case item::PARAM_KIND_TWEETER:
            if (StartToolAction(PlayerAction::HANDTOOL_BLOW, item::PARAM_KIND_TWEETER, isCheckOnly)) {
                return true;
            }
            break;
        default:
            break;
        }
    }
    // a hole under the player on the outdoor field (with the input of this frame): the player falls in
    if (m_Stamps[2].unknown10[3] == 0) {
        return false;
    }
    if (__fabsf(m_Position.y - FdInfo::GetHeightOrBgHeight(static_cast<const nn::math::VEC3&>(m_Position),
                                                                   FIELD_NAME_CURRENT)) <= 1.0f) {
        const s32 x = m_MapPosition.x;
        const s32 z = m_MapPosition.z;
        Field* field = FdInfo::GetCurrentField();
        if (field != NULL) {
            const SvFgName* fg = field->GetFg(x, z, 0);
            if (fg != NULL && fg->IsName(SvFgName::NAME_HOLE) && stage::IsOutdoorField()) {
                if (isCheckOnly) {
                    return true;
                }
                s32 pitfall = fgobj::RequestPitfall(x, z);
                if (pitfall < 0) {
                    pitfall = fgobj::RequestUnknown1E(x, z);
                }
                if (pitfall != -1) {
                    m_Unknown844 = pitfall;
                    StartBeginFallInHole(x, z);
                } else {
                    RecoverToNearbyUnit(true);
                }
                return true;
            }
        }
    }
    if (TryStartFillHole(isCheckOnly)) {
        return true;
    }
    if (m_CurrentAction != PlayerAction::SIGNBOARD_WAIT && TryStartReleaseAction(isCheckOnly)) {
        return true;
    }
    return TryStartPressAction(isCheckOnly);
}

// 0x0018116C (name is ours)
bool AcPlayer::IsHoleOrPattern(const SvFgName* fg)
{
    return fg->IsName(SvFgName::NAME_HOLE) || fg->IsName(SvFgName::NAME_PATTERN);
}

// 0x0067CC90 (name is ours)
bool AcPlayer::TryStartFillHole(bool isCheckOnly)
{
    if (m_Stamps[2].unknown10[3] == 0) {
        return false;
    }
    if (!m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_Y)) {
        return false;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        s32 x;
        s32 z;
        if (FindFgInFront(&x, &z, NULL, FdInfo::UNIT_WORLD_SIZE_ZF * 0.65f, IsHoleOrPattern, 0x1555)) {
            Field* field = FdInfo::GetCurrentField();
            if (field != NULL) {
                const SvFgName* fg = field->GetFg(x, z, 0);
                // (a pattern only with a valid own save)
                if (fg != NULL && (!fg->IsName(SvFgName::NAME_PATTERN) || PlayerIsOwnSaveValid())) {
                    if (isCheckOnly) {
                        return true;
                    }
                    const s32 request = fgobj::RequestUnknown07(x, z);
                    if (request != -1) {
                        m_Unknown844 = request;
                        if (StartFillHoleWait(x, z)) {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return TryStartPickUp(isCheckOnly);
}

// 0x00678AB0 (name is ours)
bool AcPlayer::TryStartPickUp(bool isCheckOnly)
{
    if (stage::IsInPrivateRoom()) {
        SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
        SvPlayerInventory* inventory = player != NULL ? &player->inventory : NULL;
        const bool isPocketsFull = inventory != NULL && inventory->FindEmptySlot() < 0;
        m_FtrSearchIndex = BsFtrMgr::SearchFtrOfPlayer(&m_FtrSearch, 0);
        nn::math::VEC3 target = m_FtrSearch.position;
        target.y += m_FtrSearch.radius;
        PlayerStageUnknown18* handler = g_PlayerWork.stage.unk_0x18;
        const u8 roomState = stage::GetPrivateRoomState();
        if (m_FtrSearchIndex >= 0) {
            // a furniture actor
            if (handler != NULL) {
                handler->vf_0x00();
                return false;
            }
            if (roomState == 3) {
                if (!isCheckOnly) {
                    StartMessage(SYS_ERROR_EXHIBITION_COMPANY, ANNOUNCEMENT_FILE_SYS_ERROR, &target);
                }
                return true;
            }
            if (roomState == 2) {
                if (!isCheckOnly) {
                    StartMessage(SYS_ERROR_ROOM_COMPANY, ANNOUNCEMENT_FILE_SYS_ERROR, &target);
                }
                return true;
            }
            if (isPocketsFull && m_FtrSearch.baseItem.CanBeInInventory()) {
                if (!isCheckOnly) {
                    StartMessage(SYS_PLAYER_POCKETS_FULL_CLEAN_UP, ANNOUNCEMENT_FILE_SYS_PLAYER, &target);
                }
                return true;
            }
            if (isCheckOnly) {
                return true;
            }
            return DoAction(PlayerAction::PICK_UP_FTR, NULL, false);
        }
        if (m_FtrSearchIndex != -2 && m_FtrSearchIndex != -3) {
            return false;
        }
        // an item on the ground
        if (handler != NULL) {
            handler->vf_0x00();
            return false;
        }
        if (roomState == 3) {
            if (!isCheckOnly) {
                StartMessage(SYS_ERROR_EXHIBITION_COMPANY, ANNOUNCEMENT_FILE_SYS_ERROR, &target);
            }
            return true;
        }
        if (roomState == 2) {
            if (!isCheckOnly) {
                StartMessage(SYS_ERROR_ROOM_COMPANY, ANNOUNCEMENT_FILE_SYS_ERROR, &target);
            }
            return true;
        }
        if (isPocketsFull) {
            if (!isCheckOnly) {
                StartMessage(SYS_PLAYER_POCKETS_FULL_CLEAN_UP, ANNOUNCEMENT_FILE_SYS_PLAYER, &target);
            }
            return true;
        }
        if (isCheckOnly) {
            return true;
        }
        s32 x;
        s32 z;
        FdInfo::ToUnit(x, z, m_FtrSearch.position);
        return RequestPickUpAt(x, z, m_FtrSearchIndex != -3, m_FtrSearch.unk19 == 2, false);
    }
    if (!stage::IsOutdoorField()) {
        return false;
    }
    return RequestPickUpAt(-1, -1, 0, 0, isCheckOnly);
}

// 0x0067B7D0 (name is ours)
void AcPlayer::PrepareDoAction(u8 previous, u8 next)
{
    (void)previous;
    m_ActionFlags.On(ACTION_FLAG_NEED_PROCESS);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_1);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_2);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_3);
    const PlayerActionInfo* info = GetPlayerActionInfo(next);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && info != NULL) {
        const bool isOrder5 = demo::IsOrder5Running();
        const u32 pose = info->unknown5 >> 4;
        bool needsOrder5;
        if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_7) || (pose < 7 && pose == PlayerActionInfo::TALK_POSE_UNKNOWN_6)) {
            needsOrder5 = true;
        } else if ((pose >= 7 || pose == PlayerActionInfo::TALK_POSE_NONE) &&
                   (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || demo::IsAnyOrder())) {
            needsOrder5 = true;
        } else {
            needsOrder5 = false;
        }
        if (isOrder5 != needsOrder5) {
            if (needsOrder5) {
                if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                    Func5C22B4(m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_58));
                }
            } else if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                PlayerEndDemoOrder5();
            }
        }
        const u32 talkPose = info->unknown5 >> 4;
        if (talkPose < 7 && (talkPose == PlayerActionInfo::TALK_POSE_STAND || talkPose == PlayerActionInfo::TALK_POSE_SIT ||
                             talkPose == PlayerActionInfo::TALK_POSE_LIE || talkPose == PlayerActionInfo::TALK_POSE_SWIM ||
                             talkPose == PlayerActionInfo::TALK_POSE_UNKNOWN_1)) {
            m_NextAction = info->nextAction < PLAYER_ACTION_NUM ? info->nextAction : 0;
        }
    }
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_58);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (!Func76BA8C(GetNetPlayerTool(m_PlayerNo))) {
            SetToolScale(0.0f);
            return;
        }
        if (info == NULL) {
            return;
        }
        if ((GetItemParamKind(m_Model.m_Outfit.GetHeldItem()) != item::PARAM_KIND_UMBRELLA && Func5C2834()) ||
            Func5C2244()) {
            SetToolScale(0.0f);
            return;
        }
        switch (info->toolVisibility) {
        case PlayerActionInfo::TOOL_VISIBILITY_HIDE:
            SetToolScale(0.0f);
            return;
        case PlayerActionInfo::TOOL_VISIBILITY_SHOW: {
            const u32 pose = info->unknown5 >> 4;
            if (pose < 7 && pose == PlayerActionInfo::TALK_POSE_UNKNOWN_6) {
                return;
            }
            SetToolScale(1.0f);
            return;
        }
        case PlayerActionInfo::TOOL_VISIBILITY_HIDE_IN_DIALOG:
            if (m_State.flags2.m_Bits & (1 << PlayerState::FLAG2_DIALOG)) {
                SetToolScale(0.0f);
            } else {
                SetToolScale(1.0f);
            }
            return;
        default:
            return;
        }
    }
    // another player
    const bool isRetrieve = m_State.flags.Test(PlayerState::FLAG_RETRIEVE_TOOL);
    if (next == PlayerAction::PUTAWAY_HELD_ITEM || next == PlayerAction::PUTAWAY_HELD_ITEM_TALK ||
        next == PlayerAction::UMBRELLA_OPEN || next == PlayerAction::UMBRELLA_PUTAWAY) {
        return;
    }
    if (Func76BA8C(GetNetPlayerTool(m_PlayerNo))) {
        SetToolScale(isRetrieve ? 0.0f : 1.0f);
    } else {
        SetToolScale(0.0f);
    }
    if (next != PlayerAction::IDLE) {
        return;
    }
    if (!Func76BA8C(GetNetPlayerTool(m_PlayerNo))) {
        return;
    }
    const SvFgName tool(*GetNetPlayerTool(m_PlayerNo));
    if (tool.IsEmpty()) {
        return;
    }
    SetToolScale(1.0f);
    m_State.flags.Clear(PlayerState::FLAG_RETRIEVE_TOOL);
    m_Outfit.heldItem = tool;
    ApplyAppearance();
}

// 0x00678DD8 (name is ours)
bool AcPlayer::StartCeremonyTreePut(const nn::math::VEC3* position, const math::Angle16* angle, u8 isNoTalk)
{
    PlayerState* state = GetScratchState();
    ActionCeremonyTreePut* data = state->GetActionData<ActionCeremonyTreePut>();
    data->isNoTalk = isNoTalk;
    data->position.Set(static_cast<const nn::math::VEC3&>(m_Position));
    data->angle = static_cast<s16>(m_Rotation.y.value) >> 8;
    if (position != NULL) {
        data->position.Set(*position);
    }
    if (angle != NULL) {
        data->angle = static_cast<s16>(angle->value) >> 8;
    }
    return DoAction(PlayerAction::CEREMONY_TREE_PUT, state, false);
}

// 0x00674BB0 (name is ours)
void AcPlayer::PutHalloweenChangeEffect()
{
    PlaySe(SE_ACT_HALLOWEEN_TRICK_CHANGE, false);
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        return;
    }
    nn::math::VEC3 position = m_MapPositionF;
    const u32 slot = m_State.GetActionData<ActionHalloweenChange>()->slot;
    if (slot > 50) {
        return;
    }
    switch (slot) {
    case SvPlayerOutfit::SLOT_HAT:
    case SvPlayerOutfit::SLOT_ACCESSORY: {
        // at the head
        const nn::math::VEC3* head = static_cast<const nn::math::VEC3*>(vf_0x5C());
        if (head != NULL) {
            position = *head;
            position.y += 19.0f;
        }
        break;
    }
    case SvPlayerOutfit::SLOT_BOTTOM_WEAR:
        m_Model.GetBonePosition(&position, m_Model.m_BoneIndices[HumanModel::BONE_WAIST], true);
        position.y += 8.0f;
        break;
    case SvPlayerOutfit::SLOT_SOCKS:
    case SvPlayerOutfit::SLOT_SHOES:
        position.y += 15.0f;
        break;
    default:
        m_Model.GetBonePosition(&position, m_Model.m_BoneIndices[HumanModel::BONE_CHEST], true);
        position.y += 13.0f;
        break;
    }
    if (BsCamera::s_pInstance != NULL) {
        const nn::math::VEC3 eye = BsCamera::s_pInstance->m_pCamera->m_Eye;
        Actor::CalcAngleY(&position, &eye);
        const nn::math::VEC3 offset(0.0f, PLAYER_CONST_887C18, 10.0f);
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        SeadParticle::Start(PARTICLE_CGU_PLY_PKN_CHANGE, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
    }
}

// 0x00674D98 (name is ours)
bool AcPlayer::UpdateArrival()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return false;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_ARRIVED)) {
        if (!TestAndOnFlag(m_ActionFlags, ACTION_FLAG_UNKNOWN_49)) {
            demo::EndOrder0Or3();
        }
        return true;
    }
    m_ActionFlags.On(ACTION_FLAG_IS_ARRIVED);
    PlayerSetArrivalType(0);
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_56)) {
        StartFaint(0);
    } else if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_UNKNOWN_57)) {
        DoAction(PlayerAction::CEREMONY_COMPLETE, NULL, false);
    }
    return true;
}

// 0x00674E40
void AcPlayer::UpdateEmoticon()
{
    const ActionEmoticon* data = m_State.GetActionData<ActionEmoticon>();
    const u8 emoticon = data->emoticon;
    const math::Angle16 angle = {data->angle};
    const bool hasAngle = data->hasAngle;
    const u8 endKind = data->endKind;
    const u8 delay = data->delay;
    const u8 npcNotify = data->npcNotify;
    const bool isLoop = data->isLoop;
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    const bool isRemote = !isControlled;
    if (m_State.flags.Test(PlayerState::FLAG_SITTING_BOAT)) {
        const nn::math::VEC3 position = GetBoatSeatPosition();
        m_Position = position;
        m_BackupPosition = position;
        m_Unknown53C.Set(VEC3_ZERO);
        const math::Angle16 boatAngle = GetBoatAngleY();
        m_Rotation.y = boatAngle;
        m_BackupRotation.y = boatAngle;
    }
    if (isRemote && (npcNotify == 0 || m_ActionFlags.Test(ACTION_FLAG_EMOTE_DONE))) {
        return;
    }
    if (isControlled) {
        // the player looks at the actor it talks to
        DemoActor* actor = demo::GetTalkActor();
        if (actor != NULL && !actor->IsFlag3()) {
            const nn::math::VEC3* head = static_cast<const nn::math::VEC3*>(actor->vf_0x60());
            if (head != NULL) {
                nn::math::VEC3 target = *head;
                target.y = PLAYER_CONST_8878BC + target.y;
                m_Model.m_HeadCtrl.SetTarget(&target, 20, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[1]);
            }
        }
    }
    if (hasAngle) {
        TurnTo(angle.value, 5, 0x3000, 0x200);
    }
    if (delay != 0) {
        const bool isWaiting = m_Unknown5BA[4] != 0;
        if (isWaiting) {
            ToolBank::CountDown(&m_Unknown5BA[4]);
        }
        if (isWaiting) {
            if (m_Unknown5BA[4] != 0) {
                goto turn;
            }
            StartEmoticon(emoticon);
        }
    }
    if (m_Unknown5BA[4] != 0) {
        goto turn;
    }
    if (isControlled) {
        if (m_State.flags.Test(PlayerState::FLAG_SWIMMING) && PlayerIsStandingNpcEmoticon() && TryStartJellySting()) {
            return;
        }
        if (emoticon == EMOTICON_SHRUNK_FUNK_SHUFFLE && m_Unknown5BA[5] == 0 && (endKind == 1 || endKind == 3) &&
            TryInterruptByInput(false)) {
            return;
        }
    }
    if (UpdateEmoticonFrame(emoticon, !isLoop)) {
        if (m_Unknown5BA[3] == 0) {
            if (isControlled) {
                EndEmoticonAction();
            } else {
                switch (endKind) {
                case 2:
                    PlayMenuThinkAnim(8.0f);
                    break;
                case 3:
                    PlayWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
                    break;
                default:
                    m_ActionFlags.On(ACTION_FLAG_EMOTE_DONE);
                    // fall through
                case 1:
                    PlayWaitAnim(10.0f);
                    break;
                }
            }
        }
        if (m_Unknown5BA[3] != 0) {
            ToolBank::CountDown(&m_Unknown5BA[3]);
        }
    }
    if (m_Unknown5BA[5] != 0) {
        ToolBank::CountDown(&m_Unknown5BA[5]);
    }
turn:
    if (isRemote) {
        TurnTo(static_cast<s16>(m_State.rotation), 11, 4096, 256);
    }
}

// 0x00675238
void AcPlayer::UpdateDiveCatch()
{
    ActionDiveCatch* data = m_State.GetActionData<ActionDiveCatch>();
    bool isPocketsFull = data->isPocketsFull != 0;
    const bool isAllCaught = data->isAllCaught != 0;
    bool isEncyclopedia = data->isEncyclopedia != 0;
    bool canSwap = data->canSwap != 0;
    SvFgNameWord item(&data->item);
    u32 index = 0;
    if (item.GetKind() == item::KIND_DIVE_FISH) {
        index = item::GetIndex(item);
    }
    const u8 kind = item.GetKind();
    s32 number = SYS_GET_DIVING_DREAM;
    if (!IsDreamNetgame()) {
        if (IsCurrentTour(isfactory::TOUR_TYPE_DIVING, TourData::TOUR_ANY)) {
            const u8 result = GetTourUnknown1D();
            if (result == 1) {
                number = SYS_GET_DIVING_TOUR_WORTH;
            } else if (result == 2 && !Func658244(&item)) {
                number = SYS_GET_DIVING_TOUR_NOT_TARGET;
            } else {
                number = SYS_GET_DIVING_TOUR_CAUGHT;
            }
        } else if (kind == item::KIND_DIVE_FISH_EGG) {
            number = SYS_GET_DIVING_DIVE_FISH_EGG;
            isEncyclopedia = false;
        } else {
            number = SYS_GET_DIVING_DIVE_FISH_0 + index;
        }
    }
    const f32 frame = m_Model.GetAnimFrame(0);
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::SWIM_GET_1);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    // the item grows in the hand until 5 frames before the end
    const u32 scaleTo = static_cast<u32>(frameSize) - 5;
    ItemMoveFrames frames;
    frames.moveBegin = 0;
    frames.moveEnd = 0;
    frames.scaleTo = scaleTo;
    frames.scaleFrom = scaleTo >> 1;
    nn::math::VEC3 target;
    m_State.position.GetPosition(&target);
    StepTo(&target);
    TurnTo(0, 9, 4096, 256);
    s32 noRoomNumber = SYS_GET_DIVING_NO_ROOM_LET_GO;
    if (canSwap) {
        if (item.IsName(SvFgName::NAME_SEAWEED) || item.IsName(SvFgName::NAME_SEA_GRAPES)) {
            noRoomNumber = SYS_GET_DIVING_NO_ROOM_SWAP_OR_FORGET;
        } else if (kind == item::KIND_DIVE_FISH) {
            noRoomNumber = SYS_GET_DIVING_NO_ROOM_SWAP_OR_LET_GO;
        } else {
            noRoomNumber = SYS_GET_DIVING_NO_ROOM_SWAP_OR_DROP;
        }
    }
    nn::math::VEC3* releasePosition = &m_DiveReleasePosition;
    if (m_Model.m_AnimIds[0] == HumanAnimName::SWIM_GET_1) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) &&
            m_Model.IsAnimFramePassed(static_cast<f32>(PLAYER_CONST_887C54), 0)) {
            StartCameraState3();
        }
        UpdateDiveRiseEffects(false);
        if (m_Model.IsAnimFramePassed(57.0f, 0) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
            m_Model.GetBonePosition(&m_LeftHandPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], true);
            SeadParticle::Start(PARTICLE_CGU_ITM_SWIMGET, &m_LeftHandPosition, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true,
                                SeadParticle::GROUP_DEFAULT);
        }
        const nn::math::VEC3* toOffset = &VEC3_ZERO;
        if (!item.IsInsectOrFish()) {
            toOffset = GetHandItemOffset();
        }
        // (the start position is not set: the item does not move, the original reads it uninitialized)
        nn::math::VEC3 position;
        MoveItemToHand(&position, item, &frames, frame, GetShowItemOffset(), toOffset, 0);
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Model.IsAnimFramePassed(49.0f, 0)) {
            SvFgNameWord caught(&data->item);
            const s32 value = GetQuarterPrice(&caught);
            if (kind == item::KIND_DIVE_FISH) {
                CountSeaCreatureCatch(caught, isPocketsFull);
            }
            // the item is let go at a random place of water in front of the player (or where the player is)
            u32 i;
            nn::math::VEC3 place;
            for (i = 0; i < 10; i++) {
                GetPositionTo(place, math::Angle16::Make(GetRandom(0x2000) - 0x1000), FdInfo::UNIT_WORLD_SIZE_ZF, true);
                if (Func6F9D80(&place, FdInfo::UNIT_WORLD_SIZE_HALF_XF)) {
                    break;
                }
            }
            if (i >= 10) {
                place = m_Position;
            }
            *releasePosition = place;
            if (isPocketsFull && !IsCurrentTour(isfactory::TOUR_TYPE_DIVING, TourData::TOUR_ANY)) {
                if (isAllCaught) {
                    if (isEncyclopedia) {
                        Request(true, "SYS_Get_Diving", number, SYS_GET_DIVING_ENCYCLOPEDIA, SYS_GET_DIVING_ALL_CAUGHT_1,
                                SYS_GET_DIVING_ALL_CAUGHT_2, noRoomNumber, 0, caught, value, -1, -1, -1, -1);
                    } else {
                        Request(true, "SYS_Get_Diving", number, SYS_GET_DIVING_ALL_CAUGHT_1, SYS_GET_DIVING_ALL_CAUGHT_2,
                                noRoomNumber, -1, 0, caught, value, -1, -1, -1, -1);
                    }
                } else if (isEncyclopedia) {
                    Request(true, "SYS_Get_Diving", number, SYS_GET_DIVING_ENCYCLOPEDIA, noRoomNumber, -1, -1, 0, caught,
                            value, -1, -1, -1, -1);
                } else {
                    Request(true, "SYS_Get_Diving", number, noRoomNumber, -1, -1, -1, 0, caught, value, -1, -1, -1, -1);
                }
            } else if (isAllCaught) {
                if (isEncyclopedia) {
                    Request(true, "SYS_Get_Diving", number, SYS_GET_DIVING_ENCYCLOPEDIA, SYS_GET_DIVING_ALL_CAUGHT_1,
                            SYS_GET_DIVING_ALL_CAUGHT_2, -1, 0, caught, value, -1, -1, -1, -1);
                } else {
                    Request(true, "SYS_Get_Diving", number, SYS_GET_DIVING_ALL_CAUGHT_1, SYS_GET_DIVING_ALL_CAUGHT_2, -1,
                            -1, 0, caught, value, -1, -1, -1, -1);
                }
            } else if (isEncyclopedia) {
                Request(true, "SYS_Get_Diving", number, SYS_GET_DIVING_ENCYCLOPEDIA, -1, -1, -1, 0, caught, value, -1,
                        -1, -1, -1);
            } else {
                Request(true, "SYS_Get_Diving", number, -1, -1, -1, -1, 0, caught, value, -1, -1, -1, -1);
            }
        }
        if (m_Model.IsAnimFinished(0)) {
            data->isAnimFinished = true;
            PlayAnim(HumanAnimName::SWIM_GET_WAIT_1, 0.0f, 1, 1.0f, 0, GetPlayerConst887C4C(),
                       GetPlayerConst887C50(), GetPlayerConst887C50(), 1);
        }
    } else {
        const nn::math::VEC3* toOffset = &VEC3_ZERO;
        if (!item.IsInsectOrFish()) {
            toOffset = GetHandItemOffset();
        }
        SvFgNameWord held(&data->item);
        SetItem88CAtHand(held, toOffset, 0, 1.0f);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Unknown79_3) {
        if (IsCurrentTour(isfactory::TOUR_TYPE_DIVING, TourData::TOUR_ANY)) {
            isPocketsFull = true;
            canSwap = false;
        }
        if (isAllCaught) {
            const s32 current = GetBeginNumber();
            if (current == SYS_GET_DIVING_ALL_CAUGHT_1) {
                if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_UNKNOWN_2)) {
                    EndFanfares(-1);
                    StartFanfareComplete(false, false);
                }
            } else if (current == SYS_GET_DIVING_ALL_CAUGHT_2) {
                StartNetCatchPutaway(&item, isPocketsFull, !canSwap, releasePosition);
            }
        } else {
            FinishCatchMessage(&item, isPocketsFull, !canSwap, releasePosition);
        }
    }
}

// 0x00675BE0
void AcPlayer::UpdateJellyStingBegin()
{
    const u32 slot = m_Model.IsArmAnimPlaying();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    if (m_Model.GetAnimPlayMode(slot) == g3d::FrameController::PLAY_MODE_ONETIME && m_Model.IsAnimFinished(slot)) {
        PlayAnim(HumanAnimName::SWIM_STING_DOWN_2, 0.0f, 1, 1.0f, 0, 4.0f, 4.0f, 4.0f, 1);
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            DoAction(PlayerAction::JELLY_STING, NULL, false);
        }
    }
}

// 0x00675CC8
void AcPlayer::UpdateUseMegaphone()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    if (m_Unknown5BA[3] != 0) {
        ToolBank::CountDown(&m_Unknown5BA[3]);
        if (m_Unknown5BA[3] != 0) {
            return;
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        DoAction(PlayerAction::MEGAPHONE_FAIL, NULL, false);
    } else {
        PlayAnim(HumanAnimName::MEGAPHONE_POSE_WAIT_1, 0.0f, 1, 1.0f, 0, 4.0f, 4.0f, 4.0f, 1);
    }
}

// 0x00675DA8
void AcPlayer::UpdateUmbrellaRotate()
{
    const u32 slot = m_Model.IsArmAnimPlaying();
    if (m_Model.m_AnimIds[slot] != HumanAnimName::UMB_ROTATE_1) {
        return;
    }
    // in rain the umbrella splashes water from the bone "eff" of the umbrella
    SeadParticleHandle* effect = &m_UmbrellaEffect;
    if (m_Model.IsAnimFramePassed(1.0f, slot)) {
        if (IsWeatherRain() && effect->GetEmitterSet() == NULL) {
            ToolBank* bank = m_Model.GetToolBank();
            nn::math::MTX34 matrix;
            if (bank != NULL && bank->GetBoneMatrix(&matrix, bank->m_EffectBoneIndex)) {
                SeadParticle::StartMatrix(effect, PARTICLE_CGU_ITM_UMBRELLASPLASH, &matrix, SeadParticle::GROUP_DEFAULT);
            }
        }
    } else if (m_Model.GetAnimFrame(slot) >= 1.0f && effect->GetEmitterSet() != NULL) {
        ToolBank* bank = m_Model.GetToolBank();
        nn::math::MTX34 matrix;
        if (bank != NULL && bank->GetBoneMatrix(&matrix, bank->m_EffectBoneIndex)) {
            effect->SetMatrixRT(&matrix);
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_Model.GetAnimFrame(slot);
        if (m_Model.IsAnimFinished(slot)) {
            PlayWaitAnim(4.0f);
            StartRest(8.0f);
        }
    } else if (m_Model.IsAnimFinished(slot)) {
        PlayWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
    }
}

// 0x00676018
void AcPlayer::UpdateScoopWait()
{
    const ActionScoopWait* data = m_State.GetActionData<ActionScoopWait>();
    const s8 x = data->x;
    const s8 z = data->z;
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        TurnToward(NULL);
        return;
    }
    if (m_Unknown844 < 0) {
        DoAction(PlayerAction::SCOOP_MISS, NULL, false);
        return;
    }
    if (!m_Model.IsAnimFramePassed(0.0f, 0)) {
        return;
    }
    const SvFgName* fg = GetCurrentFieldFg(x, z, 0);
    SvFgName item(fg != NULL ? *fg : SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_APPLE)));
    fgobj::ConvertLuckyClover(&item);
    item.ClearBuried();
    const u8 placeType = data->placeType;
    switch (fgobj::GetPlaceRequestState(m_Unknown844)) {
    case fgobj::PlaceRequest::STATE_IN_PROGRESS:
        return;
    case fgobj::PlaceRequest::STATE_SUCCESS:
        switch (placeType) {
        case fgobj::PLACE_TYPE_HIT_ITEM: {
            // a hard hit on an item that is not usual (no mail item, no rafflesia)
            const bool isHard = fg != NULL && !fg->IsUsual() && !fg->Func769190() && !fg->IsName(SvFgName::NAME_RAFFLESIA);
            PlayerState* state = GetScratchState();
            ActionScoopHit* hit = state->GetActionData<ActionScoopHit>();
            hit->x = x;
            hit->z = z;
            hit->isPlaceAction = false;
            hit->isHard = isHard;
            hit->isBreakRock = false;
            hit->stepBackPosition.Set(VEC3_ZERO);
            DoAction(PlayerAction::SCOOP_HIT, state, false);
            return;
        }
        case fgobj::PLACE_TYPE_HIT_COIN_STONE:
        case fgobj::PLACE_TYPE_BREAK_ROCK: {
            const bool isBreakRock = placeType == fgobj::PLACE_TYPE_BREAK_ROCK;
            PlayerState* state = GetScratchState();
            ActionScoopHit* hit = state->GetActionData<ActionScoopHit>();
            hit->x = x;
            hit->z = z;
            hit->isPlaceAction = true;
            hit->isHard = true;
            hit->isBreakRock = isBreakRock;
            hit->stepBackPosition.Set(VEC3_ZERO);
            DoAction(PlayerAction::SCOOP_HIT, state, false);
            return;
        }
        case fgobj::PLACE_TYPE_DIG_HOLE: {
            PlayerState* state = GetScratchState();
            ActionDigHole* dig = state->GetActionData<ActionDigHole>();
            dig->isStump = false;
            dig->unknown8 = 0;
            dig->item = SvFgName::s_Empty.GetWord();
            dig->x = x;
            dig->z = z;
            dig->isBuryAsk = false;
            dig->position.Set(m_Position);
            DoAction(PlayerAction::DIG_HOLE, state, false);
            return;
        }
        case fgobj::PLACE_TYPE_DIG_STUMP: {
            PlayerState* state = GetScratchState();
            ActionDigHole* dig = state->GetActionData<ActionDigHole>();
            dig->isStump = true;
            dig->unknown8 = 0;
            dig->item = item.GetWord();
            dig->x = x;
            dig->z = z;
            dig->isBuryAsk = false;
            dig->position.Set(m_Position);
            DoAction(PlayerAction::DIG_HOLE, state, false);
            return;
        }
        case fgobj::PLACE_TYPE_UNKNOWN_1A: {
            PlayerState* state = GetScratchState();
            ActionDigHole* dig = state->GetActionData<ActionDigHole>();
            dig->isStump = false;
            dig->unknown8 = 0;
            dig->item = SvFgName::s_Empty.GetWord();
            dig->x = x;
            dig->z = z;
            dig->isBuryAsk = true;
            dig->position.Set(m_Position);
            DoAction(PlayerAction::DIG_HOLE, state, false);
            return;
        }
        case fgobj::PLACE_TYPE_DIG_ITEM: {
            u8 kind = ActionDigOutItem::KIND_ITEM;
            if (IsCurrentTour(isfactory::TOUR_TYPE_TREASURE_HUNT, TourData::TOUR_ANY)) {
                SvPlayerInventory* inventory = GetInventoryOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
                if (inventory != NULL && inventory->Func72519C() != 16) {
                    kind = ActionDigOutItem::KIND_TOUR_PAIR;
                }
            }
            StartDigOutItem(x, z, &m_Position, &item, kind);
            return;
        }
        case fgobj::PLACE_TYPE_UNKNOWN_15:
            StartDigOutItem(x, z, &m_Position, &item, ActionDigOutItem::KIND_POCKETS_FULL);
            return;
        case fgobj::PLACE_TYPE_UNKNOWN_16:
            Func5BC160(&item);
            StartDigOutItem(x, z, &m_Position, &item, ActionDigOutItem::KIND_UNKNOWN_3);
            return;
        case fgobj::PLACE_TYPE_UNKNOWN_17:
            StartDigOutItem(x, z, &m_Position, &item, ActionDigOutItem::KIND_LETTERS_FULL);
            return;
        case fgobj::PLACE_TYPE_UNKNOWN_18:
            StartDigOutItem(x, z, &m_Position, &item, ActionDigOutItem::KIND_TOWN_OWNER);
            return;
        case fgobj::PLACE_TYPE_UNKNOWN_19:
            StartDigOutItem(x, z, &m_Position, &item, ActionDigOutItem::KIND_TOUR_NO_PAIR);
            return;
        case fgobj::PLACE_TYPE_FILL: {
            PlayerState* state = GetScratchState();
            ActionScoopFillHole* fill = state->GetActionData<ActionScoopFillHole>();
            fill->x = x;
            fill->z = z;
            fill->isBury = false;
            fill->unknown3 = 0;
            fill->unknown8 = 0;
            DoAction(PlayerAction::SCOOP_FILL_HOLE, state, false);
            return;
        }
        }
        break;
    }
    StartIdleOrRetrieveTool(8.0f, false);
}

// 0x00676554
void AcPlayer::UpdateFireSetoff()
{
    const u32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && anim != HumanAnimName::FIRE_SETOFF_1) {
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    ToolBank* bank = m_Model.GetToolBank();
    if (bank == NULL) {
        return;
    }
    if (anim == HumanAnimName::FIRE_SETOFF_1) {
        const SvFgName item(*m_Model.GetToolItem());
        // a sparkler, else a roman candle
        const bool isSparkler = item.GetFgNameId() == SvFgName::NAME_SPARKLER;
        if (isSparkler) {
            HoldSoundUnlessFinalizing(SE_ACT_SPARKLER_FIRE, true);
        } else {
            HoldSoundUnlessFinalizing(SE_ACT_ROMAN_CANDLE_FIRE, true);
        }
        nn::math::MTX34 matrix;
        if (!bank->IsAnimFinished() && bank->GetBoneMatrix(&matrix, bank->m_EffectBoneIndex)) {
            if (bank->IsAnimFramePassed(1.0f) && m_BlowEffect.GetEmitterSet() == NULL) {
                m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
                if (isSparkler) {
                    const nn::math::VEC3 position = GetToolEffectPosition(NULL);
                    SeadParticle::Start(&m_BlowEffect, PARTICLE_CGU_ITM_HANDFIREWORKS01, &position, &ANGLE16_VEC3_ZERO,
                                        &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT);
                } else {
                    SeadParticle::StartMatrix(&m_BlowEffect, PARTICLE_CGU_ITM_HANDFIREWORKS00, &matrix,
                                              SeadParticle::GROUP_DEFAULT);
                }
            }
            if (bank->GetAnimFrame() > 1.0f && m_BlowEffect.GetEmitterSet() != NULL) {
                if (isSparkler) {
                    const nn::math::VEC3 position = GetToolEffectPosition(NULL);
                    m_BlowEffect.SetTransform(&position, &ANGLE16_VEC3_ZERO, false);
                } else {
                    m_BlowEffect.SetMatrix(&matrix, 1.0f);
                }
            }
        }
    }
    if (!bank->IsAnimFinished()) {
        return;
    }
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_30);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartRest(6.0f);
    } else {
        PlayNmlWaitAnim(6.0f);
    }
}

// 0x00676860
void AcPlayer::UpdateEnterConnectionStair()
{
    const ActionEnterConnectionStair* data = m_State.GetActionData<ActionEnterConnectionStair>();
    ToolBank::CountDown(&m_Unknown5BA[3]);
    nn::math::VEC3 target(data->target[0] * 0.25f, data->target[1] * 0.25f, data->target[2] * 0.25f);
    target.y = FdInfo::GetHeight(target, FIELD_NAME_CURRENT);
    StepTo(&target);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    StepRotationYTo(angle);
    m_EatLerp.Step();
    const f32 brightness = m_EatLerp.GetValue();
    const f32 light = Func1AC174(static_cast<const nn::math::VEC3*>(&m_Position));
    m_Model.SetBrightness(light * brightness);
    m_Brightness = brightness * brightness;
    // a step sound every 8 frames from frame 4
    const u32 frame = static_cast<u32>(m_Model.GetAnimFrame(0));
    if (frame >= 4 && (frame - 4) % 8 == 0) {
        PlayStepSound(&m_MapPositionF, false);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (m_Unknown5BA[3] == 0 && m_ExitIndex >= 0 &&
            stage::GetTransitionMgr()->TransitionByEntrance(m_ExitIndex, 0, 0, 1, 1)) {
            m_ExitIndex = -1;
        }
    } else if (m_Model.IsAnimFinished(0) && SyncWithState(NULL, false, false)) {
        return;
    }
    m_Unknown85C = m_MapPositionF.y;
}

// 0x00676A60
void AcPlayer::UpdateShakeTreeWait()
{
    const ActionShakeTree* data = m_State.GetActionData<ActionShakeTree>();
    const s32 x = data->x;
    const s32 z = data->z;
    const bool hasBees = data->hasBees != 0;
    nn::math::VEC3 tree;
    FdInfo::ToCenterWorldWithUnitHeight(&tree, x, z);
    nn::math::VEC3 target;
    CalcPositionTowards(&target, &tree, &m_Position, GetShakeTreeDistance());
    ChasePositionXZ(static_cast<nn::math::VEC3*>(&m_Position), &target, 0.15f);
    if (!TurnTo(CalcAngleY(&m_Position, &tree).value, 4, 4096, 256)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // the own player waits for the request to shake the tree
        if (m_Unknown844 < 0) {
            StartIdleOrRetrieveTool(8.0f, false);
            return;
        }
        if (m_Model.m_AnimIds[0] == HumanAnimName::TREE_SHAKE_WAIT_1 && !m_Model.IsAnimFramePassed(0.0f, 0)) {
            return;
        }
        switch (fgobj::GetPlaceRequestState(m_Unknown844)) {
        case fgobj::PlaceRequest::STATE_IN_PROGRESS:
            break;
        case fgobj::PlaceRequest::STATE_SUCCESS: {
            PlayerState* state = GetScratchState();
            ActionShakeTree* main = state->GetActionData<ActionShakeTree>();
            main->x = x;
            main->z = z;
            main->hasBees = hasBees;
            DoAction(PlayerAction::SHAKE_TREE_MAIN, state, false);
            return;
        }
        default:
            StartIdleOrRetrieveTool(8.0f, false);
            return;
        }
    }
    if (m_Model.m_AnimIds[0] != HumanAnimName::TREE_SHAKE_WAIT_1) {
        PlayAnim(HumanAnimName::TREE_SHAKE_WAIT_1, 0.0f, 1, 1.0f, 0, PLAYER_CONST_8878B4, PLAYER_CONST_8878B4,
                   PLAYER_CONST_8878B4, 1);
        return;
    }
    if (m_Model.IsAnimFramePassed(PLAYER_CONST_8878B4, 0)) {
        SwingTreeAt(x, z);
    }
}

// 0x00676CA0
void AcPlayer::UpdateCeremonyTreeHold()
{
    const ActionCeremonyTreeHold* data = m_State.GetActionData<ActionCeremonyTreeHold>();
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    StepTo(&position);
    StepRotationYTo(angle);
    if (m_Model.m_AnimIds[0] != HumanAnimName::TREE_PLANT_TURN_1) {
        return;
    }
    if (m_Model.IsAnimFramePassed(10.0f, 0) || m_Model.IsAnimFinished(0)) {
        PlayStepSound(&m_MapPositionF, false);
    }
    if (m_Model.IsAnimFinished(0)) {
        PlayAnim(HumanAnimName::TRANS_RECEIVE_WAIT_1, 0.0f, 1, 1.0f, 0, 3.0f, GetPlayerConst887C50(),
                 GetPlayerConst887C50(),
                   1);
    }
}

// 0x00676DA8
void AcPlayer::EndBlowDandelion1(PlayerAction::Name, PlayerState*)
{
    // the blown dandelion is used up
    m_BlowEffect.Release();
    m_Outfit.heldItem = SvFgName::s_Empty;
    ApplyAppearance();
    SvPlayer* sv = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (sv != NULL) {
        sv->playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
    }
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
}

// 0x00676E0C
void AcPlayer::EndSitTalk(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_Model.m_HeadCtrl.m_Timer = 0;
    }
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_88);
}

// 0x00676E48
void AcPlayer::EndFillHoleWait(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00676E4C
void AcPlayer::EndSignboardWait(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        EndCameraState();
    }
}

// 0x00676E64
void AcPlayer::EndCrackerSetoff(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // popped on New Year's Day before 6:00
        const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
        if (date->month == 1 && date->day <= 1 && date->hour < 6) {
            GetCensus()->AddPartyPoppersPoppedAtNewYears(1);
        }
    }
    if (TestAndClearFlagByte(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        // the party popper is used up
        m_Outfit.heldItem = SvFgName::s_Empty;
        ApplyAppearance();
        SvPlayer* sv = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if (sv != NULL) {
            sv->playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
        }
    }
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_16);
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
}

// 0x00676F34
void AcPlayer::EndStingMosquito(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        EndCameraState();
        EndFanfares(-1);
    }
}

// 0x00676F68
void AcPlayer::EndSlingshotBegin(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00676F6C
void AcPlayer::EndPickUpShowOff(PlayerAction::Name, PlayerState*)
{
    ProcessPickUpPlace();
    ResetUnknown84C();
}

// 0x00676F84
void AcPlayer::EndRodCatch(PlayerAction::Name, PlayerState*)
{
    HideShow();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        RemoveMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_40);
    }
}

// 0x00676FB4
void AcPlayer::EndBuryItem(PlayerAction::Name, PlayerState*)
{
    const math::Angle16 level = {0};
    RotateXTo(level, 240);
    if (m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        // the action ended before the item was buried
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        const ActionScoopFillHole* data = m_State.GetActionData<ActionScoopFillHole>();
        StartBuryAction(data->x, data->z);
    }
}

// 0x00677010
void AcPlayer::EndScoopDestroySnowball(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00677014
void AcPlayer::EndSitStump(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        HideItemName();
        {
            u16& frameCount = m_Unknown5B8;
            frameCount = 300;
        }
    }
}

// 0x00677048
void AcPlayer::BeginAxeDestroySnowball(const PlayerState*)
{
    ActionAxeDestroySnowball* data = m_State.GetActionData<ActionAxeDestroySnowball>();
    PlayAnim(HumanAnimName::AXE_HANE_1, 0.0f, 0, 1.0f, 0, 5.0f, GetPlayerConst887C50(),
               GetPlayerConst887C50(), 15);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        nn::math::VEC3 position;
        GetPositionTo(position, m_Rotation.y, -8.0f, true);
        data->stepPosition.Set(position);
        data->playerPosition.Set(static_cast<const nn::math::VEC3&>(m_Position));
    }
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 4;
    }
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = 9;
    }
}

// 0x00677114
void AcPlayer::BeginFtrBedStandupPrepare(const PlayerState*)
{
    const ActionFtrBedPrepare* data = m_State.GetActionData<ActionFtrBedPrepare>();
    nn::math::VEC3 position;
    data->position.GetPositionOnUnit(&position);
    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    const bool isRightSide = data->unknown5 != 0;
    PlayAnim(HumanAnimName::BED_SLEEP_WAIT_1, 0.0f, 1, 1.0f, 0, 0.0f, 0.0f, 0.0f, 1);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        nn::math::VEC3 side;
        math::Angle16 sideAngle;
        sideAngle.value = 0;
        GetBedSidePosition(&side, &sideAngle, &position, angle, isRightSide);
        if (stage::IsOutdoorField()) {
            m_Unknown844 = RequestPitfallOrUnknown1EAt(&side);
        } else {
            ftr::RequestSeat3(this, &side);
        }
    }
    m_Position = position;
    m_BackupPosition = position;
    m_Unknown53C.Set(VEC3_ZERO);
    const math::Angle16Vec3 rotation = {{0}, angle, {0}};
    m_Rotation = rotation;
    m_BackupRotation = rotation;
}

// 0x00677278
void AcPlayer::BeginFtrBedTurn(const PlayerState*)
{
    const ActionFtrBedPrepare* data = m_State.GetActionData<ActionFtrBedPrepare>();
    m_UnknownCC2 = data->unknown5 != 0 ? HumanAnimName::BED_TURN_L_R_2 : HumanAnimName::BED_TURN_R_L_2;
    PlayAnim(m_UnknownCC2, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, m_UnknownCC2);
    const u16 frames = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    m_Unknown5AC[2] = frames - 3.0f;
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = frames - 3.0f;
    }
    PlaySe(SE_ACT_BED_CMN_ROLL, true);
}

// 0x0067737C
void AcPlayer::BeginBlowBubble(const PlayerState*)
{
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        PlaySitWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
    }
    PlayAnim(HumanAnimName::HANDTOOL_FLY_1, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
    PlaySe(SE_ACT_BLOW, false);
}

// 0x0067741C (name is ours)
void AcPlayer::FinishDoAction(u8 previous, u8 next)
{
    (void)previous;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.counter++;
        m_State.stage = stage::GetCurrent();
        m_State.actionName = next;
        m_State.position.x = static_cast<s16>(m_Position.x * 4.0f);
        m_State.position.z = static_cast<s16>(m_Position.z * 4.0f);
        m_State.rotation = m_Rotation.y.value;
        m_State.flags.Set(PlayerState::FLAG_MOVING, m_Speed != 0.0f);
        const PlayerActionInfo* info = GetPlayerActionInfo(next);
        if (info != NULL && info->isStateHeld == 1 && !stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent()) &&
            netgame::GetMyPlayerNo() == m_PlayerNo) {
            PlayerSendState(static_cast<netgame::PlayerNo>(m_PlayerNo), &m_State);
        }
    } else {
        const PlayerActionInfo* info = GetPlayerActionInfo(next);
        if (info == NULL || !info->isStateHeld) {
            m_Unknown888 = m_State.counter;
        }
    }
    m_ActionFlags.Set(ACTION_FLAG_UNKNOWN_22, m_CurrentAction != PlayerAction::HIDE &&
                                                  m_CurrentAction != PlayerAction::DOOR_EXIT_BEGIN &&
                                                  m_CurrentAction != PlayerAction::ROOM_EDIT);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        m_Unknown1524 = Func1ABA38(&static_cast<const nn::math::VEC3&>(m_Position));
    } else {
        m_Unknown1524 = 0.0f;
    }
    m_ActionFlags.Set(ACTION_FLAG_UNKNOWN_23, IsOutsideCameraView(m_Unknown1524));
    if (m_ActionFlags.Test(ACTION_FLAG_UPDATING_ACTION)) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_8);
    }
}

// 0x00677604
void AcPlayer::BeginLieTalk(const PlayerState*)
{
    // (the own player: flags0 bit 0 skips the animation once)
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && (g_PlayerWork.flags.flags0 & UnknownAAEAD4::FLAG0_UNKNOWN_0) != 0) {
        g_PlayerWork.flags.flags0 &= ~UnknownAAEAD4::FLAG0_UNKNOWN_0;
        return;
    }
    PlayAnim(HumanAnimName::BED_SLEEP_WAIT_1, 0.0f, 1, 1.0f, 0, 0.0f, 0.0f, 0.0f, 1);
}

// (a nop entry that falls into BeginDoorExitWait)
// 0x0067766C
void AcPlayer::BeginDoorExitBegin(const PlayerState* state)
{
    BeginDoorExitWait(state);
}

// 0x00677670
void AcPlayer::BeginDoorExitWait(const PlayerState*)
{
    ActionDoorExitWait* data = m_State.GetActionData<ActionDoorExitWait>();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        data->isFromRvCar = stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage::GetPrevious());
    }
    if (data->isFromRvCar) {
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
    }
    PlayAnim(HumanAnimName::NODOOR_OUT_WAIT_1, 0.0f, 1, 1.0f, 0, 0.0f, 0.0f, 0.0f, 1);
    // (DOOR_EXIT_WAIT: hidden, DOOR_EXIT_BEGIN: shown)
    m_Model.SetBrightness(m_CurrentAction == PlayerAction::DOOR_EXIT_WAIT ? 0.0f : 1.0f);
    m_Unknown154C = PLAYER_CONST_8879C4;
    m_Unknown1548 = PLAYER_CONST_8879C4;
}

// 0x0067778C
void AcPlayer::BeginFaint(const PlayerState*)
{
    const ActionFaint* data = m_State.GetActionData<ActionFaint>();
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_40);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        RequestShobon();
    }
    const item::ParamKind tool = GetItemParamKind(GetHeldTool());
    if (tool == item::PARAM_KIND_FISHING_ROD || tool == item::PARAM_KIND_NET || tool == item::PARAM_KIND_UMBRELLA ||
        tool == item::PARAM_KIND_DRINK) {
        PlayAnim(HumanAnimName::STING_DOWN_B_1, 0.0f, 0, 1.0f, 0, 4.0f, 4.0f, 4.0f, 15);
    } else {
        PlayAnim(HumanAnimName::STING_DOWN_A_1, 0.0f, 0, 1.0f, 0, 4.0f, 4.0f, 4.0f, 15);
    }
    nn::math::VEC3 position;
    m_Model.GetBonePosition(&position, m_Model.m_BoneIndices[HumanModel::BONE_FEEL], true);
    const math::Angle16Vec3 rotate = {{0}, m_Rotation.y, {0}};
    SeadParticle::Start(PARTICLE_CGU_MP_FAINT, &position, &rotate, &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT);
    SwayFgAtPosition(&m_MapPositionF, true);
    switch (data->kind) {
    case ActionFaint::KIND_SCORPION:
        PlaySe(SE_INSECT_SCORPION_BITE, false);
        break;
    case ActionFaint::KIND_TARANTULA:
        PlaySe(SE_INSECT_TARANTULA_BITE, false);
        break;
    }
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_6);
    m_Unknown5BA[3] = 35;
    m_ExitIndex = -1;
    // a drink is dropped
    if (GetItemParamKind(GetHeldItem()) == item::PARAM_KIND_DRINK) {
        m_Outfit.heldItem = SvFgName::s_Empty;
    }
    Func65234C();
}

// 0x00677978
void AcPlayer::BeginJankenPose(const PlayerState*)
{
    PlayAnim(HumanAnimName::JANKEN_POSE_1, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
}

// 0x006779B8
void AcPlayer::BeginJump(const PlayerState*)
{
    const ActionJump* data = m_State.GetActionData<ActionJump>();
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = m_CurrentAction == PlayerAction::JUMP && data->isLong != 0 ? PLAYER_CONST_887938 / 2
                                                                                 : PLAYER_CONST_887934 / 2;
    }
    nn::math::VEC3 target;
    data->target.GetPosition(&target);
    m_JumpAngle = Actor::CalcAngleY(&m_Position, &target).value;
    const f32 standFrames = static_cast<f32>(PLAYER_CONST_887928) * 0.5f;
    const f32 runFrames = static_cast<f32>(PLAYER_CONST_88792C) * 0.5f;
    const u16 runUp = PLAYER_CONST_887924 / 2;
    if (m_Speed == 0.0f) {
        // from a stand the player first waits
        {
            u16& frameCount = m_Unknown5BA[3];
            frameCount = runUp;
        }
        PlayAnim(HumanAnimName::SWIM_DIVE_1, 0.0f, 0, 1.0f, 0, standFrames, standFrames, standFrames, 15);
    } else {
        {
            u16& frameCount = m_Unknown5BA[3];
            frameCount = 1;
        }
        PlayAnim(HumanAnimName::SWIM_DIVE_1, static_cast<f32>(runUp), 0, 1.0f, 0, runFrames, runFrames, runFrames,
                   15);
    }
    m_ActionFlags.Clear(ACTION_FLAG_JUMP_IN_WATER);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
}

// 0x00677B1C
void AcPlayer::BeginUnknown228(const PlayerState*)
{
    // empty (in the original too)
}

// 0x00677B20
void AcPlayer::BeginFallInHole(const PlayerState*)
{
    const ActionFallInHole* data = m_State.GetActionData<ActionFallInHole>();
    const s32 x = data->x;
    const s32 z = data->z;
    if (data->unknown2) {
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        SvFgName tool(*GetHeldTool());
        const item::ParamKind kind = GetItemParamKind(&tool);
        const u32 anim = kind == item::PARAM_KIND_MEGAPHONE || kind == item::PARAM_KIND_WATERING_CAN ||
                                 kind == item::PARAM_KIND_TOY_HAMMER
                             ? HumanAnimName::PITFALL_FALL_2B
                             : HumanAnimName::PITFALL_FALL_2;
        PlayAnim(anim, 2.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            NotifyFallToPitfall();
        }
        PlaySe(SE_ACT_HOLE_FALL_IN, true);
    } else {
        PlayAnim(HumanAnimName::PITFALL_FALL_1, 0.0f, 0, 1.0f, 0, 2.0f, 2.0f, 2.0f, 15);
        PlaySe(SE_ACT_HOLE_TRAPPED, true);
        if (!m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
            nn::math::VEC3 position;
            FdInfo::ToCenterWorld(&position, x, z);
            position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
            const u32 particle = GetGroundKind(x, z, FIELD_NAME_CURRENT) == GROUND_KIND_SAND ? PARTICLE_CGU_FG_HOLESAND_IN
                                                                                 : PARTICLE_CGU_FG_HOLESOIL_IN;
            SeadParticle::Start(particle, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
        }
    }
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::PITFALL_FALL_1);
    const f32 frames = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    m_Unknown5AC[2] = static_cast<u16>(frames - 6.0f);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartCameraState6();
        Func64E8C4();
    }
}

// 0x00677D54
void AcPlayer::BeginPutawayHeldItemTalk(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        SetRestStateFlags(false);
    }
    SetToolScale(0.0f);
    if (m_PreviousAction == PlayerAction::FTR_BED_STANDUP) {
        PlayAnim(HumanAnimName::TOOL_PUTAWAY_1, 0.0f, 0, -1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
    } else {
        const f32 frames = static_cast<f32>(PLAYER_CONST_887C50);
        PlayAnim(HumanAnimName::TOOL_PUTAWAY_1, 0.0f, 0, -1.0f, 0, 9.0f, frames, frames, 15);
    }
}

// 0x00677E74
void AcPlayer::BeginPutawayHeldItem(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        SetRestStateFlags(false);
    }
    const f32 frames = static_cast<f32>(PLAYER_CONST_887C50);
    PlayAnim(HumanAnimName::TOOL_PUTAWAY_1, 0.0f, 0, 1.0f, 0, 9.0f, frames, frames, 15);
    SetToolScale(1.0f);
}

// 0x00677F70
void AcPlayer::BeginTransactionMail(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // (played backwards)
        PlayAnim(HumanAnimName::MAIL_PASS_1, 0.0f, 0, -1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(),
                   GetPlayerConst887C50(), 15);
    }
}

// 0x00677FD8
void AcPlayer::BeginScoopCancel(const PlayerState*)
{
    PlayAnim(HumanAnimName::SCOOP_CANCEL_1, 0.0f, 0, 1.0f, 0, 5.0f, GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
}

// 0x00678024
void AcPlayer::BeginChairSitTurn(const PlayerState*)
{
    const ActionChairSitTurn* data = m_State.GetActionData<ActionChairSitTurn>();
    const u32 anim = data->isLeft != 0 ? HumanAnimName::CHAIR_STANDUP_L_1 : HumanAnimName::CHAIR_STANDUP_R_1;
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    m_Unknown1544 = (m_State.flags2.m_Bits & (1 << PlayerState::FLAG2_SITTING)) ? m_State.chairDist : 0;
    m_Unknown1538 = CalcChairOffset(m_Unknown1544);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_Rotation.y = angle;
    }
    PlayAnim(anim, 0.0f, 0, 1.0f, 0, PLAYER_CONST_887A4C * 0.5f, GetPlayerConst887C50(),
               GetPlayerConst887C50(), 15);
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, anim);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    const u16 frames = static_cast<u16>(frameSize - 1.0f);
    m_Unknown5AC[2] = frames;
    m_Unknown5AC[5] = frames;
    PlaySe(SE_ACT_CHAIR_CMN_TURN, false);
}

// 0x00678168
void AcPlayer::BeginSleep(const PlayerState*)
{
    const ActionSleep* data = m_State.GetActionData<ActionSleep>();
    f32 morph;
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        morph = 16.0f;
    } else {
        morph = data->morphFrames * (1.0f / 4096.0f);
    }
    PlayAnim(HumanAnimName::MR_SLEEP_1, 0.0f, 1, 1.0f, 0, morph, morph, morph, 1);
    m_Unknown5BA[3] = 1;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.chairDist = 0;
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
    }
}

// (a nop entry that falls into BeginExitConnectionWalk)
// 0x0067827C
void AcPlayer::BeginExitConnectionWalkSlow(const PlayerState* state)
{
    BeginExitConnectionWalk(state);
}

// 0x00678280
void AcPlayer::BeginExitConnectionWalk(const PlayerState* state)
{
    ActionExitConnectionWalk* data = m_State.GetActionData<ActionExitConnectionWalk>();
    const bool isMuseum = IsMuseumExhibitionRoom();
    // the own player (or a start without a state) walks to its position
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || state == NULL) {
        data->position.Set(static_cast<const nn::math::VEC3&>(m_Position));
        data->angle = m_Rotation.y.value >> 8;
        data->isOwnHouseRoom = stage::IsOwnHouseRoom(stage::GetCurrent());
        if (IsTourDeskFront(stage::GetCurrent(), &m_Position)) {
            data->isFromOutdoor = true;
            data->isOutdoor = true;
        } else {
            data->isFromOutdoor = stage::IsKind(stage::KIND_OUTDOOR, stage::GetPrevious());
            data->isOutdoor = stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent());
        }
        SetCameraPosition(static_cast<const nn::math::VEC3*>(&m_Position));
        m_Unknown5BA[5] = PLAYER_CONST_887C44;
    }
    const bool isKnock = !data->isOwnHouseRoom;
    const bool isOutdoor = data->isOutdoor != 0;
    const bool isFromOutdoorOnly = data->isFromOutdoor != 0 && !isOutdoor;
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    m_Position = position;
    m_Position.y = FdInfo::GetHeight(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
    m_Rotation.y = angle;
    // the player starts behind the end of the walk
    nn::math::VEC3& start = static_cast<nn::math::VEC3&>(m_Position);
    switch (m_CurrentAction) {
    case PlayerAction::EXIT_CONNECTION_RUN:
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            GetPositionTo(start, angle, -PLAYER_CONST_887D10, false);
        } else {
            GetPositionTo(start, angle, -PLAYER_CONST_887D14, false);
        }
        m_Model.SetScale(0.82f);
        break;
    case PlayerAction::EXIT_AUTOCAMP:
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            GetPositionTo(start, angle, -s_ExitWalkDistance, false);
        } else {
            GetPositionTo(start, angle, -PLAYER_CONST_887D14, false);
        }
        break;
    default:
        if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
            GetPositionTo(start, angle, -g_ExitWalkDistanceAutoCamp, false);
        } else {
            GetPositionTo(start, angle, -s_ExitWalkDistance, false);
        }
        break;
    }
    // another player coming in from outdoor: the door sound plays after the door opened
    m_ActionFlags.Clear(ACTION_FLAG_ENABLE_INDOOR_SE);
    if (isFromOutdoorOnly && !m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_ActionFlags.On(ACTION_FLAG_ENABLE_INDOOR_SE);
        m_Unknown5BA[3] = BsIndoorDoorSE::GetDoorFrames(isKnock) - BsIndoorDoorSE::GetDoorFrames(false) + 10;
    } else {
        {
            u16& frameCount = m_Unknown5BA[3];
            frameCount = 4;
        }
    }
    if (!isOutdoor) {
        m_Model.SetBrightness(0.0f);
        m_Brightness = 0.0f;
    }
    // the player fades in
    if (isMuseum) {
        m_EatLerp.Set(PLAYER_CONST_887CD8, 0.0f, 1.0f);
        {
            u16& frameCount = m_Unknown5BA[4];
            frameCount = PLAYER_CONST_887CD4;
        }
    } else {
        m_EatLerp.Set(PLAYER_CONST_887CC8, 0.0f, 1.0f);
        {
            u16& frameCount = m_Unknown5BA[4];
            frameCount = PLAYER_CONST_887CC4;
        }
    }
    ClearAutoCampCameraEnded();
}

// 0x00678648 (name is ours)
bool AcPlayer::UpdateFossilDigTour()
{
    if (IsCurrentTour(isfactory::TOUR_TYPE_FOSSIL_DIG, TourData::TOUR_ANY) && TourResult::s_pInstance != NULL) {
        TourResult::s_pInstance->MarkHutIfFtrSame();
    }
    return true;
}

// 0x0067867C (name is ours)
void AcPlayer::SetUnknown870Kind10(const nn::math::VEC3* position)
{
    m_Unknown870.unknown0 = 10;
    m_Unknown870.unknown4 = m_MapPosition.x;
    m_Unknown870.unknown8 = m_MapPosition.z;
    m_Unknown870.unknownC = position->x;
    m_Unknown870.unknown10 = position->z;
}

// 0x006786AC (name is ours)
void AcPlayer::ReceiveState(netgame::PlayerNo player, u8 stage, const PlayerState* state)
{
    const u8 action = state->actionName;
    if (stage::GetCurrent() == stage) {
        AcPlayer* actor = PlayerGetActor(player, true);
        if (actor != NULL && (actor->m_UtlFlags & UTL_FLAG_INITIALIZED) && !(actor->m_UtlFlags & UTL_FLAG_FINALIZING)) {
            if (actor->m_CurrentAction == PlayerAction::UNKNOWN_2 || actor->m_CurrentAction == PlayerAction::SIT_BOAT) {
                return;
            }
            const u8 counter = PlayerGetState(player)->counter;
            if (state->counter > counter) {
                actor->SyncWithState(NULL, true, false);
            }
            const u8 previous = actor->m_CurrentAction;
            if (actor->DoAction(static_cast<PlayerAction::Name>(action), state, false)) {
                const PlayerActionInfo* info = GetPlayerActionInfo(previous);
                if (info != NULL && (info->flags & PlayerActionInfo::FLAG_UNKNOWN_7)) {
                    actor->m_Unknown888 = counter;
                }
                return;
            }
        }
    }
    ApplySvState(player, state);
}

// 0x00678798 (name is ours)
void AcPlayer::ApplySvState(netgame::PlayerNo player, const PlayerState* state)
{
    const u8 action = state->actionName;
    const PlayerActionInfo* info = GetPlayerActionInfo(action);
    if (info != NULL && info->isStateHeld == 1) {
        s_ActionFuncs[action].applySv(player, state);
    }
}

// 0x006889DC (name is ours)
bool AcPlayer::IsLastMissingOfKind(u32 kind, const SvFgName* item)
{
    const SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return false;
    }
    const SvPlayer* current = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (current != NULL && current->unlockedItems.IsKindComplete(kind)) {
        return false;
    }
    if (player->unlockedItems.IsUnlocked(*item)) {
        return false;
    }
    return Func5360A8(kind)->count - player->unlockedItems.CountOfKind(kind, true) == 1;
}

// 0x00688450 (name is ours)
void AcPlayer::MoveTumbleEffects()
{
    if (m_CurrentAction != PlayerAction::TUMBLE) {
        return;
    }
    const math::Angle16Vec3 rotation = {{0}, m_Rotation.y, {0}};
    nn::math::VEC3 delta;
    delta.x = m_Position.x - m_BackupPosition.x;
    delta.y = m_Position.y - m_BackupPosition.y;
    delta.z = m_Position.z - m_BackupPosition.z;
    delta.y = 0.0f;
    if (m_SpillEffect.GetEmitterSet() != NULL) {
        m_SpillPosition.x += delta.x;
        m_SpillPosition.y += delta.y;
        m_SpillPosition.z += delta.z;
        m_SpillEffect.SetTransform(&m_SpillPosition, &rotation, true);
    }
    if (m_DownTrackEffect.GetEmitterSet() != NULL) {
        m_DownTrackPosition.x += delta.x;
        m_DownTrackPosition.y += delta.y;
        m_DownTrackPosition.z += delta.z;
        m_DownTrackEffect.SetTransform(&m_DownTrackPosition, &rotation, true);
    }
    if (m_DownEffect.GetEmitterSet() != NULL) {
        m_DownEffectPosition.x += delta.x;
        m_DownEffectPosition.y += delta.y;
        m_DownEffectPosition.z += delta.z;
        m_DownEffect.SetTransform(&m_DownEffectPosition, &rotation, true);
    }
}

// 0x00688264 (name is ours)
void AcPlayer::InitializeOwnState()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    switch (GetArg()) {
    case PlayerAction::UNKNOWN_9:
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_12);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_57);
        m_Arg = PlayerAction::IDLE;
        break;
    case PlayerAction::UNKNOWN_8:
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_12);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_55);
        m_Arg = PlayerAction::IDLE;
        break;
    case PlayerAction::UNKNOWN_7: {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_12);
        const SvFgName popper(static_cast<SvFgName::ID>(SvFgName::NAME_PARTY_POPPER));
        PlayerReplaceHeldItemsEntry(&popper);
        m_Arg = PlayerAction::IDLE;
        break;
    }
    case PlayerAction::SIT_STUMP:
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_12);
        m_Arg = PlayerAction::IDLE;
        break;
    case PlayerAction::UNKNOWN_11:
        g_PlayerWork.flags.flags0 |= UnknownAAEAD4::FLAG0_UNKNOWN_3;
        m_Arg = PlayerAction::IDLE;
        break;
    case PlayerAction::BOAT_GET_UP_PREPARE:
        g_PlayerWork.flags.flags0 |= UnknownAAEAD4::FLAG0_UNKNOWN_3;
        m_Arg = PlayerAction::BOAT_SITTING;
        break;
    }
    m_State.stage = stage::GetCurrent();
    m_State.position.x = static_cast<s16>(m_Position.x * 4.0f);
    m_State.position.z = static_cast<s16>(m_Position.z * 4.0f);
    m_State.rotation = m_Rotation.y.value;
    m_State.actionName = GetArg();
    m_State.flags.Set(PlayerState::FLAG_MOVING, m_Speed != 0.0f);
    m_State.flags2.m_Bits = g_PlayerWork.own.savedStateFlags2;
}

// 0x00687B54 (name is ours)
bool AcPlayer::SyncWithState(const PlayerState* state, bool skipHeldStart, bool unused)
{
    (void)unused;
    if (state != NULL) {
        const u8 action = state->actionName;
        nn::math::VEC3 position;
        state->position.GetPosition(&position);
        position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
        m_Position = position;
        m_BackupPosition = position;
        m_Rotation.x.value = 0;
        m_Rotation.y.value = state->rotation;
        m_Rotation.z.value = 0;
        m_MapPositionF = position;
        m_LeftFootPosition = position;
        m_RightFootPosition = position;
        m_LeftHandPosition = position;
        m_RightHandPosition = position;
        m_BasePosition = position;
        m_HeadPosition = position;
        FdInfo::ToUnit(m_MapPosition.x, m_MapPosition.z, m_MapPositionF);
        m_MapPosition2 = m_MapPosition;
        memcpy(&m_State, state, sizeof(PlayerState));
        for (u32 i = 0; i < sizeof(m_State.action) / sizeof(m_State.action[0]); i++) {
            m_State.action[i] = 0;
        }
        return DoAction(static_cast<PlayerAction::Name>(action));
    }
    const PlayerState* current = PlayerGetState(static_cast<netgame::PlayerNo>(m_PlayerNo));
    const u8 action = current->actionName;
    if (stage::GetCurrent() != current->stage) {
        if (m_CurrentAction == PlayerAction::UNKNOWN_2 || m_CurrentAction == PlayerAction::SIT_BOAT ||
            m_CurrentAction == PlayerAction::HIDE) {
            return false;
        }
        return DoAction(PlayerAction::HIDE);
    }
    if (action >= PLAYER_ACTION_NUM) {
        return false;
    }
    if (current->counter == static_cast<u16>(m_Unknown888)) {
        if (m_CurrentAction == PlayerAction::HIDE) {
            if (action != PlayerAction::HIDE) {
                return DoAction(static_cast<PlayerAction::Name>(action), current);
            }
        } else if (m_CurrentAction != action) {
            return false;
        }
        memcpy(&m_State, current, sizeof(PlayerState));
        m_Unknown888 = current->counter;
        return false;
    }
    const PlayerActionInfo* info = GetPlayerActionInfo(m_CurrentAction);
    if (skipHeldStart && info != NULL && (info->flags & PlayerActionInfo::FLAG_UNKNOWN_7)) {
        return false;
    }
    return DoAction(static_cast<PlayerAction::Name>(action), current);
}

// 0x00678E54 (name is ours)
bool AcPlayer::StartUmbrellaOpen(u8 emoticon)
{
    if (m_CurrentAction == PlayerAction::UMBRELLA_OPEN) {
        return true;
    }
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionUmbrellaOpen>()->emoticon = emoticon;
    return DoAction(PlayerAction::UMBRELLA_OPEN, state, false);
}

// 0x00678E98 (name is ours)
bool AcPlayer::StartUmbrellaPutaway(u8 next, const nn::math::VEC3* position, math::Angle16 angle)
{
    PlayerState* state = GetScratchState();
    ActionPutawayHeldItem* data = state->GetActionData<ActionPutawayHeldItem>();
    data->next = next;
    if (position != NULL) {
        data->position.Set(*position);
    } else {
        data->position.Set(VEC3_ZERO);
    }
    data->angle = static_cast<u8>(angle.value >> 8);
    return DoAction(PlayerAction::UMBRELLA_PUTAWAY, state, false);
}

// 0x00678F0C (name is ours)
void AcPlayer::StartDigOutItem(s8 x, s8 z, const nn::math::VEC3_* position, const SvFgName* item, u8 kind)
{
    PlayerState* state = GetScratchState();
    ActionDigOutItem* data = state->GetActionData<ActionDigOutItem>();
    data->unknown6 = 0;
    data->kind = kind;
    data->item = item->GetWord();
    data->x = x;
    data->z = z;
    data->unknown7 = 0;
    data->position.Set(static_cast<const nn::math::VEC3&>(*position));
    DoAction(PlayerAction::DIG_OUT_ITEM, state, false);
}

// 0x00678D50 (name is ours)
bool AcPlayer::StartAnimation(u16 anim, u8 pose, const math::Angle16* angle, f32 seFrame, u8 isCancelable,
                              s16 frames, s32 se)
{
    PlayerState* state = GetScratchState();
    ActionAnimation* data = state->GetActionData<ActionAnimation>();
    data->anim = anim;
    data->frames = frames;
    if (angle == NULL) {
        angle = &m_Rotation.y;
    }
    data->se = se;
    data->seFrame = static_cast<u8>(seFrame);
    data->pose = pose;
    data->angle = static_cast<u8>(static_cast<s16>(angle->value) >> 8);
    data->isCancelable = isCancelable;
    return DoAction(PlayerAction::ANIMATION, state, false);
}

// 0x00688AB8 (name is ours)
bool AcPlayer::StartAnimationLoop(u16 anim, u16 loopAnim, u8 pose, u8 loopCount, const math::Angle16* angle,
                                  u8 isCancelable)
{
    PlayerState* state = GetScratchState();
    ActionAnimationLoop* data = state->GetActionData<ActionAnimationLoop>();
    data->anim = anim;
    data->loopAnim = loopAnim;
    if (angle == NULL) {
        angle = &m_Rotation.y;
    }
    data->pose = pose;
    data->loopCount = loopCount;
    data->angle = static_cast<u8>(static_cast<s16>(angle->value) >> 8);
    data->isCancelable = isCancelable;
    return DoAction(PlayerAction::ANIMATION_LOOP, state, false);
}

// 0x0068B2E4 (name is ours)
void AcPlayer::UpdateAppearance()
{
    SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return;
    }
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
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_21);
}

// 0x0067909C
void AcPlayer::UpdateFtrBedFail()
{
    const bool isRight = *m_State.GetActionData<u8>() != 0;
    const u16 anim = m_Model.m_AnimIds[0];
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && anim == HumanAnimName::BED_SLEEP_WAIT_1) {
        return;
    }
    if (anim == HumanAnimName::BED_TURN_L_R_1 || anim == HumanAnimName::BED_TURN_R_L_1) {
        // the turn hits the end of the bed
        if (!m_Model.IsAnimFinished(0)) {
            return;
        }
        PlayAnim(isRight ? HumanAnimName::BED_TURN_L_R_3 : HumanAnimName::BED_TURN_R_L_3, 0.0f, 0, 1.0f, 0, 4.0f,
                   GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
        PlaySe(SE_ACT_BED_CMN_ROLL_HIT, false);
        return;
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        DoAction(PlayerAction::FTR_BED_SLEEP, NULL, false);
        return;
    }
    PlayAnim(HumanAnimName::BED_SLEEP_WAIT_1, 0.0f, 1, 1.0f, 0, 0.0f, 0.0f, 0.0f, 1);
}

// 0x006791F8
void AcPlayer::UpdateFaintWake()
{
    Func65234C();
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.IsAnimFramePassed(31.0f, 0)) {
        PlaySe(SE_ACT_TUMBLE_UP, false);
        SwayFgAtPosition(&m_MapPositionF, true);
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    ResetUnknown84C();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        Func6741B4(true);
        return;
    }
    PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
}

// 0x006792C4
void AcPlayer::UpdateGoSwimFail()
{
    Func65234C();
    if (IsRemoteActionDone() || !m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartIdleOrRetrieveTool(8.0f, false);
    } else {
        PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
    }
}

// 0x0067934C
void AcPlayer::UpdateAnimation()
{
    const ActionAnimation* data = m_State.GetActionData<ActionAnimation>();
    const u8 pose = data->pose;
    const s16 frames = data->frames;
    const s32 se = data->se;
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    if (data->isCancelable && m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && pose == TALK_POSE_REST &&
        m_ActionFrames >= 3 && TryInterruptByInput(false)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnTo(angle.value, 5, 10240, 512);
    } else {
        TurnTo(angle.value, 5, 10240, 512);
        ChasePosition(NULL, 0.2f);
        if (IsRemoteActionDone()) {
            return;
        }
    }
    if (se >= 0 && m_Model.IsAnimFramePassed(data->seFrame, 0)) {
        PlaySe(se, false);
    }
    if (frames >= 0 && m_Unknown5BA[3] == 0) {
        ResumeTalk(pose);
    }
    ToolBank::CountDown(&m_Unknown5BA[3]);
}

// 0x006794CC
void AcPlayer::UpdateInHole()
{
    // (armlink removed a call for the own player here)
    if (m_Model.IsAnimFramePassed(0.0f, 0)) {
        PlaySe(SE_ACT_HOLE_TRY_ESCAPE, true);
    }
    if (m_Model.IsAnimFramePassed(19.0f, 0)) {
        PlaySe(SE_ACT_HOLE_TRY_ESCAPE_2, true);
    }
    if (m_Model.IsAnimFramePassed(1.0f, 0)) {
        // the sweat at the feel bone: moved when it still runs, else started again
        nn::math::VEC3 position;
        m_Model.GetBonePosition(&position, m_Model.m_BoneIndices[HumanModel::BONE_FEEL], true);
        if (m_Particle110C.GetEmitterSet() != NULL) {
            m_Particle110C.SetTransform(&position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true);
        } else {
            SeadParticle::Start(&m_Particle110C, PARTICLE_CG_MP_ASE, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
        }
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        TurnToward(NULL);
    }
    if (UpdateStruggle()) {
        DoAction(PlayerAction::EXIT_HOLE, NULL, false);
    }
}

// 0x0067967C
void AcPlayer::UpdateCeremonyTreePut()
{
    const ActionCeremonyTreePut* data = m_State.GetActionData<ActionCeremonyTreePut>();
    const u8 isNoTalk = data->isNoTalk;
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    StepTo(&position);
    StepRotationYTo(angle);
    // the dirt at the right hand: moved when it still runs, else started again
    nn::math::MTX34 matrix;
    m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false);
    if (m_Particle14BC.GetEmitterSet() != NULL) {
        m_Particle14BC.SetMatrixRT(&matrix);
    } else {
        SeadParticle::StartMatrix(&m_Particle14BC, PARTICLE_CG_PLY_PLANT, &matrix, 0);
    }
    if (m_Model.IsAnimFramePassed(38.0f, 0)) {
        PlaySe(SE_ACT_PLANT_TREE, false);
    } else if (m_Model.IsAnimFramePassed(55.0f, 0) || m_Model.IsAnimFramePassed(67.0f, 0)) {
        PlaySe(SE_ACT_PLANT_TREE_HAND, false);
    } else if (m_Model.IsAnimFramePassed(10.0f, 0) || m_Model.IsAnimFramePassed(15.0f, 0) ||
               m_Model.IsAnimFramePassed(99.0f, 0) || m_Model.IsAnimFramePassed(106.0f, 0)) {
        PlayStepSound(&m_MapPositionF, false);
    }
    if (!m_Model.IsAnimFinished(0) || !m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (isNoTalk) {
        StartIdleOrRetrieveTool(8.0f, false);
        return;
    }
    DoAction(PlayerAction::TALK, NULL, false);
}

// 0x006798CC
void AcPlayer::UpdateCook()
{
    TurnTo(0, 6, 4096, 256);
    if (m_Model.IsAnimFinished(0)) {
        DoAction(PlayerAction::COOK_2, NULL, false);
    }
}

// 0x00679924
void AcPlayer::UpdateUmbrellaOpen()
{
    const ActionUmbrellaOpen* data = m_State.GetActionData<ActionUmbrellaOpen>();
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.IsAnimFramePassed(11.0f, 0)) {
        SetToolScale(1.0f);
    }
    if (m_Model.IsAnimFramePassed(11.0f, 0)) {
        PlaySe(SE_ACT_UMBRELLA_OPEN, false);
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        return;
    }
    if (data->emoticon != 0) {
        DoEmoticonAction(static_cast<EmoticonId>(data->emoticon), true, 0, 0, 0, NULL, 2, 0);
        return;
    }
    DoAction(PlayerAction::IDLE, NULL, false);
}

// 0x00679A6C
void AcPlayer::UpdateUmbrellaPutaway()
{
    const ActionPutawayHeldItem* data = m_State.GetActionData<ActionPutawayHeldItem>();
    // the umbrella opens backwards: it is gone 21 frames before the start
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::UMB_OPEN_1);
    const f32 frame = (entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f) - 21.0f;
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.IsAnimFramePassed(frame, 0)) {
        SetToolScale(0.0f);
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        return;
    }
    switch (data->next) {
    case ActionPutawayHeldItem::NEXT_JUMP: {
        nn::math::VEC3 target;
        data->position.GetPosition(&target);
        const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
        PlayerState* next = GetScratchState();
        ActionJump* jump = next->GetActionData<ActionJump>();
        jump->target.Set(target);
        jump->angle = static_cast<s16>(angle.value) >> 8;
        jump->isLong = FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f <
                       std::fabs(m_Position.y - FdInfo::GetHeightOrBgHeight(target, FIELD_NAME_CURRENT));
        DoAction(PlayerAction::JUMP, next, false);
        break;
    }
    case ActionPutawayHeldItem::NEXT_GO_SWIM: {
        nn::math::VEC3 target;
        data->position.GetPosition(&target);
        const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
        PlayerState* next = GetScratchState();
        ActionGoSwim* swim = next->GetActionData<ActionGoSwim>();
        swim->target.Set(target);
        swim->angle = static_cast<s16>(angle.value) >> 8;
        DoAction(PlayerAction::GO_SWIM, next, false);
        break;
    }
    case ActionPutawayHeldItem::NEXT_FTR_BED_LIEDOWN: {
        nn::math::VEC3 position;
        data->position.GetPositionOnUnit(&position);
        const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
        const bool isRightSide = data->isRightSide != 0;
        const u8 unknown7 = data->unknown7;
        PlayerState* next = GetScratchState();
        ActionFtrBedLiedown* liedown = next->GetActionData<ActionFtrBedLiedown>();
        liedown->position.Set(position);
        liedown->angle = static_cast<s16>(angle.value) >> 8;
        liedown->unknown5 = isRightSide;
        liedown->unknown6 = unknown7;
        DoAction(PlayerAction::FTR_BED_LIEDOWN, next, false);
        break;
    }
    case ActionPutawayHeldItem::NEXT_IDLE:
        StartIdle(8.0f);
        break;
    case ActionPutawayHeldItem::NEXT_BOAT_SIT_PREPARE:
        DoAction(PlayerAction::BOAT_SIT_PREPARE, NULL, false);
        break;
    default:
        DoAction(static_cast<PlayerAction::Name>(m_PreviousAction), NULL, false);
        break;
    }
}

// 0x00679D8C
void AcPlayer::UpdateUnknown2()
{
    UpdateIdle();
}

// (a nop entry that falls into UpdateDigOutItem)
// 0x00679D90
void AcPlayer::UpdateDigItemEnd()
{
    UpdateDigOutItem();
}

// 0x00679D94
void AcPlayer::UpdateDigOutItem()
{
    const ActionDigOutItem* data = m_State.GetActionData<ActionDigOutItem>();
    SvFgName dug;
    dug.id = data->item;
    // anything else than a usual item comes out as an apple
    SvFgName item(dug.IsUsual() || dug.Func769190() ? dug
                                                     : SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_APPLE)));
    u8 kind = data->kind;
    const bool isPocketsFull = kind < ActionDigOutItem::KIND_NUM && kind == ActionDigOutItem::KIND_POCKETS_FULL;
    // the item goes back into the ground
    const bool isBuriedAgain = kind < ActionDigOutItem::KIND_NUM &&
                               (kind == ActionDigOutItem::KIND_UNKNOWN_3 || kind == ActionDigOutItem::KIND_LETTERS_FULL ||
                                kind == ActionDigOutItem::KIND_TOWN_OWNER);
    // the place request is confirmed at once (no swap)
    const bool isPutBack = kind < ActionDigOutItem::KIND_NUM &&
                           (kind == ActionDigOutItem::KIND_LETTERS_FULL || kind == ActionDigOutItem::KIND_TOWN_OWNER ||
                            kind == ActionDigOutItem::KIND_TOUR_NO_PAIR);
    if (kind >= ActionDigOutItem::KIND_NUM) {
        kind = ActionDigOutItem::KIND_NONE;
    }
    const s32 x = data->x;
    const s32 z = data->z;
    const bool isEnd = m_CurrentAction == PlayerAction::DIG_ITEM_END;
    if (isEnd) {
        StepTo(&m_ScoopPosition);
        const math::Angle16 zero = {0};
        StepRotationXTo(zero);
    } else {
        if (m_Model.m_AnimIds[0] == HumanAnimName::SCOOP_GET_1) {
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Model.IsAnimFramePassed(6.0f, 0)) {
                StartFanfareGet(false);
            }
            if (m_Model.IsAnimFramePassed(5.0f, 0)) {
                StartDigEffect(x, z, true);
                nn::math::VEC3 position;
                FdInfo::ToCenterWorldWithUnitOrBgHeight(&position, x, z);
                StartScoopEffect(&position, m_Rotation.y, 1);
            }
            if (m_Model.IsAnimFramePassed(7.0f, 0)) {
                PlaySe(SE_ACT_SCOOP_DIG_IN, true);
            }
            if (m_Model.IsAnimFramePassed(54.0f, 0) && (IsGoldenTool(&item) || IsSilverTool(&item))) {
                // the light of a golden or silver tool at the left hand
                m_Model.GetBonePosition(&m_LeftHandPosition, m_Model.m_BoneIndices[HumanModel::BONE_L_HAND], true);
                nn::math::VEC3 position = m_LeftHandPosition;
                const nn::math::VEC3 offset(PLAYER_CONST_887C0C, PLAYER_CONST_887C10, PLAYER_CONST_887C14);
                position.x += offset.x;
                position.y += offset.y;
                position.z += offset.z;
                SeadParticle::Start(IsGoldenTool(&item) ? PARTICLE_CGU_ITM_GLDLIGHT : PARTICLE_CGU_ITM_SLVLIGHT,
                                    &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
            }
        }
        StepTo(&m_ScoopPosition);
        StepRotationXTo(m_ScoopAngleX);
    }
    const f32 frame = m_Model.GetAnimFrame(0);
    if (frame > 15.0f) {
        TurnTo(0, 9, 4096, 256);
    } else {
        StepRotationYTo(m_ScoopAngleY);
    }
    if (frame > 35.0f) {
        SetItem88CAtHand(SvFgName(item), GetHandItemOffset(), 1, 1.0f);
    } else if (frame > 15.0f) {
        // 0x00986700 (guard 0x0094EF54)
        static const nn::math::VEC3 s_DigOutToolOffset(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_HALF_XF);
        SetItem88CAtTool(item, 1.0f, &s_DigOutToolOffset);
    }
    if (isEnd) {
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            return;
        }
        if (isPutBack) {
            if (CanRequest() && m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_2)) {
                m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_2);
                FinishPendingPlaceRequest();
            }
            return;
        }
        if (isPocketsFull && !isBuriedAgain) {
            // the choice of SYS_PLAYER_DUG_UP_CANT_CARRY: 0 swap, else bury it again
            const s32 choice = m_Choice;
            if (!CanRequest() || choice == -1) {
                return;
            }
            if (choice != 0) {
                FinishPendingPlaceRequest();
            } else {
                StartPutAway(&item, 0, ActionPutAway::NEXT_FAIL, HumanAnimName::SCOOP_PUTAWAY_1, 0, &VEC3_ZERO);
            }
            m_Choice = -1;
            return;
        }
        if (!CanRequest()) {
            return;
        }
        if (kind == ActionDigOutItem::KIND_TOUR_PAIR) {
            // the pair is complete: the pockets are emptied
            StartPutAway(&item, 0, ActionPutAway::NEXT_WAIT, HumanAnimName::SCOOP_PUTAWAY_1, 0, &VEC3_ZERO);
            SvPlayerInventory* inventory = GetInventoryOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
            if (inventory != NULL) {
                inventory->Clear();
            }
            return;
        }
        StartPutAway(&item, !isBuriedAgain, ActionPutAway::NEXT_WAIT, HumanAnimName::SCOOP_PUTAWAY_1, 0, &VEC3_ZERO);
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (m_Model.IsAnimFramePassed(46.0f, 0)) {
            NotifyTourDigOut(x, z, &item, isPocketsFull, kind == ActionDigOutItem::KIND_TOUR_PAIR);
            if (isBuriedAgain) {
                if (!isPutBack) {
                    Request(true, "SYS_Player", SYS_PLAYER_DUG_UP, -1, -1, -1, -1, 0, item, 0, -1, -1, -1, -1);
                } else if (kind == ActionDigOutItem::KIND_LETTERS_FULL) {
                    Request(true, "SYS_Player", SYS_PLAYER_DUG_UP, SYS_PLAYER_DUG_UP_LETTERS_FULL, -1, -1, -1, 0, item,
                            0, -1, -1, -1, -1);
                } else {
                    Request(true, "SYS_Player", SYS_PLAYER_DUG_UP, SYS_PLAYER_DUG_UP_TOWN_OWNER, -1, -1, -1, 0, item,
                            0, -1, -1, -1, -1);
                }
            } else {
                SvPlayer* player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
                if (kind == ActionDigOutItem::KIND_TOUR_PAIR) {
                    Request(true, "SYS_Player", SYS_PLAYER_DUG_UP_TOUR_PAIR, -1, -1, -1, -1, 0, item, 0, -1, -1, -1,
                            -1);
                } else if (isPutBack) {
                    Request(true, "SYS_Player", SYS_PLAYER_DUG_UP_TOUR_NO_PAIR, -1, -1, -1, -1, 0, item, 0, -1, -1, -1,
                            -1);
                } else if (IsCurrentTour(isfactory::TOUR_TYPE_TREASURE_HUNT, TourData::TOUR_ANY)) {
                    Request(true, "SYS_Player", SYS_PLAYER_DUG_UP_TOUR_FIRST, -1, -1, -1, -1, 0, item, 0, -1, -1, -1,
                            -1);
                } else {
                    // the first fossil has its own message (not in the Dream Suite)
                    const bool isFirstFossil = item.IsName(SvFgName::NAME_FOSSIL) && !IsDreamNetgame() &&
                                               player != NULL && !player->playerFlags.hasDugUpFossil;
                    if (isFirstFossil) {
                        player->playerFlags.hasDugUpFossil = 1;
                    }
                    const s32 number = isFirstFossil ? SYS_PLAYER_DUG_UP_FIRST_FOSSIL : SYS_PLAYER_DUG_UP;
                    if (isPocketsFull) {
                        Request(true, "SYS_Player", number, SYS_PLAYER_DUG_UP_CANT_CARRY, -1, -1, -1, 0, item, 0, -1,
                                -1, -1, -1);
                    } else {
                        Request(true, "SYS_Player", number, -1, -1, -1, -1, 0, item, 0, -1, -1, -1, -1);
                    }
                }
            }
        }
        if (m_Model.IsAnimFramePassed(35.0f, 0)) {
            StartCameraState3();
        }
    }
    if (m_Model.IsAnimFramePassed(15.0f, 0)) {
        ProcessScoopAtUnit(&item);
        m_ScoopAngleX.value = 0;
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::SCOOP_DIG_1);
        const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
        m_Unknown5AC[4] = static_cast<u16>(frameSize - m_Model.GetAnimFrame(0));
        PlaySe(SE_ACT_SCOOP_DIG_OUT_ITEM, true);
    }
    if (!m_Model.IsAnimFinished(0) || !m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    PlayerState* next = GetScratchState();
    ActionDigOutItem* end = next->GetActionData<ActionDigOutItem>();
    end->unknown6 = 0;
    end->kind = kind;
    end->item = item.id;
    end->x = x;
    end->z = z;
    end->unknown7 = 0;
    end->position.Set(position);
    DoAction(PlayerAction::DIG_ITEM_END, next, false);
}

// (a nop entry that falls into UpdateExitConnectionStairUp)
// 0x0067A9EC
void AcPlayer::UpdateExitConnectionStairDown()
{
    UpdateExitConnectionStairUp();
}

// 0x0067A9F0
void AcPlayer::UpdateExitConnectionStairUp()
{
    const ActionExitConnectionStair* data = m_State.GetActionData<ActionExitConnectionStair>();
    const u16 anim = data->isUp ? HumanAnimName::STAIR_UP_2 : HumanAnimName::STAIR_DOWN_2;
    Func770970(&g_HumanAnimTable, anim);
    // the player fades in
    if (m_Model.m_AnimIds[0] == anim && m_Model.GetAnimFrame(0) >= PLAYER_CONST_887CDC) {
        m_EatLerp.Step();
        const f32 brightness = m_EatLerp.GetValue();
        const f32 light = Func1AC174(static_cast<const nn::math::VEC3*>(&m_Position));
        m_Model.SetBrightness(light * brightness);
        m_Brightness = brightness * brightness;
    }
    // a step sound every 8 frames from frame 7
    const u32 frame = static_cast<u32>(m_Model.GetAnimFrame(0));
    if (frame >= 7 && m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_29) && (frame - 7) % 8 == 0) {
        PlayStepSound(&m_BasePosition, true);
    }
    if (m_Model.IsAnimFinished(0)) {
        m_Model.SetBrightness(Func1AC174(static_cast<const nn::math::VEC3*>(&m_Position)));
        m_Brightness = 1.0f;
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            StartIdleOrRetrieveTool(8.0f, false);
            return;
        }
        if (SyncWithState(NULL, false, false)) {
            return;
        }
    }
    m_Unknown85C = m_MapPositionF.y;
}

// 0x0067AB90
void AcPlayer::UpdateRecover()
{
    nn::math::VEC3 position;
    m_State.GetActionData<ActionPosition>()->GetPosition(&position);
    if (StepTo(&position) && m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartIdleOrRetrieveTool(8.0f, false);
    }
    m_Position.y = FdInfo::GetHeightOrBgHeight(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
}

// 0x0067ABFC
void AcPlayer::UpdateUnknown11()
{
    UpdateIdle();
}

// 0x0067AC00
void AcPlayer::UpdateGreet2()
{
    const bool isWaitDone = m_Unknown5BA[3] == 0;
    if (!isWaitDone) {
        ToolBank::CountDown(&m_Unknown5BA[3]);
    }
    if (IsRemoteActionDone()) {
        return;
    }
    if (!isWaitDone && m_Unknown5BA[3] == 0) {
        PlayAnim(HumanAnimName::NPC_GRE_FRIENDLY_1, 0.0f, 0, 1.0f, 0, 7.0f, 7.0f, 7.0f, 15);
        return;
    }
    if (m_Model.m_AnimIds[0] == HumanAnimName::NML_WAIT_1) {
        return;
    }
    if (!netgame::IsMultiPlayer() && m_Model.IsAnimFramePassed(15.0f, 0) && BsNpcMgr::s_pInstance != NULL) {
        AcNpc* npc = BsNpcMgr::s_pInstance->FindNpcByModel("szo");
        if (npc != NULL) {
            Func1502D0(npc);
        }
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartIdleOrRetrieveTool(7.0f, false);
        return;
    }
    PlayNmlWaitAnim(7.0f);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
}

// 0x0067AD9C
void AcPlayer::EndEmoticon(PlayerAction::Name, PlayerState*)
{
    const ActionEmoticon* data = m_State.GetActionData<ActionEmoticon>();
    const u8 emoticon = data->emoticon;
    const u8 npcNotify = data->npcNotify;
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    FadeEmoticonEffects();
    m_ActionFlags.Clear(ACTION_FLAG_EMOTE_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
    if (isControlled) {
        if (data->isCameraSet) {
            EndCameraState();
        }
        NotifyEndEmoticon(emoticon, npcNotify);
    }
}

// 0x0067AE1C
void AcPlayer::EndDiveCatch(PlayerAction::Name next, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && next != PlayerAction::NET_CATCH_PUTAWAY) {
        EndCameraState();
        EndFanfares(-1);
    }
}

// 0x0067AE54
void AcPlayer::EndJellyStingBegin(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0067AE58
void AcPlayer::EndUseMegaphone(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0067AE5C
void AcPlayer::EndUmbrellaRotate(PlayerAction::Name, PlayerState*)
{
    m_UmbrellaEffect.Release();
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
}

// 0x0067AE8C
void AcPlayer::EndScoopWait(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0067AE90
void AcPlayer::EndFireSetoff(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        RemoveMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_42);
    }
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
    // the fireworks are used up
    m_BlowEffect.Release();
    m_Outfit.heldItem = SvFgName::s_Empty;
    ApplyAppearance();
    SvPlayer* sv = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (sv != NULL) {
        sv->playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
    }
}

// 0x0067AF28
void AcPlayer::EndEnterConnectionStair(PlayerAction::Name, PlayerState*)
{
    m_Brightness = 0.0f;
}

// 0x0067AF3C
void AcPlayer::EndShakeTreeWait(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0067AF40
void AcPlayer::EndCeremonyTreeHold(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0067AF5C
void AcPlayer::BeginAxeWait(const PlayerState*)
{
    PlayAnim(HumanAnimName::AXE_SWING_WAIT_1, 0.0f, 1, 1.0f, 0, 5.0f, GetPlayerConst887C50(), GetPlayerConst887C50(),
             1);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Unknown844 != -1) {
        m_State.GetActionData<ActionAxeWait>()->placeType = fgobj::GetPlaceRequestType(m_Unknown844);
    }
}

// 0x0067AFD8
void AcPlayer::BeginBlowDandelion2(const PlayerState*)
{
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        PlaySitWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
    }
    PlayAnim(HumanAnimName::HANDTOOL_FLY_1, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
    PlaySe(SE_ACT_BLOW, false);
}

// 0x0067B078
void AcPlayer::BeginFtrChairSitdown(const PlayerState* state)
{
    const ActionFtrChairSitdown* data = m_State.GetActionData<ActionFtrChairSitdown>();
    u32 side = data->side;
    if (side >= ActionFtrChairSitdown::SIDE_NUM) {
        side = ActionFtrChairSitdown::SIDE_FRONT;
    }
    const bool isStrc = data->isStrc != 0;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        const math::Angle16 seatAngle = {static_cast<u16>(data->angle << 8)};
        nn::math::VEC3 seat;
        data->position.GetPosition(&seat);
        nn::math::VEC3 front;
        Func64F96C(&front, &seat, seatAngle, s_Unknown94EF14, true);
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, true);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, isStrc);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
        SetChairDistAt(&front);
    }
    m_SitdownAnimId = s_SitdownAnimIds[side];
    PlayAnim(m_SitdownAnimId, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, m_SitdownAnimId);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    const u16 frames = static_cast<u16>(frameSize - 9.0f);
    m_Unknown5AC[2] = frames;
    m_Unknown5AC[5] = frames;
    PlayJumpSoundAt(FIELD_ATTRIBUTE_NUM);
    m_CreditsState = CREDITS_STATE_NONE;
}

// 0x0067B240
void AcPlayer::BeginFtrChairStandup(const PlayerState*)
{
    ActionFtrChairStandup* data = m_State.GetActionData<ActionFtrChairStandup>();
    u32 side = data->side;
    if (side >= ActionFtrChairSitdown::SIDE_NUM) {
        side = ActionFtrChairSitdown::SIDE_FRONT;
    }
    m_StandupAnimId = s_StandupAnimIds[side];
    PlayAnim(m_StandupAnimId, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    if (side != ActionFtrChairSitdown::SIDE_FRONT) {
        PlaySe(SE_ACT_CHAIR_CMN_TURN, true);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
    }
    const HumanAnimEntry* front = Func770970(&g_HumanAnimTable, HumanAnimName::CHAIR_STANDUP_F_1);
    const u16 frontFrames = static_cast<u16>((front->anim0.IsValid() ? front->anim0.GetFrameSize() : 0.0f) - 1.0f);
    const HumanAnimEntry* sideward = Func770970(&g_HumanAnimTable, HumanAnimName::CHAIR_STANDUP_R_1);
    const u16 sideFrames = static_cast<u16>((sideward->anim0.IsValid() ? sideward->anim0.GetFrameSize() : 0.0f) - 1.0f);
    if (side != ActionFtrChairSitdown::SIDE_FRONT) {
        {
            u16& frameCount = m_Unknown5AC[2];
            frameCount = sideFrames - 5;
        }
        m_Unknown5AC[5] = sideFrames - 5;
    } else {
        {
            u16& frameCount = m_Unknown5AC[2];
            frameCount = static_cast<u16>(static_cast<f32>(frontFrames) - 9.0f);
        }
        {
            u16& frameCount = m_Unknown5AC[5];
            frameCount = frontFrames - 5;
        }
    }
    SetupToolBody(&static_cast<const nn::math::VEC3&>(m_Position), FdInfo::UNIT_WORLD_SIZE_HALF_XF * 0.8f,
                  FdInfo::UNIT_WORLD_SIZE_XF);
    const bool isStrc = m_State.flags2.Test(PlayerState::FLAG2_SITTING_STRC);
    // the player stands up to the side or to the front of the seat
    const math::Angle16 seatAngle = {static_cast<u16>(data->angle << 8)};
    s32 sideAngle;
    if (data->side >= ActionFtrChairSitdown::SIDE_NUM || data->side == ActionFtrChairSitdown::SIDE_FRONT) {
        sideAngle = 0;
    } else if (data->side == ActionFtrChairSitdown::SIDE_LEFT) {
        sideAngle = 0x4000;
    } else {
        sideAngle = -0x4000;
    }
    const math::Angle16 angle = {static_cast<u16>(static_cast<s16>(seatAngle.value + sideAngle))};
    nn::math::VEC3 seat;
    data->position.GetPositionOnUnit(&seat);
    f32 distance;
    if (isStrc) {
        distance = FdInfo::UNIT_WORLD_SIZE_XF;
    } else {
        // from the furniture: from the point of the seat where the player sat down
        const f32 offset = -GetSitdownOffset();
        const math::Angle16 seatAngle2 = {static_cast<u16>(data->angle << 8)};
        nn::math::VEC3 seat2;
        data->position.GetPositionOnUnit(&seat2);
        Func64F96C(&seat, &seat2, seatAngle2, offset, true);
        distance = s_Unknown94EF14;
    }
    nn::math::VEC3 target;
    Func64F96C(&target, &seat, angle, distance, true);
    target.y = FdInfo::GetHeightOrBgHeight(target, FIELD_NAME_CURRENT);
    if (isStrc) {
        // on the same object as the seat in one of the four directions: the center of the unit
        const void* object = ftr::GetUnitMap()->GetActorAt(&seat, 0);
        if (object != NULL) {
            const f32 reach = PLAYER_CONST_8439E8 * 0.975f;
            const nn::math::VEC3 offsets[4] = {
                nn::math::VEC3(reach, 0.0f, 0.0f),
                nn::math::VEC3(-reach, 0.0f, 0.0f),
                nn::math::VEC3(0.0f, 0.0f, reach),
                nn::math::VEC3(0.0f, 0.0f, -reach),
            };
            for (u32 i = 0; i < 4; i++) {
                const nn::math::VEC3 point(target.x + offsets[i].x, target.y + offsets[i].y, target.z + offsets[i].z);
                if (ftr::GetUnitMap()->GetActorAt(&point, 0) == object) {
                    FdInfo::ToCenterWorld(&target, target);
                    target.y = FdInfo::GetHeightOrBgHeight(target, FIELD_NAME_CURRENT);
                    break;
                }
            }
        }
    }
    data->position2.Set(target);
}

// 0x0067B5E0
void AcPlayer::BeginChangeOutfit(const PlayerState*)
{
    ActionChangeOutfit* data = m_State.GetActionData<ActionChangeOutfit>();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        u32 endMode;
        if (demo::CheckOrder(demo::PLAYER_THINK, false)) {
            endMode = END_MODE_THINK;
        } else {
            endMode = IsRemoteOrInDemo() ? END_MODE_TALK : END_MODE_REST;
        }
        data->endMode = endMode;
        if (data->isCameraAngle) {
            if (m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
                data->angle = GetCameraAngleY().value >> 8;
            } else {
                data->angle = 0;
            }
        } else {
            data->angle = m_Rotation.y.value >> 8;
        }
    }
    if (!data->isAnimated) {
        ApplySvChangeOutfit(static_cast<netgame::PlayerNo>(m_PlayerNo), &m_State);
        return;
    }
    PlayAnim(HumanAnimName::MENU_CHANGE_1, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    TurnYTo(angle, 0x1400);
    ApplySvChangeOutfit(static_cast<netgame::PlayerNo>(m_PlayerNo), &m_State);
    SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player != NULL) {
        m_Outfit = player->playerAppearance.playerOutfit;
    }
    OnOutfitChanged(data->isUncounted);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_51);
    }
}

// 0x0067BBD0
void AcPlayer::BeginSwimTalk(const PlayerState*)
{
    // (the own player: flags0 bit 0 skips the animation once)
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && (g_PlayerWork.flags.flags0 & UnknownAAEAD4::FLAG0_UNKNOWN_0) != 0) {
        g_PlayerWork.flags.flags0 &= ~UnknownAAEAD4::FLAG0_UNKNOWN_0;
        return;
    }
    PlayAnim(HumanAnimName::SWIM_WAIT_1, 0.0f, 1, 1.0f, 0, 10.0f, 10.0f, 10.0f, 1);
}

// 0x0067BC3C
void AcPlayer::BeginGoSwim(const PlayerState*)
{
    nn::math::VEC3 target;
    m_State.GetActionData<ActionGoSwim>()->target.GetPosition(&target);
    const f32 blend = static_cast<f32>(PLAYER_CONST_887920) * 0.5f;
    PlayAnim(HumanAnimName::SWIM_INTO_1, 0.0f, 0, 1.0f, 0, blend, blend, blend, 15);
    m_Unknown5AC[5] = 15;
    {
        u16& frameCount = m_Unknown5AC[3];
        frameCount = 40;
    }
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 68;
    }
    {
        u16& goSwimAngle = m_GoSwimAngle;
        goSwimAngle = CalcAngleY(&m_Position, &target).value;
    }
    m_GoSwimSpeed = FdInfo::UNIT_WORLD_SIZE_XF * (1.0f / 68.0f);
    PlaySe(SE_ACT_SEA_INTO, false);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
}

// 0x0067BD28
void AcPlayer::BeginDrink(const PlayerState*)
{
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        PlaySitWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
    }
    ActionDrink* data = m_State.GetActionData<ActionDrink>();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        data->isLast = false;
        SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if (player != NULL) {
            const SvFgName item(*player->playerAppearance.playerOutfit.GetHeldItem());
            if (GetItemParamKind(&item) == item::PARAM_KIND_DRINK && GetDrinkSips(&item) >= 4) {
                data->isLast = true;
            }
        }
    }
    u32 anim;
    if (data->isLast) {
        anim = HumanAnimName::TAKEOUT_DRINK_2;
        PlaySe(SE_ACT_TAKEOUT_DRINK_LAST, false);
    } else {
        anim = HumanAnimName::TAKEOUT_DRINK_1;
        PlaySe(SE_ACT_TAKEOUT_DRINK, false);
    }
    PlayAnim(anim, 0.0f, 0, 1.0f, 0, 8.0f, 8.0f, 8.0f, 15);
    m_Model.SetToolScaleFactor(1.0f);
    ApplySvDrink(static_cast<netgame::PlayerNo>(m_PlayerNo), &m_State);
}

// 0x0067BF28
void AcPlayer::BeginJellyStingEnd(const PlayerState*)
{
    PlayAnim(HumanAnimName::SWIM_STING_DOWN_3, 0.0f, 0, 1.0f, 0, 4.0f, 4.0f, 4.0f, 15);
    PlaySe(SE_ACT_SEA_SUCCESS_ESCAPE, false);
}

// 0x0067BF84
void AcPlayer::BeginLeaveWater(const PlayerState*)
{
    PlaySe(SE_ACT_SEA_OUT, true);
    m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
}

// 0x0067BFAC
void AcPlayer::BeginMegaphoneFail(const PlayerState*)
{
    PlayAnim(HumanAnimName::MEGAPHONE_POSE_WAIT_1, 0.0f, 1, 1.0f, 0, 4.0f, 4.0f, 4.0f, 1);
    m_Unknown5BA[3] = 0;
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    ActionMegaphoneFail* data = m_State.GetActionData<ActionMegaphoneFail>();
    data->reason = ActionMegaphoneFail::REASON_FEEDBACK;
    if (stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_EXHIBITION, stage::GetCurrent())) {
        data->reason = ActionMegaphoneFail::REASON_MAIN_STREET;
    } else if ((g_MicState.flags & 2) != 0 && StartMicUser(0)) {
        data->reason = ActionMegaphoneFail::REASON_NONE;
    } else {
        const SvFgName megaphone(static_cast<SvFgName::ID>(SvFgName::NAME_MEGAPHONE));
        if (Func76BA8C(&megaphone) && netgame::IsMultiplePlayer()) {
            data->reason = ActionMegaphoneFail::REASON_WIRELESS;
        }
    }
    switch (data->reason) {
    case ActionMegaphoneFail::REASON_WIRELESS:
    case ActionMegaphoneFail::REASON_FEEDBACK:
    case ActionMegaphoneFail::REASON_MAIN_STREET:
        // the message comes after 30 frames
        {
            u16& frameCount = m_Unknown5BA[3];
            frameCount = 30;
        }
        break;
    }
    m_ActionFlags.Clear(ACTION_FLAG_MEGAPHONE_VOICE);
}

// 0x0067C104
void AcPlayer::BeginSlingshotEnd(const PlayerState*)
{
    const f32 blend = static_cast<f32>(PLAYER_CONST_887C50);
    PlayAnim(HumanAnimName::SLING_SHOOT_3, 0.0f, 0, 1.0f, 0, 4.0f, blend, blend, 15);
    m_SlingshotShotFlags.m_Bits = 0;
    PlaySe(SE_ACT_SLING_SHOT, true);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
}

// 0x0067C188
void AcPlayer::BeginSlingshotShoot(const PlayerState*)
{
    const f32 blend = static_cast<f32>(PLAYER_CONST_887C50);
    PlayAnim(HumanAnimName::SLING_SHOOT_2, 0.0f, 1, 1.0f, 0, 4.0f, blend, blend, 1);
}

// 0x0067C1D0
void AcPlayer::BeginBeginFallInHole(const PlayerState*)
{
    // empty (in the original too)
}

// 0x0067C1D4
void AcPlayer::BeginPullMain(const PlayerState*)
{
    PlayAnim(HumanAnimName::PICKUP_WEEDS_1, 0.0f, 0, 1.0f, 0, 7.0f, 7.0f, 7.0f, 15);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        {
            u16& frameCount = m_Unknown5AC[2];
            frameCount = 15;
        }
    }
}

// 0x0067C22C
void AcPlayer::BeginScoopHit(const PlayerState*)
{
    PlayAnim(HumanAnimName::SCOOP_HANE_1, 0.0f, 0, 1.0f, 0, 5.0f, GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ActionScoopHit* data = m_State.GetActionData<ActionScoopHit>();
        nn::math::VEC3 position;
        GetPositionTo(position, m_Rotation.y, -8.0f, true);
        data->stepBackPosition.Set(position);
        data->playerPosition.Set(static_cast<const nn::math::VEC3&>(m_Position));
    }
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 4;
    }
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = 6;
    }
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
}

// 0x0067C30C
void AcPlayer::BeginFgSitdown(const PlayerState*)
{
    const f32 toolMorphFrames = static_cast<f32>(PLAYER_CONST_887C50);
    const f32 duration = static_cast<f32>(PLAYER_CONST_887C4C);
    const f32 toolDuration = static_cast<f32>(PLAYER_CONST_887C50);
    PlayAnim(HumanAnimName::CHAIR_SITDOWN_F_1, 0.0f, 0, 1.0f, 0, duration, toolDuration, toolMorphFrames, 15);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, true);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, true);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        const ActionFgSitdown* data = m_State.GetActionData<ActionFgSitdown>();
        nn::math::VEC3 seat;
        data->position.GetPositionOnUnit(&seat);
        SetChairDistAt(&seat);
    }
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::CHAIR_STANDUP_F_1);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    const u16 standupFrames = static_cast<u16>(frameSize - 1.0f);
    const u16 holdFrames = static_cast<u16>(standupFrames - 9.0f);
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = holdFrames;
    }
    m_Unknown5AC[5] = static_cast<u16>(standupFrames - 9.0f);
    PlayJumpSoundAt(FIELD_ATTRIBUTE_NUM);
}

// 0x0067C498
void AcPlayer::BeginFgStandup(const PlayerState*)
{
    const f32 toolMorphFrames = static_cast<f32>(PLAYER_CONST_887C50);
    const f32 duration = static_cast<f32>(PLAYER_CONST_887C4C);
    const f32 toolDuration = static_cast<f32>(PLAYER_CONST_887C50);
    PlayAnim(HumanAnimName::CHAIR_STANDUP_F_1, 0.0f, 0, 1.0f, 0, duration, toolDuration, toolMorphFrames, 15);
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::CHAIR_STANDUP_F_1);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    const u16 standupFrames = static_cast<u16>(frameSize - 1.0f);
    const u16 holdFrames = static_cast<u16>(standupFrames - 9.0f);
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = holdFrames;
    }
    m_Unknown5AC[5] = static_cast<u16>(standupFrames - 9.0f);
    SetupToolBody(&static_cast<const nn::math::VEC3&>(m_Position), FdInfo::UNIT_WORLD_SIZE_HALF_XF * 0.8f,
                  FdInfo::UNIT_WORLD_SIZE_XF);
}

// (a nop entry that falls into BeginEnterConnectionWalk)
// 0x0067C5AC
void AcPlayer::BeginEnterConnectionWalk2(const PlayerState* state)
{
    BeginEnterConnectionWalk(state);
}

// 0x0067C5B0
void AcPlayer::BeginEnterConnectionWalk(const PlayerState*)
{
    const ActionEnterConnectionWalk* data = m_State.GetActionData<ActionEnterConnectionWalk>();
    const bool isMuseumExhibitionRoom = IsMuseumExhibitionRoom();
    m_Unknown5BA[3] = m_CurrentAction == PlayerAction::ENTER_DOWNTOWN ? PLAYER_CONST_887D0C : 30;
    if (isMuseumExhibitionRoom) {
        m_EatLerp.Set(PLAYER_CONST_887CD0, 1.0f, 0.0f);
        {
            u16& frameCount = m_Unknown5BA[4];
            frameCount = PLAYER_CONST_887CCC;
        }
    } else {
        m_EatLerp.Set(PLAYER_CONST_887CC0, 1.0f, 0.0f);
        {
            u16& frameCount = m_Unknown5BA[4];
            frameCount = PLAYER_CONST_887CBC;
        }
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR) &&
        data->unknown9 != 0) {
        m_ActionFlags.On(ACTION_FLAG_ENABLE_INDOOR_SE);
        {
            u16& frameCount = m_Unknown5BA[3];
            frameCount = 29;
        }
    }
    m_Brightness = 1.0f;
}

// 0x0067C6C0
void AcPlayer::BeginStarPray(const PlayerState*)
{
    PlayAnim(HumanAnimName::STAR_PRAY_1, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        camera::StartUpwardTiltNow();
    }
    m_ActionFlags.Clear(ACTION_FLAG_FIRST_STAR_WISH);
}

// 0x0067D398
void AcPlayer::UpdateFtrBedTurnPrepare()
{
    const ActionFtrBedPrepare* data = m_State.GetActionData<ActionFtrBedPrepare>();
    nn::math::VEC3 position;
    data->position.GetPositionOnUnit(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    const bool isRightSide = data->unknown5 != 0;
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    switch (ftr::GetSeatPermission2(this)) {
    case ftr::SEAT_PERMISSION_WAIT:
        break;
    case ftr::SEAT_PERMISSION_ALLOWED: {
        PlayerState* next = GetScratchState();
        ActionFtrBedPrepare* turn = next->GetActionData<ActionFtrBedPrepare>();
        turn->position.Set(position);
        turn->angle = static_cast<s16>(angle.value) >> 8;
        turn->unknown5 = isRightSide;
        DoAction(PlayerAction::FTR_BED_TURN, next, false);
        break;
    }
    case ftr::SEAT_PERMISSION_DENIED: {
        PlayerState* next = GetScratchState();
        ActionFtrBedFail* fail = next->GetActionData<ActionFtrBedFail>();
        fail->unknown0 = isRightSide;
        fail->unknown1 = 0;
        DoAction(PlayerAction::FTR_BED_FAIL, next, false);
        break;
    }
    }
}

// 0x0067D480
void AcPlayer::UpdateFtrChairSitting()
{
    HumanFaceAnimControl* face = m_Model.GetFaceCtrl();
    if (face != NULL) {
        if (m_State.flags.Test(PlayerState::FLAG_SIT_SLEEP)) {
            if (face->GetAnimIdA() != HumanAnimName::CHAIR_SLEEP_WAIT_1) {
                face->PlayAnimA(HumanAnimName::CHAIR_SLEEP_WAIT_1, g3d::FrameController::PLAY_MODE_LOOP, false, 1.0f,
                                1.0f);
            }
        } else if (face->GetAnimIdA() == HumanAnimName::CHAIR_SLEEP_WAIT_1) {
            face->PlayAnimA(HumanAnimName::NML_WAIT_1, g3d::FrameController::PLAY_MODE_NONE, false, 0.0f, 1.0f);
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR) &&
        m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_A) && CanMoveFtrFromSeat()) {
        PlayerState* state = GetScratchState();
        ActionMoveFtr* data = state->GetActionData<ActionMoveFtr>();
        data->position.Set(m_Position);
        data->angle = m_Rotation.y.value >> 8;
        DoAction(PlayerAction::MOVE_FTR, state, false);
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Stamps[2].unknown10[3] != 0 &&
        stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage::GetCurrent()) && m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_A)) {
        nn::math::VEC3 point;
        UnitToWorld(&point, 6, 11);
        if (point.x > m_Position.x && m_Position.z > point.z) {
            DoAction(PlayerAction::AUTOCAMP_HONK, NULL, false);
            return;
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
        ftr::UpdateSitChair(this);
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            StartFtrChairStandupByStick(0, false);
        }
    } else if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        switch (m_CreditsState) {
        case CREDITS_STATE_NONE:
            if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) && IsOnCreditsSeat() &&
                demo::MakeOrderCredits()) {
                m_CreditsState = CREDITS_STATE_ORDERED;
                m_State.flags.Clear(PlayerState::FLAG_SIT_SLEEP);
                break;
            }
            StartFtrChairStandupByStick(0, false);
            break;
        case CREDITS_STATE_ORDERED:
            if (demo::IsCreditsRunning()) {
                m_CreditsState = CREDITS_STATE_CAMERA;
                audio::bgm::StartSub();
                m_State.flags.On(PlayerState::FLAG_SIT_SLEEP);
                camera::SetSettingAtTownPlaza();
                m_Unknown5BA[3] = camera::GetTransitionFramesLeft() + 5;
            }
            break;
        case CREDITS_STATE_CAMERA:
            if (audio::bgm::IsBgmInactive() && m_Unknown5BA[3] == 0) {
                m_CreditsState = CREDITS_STATE_MUSIC;
                audio::bgm::ResumeSub();
            }
            break;
        case CREDITS_STATE_MUSIC:
            if (audio::bgm::IsSubPlayingE1()) {
                m_CreditsState = CREDITS_STATE_ROLL;
                BsMenuMgr::s_IsCreditsEnd = false;
                BsMenuMgr::OpenWhatTreeIsThisTree();
            } else if (audio::bgm::IsSubPlaying()) {
                CancelCreditsByStick();
            }
            break;
        case CREDITS_STATE_ROLL:
            if (audio::bgm::IsSubPlayingE2() & BsMenuMgr::s_IsCreditsEnd) {
                m_CreditsState = CREDITS_STATE_FADE;
                audio::bgm::FadeSubLong();
            } else if (audio::bgm::IsSubPlaying()) {
                CancelCreditsByStick();
            }
            break;
        case CREDITS_STATE_FADE:
            if (audio::bgm::IsSubStopped()) {
                m_CreditsState = CREDITS_STATE_DONE;
                m_State.flags.Clear(PlayerState::FLAG_SIT_SLEEP);
                if (m_CreditsStandupSide != ActionFtrChairSitdown::SIDE_NUM) {
                    camera::EndState2();
                    StartFtrChairStandup(&static_cast<const nn::math::VEC3&>(m_Position), m_Rotation.y, m_CreditsStandupSide, 2, 2);
                } else {
                    camera::StartUpwardTiltNow();
                    audio::bgm::EndSub();
                    demo::EndCredits();
                }
            }
            break;
        case CREDITS_STATE_DONE:
            StartFtrChairStandupByStick(0, false);
            break;
        }
    }
    if (m_Unknown5BA[3] != 0) {
        ToolBank::CountDown(&m_Unknown5BA[3]);
    }
}

// 0x0067D928
void AcPlayer::UpdateFtrChairSitFail()
{
    const u32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    m_Model.GetFaceCtrl();
    if (anim != HumanAnimName::CHAIR_STANDUP_FAIL_1) {
        bool isDone;
        if (m_Unknown5BA[3] == 0) {
            isDone = true;
        } else {
            {
                u16& frameCount = m_Unknown5BA[3];
                frameCount = m_Unknown5BA[3] >= 1 ? m_Unknown5BA[3] - 1 : 0;
            }
            isDone = m_Unknown5BA[3] == 0;
        }
        if (isDone) {
            PlayAnim(HumanAnimName::CHAIR_STANDUP_FAIL_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
                       GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
        }
    } else if (m_Model.IsAnimFinished(slot)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionFixed>()->Set(10.0f);
            DoAction(PlayerAction::FTR_CHAIR_SITTING, state, false);
        } else {
            PlaySitWaitAnim(10.0f);
        }
    }
}

// 0x0067DA78
void AcPlayer::UpdateBoatSitDown()
{
    switch (m_ActionStep) {
    case BOAT_SIT_STEP_TURN_TO_DOCK: {
        const nn::math::VEC3 dock = GetBoatDockPosition();
        const math::Angle16 angle = Actor::CalcAngleY(&m_BoatSitStartPosition, &dock);
        if (ChaseRotationY(angle.value, PLAYER_CONST_887AC0, 0x2800, 0x80)) {
            m_ActionStep = BOAT_SIT_STEP_WALK_TO_DOCK;
        }
        m_BackupRotation = m_Rotation;
        break;
    }
    case BOAT_SIT_STEP_WALK_TO_DOCK: {
        const nn::math::VEC3 step = GetBoatStepPosition();
        math::Angle16 angle;
        if (std::fabs(step.x * step.x + step.y * step.y + step.z * step.z) > FLT_EPSILON) {
            angle = Actor::CalcAngleY(&m_Position, &step);
        } else {
            const nn::math::VEC3 seat = GetBoatSeatPosition();
            angle = Actor::CalcAngleY(&m_Position, &seat);
        }
        const nn::math::VEC3 dock = GetBoatDockPosition();
        if (WalkTo(&dock, &angle, WALK_KIND_DEFAULT, 0.0f, 0)) {
            StopMove();
            ResetTurn();
            m_ActionStep = BOAT_SIT_STEP_TURN_TO_BOAT;
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_88);
        }
        m_BackupRotation = m_Rotation;
        break;
    }
    case BOAT_SIT_STEP_TURN_TO_BOAT: {
        const nn::math::VEC3 step = GetBoatStepPosition();
        math::Angle16 angle;
        if (std::fabs(step.x * step.x + step.y * step.y + step.z * step.z) > FLT_EPSILON) {
            angle = Actor::CalcAngleY(&m_Position, &step);
        } else {
            const nn::math::VEC3 seat = GetBoatSeatPosition();
            angle = Actor::CalcAngleY(&m_Position, &seat);
        }
        if (TurnTo(angle.value, 6, 0x2800, 0x200)) {
            const nn::math::VEC3 next = GetBoatStepPosition();
            m_ActionStep = std::fabs(next.x * next.x + next.y * next.y + next.z * next.z) > FLT_EPSILON
                                ? BOAT_SIT_STEP_JUMP_TO_STEP
                                : BOAT_SIT_STEP_JUMP_TO_SEAT;
            m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                StartBoatCamera();
            }
        }
        m_BackupRotation = m_Rotation;
        break;
    }
    case BOAT_SIT_STEP_JUMP_TO_STEP: {
        PlayAnim(HumanAnimName::BOAT_SITDOWN_B, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
        m_BoatJumpGravity = PLAYER_CONST_887AE8;
        m_BoatJumpFrames = PLAYER_CONST_887AE4;
        const nn::math::VEC3 step = GetBoatStepPosition();
        nn::math::VEC3 speed;
        CalcThrowSpeed(&speed, static_cast<const nn::math::VEC3*>(&m_Position), &step, m_BoatJumpFrames,
                       m_BoatJumpGravity);
        m_BoatJumpSpeedXZ = std::sqrt(speed.x * speed.x + speed.z * speed.z);
        m_BoatJumpSpeedY = speed.y;
        m_BoatJumpAngle = Actor::CalcAngleY(&m_Position, &step).value;
        m_BoatJumpTarget = step;
        StopMove();
        m_Unknown5BA[4] = m_BoatJumpFrames;
        m_ActionStep = BOAT_SIT_STEP_JUMPING_TO_STEP;
        break;
    }
    case BOAT_SIT_STEP_JUMPING_TO_STEP: {
        const nn::math::VEC3 step = GetBoatStepPosition();
        m_BoatJumpSpeedY += m_BoatJumpGravity;
        const f32 frames = static_cast<f32>(m_Unknown5BA[4]);
        const s16 target = GetBoatAngleY().value - 0x2AAA;
        if (frames == 0.0f) {
            m_Rotation.y.value = target;
        } else {
            ssys::ma::ChaseAngle(reinterpret_cast<s16*>(&m_Rotation.y.value), target,
                                 static_cast<s16>(static_cast<f32>(target - static_cast<s16>(m_Rotation.y.value)) /
                                                  frames));
        }
        if (m_Unknown5BA[4] != 0) {
            m_Position.x += nn::math::SinIdx(m_BoatJumpAngle) * m_BoatJumpSpeedXZ;
            m_Position.y += m_BoatJumpSpeedY;
            m_Position.z += nn::math::CosIdx(m_BoatJumpAngle) * m_BoatJumpSpeedXZ;
            const f32 rise = (step.y - m_BoatJumpTarget.y) / static_cast<f32>(m_Unknown5BA[4]);
            m_BoatJumpTarget.y += rise;
            m_Position.y += rise;
        } else {
            m_Model.SetAnimSpeed(0, 0.0f);
            m_Position = step;
            m_ActionStep = BOAT_SIT_STEP_ON_STEP;
        }
        if (m_Unknown5BA[4] != 0) {
            m_Unknown5BA[4] = m_Unknown5BA[4] >= 1 ? m_Unknown5BA[4] - 1 : 0;
        }
        break;
    }
    case BOAT_SIT_STEP_ON_STEP: {
        const u8 seat = GetBoatSeat();
        if (seat == 0 || seat == 2) {
            m_Model.SetAnimSpeed(0, 1.0f);
            m_BoatJumpGravity = 0.0f;
            m_BoatJumpFrames = PLAYER_CONST_887AEC;
        } else {
            PlayAnim(HumanAnimName::BOAT_SITDOWN_A, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
            m_BoatJumpGravity = 0.0f;
            m_BoatJumpFrames = PLAYER_CONST_887AF8;
        }
        const nn::math::VEC3 seatPosition = GetBoatSeatPosition();
        nn::math::VEC3 speed;
        CalcMoveSpeed(&speed, static_cast<const nn::math::VEC3*>(&m_Position), &seatPosition, m_BoatJumpFrames);
        m_BoatJumpSpeedXZ = std::sqrt(speed.x * speed.x + speed.z * speed.z);
        m_BoatJumpSpeedY = speed.y;
        m_BoatJumpAngle = Actor::CalcAngleY(&m_Position, &seatPosition).value;
        m_BoatJumpTarget = seatPosition;
        StopMove();
        m_Unknown5BA[4] = m_BoatJumpFrames;
        m_ActionStep = BOAT_SIT_STEP_MOVING_TO_SEAT;
        break;
    }
    case BOAT_SIT_STEP_MOVING_TO_SEAT: {
        const nn::math::VEC3 seatPosition = GetBoatSeatPosition();
        if (m_Unknown5BA[4] != 0) {
            m_Position.x += nn::math::SinIdx(m_BoatJumpAngle) * m_BoatJumpSpeedXZ;
            m_Position.z += nn::math::CosIdx(m_BoatJumpAngle) * m_BoatJumpSpeedXZ;
            m_Position.y += (seatPosition.y - m_Position.y) / static_cast<f32>(m_Unknown5BA[4]);
        } else {
            m_Position = seatPosition;
        }
        const f32 frames = static_cast<f32>(m_Unknown5BA[4]);
        const math::Angle16 boatAngle = GetBoatAngleY();
        if (frames == 0.0f) {
            m_Rotation.y = boatAngle;
        } else {
            ssys::ma::ChaseAngle(reinterpret_cast<s16*>(&m_Rotation.y.value), boatAngle.value,
                                 static_cast<s16>(static_cast<f32>(static_cast<s16>(boatAngle.value) -
                                                                   static_cast<s16>(m_Rotation.y.value)) /
                                                  frames));
        }
        if (m_Model.IsAnimFinished(0)) {
            m_Position = seatPosition;
            m_Rotation.y = boatAngle;
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                DoAction(PlayerAction::BOAT_SITTING, NULL, false);
            } else if (SyncWithState(NULL, false, false)) {
                return;
            }
        }
        if (m_Unknown5BA[4] != 0) {
            m_Unknown5BA[4] = m_Unknown5BA[4] >= 1 ? m_Unknown5BA[4] - 1 : 0;
        }
        break;
    }
    case BOAT_SIT_STEP_JUMP_TO_SEAT: {
        PlayAnim(HumanAnimName::BOAT_SITDOWN_A, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
        m_BoatJumpGravity = PLAYER_CONST_887AF4;
        m_BoatJumpFrames = PLAYER_CONST_887AF8;
        const nn::math::VEC3 seatPosition = GetBoatSeatPosition();
        nn::math::VEC3 speed;
        CalcThrowSpeed(&speed, static_cast<const nn::math::VEC3*>(&m_Position), &seatPosition, m_BoatJumpFrames,
                       m_BoatJumpGravity);
        m_BoatJumpSpeedXZ = std::sqrt(speed.x * speed.x + speed.z * speed.z);
        m_BoatJumpSpeedY = speed.y;
        m_BoatJumpAngle = Actor::CalcAngleY(&m_Position, &seatPosition).value;
        m_BoatJumpTarget = seatPosition;
        StopMove();
        m_Unknown5BA[3] = PLAYER_CONST_887AF0;
        m_Unknown5BA[4] = m_BoatJumpFrames;
        m_ActionStep = BOAT_SIT_STEP_JUMPING_TO_SEAT;
        break;
    }
    case BOAT_SIT_STEP_JUMPING_TO_SEAT: {
        const nn::math::VEC3 seatPosition = GetBoatSeatPosition();
        if (m_Unknown5BA[4] != 0) {
            m_BoatJumpSpeedY += m_BoatJumpGravity;
            m_Position.x += nn::math::SinIdx(m_BoatJumpAngle) * m_BoatJumpSpeedXZ;
            m_Position.y += m_BoatJumpSpeedY;
            m_Position.z += nn::math::CosIdx(m_BoatJumpAngle) * m_BoatJumpSpeedXZ;
            const f32 rise = (seatPosition.y - m_BoatJumpTarget.y) / static_cast<f32>(m_Unknown5BA[4]);
            m_BoatJumpTarget.y += rise;
            m_Position.y += rise;
        } else {
            m_Position = seatPosition;
        }
        const f32 frames = static_cast<f32>(m_Unknown5BA[3]);
        const math::Angle16 boatAngle = GetBoatAngleY();
        if (frames == 0.0f) {
            m_Rotation.y = boatAngle;
        } else {
            ssys::ma::ChaseAngle(reinterpret_cast<s16*>(&m_Rotation.y.value), boatAngle.value,
                                 static_cast<s16>(static_cast<f32>(static_cast<s16>(boatAngle.value) -
                                                                   static_cast<s16>(m_Rotation.y.value)) /
                                                  frames));
        }
        if (m_Unknown5BA[3] != 0) {
            m_Unknown5BA[3] = m_Unknown5BA[3] >= 1 ? m_Unknown5BA[3] - 1 : 0;
        }
        if (m_Model.IsAnimFinished(0)) {
            m_Position = seatPosition;
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                DoAction(PlayerAction::BOAT_SITTING, NULL, false);
            } else if (SyncWithState(NULL, false, false)) {
                return;
            }
        }
        if (m_Unknown5BA[4] != 0) {
            m_Unknown5BA[4] = m_Unknown5BA[4] >= 1 ? m_Unknown5BA[4] - 1 : 0;
        }
        break;
    }
    }
    // the sounds of the jump into the boat
    const u16 anim = m_Model.m_AnimIds[0];
    if (anim == HumanAnimName::BOAT_SITDOWN_A) {
        if (m_Model.IsAnimFramePassed(1.0f, 0)) {
            PlayJumpSound(SE_ACT_WALK_L_WOOD, 255);
        }
        if (m_Model.IsAnimFramePassed(16.0f, 0)) {
            PlayLandSound(SE_ACT_WALK_L_SHIPSEAT, 255);
            RockBoat();
        }
        if (m_Model.IsAnimFramePassed(30.0f, 0)) {
            PlaySe(SE_ACT_SIT_SHIP, true);
        }
    } else if (anim == HumanAnimName::BOAT_SITDOWN_B) {
        if (m_Model.IsAnimFramePassed(1.0f, 0)) {
            PlayJumpSound(SE_ACT_WALK_L_WOOD, 255);
        }
        if (m_Model.IsAnimFramePassed(10.0f, 0)) {
            PlayLandSound(SE_ACT_WALK_L_SHIP, 255);
            RockBoat();
        }
        if (m_Model.IsAnimFramePassed(33.0f, 0)) {
            PlaySe(SE_ACT_SIT_SHIP, true);
        }
    }
}

// 0x0067E668
void AcPlayer::UpdateHandtoolBlow()
{
    const u32 slot = m_Model.IsArmAnimPlaying();
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    if (!isControlled && m_Model.m_AnimIds[slot] != HumanAnimName::HANDTOOL_BLOW_1) {
        return;
    }
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING) && m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
        ftr::UpdateSitChair(this);
    }
    if (!isControlled) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    if (!m_Model.IsAnimFinished(slot)) {
        return;
    }
    if (isControlled) {
        StartRest(6.0f);
        Func4DF194(45);
    } else {
        PlayWaitAnim(6.0f);
    }
}

// 0x0067E734
void AcPlayer::UpdateFgSitting()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const u8 direction = m_Stamps[2].unknown10[1];
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_35)) {
        if (direction == 0) {
            m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_35);
        }
        return;
    }
    if (direction == 0) {
        return;
    }
    const math::Angle16 angle = m_Rotation.y;
    nn::math::VEC3 front = m_Position;
    GetPositionTo(front, angle, s_Unknown94EF14, true);
    if (direction == 1) {
        PlayerState* state = GetScratchState();
        ActionFgStandupWait* data = state->GetActionData<ActionFgStandupWait>();
        data->seat.Set(m_Position);
        data->angle = angle.value >> 8;
        data->target.Set(front);
        data->targetAngle = angle.value >> 8;
        DoAction(PlayerAction::FG_STANDUP_WAIT, state, false);
    } else if (direction == 2) {
        PlayerState* state = GetScratchState();
        ActionChairSitTurn* data = state->GetActionData<ActionChairSitTurn>();
        data->position.Set(m_Position);
        data->angle = angle.value >> 8;
        data->isLeft = 0;
        data->isFgSitting = 1;
        DoAction(PlayerAction::CHAIR_SIT_TURN, state, false);
    } else if (direction == 4) {
        PlayerState* state = GetScratchState();
        ActionChairSitTurn* data = state->GetActionData<ActionChairSitTurn>();
        data->position.Set(m_Position);
        data->angle = angle.value >> 8;
        data->isLeft = 1;
        data->isFgSitting = 1;
        DoAction(PlayerAction::CHAIR_SIT_TURN, state, false);
    }
}

// 0x0067E8E8
void AcPlayer::UpdateFgStandupFail()
{
    if (!m_Model.IsAnimFinished(m_Model.IsArmAnimPlaying())) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayerState* state = GetScratchState();
        state->GetActionData<ActionFixed>()->Set(10.0f);
        DoAction(PlayerAction::FG_SITTING, state, false);
    } else {
        PlaySitWaitAnim(10.0f);
    }
}

// 0x0067E97C
void AcPlayer::UpdateUnknown7()
{
    UpdateIdle();
}

// 0x0067E980
void AcPlayer::EndFtrBedFail(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0067E984
void AcPlayer::EndFaintWake(PlayerAction::Name, PlayerState*)
{
    ResetUnknown84C();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StopShobon();
    }
}

// 0x0067E9B0
void AcPlayer::EndGoSwimFail(PlayerAction::Name, PlayerState*)
{
    ResetUnknown84C();
}

// 0x0067E9B4
void AcPlayer::EndAnimation(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0067E9B8
void AcPlayer::EndInHole(PlayerAction::Name, PlayerState*)
{
    m_Particle110C.Release();
}

// 0x0067E9C4
void AcPlayer::EndCeremonyTreePut(PlayerAction::Name, PlayerState*)
{
    m_Particle14BC.Release();
}

// 0x0067E9D0
void AcPlayer::EndCook(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0067E9D4
void AcPlayer::EndUmbrellaOpen(PlayerAction::Name, PlayerState*)
{
    SetToolScale(1.0f);
    Func5C7E8C(0);
}

// 0x0067E9F0
void AcPlayer::EndUmbrellaPutaway(PlayerAction::Name, PlayerState*)
{
    SetToolScale(0.0f);
}

// 0x0067E9FC
void AcPlayer::EndUnknown2(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        HideItemName();
        {
            u16& frameCount = m_Unknown5B8;
            frameCount = 300;
        }
    }
}

// 0x0067EA30
void AcPlayer::EndDigOutItem(PlayerAction::Name, PlayerState*)
{
    EndDigOutItemCommon();
}

void AcPlayer::EndDigOutItemCommon()
{
    const ActionDigOutItem* data = m_State.GetActionData<ActionDigOutItem>();
    SvFgNameWord item(&data->item);
    // (an item that cannot lie in the ground becomes an apple)
    const SvFgName buried = (item.IsUsual() || item.Func769190()) ? item : SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_APPLE));
    if (m_CurrentAction != PlayerAction::DIG_ITEM_END) {
        ProcessScoopAtUnit(&buried);
    } else if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        EndCameraState();
        EndFanfares(-1);
    }
    const math::Angle16 level = {0};
    RotateXTo(level, 240);
    ResetUnknown84C();
}

// 0x0067EB40
void AcPlayer::EndExitConnectionStairUp(PlayerAction::Name, PlayerState*)
{
    m_Model.SetBrightness(Func1AC174(static_cast<const nn::math::VEC3*>(&m_Position)));
    m_Brightness = 1.0f;
    ClearRootTranslation();
}

// 0x0067EB74
void AcPlayer::EndSwimSleep(PlayerAction::Name, PlayerState*)
{
    m_SleepEffect.Release();
}

// 0x0067EB80
void AcPlayer::EndRecover(PlayerAction::Name, PlayerState*)
{
    // the player is put on the position of the action
    nn::math::VEC3 position;
    m_State.GetActionData<ActionPosition>()->GetPosition(&position);
    m_Position.x = position.x;
    m_Position.z = position.z;
    m_Position.y = FdInfo::GetHeightOrBgHeight(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
}

// 0x0067EBC4
void AcPlayer::EndUnknown11(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        HideItemName();
        {
            u16& frameCount = m_Unknown5B8;
            frameCount = 300;
        }
    }
}

// 0x0067EBF8
void AcPlayer::EndGreet2(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0067EBFC
void AcPlayer::BeginBlowDandelion1(const PlayerState*)
{
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        PlaySitWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
    }
    PlayAnim(HumanAnimName::HANDTOOL_FLY_1, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
    PlaySe(SE_ACT_BLOW, false);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        Func114A90(m_MapPosition.x, m_MapPosition.z);
    }
}

// 0x0067ECD0
void AcPlayer::BeginSitTalk(const PlayerState*)
{
    m_Unknown1544 = m_State.flags2.Test(PlayerState::FLAG2_SITTING) ? m_State.chairDist : 0;
    m_Unknown1538 = CalcChairOffset(m_Unknown1544);
    if (m_State.flags.Test(PlayerState::FLAG_SITTING_BOAT)) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_88);
        const nn::math::VEC3 seat = GetBoatSeatPosition();
        m_Position = seat;
        m_BackupPosition = seat;
        m_Unknown53C.Set(VEC3_ZERO);
        const math::Angle16 angle = GetBoatAngleY();
        m_Rotation.y = angle;
        m_BackupRotation.y = angle;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && (g_PlayerWork.flags.flags0 & UnknownAAEAD4::FLAG0_UNKNOWN_0) != 0) {
        g_PlayerWork.flags.flags0 &= ~UnknownAAEAD4::FLAG0_UNKNOWN_0;
        return;
    }
    PlaySitWaitAnim(10.0f);
}

// 0x0067EE00
void AcPlayer::BeginFillHoleWait(const PlayerState*)
{
    PlayAnim(HumanAnimName::HOLE_BURY_WAIT_1, 0.0f, 1, 1.0f, 0, 5.0f, GetPlayerConst887C50(), GetPlayerConst887C50(),
             1);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        {
            u16& frameCount = m_Unknown5AC[5];
            frameCount = 5;
        }
    }
}

// 0x0067EE70
void AcPlayer::BeginSignboardWait(const PlayerState*)
{
    const ActionSignboardWait* data = m_State.GetActionData<ActionSignboardWait>();
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    PlayAnim(HumanAnimName::SIGNBOARD_WAIT_1, 0.0f, 0, 1.0f, 0, static_cast<f32>(PLAYER_CONST_887C4C),
               static_cast<f32>(PLAYER_CONST_887C50), static_cast<f32>(PLAYER_CONST_887C50), 15);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartFaceCutoutCamera(&position, angle);
    }
    m_ActionFlags.Clear(ACTION_FLAG_SIGNBOARD_FACE_SET);
    PlaySe(SE_ACT_KAOHAME_BOARD, false);
}

// 0x0066AE70 (name is ours)
void AcPlayer::StartFaceCutoutCamera(const nn::math::VEC3* position, math::Angle16 angle)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    nn::math::VEC3 at = *position;
    nn::math::VEC3 front;
    CalcPositionAtAngle(&front, &at, angle, FdInfo::UNIT_WORLD_SIZE_ZF);
    front.y = FdInfo::GetHeight(front, FIELD_NAME_CURRENT);
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, front);
    AcStrc* strc = static_cast<AcStrc*>(FindStrcAtUnit(x, z));
    if (strc != NULL && strc->vf_0x90()) {
        nn::math::VEC3 strcPosition;
        Func1502C8(&strcPosition, strc);
        at.x = strcPosition.x;
    }
    camera::SetSettingAtRaised(&at);
    m_ActionFlags.On(ACTION_FLAG_CAMERA_CHANGED);
}

// 0x0067EF54
void AcPlayer::BeginCrackerSetoff(const PlayerState*)
{
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        PlaySitWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
    }
    PlayAnim(HumanAnimName::CRACKER_SETOFF_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_16);
}

// 0x0067F00C
void AcPlayer::BeginStingMosquito(const PlayerState*)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    PlayAnim(HumanAnimName::STING_MOSQUITO_1, 0.0f, 0, 1.0f, 0, 4.0f, 4.0f, 4.0f, 15);
    StartFanfareShobon(false);
    PlaySe(SE_INSECT_MOSQUITO_BITE, false);
}

// 0x0067F088
void AcPlayer::BeginSlingshotBegin(const PlayerState*)
{
    PlayAnim(HumanAnimName::SLING_SHOOT_1, 0.0f, 0, 1.0f, 0, 4.0f, 4.0f, 4.0f, 15);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartCameraState13();
    }
    PlaySe(SE_ACT_SLING_PULL, false);
}

// 0x0067F0F8
void AcPlayer::BeginPickUpShowOff(const PlayerState*)
{
    ActionPickUpShowOff* data = m_State.GetActionData<ActionPickUpShowOff>();
    PlayAnim(HumanAnimName::PICKUP_GET_1, 0.0f, 0, 1.0f, 0, 7.0f, 7.0f, 7.0f, 15);
    GetFgPosition(&m_PickUpItemPosition, data->x, data->z, 0);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        data->angle = GetCameraAngleY().value >> 8;
    }
    Func65234C();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        {
            u16& frameCount = m_Unknown5AC[2];
            frameCount = 15;
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && BsDemoCancelMgr::s_pInstance != NULL) {
        BsDemoCancelMgr::s_pInstance->m_State = BsDemoCancelMgr::STATE_WAIT;
    }
}

// 0x0067F1D4
void AcPlayer::BeginRodCatch(const PlayerState*)
{
    ToolBank* bank = m_Model.GetToolBank();
    PlayAnim(HumanAnimName::POLE_GET_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    PlaySe(SE_ACT_ROD_BACK, false);
    SwayFgAtPosition(&m_MapPositionF, false);
    if (bank != NULL) {
        nn::math::MTX34 hand;
        m_Model.GetBoneMatrix(&hand, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false);
        bank->PullOutFloat(this, &hand, HumanAnimName::POLE_GET_1, false);
    }
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = 300;
    }
}

// 0x0067F308
void AcPlayer::BeginScoopDestroySnowball(const PlayerState*)
{
    ActionScoopDestroySnowball* data = m_State.GetActionData<ActionScoopDestroySnowball>();
    PlayAnim(HumanAnimName::SCOOP_HANE_1, 0.0f, 0, 1.0f, 0, 5.0f, GetPlayerConst887C50(),
               GetPlayerConst887C50(), 15);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        nn::math::VEC3 position;
        GetPositionTo(position, m_Rotation.y, -8.0f, true);
        data->stepPosition.Set(position);
        data->playerPosition.Set(static_cast<const nn::math::VEC3&>(m_Position));
    }
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 4;
    }
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = 6;
    }
}

// 0x0067F3D4
void AcPlayer::BeginSitStump(const PlayerState* state)
{
    BeginIdle(state);
}

// 0x0067F3D8 (name is ours)
void AcPlayer::ResetItemNameLookup()
{
    m_ItemNameTimer = 15;
    m_IsItemNameShown = false;
    m_ItemNamePosition = VEC3_ZERO;
}

// 0x0067FBA0 (name is ours)
bool AcPlayer::StartMessage(u8 message, u8 file, const nn::math::VEC3* target)
{
    PlayerState* state = GetScratchState();
    ActionMessage* data = state->GetActionData<ActionMessage>();
    data->message = message;
    data->file = file;
    if (target != NULL) {
        data->target[0] = static_cast<s16>(target->x * 4.0f);
        data->target[1] = static_cast<s16>(target->y * 4.0f);
        data->target[2] = static_cast<s16>(target->z * 4.0f);
    } else {
        data->target[0] = static_cast<s16>(VEC3_ZERO.x * 4.0f);
        data->target[1] = static_cast<s16>(VEC3_ZERO.y * 4.0f);
        data->target[2] = static_cast<s16>(VEC3_ZERO.z * 4.0f);
    }
    return DoAction(PlayerAction::MESSAGE, state, false);
}

// (the body of StartHammerSwing; UpdateHammerBegin embeds it)
inline bool AcPlayer::StartHammerSwingInline(u8 target, u32 targetId, const nn::math::VEC3* position,
                                                                  math::Angle16 angle)
{
    PlayerState* state = GetScratchState();
    ActionHammerSwing* data = state->GetActionData<ActionHammerSwing>();
    data->target = target;
    data->targetId = targetId;
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle.value) >> 8;
    return DoAction(PlayerAction::HAMMER_SWING, state, false);
}

// 0x0067FC8C (name is ours)
bool AcPlayer::StartHammerSwing(u8 target, u32 targetId, const nn::math::VEC3* position, math::Angle16 angle)
{
    return StartHammerSwingInline(target, targetId, position, angle);
}

namespace {

// the Mii of a Mii mask item is copied into the save of the player playerNo
inline void CopyMiiOfMask(netgame::PlayerNo playerNo, const SvFgName* item)
{
    if (!IsMiiMask(item)) {
        return;
    }
    SvPlayerAppearance* appearance = GetNetPlayerAppearance(playerNo);
    if (appearance == NULL) {
        return;
    }
    const u32 mii = GetMiiMaskMii(item);
    if (mii < 100) {
        SvPlayerUnk0* player = reinterpret_cast<SvPlayerUnk0*>(reinterpret_cast<uptr>(appearance) -
                                                               offsetof(SvPlayerUnk0, playerAppearance));
        Func583784(&player->playerMii, mii);
    }
}

} // namespace

// 0x0067C998 (name is ours)
bool AcPlayer::TryStartPressAction(bool isCheckOnly)
{
    if (m_Stamps[2].unknown10[3] == 0 || !Func7636DC()) {
        return false;
    }
    u8 isNotBlocked = true;
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR) || m_CurrentAction == PlayerAction::SIGNBOARD_WAIT) {
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
            return false;
        }
        if (TryStartMoveFtr(isCheckOnly)) {
            return true;
        }
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR) && ftr::CanMoveFtr()) {
            s32 x;
            s32 z;
            nn::math::VEC3 position;
            math::Angle16 angle;
            angle.value = 0;
            if (FindFtrSwitchHigh(&x, &z, &position, &angle)) {
                if (isCheckOnly || StartFtrSwitchHigh(x, z, &position, &angle)) {
                    return true;
                }
            }
        }
        return TryStartResetCenterVoice(isCheckOnly);
    }
    const item::ParamKind kind = GetItemParamKind(
        m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem());
    if (!(m_Model.m_ToolArmFlags & HumanModel::ARM_FLAG_LEFT)) {
        if (TryStartStrcAction(isCheckOnly)) {
            return true;
        }
        const u32 shake = TryStartShakeTree(isCheckOnly);
        if (shake == 2) {
            return true;
        }
        if (shake == 0) {
            return false;
        }
    }
    if (kind == item::PARAM_KIND_NONE) {
        // a wish to a shooting star
        if (GetItemParamKind(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty
                                                                               : m_Model.GetToolItem()) ==
                item::PARAM_KIND_NONE &&
            camera::IsUpwardTilt() && BsShootingStarMgr::s_pInstance != NULL &&
            BsShootingStarMgr::s_pInstance->IsStarFlying()) {
            if (isCheckOnly || DoAction(PlayerAction::STAR_PRAY, NULL, false)) {
                return true;
            }
        }
    } else if (kind == item::PARAM_KIND_FISHING_ROD) {
        if (StartRodCast(isCheckOnly)) {
            return true;
        }
    }
    if (TryStartGoSwim(&isNotBlocked, true, isCheckOnly)) {
        return true;
    }
    if (kind == item::PARAM_KIND_NONE && TryStartShakeTree(isCheckOnly) == 2) {
        return true;
    }
    if (StartUseItem(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem(),
                     isCheckOnly)) {
        return true;
    }
    if (kind == item::PARAM_KIND_NET || isNotBlocked) {
        return false;
    }
    if (!isCheckOnly) {
        DoAction(PlayerAction::GO_SWIM_FAIL, NULL, false);
    }
    return true;
}

// 0x007663A8 (name is ours)
bool AcPlayer::FindFtrSwitchHigh(s32* x, s32* z, nn::math::VEC3* position, math::Angle16* angle)
{
    nn::math::VEC3 front;
    CalcPositionAtAngle(&front, &m_Position, m_Rotation.y, FdInfo::UNIT_WORLD_SIZE_ZF);
    front.y = FdInfo::GetHeight(front, FIELD_NAME_CURRENT);
    s32 unitX;
    s32 unitZ;
    FdInfo::ToUnit(unitX, unitZ, front);
    if (!Func150458(unitX, unitZ)) {
        return false;
    }
    Actor* ftr = static_cast<Actor*>(ftr::GetUnitMap()->GetActor(unitX, unitZ, 0));
    if (ftr == NULL) {
        return false;
    }
    const math::Angle16 ftrAngle = ftr->m_Rotation.y;
    if (ssys::ma::GetAngleDistance(ftrAngle.value, Actor::CalcAngleY(&ftr->m_Position, &m_Position).value) >= 0x2800) {
        return false;
    }
    nn::math::VEC3 stand;
    FdInfo::ToCenterWorld(&stand, static_cast<const nn::math::VEC3&>(m_Position));
    stand.y = m_Position.y;
    nn::math::VEC3 center;
    FdInfo::ToCenterWorld(&center, unitX, unitZ);
    *x = unitX;
    *z = unitZ;
    *position = stand;
    *angle = Actor::CalcAngleY(&stand, &center);
    return true;
}

// 0x0067F968 (name is ours)
bool AcPlayer::StartFtrSwitchHigh(s32 x, s32 z, const nn::math::VEC3* position, const math::Angle16* angle)
{
    PlayerState* state = GetScratchState();
    ActionFtrSwitchHigh* data = state->GetActionData<ActionFtrSwitchHigh>();
    data->x = x;
    data->z = z;
    data->position.Set(*position);
    data->angle = static_cast<u8>(angle->value >> 8);
    return DoAction(PlayerAction::FTR_SWITCH_HIGH, state, false);
}

// 0x00688080 (name is ours)
bool AcPlayer::TryStartResetCenterVoice(bool isCheckOnly)
{
    if (stage::GetCurrent() != stage::NAME_RESET_MONITORING_CENTER || g_ModuleReMoCntA9F8 == 0 ||
        m_Unknown5AC[1] != 0) {
        return false;
    }
    // 0x0094EEE0 (guard 0x0094EEDC)
    static const f32 s_VoiceDistance = FdInfo::UNIT_WORLD_SIZE_ZF * 1.6f;
    // 0x0094EEE4 (guard 0x0094EED8)
    static const f32 s_VoiceDistanceSq = s_VoiceDistance * s_VoiceDistance;
    nn::math::VEC3 spot;
    FdInfo::ToCenterWorld(&spot, 7, 2);
    spot.y = m_Position.y;
    s32 spotX;
    s32 spotZ;
    FdInfo::ToUnit(spotX, spotZ, spot);
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, m_Position);
    if (spotX != x || spotZ + 1 != z) {
        return false;
    }
    if (GetDistanceSquaredXZ(&spot, &m_Position) > s_VoiceDistanceSq) {
        return false;
    }
    const math::Angle16 north = {0x8000};
    if (ssys::ma::GetAngleDistance(m_Rotation.y.value, static_cast<s16>(north.value)) > 0x2000) {
        return false;
    }
    if (isCheckOnly) {
        return true;
    }
    return DoAction(PlayerAction::RESET_CENTER_VOICE_RECOGNITION_INIT, NULL, false);
}

// 0x0067CDBC (name is ours)
bool AcPlayer::TryStartGoSwim(u8* isNotBlocked, bool isStart, bool isCheckOnly)
{
    u8 local = true;
    if (isNotBlocked == NULL) {
        isNotBlocked = &local;
    }
    *isNotBlocked = true;
    if (m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    if (m_Model.m_Outfit.GetTopWear()->GetKind() != item::KIND_TOPS_WET_SUIT) {
        return false;
    }
    if (g_Byte0x951155 == 0) {
        nn::math::VEC3 front;
        CalcPositionAtAngle(&front, &m_Position, m_Rotation.y, FdInfo::UNIT_WORLD_SIZE_ZF);
        front.y = FdInfo::GetHeight(front, FIELD_NAME_CURRENT);
        if (IsValidGroundCircle(&front, false, 0.0f)) {
            nn::math::VEC3 target;
            CalcPositionAtAngle(&target, &m_Position, m_Rotation.y, FdInfo::UNIT_WORLD_SIZE_ZF * 2.3f);
            target.y = FdInfo::GetHeight(target, FIELD_NAME_CURRENT);
            const f32 surface = FdInfo::GetSurfaceHeight(target, FIELD_NAME_CURRENT);
            bool isJump;
            bool isValid;
            if (FdInfo::UNIT_WORLD_SIZE_ZF * 0.25f <= std::fabs(m_Position.y - surface)) {
                isJump = true;
                isValid = IsValidGroundCircle(&target, true, 14.5f);
            } else {
                isJump = false;
                CalcPositionAtAngle(&target, &m_Position, m_Rotation.y, FdInfo::UNIT_WORLD_SIZE_ZF * 2.7f);
                target.y = FdInfo::GetHeight(target, FIELD_NAME_CURRENT);
                isValid = false;
                if (IsValidGroundCircle(&target, true, 14.5f)) {
                    CalcPositionAtAngle(&target, &m_Position, m_Rotation.y, FdInfo::UNIT_WORLD_SIZE_ZF * 3.0f);
                    target.y = FdInfo::GetHeight(target, FIELD_NAME_CURRENT);
                    isValid = IsValidGroundCircle(&target, true, 14.5f);
                }
            }
            if (isValid) {
                if (!isStart) {
                    return false;
                }
                if (isCheckOnly) {
                    return true;
                }
                const SvFgName tool(*(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty
                                                                                         : m_Model.GetToolItem()));
                const u8 next = isJump ? ActionPutawayHeldItem::NEXT_JUMP : ActionPutawayHeldItem::NEXT_GO_SWIM;
                if (GetItemParamKind(&tool) != item::PARAM_KIND_UMBRELLA) {
                    if (GetItemParamKind(&tool) != item::PARAM_KIND_NONE) {
                        StartPutawayHeldItem(next, &target, m_Rotation.y);
                    } else if (isJump) {
                        StartJump(&target, m_Rotation.y);
                    } else {
                        StartGoSwim(target, m_Rotation.y);
                    }
                } else {
                    StartUmbrellaPutaway(next, &target, m_Rotation.y);
                }
                return true;
            }
        }
    }
    *isNotBlocked = false;
    return false;
}

// 0x00683E9C (name is ours)
bool AcPlayer::TryStartReleaseAction(bool isCheckOnly)
{
    if (m_Stamps[2].unknown10[3] == 0) {
        return false;
    }
    const u8 previous = stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent()) ? m_Stamps[0].stamp.unknownF.m_Bits
                                                                                   : m_Stamps[1].stamp.unknownF.m_Bits;
    if (((previous >> Stamp::INPUT_A) & 1) == 0) {
        return false;
    }
    const u8 current = stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent()) ? m_Stamps[1].stamp.unknownF.m_Bits
                                                                                  : m_Stamps[2].stamp.unknownF.m_Bits;
    if ((current >> Stamp::INPUT_A) & 1) {
        return false;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        return false;
    }
    u8 isNotBlocked = true;
    const item::ParamKind kind = GetItemParamKind(
        m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem());
    if (TryStartGoSwim(&isNotBlocked, false, isCheckOnly)) {
        return true;
    }
    if (kind == item::PARAM_KIND_NET &&
        GetItemParamKind(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty
                                                                           : m_Model.GetToolItem()) ==
            item::PARAM_KIND_NET) {
        if (isCheckOnly || DoAction(PlayerAction::NET_SWING, NULL, false)) {
            return true;
        }
    }
    if (isNotBlocked) {
        return false;
    }
    if (!isCheckOnly) {
        DoAction(PlayerAction::GO_SWIM_FAIL, NULL, false);
    }
    return true;
}

// 0x00683FF8 (name is ours)
bool AcPlayer::TryStartToolSwap(bool withPutAway)
{
    if (m_Stamps[2].unknown10[3] == 0) {
        return false;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CLUB_DJKK)) {
        for (u32 i = 0; i < 4; i++) {
            if (m_Stamps[2].stamp.unknownE.Test(s_StartActionBits[i].bit)) {
                if (StartUnknown227(s_StartActionBits[i].unknown1)) {
                    return true;
                }
                break;
            }
        }
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        return false;
    }
    if (m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_DPAD_RIGHT)) {
        SvFgName tool = PlayerSwapNextTool(&g_PlayerWork.pocketSlot);
        if (tool.IsEmpty()) {
            return false;
        }
        return PlayerStartChangeTool(&tool, 1);
    }
    if (m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_DPAD_LEFT)) {
        SvFgName tool = PlayerSwapPrevTool(&g_PlayerWork.pocketSlot);
        if (tool.IsEmpty()) {
            return false;
        }
        return PlayerStartChangeTool(&tool, 1);
    }
    if (!withPutAway || !m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_DPAD_DOWN)) {
        return false;
    }
    SvPlayer* sv = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    const bool isFull = sv != NULL ? sv->inventory.FindEmptySlot() < 0 : false;
    if (m_State.flags.Test(PlayerState::FLAG_RETRIEVE_TOOL)) {
        return false;
    }
    if (isFull) {
        // (no room in the pockets)
        SvFgName tool(*(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem()));
        if (tool.Func30F704()) {
            return PlayerStartChangeTool(&SvFgName::s_Empty, 1);
        }
        if (tool.Func30BB68()) {
            return DoAction(PlayerAction::TOOL_PUTAWAY_FULL, NULL, false);
        }
        return false;
    }
    if (!PlayerPutAwayTool(&g_PlayerWork.pocketSlot)) {
        return false;
    }
    return PlayerStartChangeTool(&SvFgName::s_Empty, 1);
}

// 0x0068425C (name is ours)
bool AcPlayer::TryStartUmbrellaRotate(bool isCheckOnly)
{
    if (GetItemParamKind(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem()) !=
        item::PARAM_KIND_UMBRELLA) {
        return false;
    }
    ToolBank* bank = m_Model.GetToolBank();
    if (bank == NULL) {
        return false;
    }
    // (not while the umbrella still turns)
    if (bank->m_AnimIds[bank->GetCurrentSlot()] == HumanAnimName::TF_UMB_ROTATE_1 && !bank->IsAnimFinished()) {
        return false;
    }
    if (isCheckOnly) {
        return true;
    }
    return DoAction(PlayerAction::UMBRELLA_ROTATE, NULL, false);
}

// 0x0068434C (name is ours)
u32 AcPlayer::TryStartShakeTree(bool isCheckOnly)
{
    if (stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent()) && netgame::IsMultiplePlayer()) {
        return 1;
    }
    nn::math::VEC3 point;
    GetShakeTreePoint(&point);
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, point);
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return 1;
    }
    const SvFgName* fg = field->GetFg(x, z, 0);
    if (fg == NULL || !fgobj::IsGrownTreeOfSize2(fg)) {
        return 1;
    }
    if (GetHighestGroundAround(x, z, false, m_Position.y) > FdInfo::UNIT_WORLD_SIZE_ZF) {
        return 1;
    }
    if (!Func614B90(x, z, static_cast<const nn::math::VEC3*>(&m_Position))) {
        return 1;
    }
    if (isCheckOnly) {
        return 2;
    }
    const s32 handle = fgobj::RequestUnitAction(x, z, fgobj::UNIT_ACTION_SHAKE);
    if (handle == -1) {
        return 0;
    }
    m_Unknown844 = handle;
    StartShakeTreeWait(x, z, fgobj::GetPlaceRequestType(handle) == fgobj::PLACE_TYPE_SHAKE_TREE_BEES);
    return 2;
}

// 0x00684480 (name is ours)
bool AcPlayer::StartBarberChangeAppearance(s8 hairStyle, s8 hairColor, s8 eyeColor, const SvFgName* item, u8 unknown7)
{
    PlayerState* state = GetScratchState();
    ActionBarberChangeAppearance* data = state->GetActionData<ActionBarberChangeAppearance>();
    data->hairStyle = hairStyle;
    data->hairColor = hairColor;
    data->eyeColor = eyeColor;
    std::memcpy(&data->item, item, sizeof(data->item));
    data->unknown7 = unknown7;
    if (IsMiiMask(item)) {
        CopyMiiOfMask(static_cast<netgame::PlayerNo>(m_PlayerNo), item);
        PlayerSendMii(m_PlayerNo);
    }
    return DoAction(PlayerAction::BARBER_CHANGE_APPEARANCE, state, false);
}

// 0x00684530 (name is ours)
bool AcPlayer::StartChangeEquipSantaBag(u8 isEquip)
{
    SvPlayer* player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return false;
    }
    if (!isEquip) {
        bool hasBag = player->playerAppearance.playerOutfit.GetHeldItem()->IsName(SvFgName::NAME_SANTA_BAG);
        u32 i = 0;
        while (true) {
            hasBag |= player->inventory.GetItem(i)->IsName(SvFgName::NAME_SANTA_BAG);
            if (hasBag) {
                break;
            }
            if (++i >= SvPlayerInventory::SIZE) {
                return false;
            }
        }
    }
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionChangeEquipSantaBag>()->isEquip = isEquip;
    return DoAction(PlayerAction::CHANGE_EQUIP_SANTA_BAG, state, false);
}

// 0x00684608 (name is ours)
bool AcPlayer::StartTransactionPass(u8 kind, const SvFgName* item)
{
    PlayerState* state = GetScratchState();
    ActionTransaction* data = state->GetActionData<ActionTransaction>();
    data->kind = kind;
    data->item = item->GetWord();
    return DoAction(PlayerAction::TRANSACTION_PASS, state, false);
}

// 0x006845DC (name is ours)
bool AcPlayer::StartSlingshotShootEnd(u8 isTurn)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionSlingshotShootEnd>()->isTurn = isTurn;
    return DoAction(PlayerAction::SLINGSHOT_SHOOT_END, state, false);
}

// 0x0067FCE0 (name is ours)
bool AcPlayer::StartRodFail(const nn::math::VEC3* position, const nn::math::VEC3* floatPosition)
{
    PlayerState* state = GetScratchState();
    ActionRodFail* data = state->GetActionData<ActionRodFail>();
    data->position.Set(*position);
    data->floatPosition[0] = static_cast<s16>(floatPosition->x * 4.0f);
    data->floatPosition[1] = static_cast<s16>(floatPosition->y * 4.0f);
    data->floatPosition[2] = static_cast<s16>(floatPosition->z * 4.0f);
    return DoAction(PlayerAction::ROD_FAIL, state, false);
}

// 0x0067F910 (name is ours)
bool AcPlayer::StartFtrChairSitdownPrepare(const nn::math::VEC3* position, math::Angle16 angle, u8 side, u8 isStrc)
{
    PlayerState* state = GetScratchState();
    ActionFtrChairSitdown* data = state->GetActionData<ActionFtrChairSitdown>();
    data->position.Set(*position);
    data->angle = angle.value >> 8;
    data->side = side;
    data->isStrc = isStrc;
    return DoAction(PlayerAction::FTR_CHAIR_SITDOWN_PREPARE, state, false);
}

// 0x0067F9C0 (name is ours)
bool AcPlayer::StartAnnouncement(u8 file, u8 message, u16 anim, u32 isLoop, const SvFgName* item, u32 extraFrames,
                                 u32 isTurnToCamera, u32 cameraState, u32 waitFrames, u32 value)
{
    PlayerAnnouncement data;
    data.file = file;
    data.lines[0].message = message;
    data.lines[0].anim = anim;
    data.lines[0].isLoop = isLoop;
    data.lines[1].message = 0;
    data.lines[1].anim = 0;
    data.lines[1].isLoop = 0;
    data.isSecondStarted = 0;
    memcpy(&data.item, item, sizeof(data.item));
    data.isTurnToCamera = isTurnToCamera;
    data.cameraState = cameraState;
    data.isAnimDone = 0;
    data.extraFrames = extraFrames;
    data.waitFrames = waitFrames;
    return Func67FAF8(&data, value);
}

// 0x0067FAF8 (name after the address)
bool AcPlayer::Func67FAF8(const PlayerAnnouncement* data, u32 value)
{
    PlayerState* state = GetScratchState();
    ActionAnnouncement* announcement = state->GetActionData<ActionAnnouncement>();
    *announcement = *data;
    m_Unknown146C = value;
    if (!DoAction(PlayerAction::ANNOUNCEMENT, state, false)) {
        return false;
    }
    if ((announcement->file >= 3 || announcement->file == ANNOUNCEMENT_FILE_SYS_PLAYER) &&
        announcement->lines[0].message == SYS_PLAYER_HAPPY_BIRTHDAY_TO_ME) {
        m_ActionFlags.On(ACTION_FLAG_ENABLE_WARP);
    }
    return true;
}

// 0x0067FD74 (name is ours)
bool AcPlayer::RecoverToNearbyUnit(bool checkPlayers)
{
    s32 px;
    s32 pz;
    FdInfo::ToUnit(px, pz, static_cast<const nn::math::VEC3&>(m_Position));
    for (s32 dz = -1; dz <= 1; dz++) {
        for (s32 dx = -1; dx <= 1; dx++) {
            const s32 x = px + dx;
            const s32 z = pz + dz;
            if (!HasAttributeFlag01At(x, z, FIELD_NAME_CURRENT)) {
                continue;
            }
            const SvFgName* item = GetCurrentFieldFg(x, z, 0);
            if (item != NULL) {
                const fgobj::FgModel* model = fgobj::GetFgModelOf(item);
                if (model != NULL && model->collisionRadius != 0) {
                    continue;
                }
            }
            if (checkPlayers) {
                bool isOccupied = false;
                for (u32 i = 0; i < 4; i++) {
                    if (i == m_PlayerNo) {
                        continue;
                    }
                    const AcPlayer* player = PlayerGetActorCopy(static_cast<netgame::PlayerNo>(i), false);
                    if (player == NULL) {
                        continue;
                    }
                    s32 ox;
                    s32 oz;
                    FdInfo::ToUnit(ox, oz, static_cast<const nn::math::VEC3&>(player->m_Position));
                    if (ox == x && oz == z) {
                        isOccupied = true;
                        break;
                    }
                }
                if (isOccupied) {
                    continue;
                }
            }
            if (!Func614B8C(x, z, static_cast<const nn::math::VEC3*>(&m_Position))) {
                continue;
            }
            nn::math::VEC3 position;
            FdInfo::ToCenterWorld(&position, x, z);
            position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionPosition>()->Set(position);
            return DoAction(PlayerAction::RECOVER, state, false);
        }
    }
    if (!checkPlayers) {
        return false;
    }
    return RecoverToNearbyUnit(false);
}

// 0x0067FF08
void AcPlayer::UpdateFtrChairSitdownPrepare()
{
    const ActionFtrChairSitdown* data = m_State.GetActionData<ActionFtrChairSitdown>();
    nn::math::VEC3 seat;
    data->position.GetPosition(&seat);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    u8 side = data->side;
    if (side >= ActionFtrChairSitdown::SIDE_NUM) {
        side = ActionFtrChairSitdown::SIDE_FRONT;
    }
    const bool isStrc = data->isStrc != 0;
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
        return;
    }
    const ftr::SeatPermission state = ftr::GetSeatPermission4(this);
    if (state == ftr::SEAT_PERMISSION_WAIT) {
        return;
    }
    if (state != ftr::SEAT_PERMISSION_ALLOWED) {
        if (state == ftr::SEAT_PERMISSION_DENIED) {
            StartIdleOrRetrieveTool(8.0f, false);
        }
        return;
    }
    const SvPlayer* player;
    if (stage::GetCurrent() == stage::NAME_TOUR_DESK &&
        (player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo))) != NULL && Func76EA58(player)) {
        u8 message = 0;
        if (netgame::IsMultiplePlayer()) {
            if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH) {
                if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && BsDemoCancelMgr::s_pInstance != NULL) {
                    BsDemoCancelMgr::s_pInstance->m_State = BsDemoCancelMgr::STATE_TALK;
                }
                message = netgame::g_TourStatus.state == netgame::TourStatus::STATE_TOUR
                              ? SYS_PLAYER_SIT_DOWN_TOUR
                              : SYS_PLAYER_SIT_DOWN_TOUR_ASKED;
            } else if (netgame::g_TourStatus.state == netgame::TourStatus::STATE_TOUR) {
                message = SYS_PLAYER_SIT_DOWN_TOUR;
            } else {
                message = netgame::g_TourStatus.state == netgame::TourStatus::STATE_RETURN
                              ? SYS_PLAYER_SIT_DOWN_RETURN
                              : SYS_PLAYER_SIT_DOWN_TOUR_OR_HOME_ASKED;
            }
        } else if (netgame::g_TourStatus.state == netgame::TourStatus::STATE_TOUR) {
            message = SYS_PLAYER_SIT_DOWN_TOUR;
        }
        if (message != 0) {
            PlayerState* scratch = GetScratchState();
            ActionFtrChairSitdownAsk* ask = scratch->GetActionData<ActionFtrChairSitdownAsk>();
            ask->message = message;
            ask->position.Set(seat);
            ask->angle = angle.value >> 8;
            ask->side = side;
            ask->isStrc = isStrc;
            DoAction(PlayerAction::FTR_CHAIR_SITDOWN_ASK, scratch, false);
            return;
        }
    }
    StartFtrChairSitdown(&seat, angle, side, isStrc);
}

// 0x0068010C
void AcPlayer::UpdateFtrChairStandupWait()
{
    const ActionFtrChairStandupWait* data = m_State.GetActionData<ActionFtrChairStandupWait>();
    if (m_Unknown5BA[3] != 0) {
        {
            u16& frameCount = m_Unknown5BA[3];
            frameCount = m_Unknown5BA[3] >= 1 ? m_Unknown5BA[3] - 1 : 0;
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Unknown5BA[3] == 0) {
        if (stage::IsOutdoorField()) {
            if (m_Unknown844 >= 0) {
                const fgobj::PlaceType type = fgobj::GetPlaceRequestType(m_Unknown844);
                const fgobj::PlaceRequest::State placeState = fgobj::GetPlaceRequestState(m_Unknown844);
                if (placeState == fgobj::PlaceRequest::STATE_IN_PROGRESS) {
                    UpdateBrightness();
                    return;
                }
                if (placeState == fgobj::PlaceRequest::STATE_SUCCESS) {
                    u8 next;
                    if (type == fgobj::PLACE_TYPE_UNKNOWN_1F) {
                        next = 0;
                    } else if (type == fgobj::PLACE_TYPE_PITFALL) {
                        next = 1;
                    } else {
                        next = 2;
                    }
                    u8 side = ActionFtrChairSitdown::SIDE_FRONT;
                    if (data->side < ActionFtrChairSitdown::SIDE_NUM) {
                        side = data->side;
                    }
                    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
                    nn::math::VEC3 seat;
                    data->position.GetPositionOnUnit(&seat);
                    StartFtrChairStandup(&seat, angle, side, next, 1);
                    return;
                }
                if (placeState != fgobj::PlaceRequest::STATE_FAIL) {
                    PlayerState* state = GetScratchState();
                    state->GetActionData<ActionFixed>()->Set(0.0f);
                    DoAction(PlayerAction::FTR_CHAIR_SITTING, state, false);
                    return;
                }
            }
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionFtrChairSitFail>()->waitFrames = 0;
            DoAction(PlayerAction::FTR_CHAIR_SIT_FAIL, state, false);
            return;
        } else {
            switch (ftr::GetSeatPermission5(this)) {
            case ftr::SEAT_PERMISSION_ALLOWED: {
                const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
                u8 side = data->side;
                if (side >= ActionFtrChairSitdown::SIDE_NUM) {
                    side = ActionFtrChairSitdown::SIDE_FRONT;
                }
                nn::math::VEC3 seat;
                data->position.GetPositionOnUnit(&seat);
                StartFtrChairStandup(&seat, angle, side, 2, 1);
                return;
            }
            case ftr::SEAT_PERMISSION_DENIED: {
                PlayerState* state = GetScratchState();
                state->GetActionData<ActionFixed>()->Set(0.0f);
                DoAction(PlayerAction::FTR_CHAIR_SITTING, state, false);
                return;
            }
            }
        }
    }
    UpdateBrightness();
}

// 0x00680340
void AcPlayer::UpdateUnknown5()
{
    const f32 frame = 8.0f;
    StartIdleOrRetrieveTool(frame, false);
}

// 0x00680350
void AcPlayer::UpdateDoorExitBegin()
{
    if (m_CurrentAction == PlayerAction::DOOR_EXIT_WAIT) {
        m_Model.SetBrightness(0.0f);
    }
}

// 0x00680370
void AcPlayer::UpdateAnnouncement()
{
    ActionAnnouncement* data = m_State.GetActionData<ActionAnnouncement>();
    const char* file = s_AnnouncementFiles[data->file < 3 ? data->file : 0];
    SvFgNameWord item(&data->item);
    const bool isTurnToCamera = data->isTurnToCamera;
    const u32 cameraState = data->cameraState;
    const u16 anim0 = data->lines[0].anim;
    const u8 message0 = data->lines[0].message;
    const u8 message1 = data->lines[1].message;
    const s32 lineNum = (message0 != 0 ? 1 : 0) + (message1 != 0 ? 1 : 0);
    const bool isControlled = m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED);
    if (!isControlled) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    } else {
        if (m_Model.m_AnimIds[0] == anim0) {
            data->isAnimDone = m_Model.IsAnimFinished(0);
        }
        if (isTurnToCamera) {
            TurnTo(GetCameraAngleY().value, 5, 0x2800, 0x200);
        }
        if (cameraState != 0 && m_Unknown5BA[3] != 0) {
            {
                u16& frameCount = m_Unknown5BA[3];
                frameCount = m_Unknown5BA[3] >= 1 ? m_Unknown5BA[3] - 1 : 0;
            }
            if (m_Unknown5BA[3] == 0) {
                if (cameraState == 1) {
                    StartCameraState3();
                } else {
                    StartCameraState2();
                }
            }
        }
        // the last message was said: after the own birthday (ACTION_FLAG_ENABLE_WARP) back to the town, else the next
        // action
        if ((lineNum == 1 && m_ActionFlags.Test(ACTION_FLAG_MSG_1)) ||
            (lineNum == 2 && m_ActionFlags.Test(ACTION_FLAG_MSG_2))) {
            if (CanRequest()) {
                if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_ENABLE_WARP)) {
                    DoAction(PlayerAction::WAIT, NULL, false);
                    const nn::math::VEC3 position = GetFaintPosition();
                    const math::Angle16Vec3 rotation = {{0}, {0}, {0}};
                    stage::GetTransitionMgr()->TransitionTo(stage::NAME_VILLAGE, &position, &rotation,
                                                            PLAYER_ACTION_IDLE, 0, 0, 1, 1);
                } else {
                    Func6741B4(true);
                }
                return;
            }
        }
    }
    const bool isLoop1 = data->lines[1].isLoop;
    if (isControlled) {
        if (!m_ActionFlags.Test(ACTION_FLAG_MSG_1)) {
            // the first message after the frames of the animation
            if (m_Unknown5BA[4] == 0) {
                m_ActionFlags.On(ACTION_FLAG_MSG_1);
                Request(true, file, message0, -1, -1, -1, -1, 0, item, 0, -1, -1, -1, -1);
            }
            if (m_Unknown5BA[4] != 0) {
                {
                    u16& frameCount = m_Unknown5BA[4];
                    frameCount = m_Unknown5BA[4] >= 1 ? m_Unknown5BA[4] - 1 : 0;
                }
            }
            return;
        }
        if (lineNum != 2 || m_ActionFlags.Test(ACTION_FLAG_MSG_2) || !CanRequest()) {
            return;
        }
        // the second message with its animation
        const u16 anim1 = data->lines[1].anim;
        if (anim1 < HumanAnimName::COUNT) {
            PlayAnim(anim1, 0.0f, isLoop1, 1.0f, 0, GetPlayerConst887C4C(),
                       GetPlayerConst887C50(), GetPlayerConst887C50(),
                       isLoop1 ? 1 : 15);
            data->isSecondStarted = 1;
        }
        if (cameraState != 0) {
            EndCameraState();
        }
        g_PlayerWork.flags.flags1 |= UnknownAAEAD4::FLAG1_UNKNOWN_3;
        if (m_Unknown5BA[5] != 0) {
            {
                u16& frameCount = m_Unknown5BA[5];
                frameCount = m_Unknown5BA[5] >= 1 ? m_Unknown5BA[5] - 1 : 0;
            }
            if (m_Unknown5BA[5] != 0) {
                return;
            }
        }
        Request(true, file, message1, -1, -1, -1, -1, 0, item, 0, -1, -1, -1, -1);
        m_ActionFlags.On(ACTION_FLAG_MSG_2);
    } else {
        // the copy of another player plays the second animation when its player started it
        const u16 anim1 = data->lines[1].anim;
        if (lineNum == 2 && m_Model.m_AnimIds[0] != anim1 && data->isSecondStarted == 1) {
            PlayAnim(anim1, 0.0f, isLoop1, 1.0f, 0, GetPlayerConst887C4C(),
                       GetPlayerConst887C50(), GetPlayerConst887C50(), 1);
        }
    }
}

// 0x006808C8
void AcPlayer::UpdateMessage()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (CanRequest()) {
        StartIdleOrRetrieveTool(8.0f, false);
        return;
    }
    const ActionMessage* data = m_State.GetActionData<ActionMessage>();
    nn::math::VEC3 target(data->target[0] * 0.25f, data->target[1] * 0.25f, data->target[2] * 0.25f);
    if (std::fabs(target.x * target.x + target.y * target.y + target.z * target.z) > FLT_EPSILON) {
        m_Model.m_HeadCtrl.SetTarget(&target, 8, 2, 12);
    }
}

// 0x006809C0
void AcPlayer::UpdateJellySting()
{
    if (m_Model.IsAnimFramePassed(0.0f, 0)) {
        m_Unknown18C[0]++;
        PlaySe(SE_ACT_SEA_TRY_ESCAPE, true);
    }
    if (m_Model.IsAnimFramePassed(1.0f, 0) && m_Particle110C.GetEmitterSet() == NULL) {
        // the sweat at the feel bone
        nn::math::VEC3 position;
        m_Model.GetBonePosition(&position, m_Model.m_BoneIndices[HumanModel::BONE_FEEL], true);
        SeadParticle::Start(&m_Particle110C, PARTICLE_CG_MP_ASE, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        TurnToward(NULL);
    }
    if (UpdateStruggle()) {
        DoAction(PlayerAction::JELLY_STING_END, NULL, false);
    }
}

// 0x00680AFC
void AcPlayer::UpdateBoatGetUp()
{
    switch (m_ActionStep) {
    case BOAT_GET_UP_STEP_STAND_UP: {
        StopMove();
        const u8 seat = GetBoatSeat();
        if (seat == 0 || seat == 2) {
            // onto the step first
            const nn::math::VEC3 step = GetBoatGetUpStepPosition();
            PlayAnim(HumanAnimName::BOAT_STANDUP_B, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
            m_BoatJumpGravity = 0.0f;
            m_BoatJumpFrames = PLAYER_CONST_887AFC;
            nn::math::VEC3 speed;
            CalcMoveSpeed(&speed, static_cast<const nn::math::VEC3*>(&m_Position), &step, m_BoatJumpFrames);
            m_BoatJumpSpeedXZ = std::sqrt(speed.x * speed.x + speed.z * speed.z);
            m_BoatJumpSpeedY = speed.y;
            m_BoatJumpAngle = Actor::CalcAngleY(&m_Position, &step).value;
            m_BoatJumpTarget = step;
        } else {
            PlayAnim(HumanAnimName::BOAT_STANDUP_A, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
            m_BoatJumpGravity = 0.0f;
            m_BoatJumpFrames = PLAYER_CONST_887B08;
            m_BoatJumpSpeedXZ = 0.0f;
            m_BoatJumpSpeedY = 0.0f;
            m_BoatJumpAngle = 0;
            m_BoatJumpTarget = m_Position;
        }
        {
            u16& frameCount = m_Unknown5BA[4];
            frameCount = m_BoatJumpFrames;
        }
        m_ActionStep = BOAT_GET_UP_STEP_MOVING_TO_STEP;
        break;
    }
    case BOAT_GET_UP_STEP_MOVING_TO_STEP: {
        const nn::math::VEC3 step = GetBoatGetUpStepPosition();
        const f32 frames = static_cast<f32>(m_Unknown5BA[4]);
        const nn::math::VEC3 dock = GetBoatDockPosition();
        const nn::math::VEC3 from = GetBoatGetUpStepPosition();
        const math::Angle16 angle = Actor::CalcAngleY(&from, &dock);
        const s16 target = angle.value;
        if (frames == 0.0f) {
            m_Rotation.y.value = target;
        } else {
            ssys::ma::ChaseAngle(reinterpret_cast<s16*>(&m_Rotation.y.value), target,
                                 static_cast<s16>(static_cast<f32>(target - static_cast<s16>(m_Rotation.y.value)) /
                                                  frames));
        }
        if (m_Model.IsAnimFramePassed(static_cast<f32>(m_BoatJumpFrames) - 1.0f, 0)) {
            m_Model.SetAnimSpeed(0, 0.0f);
            m_ActionStep = BOAT_GET_UP_STEP_JUMP_TO_DOCK;
        } else {
            m_Position.y += (step.y - m_Position.y) / static_cast<f32>(m_Unknown5BA[4]);
            m_Position.x += nn::math::SinIdx(m_BoatJumpAngle) * m_BoatJumpSpeedXZ;
            m_Position.z += nn::math::CosIdx(m_BoatJumpAngle) * m_BoatJumpSpeedXZ;
        }
        if (m_Unknown5BA[4] != 0) {
            {
                u16& frameCount = m_Unknown5BA[4];
                frameCount = m_Unknown5BA[4] >= 1 ? m_Unknown5BA[4] - 1 : 0;
            }
        }
        break;
    }
    case BOAT_GET_UP_STEP_JUMP_TO_DOCK: {
        const u8 seat = GetBoatSeat();
        if (seat == 0 || seat == 2) {
            m_BoatJumpGravity = PLAYER_CONST_887B04;
            m_BoatJumpFrames = PLAYER_CONST_887B00;
        } else {
            m_BoatJumpGravity = PLAYER_CONST_887B10;
            m_BoatJumpFrames = PLAYER_CONST_887B0C;
        }
        {
            u16& frameCount = m_Unknown5BA[4];
            frameCount = m_BoatJumpFrames;
        }
        m_Model.SetAnimSpeed(0, 1.0f);
        const nn::math::VEC3 dock = GetBoatDockPosition();
        nn::math::VEC3 speed;
        CalcThrowSpeed(&speed, static_cast<const nn::math::VEC3*>(&m_Position), &dock, m_BoatJumpFrames,
                       m_BoatJumpGravity);
        m_BoatJumpSpeedXZ = std::sqrt(speed.x * speed.x + speed.z * speed.z);
        m_BoatJumpSpeedY = speed.y;
        m_BoatJumpAngle = Actor::CalcAngleY(&m_Position, &dock).value;
        m_BoatJumpTarget = dock;
        StopMove();
        m_ActionStep = BOAT_GET_UP_STEP_JUMPING_TO_DOCK;
        m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
        EndCameraState();
        break;
    }
    case BOAT_GET_UP_STEP_JUMPING_TO_DOCK:
        if (m_Unknown5BA[4] != 0) {
            m_BoatJumpSpeedY += m_BoatJumpGravity;
            m_Position.x += nn::math::SinIdx(m_BoatJumpAngle) * m_BoatJumpSpeedXZ;
            m_Position.y += m_BoatJumpSpeedY;
            m_Position.z += nn::math::CosIdx(m_BoatJumpAngle) * m_BoatJumpSpeedXZ;
        } else {
            m_Position = m_BoatJumpTarget;
            m_Rotation.y.value = m_BoatJumpAngle;
        }
        if (m_Unknown5BA[4] != 0) {
            {
                u16& frameCount = m_Unknown5BA[4];
                frameCount = m_Unknown5BA[4] >= 1 ? m_Unknown5BA[4] - 1 : 0;
            }
        }
        if (m_Model.IsAnimFinished(0)) {
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                if (m_State.GetActionData<ActionBoatGetUp>()->isTalkAfter) {
                    DoAction(PlayerAction::TALK, NULL, false);
                } else {
                    StartIdleOrRetrieveTool(4.0f, false);
                }
            } else {
                PlayNmlWaitAnim(0.0f);
                m_ActionStep = BOAT_GET_UP_STEP_DONE;
            }
        }
        break;
    case BOAT_GET_UP_STEP_DONE:
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && SyncWithState(NULL, false, true)) {
            return;
        }
        break;
    }
    // the sounds of standing up and the jump out of the boat
    const u16 anim = m_Model.m_AnimIds[0];
    if (anim == HumanAnimName::BOAT_STANDUP_A) {
        if (m_Model.IsAnimFramePassed(1.0f, 0)) {
            PlaySe(SE_ACT_STAND_SHIP, true);
        }
        if (m_Model.IsAnimFramePassed(22.0f, 0)) {
            PlayJumpSound(SE_ACT_WALK_L_SHIPSEAT, 255);
            RockBoat();
        }
        if (m_Model.IsAnimFramePassed(37.0f, 0)) {
            PlayLandSound(SE_ACT_WALK_L_WOOD, 255);
        }
    } else if (anim == HumanAnimName::BOAT_STANDUP_B) {
        if (m_Model.IsAnimFramePassed(1.0f, 0)) {
            PlaySe(SE_ACT_STAND_SHIP, true);
        }
        if (m_Model.IsAnimFramePassed(10.0f, 0)) {
            PlayJumpSound(SE_ACT_WALK_L_SHIP, 255);
            RockBoat();
        }
        if (m_Model.IsAnimFramePassed(33.0f, 0)) {
            PlayLandSound(SE_ACT_WALK_L_WOOD, 255);
        }
    }
}

// 0x006811F8
void AcPlayer::UpdateHammerSwing()
{
    ActionHammerSwing* data = m_State.GetActionData<ActionHammerSwing>();
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, m_Model.m_AnimIds[0]);
    const f32 frames = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    const f32 hitFrame = frames * 0.6f;
    nn::math::VEC3 target;
    data->position.GetPosition(&target);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StepTo(&target);
        TurnTo(angle.value, 6, 0x1000, 0x100);
    }
    if (IsRemoteActionDone()) {
        return;
    }
    if (m_Model.IsAnimFramePassed(6.0f, 0)) {
        switch (data->target) {
        case HAMMER_TARGET_PLAYER: {
            PlayerModel* model = PlayerGetModel(static_cast<netgame::PlayerNo>(data->targetId & 0xFF));
            if (model != NULL) {
                model->Func1ABD20();
            }
            break;
        }
        case HAMMER_TARGET_NPC:
            BsNpcMgr::s_pInstance->PassToNpc(m_ToolFunctor.m_HitValue, GetHeldTool());
            break;
        case HAMMER_TARGET_PIKO_HAN:
            if (BsPikoHanObjMgr::s_pInstance != NULL) {
                BsPikoHanObjMgr::s_pInstance->OnHit(m_PlayerNo);
            }
            break;
        }
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        PlaySe(SE_ACT_HAMMER_HIT, true);
        SwayFgAtPosition(&m_MapPositionF, true);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS) && m_Model.GetAnimFrame(0) > hitFrame &&
        m_Stamps[2].unknown10[3] != 0 && m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_A)) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_91);
    }
    if (m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS) && m_Model.IsAnimFramePassed(frames - 2.0f, 0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_91)) {
            m_Stamps[2].stamp.unknownE.On(Stamp::INPUT_A);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_59);
        }
        StartIdleOrRetrieveTool(8.0f, false);
        return;
    }
    if (!m_Model.IsAnimFinished(0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        StartIdleOrRetrieveTool(8.0f, false);
        return;
    }
    PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
}

// 0x006814C0
void AcPlayer::UpdateRodFail()
{
    ActionRodFail* data = m_State.GetActionData<ActionRodFail>();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
    }
    if (IsRemoteActionDone()) {
        return;
    }
    nn::math::VEC3 target;
    data->position.GetPosition(&target);
    TurnTo(Actor::CalcAngleY(&m_Position, &target).value, 6, 0x1000, 0x100);
    if (m_Model.IsAnimFramePassed(20.0f, 0)) {
        PlaySe(SE_ACT_ROD_SWING_FAIL, false);
    }
    if (m_Model.IsAnimFinished(0)) {
        PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
    }
    if (m_Model.m_AnimIds[0] == HumanAnimName::POLE_SUKA_1) {
        return;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        return;
    }
    // (the own player) the next action, unless the float is still out
    ToolBank* bank = GetToolBankByHandle(&m_Model);
    if (bank != NULL && bank->m_FloatState != 0) {
        return;
    }
    StartIdleOrRetrieveTool(8.0f, false);
}

// 0x00681678
void AcPlayer::UpdateFgSitdownPrepare()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (m_Unknown844 >= 0) {
        switch (fgobj::GetPlaceRequestState(m_Unknown844)) {
        case fgobj::PlaceRequest::STATE_IN_PROGRESS:
            return;
        case fgobj::PlaceRequest::STATE_SUCCESS: {
            const ActionFgSitdown* data = m_State.GetActionData<ActionFgSitdown>();
            nn::math::VEC3 seat;
            data->position.GetPositionOnUnit(&seat);
            const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
            PlayerState* state = GetScratchState();
            ActionFgSitdown* next = state->GetActionData<ActionFgSitdown>();
            next->position.Set(seat);
            next->angle = static_cast<s16>(angle.value) >> 8;
            DoAction(PlayerAction::FG_SITDOWN, state, false);
            return;
        }
        default:
            break;
        }
    }
    StartIdleOrRetrieveTool(8.0f, false);
}

// 0x0068174C
void AcPlayer::UpdateFgStandupWait()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (m_Unknown844 < 0) {
        DoAction(PlayerAction::FG_STANDUP_FAIL, NULL, false);
        return;
    }
    const fgobj::PlaceType type = fgobj::GetPlaceRequestType(m_Unknown844);
    switch (fgobj::GetPlaceRequestState(m_Unknown844)) {
    case fgobj::PlaceRequest::STATE_IN_PROGRESS:
        return;
    case fgobj::PlaceRequest::STATE_SUCCESS: {
        const ActionFgStandupWait* data = m_State.GetActionData<ActionFgStandupWait>();
        nn::math::VEC3 seat;
        data->seat.GetPositionOnUnit(&seat);
        nn::math::VEC3 target;
        data->target.GetPosition(&target);
        const math::Angle16 angle = {static_cast<u16>(data->targetAngle << 8)};
        u8 kind;
        if (type == fgobj::PLACE_TYPE_UNKNOWN_1F) {
            kind = ActionFgStandup::KIND_HOLE;
        } else if (type == fgobj::PLACE_TYPE_PITFALL) {
            kind = ActionFgStandup::KIND_PITFALL;
        } else {
            kind = ActionFgStandup::KIND_OTHER;
        }
        PlayerState* state = GetScratchState();
        ActionFgStandup* next = state->GetActionData<ActionFgStandup>();
        next->seat.Set(seat);
        next->target.Set(target);
        next->angle = static_cast<s16>(angle.value) >> 8;
        next->kind = kind;
        DoAction(PlayerAction::FG_STANDUP, state, false);
        return;
    }
    case fgobj::PlaceRequest::STATE_FAIL:
        DoAction(PlayerAction::FG_STANDUP_FAIL, NULL, false);
        return;
    default: {
        // (no request any more) back to sitting
        PlayerState* state = GetScratchState();
        state->GetActionData<ActionFixed>()->Set(0.0f);
        DoAction(PlayerAction::FG_SITTING, state, false);
        return;
    }
    }
}

// 0x006818B4
void AcPlayer::UpdateSuperMushroom()
{
    const u32 step = m_SuperMushroomFrame / 6;
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
    }
    if (step < 11) {
        // the player grows and shrinks again
        const f32 scale = s_SuperMushroomScales[step];
        const f32 current = m_Model.m_Scale;
        if (current == 1.0f) {
            if (scale > current) {
                SeadParticle::Start(&m_SuperMushroomUpEffect, PARTICLE_CGU_ITM_SUPERMUSH_UP, static_cast<const nn::math::VEC3*>(&m_Position),
                                    &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
                PlaySe(SE_ACT_SUPER_KINOKO_BIG, true);
            }
        } else if (current == 1.8f && scale < current) {
            SeadParticle::Start(&m_SuperMushroomDownEffect, PARTICLE_CGU_ITM_SUPERMUSH_DW, static_cast<const nn::math::VEC3*>(&m_Position),
                                &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
            PlaySe(SE_ACT_SUPER_KINOKO_SMALL, true);
        }
        m_Model.SetScale(scale);
        m_Unknown858 = scale;
        const nn::math::VEC3 scales(scale, scale, scale);
        if (m_SuperMushroomUpEffect.GetEmitterSet() != NULL) {
            m_SuperMushroomUpEffect.SetTransform(static_cast<const nn::math::VEC3*>(&m_Position), &ANGLE16_VEC3_ZERO, &scales, true);
        }
        if (m_SuperMushroomDownEffect.GetEmitterSet() != NULL) {
            m_SuperMushroomDownEffect.SetTransform(static_cast<const nn::math::VEC3*>(&m_Position), &ANGLE16_VEC3_ZERO, &scales, true);
        }
    } else {
        m_Model.SetScale(1.0f);
        m_Unknown858 = 1.0f;
        const PlayerActionSuperMushroom* data = m_State.GetActionData<PlayerActionSuperMushroom>();
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            const EmoticonId emoticon = static_cast<EmoticonId>(s_SuperMushroomEmoticons[GetRandom(3)]);
            if (data->isRestAfter == 1) {
                DoEmoticonAction(emoticon, 1, 0, 0, 0, NULL, 2, 0);
            } else {
                DoEmoticonAction(emoticon, 2, 0, 0, 0, NULL, 2, 0);
            }
        } else if (data->isRestAfter == 1) {
            PlayWaitAnim(8.0f);
        } else {
            PlayMenuThinkAnim(8.0f);
        }
    }
    m_SuperMushroomFrame++;
}

// (1.35 is 0x3FACCCCC in the original, one below the nearest float 1.35f)
// 0x008445F4
const f32 AcPlayer::s_SuperMushroomScales[11] = {1.0f, 1.0f, 1.08f, 0x1.599998p+0f, 1.8f, 1.8f,
                                                 1.8f, 0x1.599998p+0f, 1.08f, 1.0f, 1.0f};
// 0x00843BE0
const u8 AcPlayer::s_SuperMushroomEmoticons[3] = {EMOTICON_CURIOSITY, EMOTICON_GRIN, EMOTICON_SUNNINESS};

// 0x00681B78
void AcPlayer::EndFtrBedTurnPrepare(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00681B7C
void AcPlayer::EndFtrChairSitting(PlayerAction::Name, PlayerState*)
{
    m_CreditsState = CREDITS_STATE_NONE;
    m_ParticleCA4.Release();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags.Clear(PlayerState::FLAG_SIT_SLEEP);
    }
    m_CreditsStandupSide = ActionFtrChairSitdown::SIDE_NUM;
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_35);
    m_SleepEffect.Release();
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_45);
}

// 0x00681BF4
void AcPlayer::EndFtrChairSitFail(PlayerAction::Name, PlayerState*)
{
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_35);
}

// 0x00681C0C
void AcPlayer::EndBoatSitDown(PlayerAction::Name, PlayerState*)
{
    PlayerGetBoatSeats()->Set(m_PlayerNo, m_State.GetActionData<ActionBoatSitDown>()->seat);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_88);
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    ClearRootTranslation();
    ClearRootRotation();
}

// 0x00681C64
void AcPlayer::EndHandtoolBlow(PlayerAction::Name, PlayerState*)
{
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_83);
}

// 0x00681C88
void AcPlayer::EndFgSitting(PlayerAction::Name, PlayerState*)
{
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_35);
}

// 0x00681CA0
void AcPlayer::EndFgStandupFail(PlayerAction::Name, PlayerState*)
{
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_35);
}

// 0x00681CB8
void AcPlayer::EndUnknown7(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        HideItemName();
        {
            u16& frameCount = m_Unknown5B8;
            frameCount = 300;
        }
    }
}

// 0x00681DF8
void AcPlayer::BeginEmoticon(const PlayerState*)
{
    ActionEmoticon* data = m_State.GetActionData<ActionEmoticon>();
    const u8 emoticon = data->emoticon;
    const u8 duration = data->duration;
    const u8 npcNotify = data->npcNotify;
    const u16 anim = m_Model.m_AnimIds[0];
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && npcNotify == 0) {
        return;
    }
    if (data->delay != 0) {
        if (anim == HumanAnimName::SWIM_ADVANCE_1 || anim == HumanAnimName::SWIM_ADVANCE_2) {
            PlayAnim(HumanAnimName::SWIM_WAIT_1, 0.0f, 0, 1.0f, 0, data->delay, data->delay, data->delay, 1);
        }
    } else {
        if (m_PreviousAction == PlayerAction::SWIM_SLEEP && emoticon == EMOTICON_SLEEPY) {
            PlayAnim(HumanAnimName::MR_NEBOKE_1, 0.0f, 0, 1.0f, 0, 16.0f, GetPlayerConst887C50(),
                       GetPlayerConst887C50(), 15);
        }
        if (anim == HumanAnimName::SWIM_ADVANCE_1 || anim == HumanAnimName::SWIM_ADVANCE_2) {
            // swimming forward: the emoticon waits until the player floats
            data->delay = 12;
            PlayAnim(HumanAnimName::SWIM_WAIT_1, 0.0f, 0, 1.0f, 0, 12.0f, 12.0f, 12.0f, 1);
        } else {
            StartEmoticon(emoticon);
        }
    }
    if (m_State.flags.Test(PlayerState::FLAG_SWIMMING) || m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
    }
    {
        u16& frameCount = m_Unknown5BA[4];
        frameCount = data->delay;
    }
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = duration;
    }
    if (emoticon != EMOTICON_SHRUNK_FUNK_SHUFFLE) {
        {
            u16& frameCount = m_Unknown5BA[5];
            frameCount = duration;
        }
    } else {
        {
            u16& frameCount = m_Unknown5BA[5];
            frameCount = PLAYER_CONST_887A50;
        }
    }
    m_ActionFlags.Clear(ACTION_FLAG_EMOTE_DONE);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        NotifyStartEmoticon(emoticon, npcNotify);
    }
}

// 0x00682008
void AcPlayer::BeginDiveCatch(const PlayerState*)
{
    ActionDiveCatch* data = m_State.GetActionData<ActionDiveCatch>();
    SvFgNameWord item(&data->item);
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 15;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        data->canSwap = HasItemKindInPockets(item::KIND_FISH) || HasItemKindInPockets(item::KIND_DIVE_FISH);
        PlayAnim(HumanAnimName::SWIM_GET_1, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
        const bool wasInEncyclopedia = IsItemUnlocked(item);
        const bool hadAllCaught = HasCaughtAllSeaCreatures();
        OnCatchSeaCreature(item);
        data->isAllCaught = !hadAllCaught && HasCaughtAllSeaCreatures();
        data->isEncyclopedia = !wasInEncyclopedia && IsItemUnlocked(item);
    } else {
        if (data->isAnimFinished != 0) {
            // a player of another console that already finished: it holds the item up
            PlayAnim(HumanAnimName::SWIM_GET_WAIT_1, 0.0f, 1, 1.0f, 0, 4.0f, static_cast<f32>(PLAYER_CONST_887C50),
                       static_cast<f32>(PLAYER_CONST_887C50), 1);
        } else {
            PlayAnim(HumanAnimName::SWIM_GET_1, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
        }
        OnCatchSeaCreature(item);
    }
    m_Unknown79_3 = false;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && BsDemoCancelMgr::s_pInstance != NULL) {
        BsDemoCancelMgr::s_pInstance->m_State = BsDemoCancelMgr::STATE_WAIT;
    }
}

// 0x0068221C
void AcPlayer::BeginJellyStingBegin(const PlayerState*)
{
    PlayAnim(HumanAnimName::SWIM_STING_DOWN_1, 0.0f, 0, 1.0f, 0, 4.0f, 4.0f, 4.0f, 15);
    m_Model.Func1ABD20();
    PlaySe(SE_INSECT_JELLYFISH_STING, false);
}

// 0x00682280
void AcPlayer::BeginUseMegaphone(const PlayerState*)
{
    PlayAnim(HumanAnimName::MEGAPHONE_POSE_WAIT_1, 0.0f, 1, 1.0f, 0, 16.0f, 16.0f, 16.0f, 1);
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = 16;
    }
    PlaySe(SE_ACT_MEGAPHONE_SET, false);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        AddMixOnce(audio::bgm::TrackMixer::MIX_MEGAPHONE);
        if ((g_MicState.flags & 2) != 0) {
            StartMicUser(0);
        }
    }
}

// 0x00682324
void AcPlayer::BeginUmbrellaRotate(const PlayerState*)
{
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        PlaySitWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
    }
    PlayAnim(HumanAnimName::UMB_ROTATE_1, 0.0f, 0, 1.0f, 0, 4.0f, 4.0f, 4.0f, 15);
    PlaySe(SE_ACT_UMBRELLA_ROTATE, true);
}

// 0x006823C4
void AcPlayer::BeginScoopWait(const PlayerState*)
{
    ActionScoopWait* data = m_State.GetActionData<ActionScoopWait>();
    PlayAnim(HumanAnimName::SCOOP_SWING_WAIT_1, 0.0f, 1, 1.0f, 0, 5.0f, GetPlayerConst887C50(),
               GetPlayerConst887C50(), 1);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_Unknown844 = fgobj::RequestUnitAction(data->x, data->z, fgobj::UNIT_ACTION_SHOVEL);
        if (m_Unknown844 != -1) {
            data->placeType = fgobj::GetPlaceRequestType(m_Unknown844);
        }
    }
}

// 0x0068245C
void AcPlayer::BeginFireSetoff(const PlayerState*)
{
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        PlaySitWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
    }
    PlayAnim(HumanAnimName::FIRE_SETOFF_1, 0.0f, 1, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(),
               GetPlayerConst887C50(), 1);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        AddMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_42);
    }
}

// 0x00682530
void AcPlayer::BeginEnterConnectionStair(const PlayerState*)
{
    const ActionEnterConnectionStair* data = m_State.GetActionData<ActionEnterConnectionStair>();
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 10;
    }
    m_Unknown5AC[5] = 10;
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = 35;
    }
    const u16 anim = data->isUp ? HumanAnimName::STAIR_UP_1 : HumanAnimName::STAIR_DOWN_1;
    // the player fades out over the animation
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, anim);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    m_EatLerp.Set(static_cast<u32>(frameSize), 1.0f, 0.0f);
    PlayAnim(anim, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    m_Brightness = 1.0f;
}

// 0x0068262C
void AcPlayer::BeginShakeTreeWait(const PlayerState*)
{
    PlayNmlWaitAnim(PLAYER_CONST_887C4C);
}

// 0x00682640
void AcPlayer::BeginCeremonyTreeHold(const PlayerState*)
{
    PlayAnim(HumanAnimName::TREE_PLANT_TURN_1, 0.0f, 0, 1.0f, 0, 5.0f, 5.0f, 5.0f, 15);
    // the player steps to the position and turns while the animation plays (but its last 3 frames)
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::TREE_PLANT_TURN_1);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    const u16 frames = static_cast<u32>(frameSize - 3.0f);
    m_Unknown5AC[2] = frames;
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = frames;
    }
}

// 0x006826E8
void AcPlayer::EndAxeHit(PlayerAction::Name, PlayerState*)
{
    ProcessAxeHit();
}

// 0x006826EC (name is ours)
void AcPlayer::ProcessAxeHit()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        return;
    }
    m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
    const ActionAxeHit* data = m_State.GetActionData<ActionAxeHit>();
    const bool isAxeWorn = data->isAxeWorn;
    const s32 x = data->x;
    const s32 z = data->z;
    SetUnknown870Kind3(x, z);
    StartPlaceActionAt(x, z);
    if (isAxeWorn) {
        SvFgNameWord axe(&data->item);
        m_Outfit.heldItem = axe;
        ApplyAppearance();
    }
}

// 0x0068278C
void AcPlayer::EndAxeBounce(PlayerAction::Name, PlayerState*)
{
    ProcessAxeBounce();
}

// 0x00682790 (name is ours)
void AcPlayer::ProcessAxeBounce()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        return;
    }
    m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
    const ActionAxeBounce* data = m_State.GetActionData<ActionAxeBounce>();
    const bool isPlaceAction = data->isPlaceAction;
    const s32 x = data->x;
    const s32 z = data->z;
    if (data->isAxeWorn) {
        SvFgNameWord worn(&data->item);
        m_Outfit.heldItem = worn;
        ApplyAppearance();
    }
    SetUnknown870Kind2(x, z);
    const u8 playerNo = m_PlayerNo;
    SvFgNameWord axe(&data->item);
    if (!axe.IsEmpty()) {
        SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(playerNo));
        if (player != NULL) {
            player->playerAppearance.playerOutfit.heldItem = axe;
        }
    }
    if (isPlaceAction) {
        StartPlaceActionAt(x, z);
    }
}

// 0x00682DDC (name is ours)
bool AcPlayer::StartTrainWalkPause(u8 unknown)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionTrainWalkPause>()->unknown0 = unknown;
    return DoAction(PlayerAction::TRAIN_WALK_PAUSE, state, false);
}

// 0x00682E08 (name is ours)
bool AcPlayer::StartPutawayHeldItemToBed(const nn::math::VEC3* position, math::Angle16 angle, u8 isRightSide,
                                         u8 unknown7)
{
    PlayerState* state = GetScratchState();
    ActionPutawayHeldItem* data = state->GetActionData<ActionPutawayHeldItem>();
    data->next = ActionPutawayHeldItem::NEXT_FTR_BED_LIEDOWN;
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle.value) >> 8;
    data->isRightSide = isRightSide;
    data->unknown7 = unknown7;
    return DoAction(PlayerAction::PUTAWAY_HELD_ITEM, state, false);
}

// 0x00682E68
void AcPlayer::EndFtrChairSitdownPrepare(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00682E6C
void AcPlayer::EndFtrChairStandupWait(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00682E70
void AcPlayer::EndUnknown5(PlayerAction::Name, PlayerState*)
{
    ResetUnknown954F38();
}

// 0x00682EF0
void AcPlayer::EndDoorExitBegin(PlayerAction::Name next, PlayerState*)
{
    if (next != PlayerAction::DOOR_EXIT) {
        m_Model.SetBrightness(1.0f);
    }
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
}

// 0x00682F20
void AcPlayer::EndAnnouncement(PlayerAction::Name, PlayerState*)
{
    const ActionAnnouncement* data = m_State.GetActionData<ActionAnnouncement>();
    const u32 cameraState = data->cameraState;
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (cameraState != 0) {
        EndCameraState();
    }
    if (m_Model.m_Outfit.GetHeldItem()->IsEmpty() && m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL)) {
        EndFanfares(PLAYER_CONST_887D08 + 30);
    } else {
        EndFanfares(PLAYER_CONST_887D08);
    }
}

// 0x00682FB4
void AcPlayer::EndMessage(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00682FB8
void AcPlayer::EndJellySting(PlayerAction::Name, PlayerState*)
{
    m_Particle110C.Release();
}

// 0x00682FC4
void AcPlayer::EndBoatGetUp(PlayerAction::Name, PlayerState* state)
{
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        state->flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        state->chairDist = 0;
        state->flags2.Set(PlayerState::FLAG2_SITTING, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        state->flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
    }
    ClearRootTranslation();
    ClearRootRotation();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayerClearBoatSeat();
    }
}

// 0x00683070
void AcPlayer::EndHammerSwing(PlayerAction::Name, PlayerState*)
{
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_91);
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
    }
}

// 0x00683098
void AcPlayer::EndExitConnectionStairDown(PlayerAction::Name, PlayerState*)
{
    m_Model.SetBrightness(Func1AC174(static_cast<const nn::math::VEC3*>(&m_Position)));
    m_Brightness = 1.0f;
    ClearRootTranslation();
}

// 0x006830CC
void AcPlayer::EndFgSitdownPrepare(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x006830D0
void AcPlayer::EndFgStandupWait(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x006830D4
void AcPlayer::EndSuperMushroom(PlayerAction::Name, PlayerState*)
{
    m_Model.SetScale(1.0f);
    m_Unknown858 = 1.0f;
    m_SuperMushroomUpEffect.Release();
    m_SuperMushroomDownEffect.Release();
}

// 0x0068311C
void AcPlayer::BeginFtrBedFail(const PlayerState*)
{
    const ActionFtrBedFail* data = m_State.GetActionData<ActionFtrBedFail>();
    const bool isLeftToRight = data->unknown0 != 0;
    if (data->unknown1 != 0) {
        PlayAnim(isLeftToRight ? HumanAnimName::BED_TURN_L_R_1 : HumanAnimName::BED_TURN_R_L_1, 0.0f, 0, 1.0f, 0,
                   4.0f, 4.0f, 4.0f, 15);
        return;
    }
    PlayAnim(isLeftToRight ? HumanAnimName::BED_TURN_L_R_3 : HumanAnimName::BED_TURN_R_L_3, 0.0f, 0, 1.0f, 0, 4.0f,
               4.0f, 4.0f, 15);
    PlaySe(SE_ACT_BED_CMN_ROLL_HIT, false);
}

// 0x006831CC
void AcPlayer::BeginFaintWake(const PlayerState*)
{
    PlayAnim(HumanAnimName::STING_UP_1, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
    Func65234C();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    // (a player of another console wakes up at the position of the state)
    nn::math::VEC3 position;
    m_State.position.GetPosition(&position);
    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    const math::Angle16 rotation = {m_State.rotation};
    m_Position = position;
    m_BackupPosition = position;
    m_Unknown53C.Set(VEC3_ZERO);
    m_Rotation.y = rotation;
    m_BackupRotation.y = rotation;
    StopMove();
    ResetTurn();
}

// 0x006832EC
void AcPlayer::BeginGoSwimFail(const PlayerState*)
{
    const f32 blend = static_cast<f32>(PLAYER_CONST_88791C >> 1);
    PlayAnim(HumanAnimName::SWIM_FAIL_INTO_1, 0.0f, 0, 1.0f, 0, blend, blend, blend, 15);
    Func65234C();
    PlaySe(SE_ACT_SEA_INTO_FAIL, false);
}

// 0x00683360
void AcPlayer::BeginAnimation(const PlayerState*)
{
    const ActionAnimation* data = m_State.GetActionData<ActionAnimation>();
    const u16 anim = data->anim;
    const s16 frames = data->frames;
    PlayAnim(anim, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
    if (frames != 0) {
        m_Unknown5BA[3] = frames;
    } else {
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, anim);
        const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
        {
            u16& frameCount = m_Unknown5BA[3];
            frameCount = static_cast<u32>(frameSize);
        }
    }
}

// 0x00683414
void AcPlayer::BeginInHole(const PlayerState*)
{
    SvFgName tool = *GetHeldTool();
    const item::ParamKind kind = GetItemParamKind(&tool);
    // (held out of the hole for these tools)
    const u32 anim = kind == item::PARAM_KIND_MEGAPHONE || kind == item::PARAM_KIND_WATERING_CAN ||
                             kind == item::PARAM_KIND_TOY_HAMMER
                         ? HumanAnimName::PITFALL_FALL_3B
                         : HumanAnimName::PITFALL_FALL_3;
    PlayAnim(anim, 0.0f, 1, 1.0f, 0, 2.0f, 2.0f, 2.0f, 1);
    ResetStruggle();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        NotifyNpcsStrugglePitfall();
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        s32 x;
        s32 z;
        FdInfo::ToUnit(x, z, static_cast<const nn::math::VEC3&>(m_Position));
        PlaceHole(x, z);
    }
}

// 0x00683508
void AcPlayer::BeginCeremonyTreePut(const PlayerState*)
{
    PlayAnim(HumanAnimName::TREE_PLANT_1, 0.0f, 0, 1.0f, 0, 8.0f, GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 16;
    }
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = 16;
    }
}

// 0x00683574
void AcPlayer::BeginCook(const PlayerState*)
{
    PlayAnim(HumanAnimName::TUK_COOKING_1, 0.0f, 0, 1.0f, 0, 5.0f, 5.0f, 5.0f, 15);
}

// 0x006835B8
void AcPlayer::BeginUmbrellaOpen(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.chairDist = 0;
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
    }
    SetToolScale(0.0f);
    // from FTR_BED_STANDUP without blending
    if (m_PreviousAction == PlayerAction::FTR_BED_STANDUP) {
        PlayAnim(HumanAnimName::UMB_OPEN_1, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
    } else {
        PlayAnim(HumanAnimName::UMB_OPEN_1, 0.0f, 0, 1.0f, 0, 9.0f, PLAYER_CONST_887C50, PLAYER_CONST_887C50, 15);
    }
}

// 0x006836D8
void AcPlayer::BeginUmbrellaPutaway(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.chairDist = 0;
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
    }
    // UMB_OPEN_1 backwards
    PlayAnim(HumanAnimName::UMB_OPEN_1, 0.0f, 0, -1.0f, 0, GetPlayerConst887C4C(), GetPlayerConst887C50(),
               GetPlayerConst887C50(), 15);
    SetToolScale(1.0f);
    PlaySe(SE_ACT_UMBRELLA_CLOSE, false);
}

// 0x006837E4
void AcPlayer::BeginUnknown2(const PlayerState* state)
{
    BeginIdle(state);
}

// (a nop entry that falls into BeginDigOutItem)
// 0x006837E8
void AcPlayer::BeginDigItemEnd(const PlayerState* state)
{
    BeginDigOutItem(state);
}

// 0x006837EC
void AcPlayer::BeginDigOutItem(const PlayerState*)
{
    const ActionDigOutItem* data = m_State.GetActionData<ActionDigOutItem>();
    const s32 x = data->x;
    const s32 z = data->z;
    if (m_CurrentAction == PlayerAction::DIG_ITEM_END) {
        // (from DIG_ITEM_END) at the end of the animation
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::SCOOP_GET_1);
        const f32 frames = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
        PlayAnim(HumanAnimName::SCOOP_GET_1, frames - 1.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
        m_Rotation.y.value = 0;
    } else {
        PlayAnim(HumanAnimName::SCOOP_GET_1, 0.0f, 0, 1.0f, 0, 5.0f, PLAYER_CONST_887C50, PLAYER_CONST_887C50, 15);
    }
    m_Unknown5AC[4] = 8;
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 8;
    }
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = 8;
    }
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    position.y = FdInfo::GetHeightOrBgHeight(position, FIELD_NAME_CURRENT);
    m_ScoopPosition = GetUnitApproachPosition(&position, x, z, NULL);
    m_ScoopAngleX = GetUnitTiltAngle(&m_ScoopPosition, x, z);
    nn::math::VEC3 center;
    FdInfo::ToCenterWorldWithUnitOrBgHeight(&center, x, z);
    m_ScoopAngleY = CalcAngleY(&m_ScoopPosition, &center);
}

// 0x0076562C (name is ours; a copy of a header inline function in the original)
bool AcPlayer::OpenItemChangeThrowSwap(const SvFgName* item)
{
    return BsMenuMgr::OpenItemChange1(*item);
}

// 0x0076615C (name is ours; a copy of a header inline function in the original)
bool AcPlayer::OpenItemChangePending(const SvFgName* item)
{
    return BsMenuMgr::OpenItemChange0(*item);
}

// 0x00766138 (name is ours; a copy of a header inline function in the original)
bool AcPlayer::OpenItemChangeThrow(const SvFgName* item)
{
    return BsMenuMgr::OpenItemChange2(*item);
}

// 0x00765650 (name is ours; a copy of a header inline function in the original)
bool AcPlayer::OpenItemChangeThrow2(const SvFgName* item, const nn::math::VEC3* position)
{
    return BsMenuMgr::OpenItemChange3(*item, reinterpret_cast<const u32*>(position));
}

// 0x007645C4 (name is ours; a copy of a header inline function in the original)
bool AcPlayer::IsMenuResultZero()
{
    return BsMenuMgr::s_Result == 0;
}

// 0x00689FF4 (name is ours)
void AcPlayer::NotifyNpcsStrugglePitfall()
{
    if (BsNpcMgr::s_pInstance != NULL) {
        BsNpcMgr::s_pInstance->OnStrugglePitfall();
    }
}

// (a nop entry that falls into BeginExitConnectionStairUp)
// 0x00683990
void AcPlayer::BeginExitConnectionStairDown(const PlayerState* state)
{
    BeginExitConnectionStairUp(state);
}

// 0x00683994
void AcPlayer::BeginExitConnectionStairUp(const PlayerState*)
{
    ActionExitConnectionStair* data = m_State.GetActionData<ActionExitConnectionStair>();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        data->isUp = m_CurrentAction == PlayerAction::EXIT_CONNECTION_STAIR_UP;
    }
    nn::math::VEC3 position;
    m_State.position.GetPosition(&position);
    const math::Angle16 rotation = {m_State.rotation};
    m_Position = position;
    m_Position.y = FdInfo::GetHeight(static_cast<const nn::math::VEC3&>(m_Position), FIELD_NAME_CURRENT);
    m_Rotation.y = rotation;
    const u16 anim = data->isUp ? HumanAnimName::STAIR_UP_2 : HumanAnimName::STAIR_DOWN_2;
    Func770970(&g_HumanAnimTable, anim);
    PlayAnim(anim, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_29);
    // the player fades in from black
    m_Model.SetBrightness(0.0f);
    m_EatLerp.Set(PLAYER_CONST_887CE0, 0.0f, 1.0f);
    m_Brightness = 0.0f;
}

// 0x00683AE4
void AcPlayer::BeginSwimSleep(const PlayerState*)
{
    f32 morph;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.chairDist = 0;
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, true);
        morph = m_State.GetActionData<ActionFixed>()->Get();
    } else {
        morph = 16.0f;
    }
    PlayAnim(HumanAnimName::SWIM_SLEEP_WAIT_1, 0.0f, 1, 1.0f, 0, morph, morph, morph, 1);
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = 1;
    }
}

// 0x00683BE0
void AcPlayer::BeginRecover(const PlayerState*)
{
    PlayAnim(HumanAnimName::PITFALL_FALL_1, 0.0f, 1, 1.0f, 0, 2.0f, 2.0f, 2.0f, 1);
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 15;
    }
}

// 0x00683C34
void AcPlayer::BeginUnknown11(const PlayerState* state)
{
    BeginIdle(state);
}

// 0x00683C38
void AcPlayer::BeginGreet2(const PlayerState*)
{
    // the greeting starts in the next frame (UpdateGreet2)
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = 1;
    }
    PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
}

// 0x00683E58
void AcPlayer::ApplySvEatItem(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

void AcPlayer::MoveToStatePosition()
{
    nn::math::VEC3 position;
    m_State.position.GetPosition(&position);
    position.y = FdInfo::GetUnitOrBgHeight(position, FIELD_NAME_CURRENT);
    m_Position = position;
    m_BackupPosition = position;
    m_Unknown53C.Set(VEC3_ZERO);
    const math::Angle16Vec3 rotation = {{0}, {m_State.rotation}, {0}};
    m_Rotation = rotation;
    m_BackupRotation = rotation;
}

namespace {

// puts the hat and the accessory of BARBER_RESTORE_OUTFIT on the outfit of the save data (name is ours)
inline void ApplyBarberRestoreToSave(netgame::PlayerNo playerNo,
                                                   const AcPlayer::ActionBarberRestoreOutfit* data)
{
    SvFgNameWord hat(&data->hat);
    SvFgNameWord accessory(&data->accessory);
    SvPlayer* player = SvGetNetPlayer(playerNo);
    if (player != NULL) {
        SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
        outfit->hat = hat;
        outfit->accessory = accessory;
    }
}

// the costume part of the action data as an item (the word is read behind the constructor call; name is ours)
struct HalloweenItemName : public SvFgName
{
    explicit HalloweenItemName(const AcPlayer::ActionHalloweenChange* data) { SetWord(data->item); }
};

// puts the costume part of HALLOWEEN_CHANGE on the outfit of the save data (ARMCC inlines ApplySvHalloweenChange
// into BeginHalloweenChange; name is ours)
inline void ApplyHalloweenToSave(netgame::PlayerNo playerNo, const AcPlayer::ActionHalloweenChange* data)
{
    SvPlayer* player = SvGetNetPlayer(playerNo);
    if (player == NULL) {
        return;
    }
    const u32 slot = data->slot;
    if (slot >= SvPlayerOutfit::SLOT_NUM) {
        return;
    }
    HalloweenItemName item(data);
    SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
    switch (slot) {
    case SvPlayerOutfit::SLOT_HAT:
        outfit->hat = item;
        if (!item.Func303238()) {
            outfit->accessory = SvFgName::s_Empty;
        }
        break;
    case SvPlayerOutfit::SLOT_ACCESSORY:
        outfit->accessory = item;
        break;
    case SvPlayerOutfit::SLOT_TOP_WEAR:
        outfit->SetTopWear(item);
        outfit->underTopWear = SvFgName::s_Empty;
        if (!item.IsNotDressOrBottoms()) {
            outfit->bottomWear = SvFgName::s_Empty;
        }
        break;
    case SvPlayerOutfit::SLOT_BOTTOM_WEAR:
        outfit->bottomWear = item;
        break;
    case SvPlayerOutfit::SLOT_SOCKS:
        outfit->socks = item;
        break;
    case SvPlayerOutfit::SLOT_SHOES:
        outfit->shoes = item;
        break;
    default:
        break;
    }
}

// the new appearance in the save of the player (EndBarberChangeAppearance, ApplySvBarberChangeAppearance; name is ours)
inline void ApplyBarberToSave(netgame::PlayerNo playerNo, const AcPlayer::ActionBarberChangeAppearance* data)
{
    const s32 hairStyle = data->hairStyle;
    const s32 hairColor = data->hairColor;
    const s32 eyeColor = data->eyeColor;
    SvFgNameWord item(&data->item);
    SvPlayer* player = SvGetNetPlayer(playerNo);
    if (player != NULL) {
        SvPlayerAppearance* appearance = &player->playerAppearance;
        appearance->playerOutfit.hat = item;
        appearance->playerOutfit.accessory = SvFgName::s_Empty;
        if (static_cast<u32>(hairStyle) < SV_HAIR_STYLE_NUM) {
            appearance->playerFeatures.hairStyle = hairStyle;
        }
        if (static_cast<u32>(hairColor) < SV_HAIR_COLOR_NUM) {
            appearance->playerFeatures.SetHairColor(hairColor);
        }
        if (static_cast<u32>(eyeColor) < SV_EYE_COLOR_NUM) {
            appearance->playerFeatures.SetEyeColor(eyeColor);
        }
    }
}

} // namespace

// 0x006846C0
void AcPlayer::UpdateBarberChangeAppearance()
{
    const ActionBarberChangeAppearance* data = m_State.GetActionData<ActionBarberChangeAppearance>();
    const s32 hairColor = data->hairColor;
    SvFgNameWord item(&data->item);
    const bool isMiiMask = IsMiiMask(&item);
    const s32 eyeColor = data->eyeColor;
    const u16 anim = m_Model.m_AnimIds[0];
    const s32 hairStyle = data->hairStyle;
    if (anim == HumanAnimName::BARBER_SET_1) {
        // the old hair goes away
        if (m_Model.IsAnimFramePassed(static_cast<f32>(PLAYER_CONST_887CFC), 0)) {
            m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
            m_Outfit.hat = SvFgName::s_Empty;
            m_Outfit.accessory = SvFgName::s_Empty;
            if (!isMiiMask) {
                m_HairStyle = 0;
            }
            ApplyAppearance();
        }
        if (m_Model.IsAnimFinished(0)) {
            u16 next;
            if (isMiiMask) {
                next = HumanAnimName::BARBER_MII_1;
            } else if (static_cast<u32>(eyeColor) < SV_EYE_COLOR_NUM) {
                next = HumanAnimName::BARBER_EYE_1;
            } else {
                next = HumanAnimName::BARBER_CUT_1;
            }
            PlayAnim(next, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
        }
        return;
    }
    // the new appearance
    if (m_Model.IsAnimFramePassed(23.0f, 0)) {
        if (isMiiMask) {
            m_Outfit.hat = item;
            m_Outfit.accessory = SvFgName::s_Empty;
        }
        if (static_cast<u32>(hairStyle) < SV_HAIR_STYLE_NUM) {
            m_HairStyle = hairStyle;
        }
        if (static_cast<u32>(hairColor) < SV_HAIR_COLOR_NUM) {
            m_HairColor = hairColor;
        }
        if (static_cast<u32>(eyeColor) < SV_EYE_COLOR_NUM) {
            m_EyeColor = eyeColor;
        }
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        ApplyAppearance();
    }
    // the contact lenses: the hair style of the save comes back
    if (anim == HumanAnimName::BARBER_EYE_1 && m_Model.IsAnimFramePassed(69.0f, 0)) {
        SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if (player != NULL) {
            m_HairStyle = GetValidHairStyle(&player->playerAppearance);
        }
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        ApplyAppearance();
    }
    // the face follows the body animation
    HumanFaceAnimControl* face = m_Model.GetFaceCtrl();
    if (face != NULL) {
        const u16 current = m_Model.m_AnimIds[0];
        const f32 frame = m_Model.GetAnimFrame(0);
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, current);
        const f32 sizeA = entry->anim1.IsValid() ? entry->anim1.GetFrameSize() : 0.0f;
        face->PlayAnimA(current, 0, false, frame >= sizeA ? sizeA - 1.0f : frame, 1.0f);
        entry = Func770970(&g_HumanAnimTable, current);
        const f32 sizeB = entry->anim2.IsValid() ? entry->anim2.GetFrameSize() : 0.0f;
        face->PlayAnimB(current, 0, false, frame >= sizeB ? sizeB - 1.0f : frame, 1.0f);
    }
    if (m_Model.IsAnimFinished(0)) {
        StartTalkAction();
    }
}

// 0x006849CC
void AcPlayer::UpdateChangeEquipSantaBag()
{
    const ActionChangeEquipSantaBag* data = m_State.GetActionData<ActionChangeEquipSantaBag>();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
        TurnToward(NULL);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Model.m_AnimIds[0] != HumanAnimName::MENU_CHANGE_1) {
        return;
    }
    if (m_Model.IsAnimFramePassed(0.0f, 0) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        nn::math::MTX34 matrix;
        if (m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_ROOT], false)) {
            SeadParticle::StartMatrix(PARTICLE_CG_CHG_KIRA, &matrix, SeadParticle::GROUP_DEFAULT);
        }
    }
    if (m_Model.IsAnimFramePassed(19.0f, 0) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        PutChangeEffect();
    }
    if (m_Model.IsAnimFramePassed(PLAYER_CONST_887C2C, 0)) {
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        SetToolScale(data->isEquip ? 1.0f : 0.0f);
        ApplyAppearance();
        m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_1);
        ApplySvChangeEquipSantaBag(static_cast<netgame::PlayerNo>(m_PlayerNo), &m_State);
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_51);
        }
        m_Model.PlayToolAnim(m_Outfit.GetHeldItem(), false, true, 4.0f, false, false, false);
        PlaySe(SE_ACT_CLOTHES_CMN_CHANGE, false);
    }
    if (m_Model.GetAnimFrame(0) >= static_cast<f32>(PLAYER_CONST_887C58)) {
        EndByMode(data->endMode, static_cast<f32>(PLAYER_CONST_887C5C));
    }
}

// 0x00684C14
void AcPlayer::UpdateSlingshotShootWait()
{
    ChaseRotationY(static_cast<s16>(0x8000), PLAYER_CONST_887AA8, 0x2800, 0x80);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
    }
    // all shots are gone
    if (m_SlingshotShotFlags.Count(true) == 0 && m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StartIdleOrRetrieveTool(8.0f, false);
    }
}

// 0x00684CDC
void AcPlayer::UpdateSlingshotShootEnd()
{
    if (m_State.GetActionData<ActionSlingshotShootEnd>()->isTurn) {
        ChaseRotationY(static_cast<s16>(0x8000), PLAYER_CONST_887AA8, 0x2800, 0x80);
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        ChasePosition(NULL, 0.2f);
    }
}

// 0x00684D3C
void AcPlayer::UpdateHammerBegin()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (m_Unknown5BA[3] == 0) {
        // the swing hits what the tool touched (-1: nothing)
        const u32 hitGroup = m_ToolFunctor.m_HitGroup;
        s32 target = -1;
        if (hitGroup != 0) {
            if (hitGroup & 2) {
                target = HAMMER_TARGET_NPC;
            } else if (hitGroup & 0x400) {
                if (BsPikoHanObjMgr::s_pInstance != NULL &&
                    BsPikoHanObjMgr::s_pInstance->IsHit(&m_Cylinder540.m_Center, 7, m_Cylinder540.m_Radius)) {
                    target = HAMMER_TARGET_PIKO_HAN;
                }
            } else {
                target = HAMMER_TARGET_OTHER;
            }
        }
        ApplyMove(0);
        if (target < 0) {
            const math::Angle16 angle = m_Rotation.y;
            PlayerState* state = GetScratchState();
            ActionHammerFail* data = state->GetActionData<ActionHammerFail>();
            data->position.Set(m_Position);
            data->angle = static_cast<s16>(angle.value) >> 8;
            DoAction(PlayerAction::HAMMER_FAIL, state, false);
        } else {
            StartHammerSwingInline(target, m_ToolFunctor.m_HitValue, static_cast<const nn::math::VEC3*>(&m_Position),
                             m_Rotation.y);
        }
    }
    if (m_Unknown5BA[3] != 0) {
        {
            u16& frameCount = m_Unknown5BA[3];
            frameCount = m_Unknown5BA[3] >= 1 ? m_Unknown5BA[3] - 1 : 0;
        }
    }
    UpdateToolBody(NULL);
}

// 0x00684F7C
void AcPlayer::UpdateHammerFail()
{
    const ActionHammerFail* data = m_State.GetActionData<ActionHammerFail>();
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StepTo(&position);
        TurnTo(angle.value, 6, 4096, 256);
    }
    if (!IsRemoteActionDone() && m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            StartIdleOrRetrieveTool(8.0f, false);
        } else {
            PlayNmlWaitAnimByConst(this, PLAYER_CONST_887C4C);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
        }
    }
}

// 0x00685070
void AcPlayer::UpdateCook2()
{
    TurnTo(0, 6, 4096, 256);
}

// 0x00685090
void AcPlayer::UpdateTransactionPass()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const ActionTransaction* data = m_State.GetActionData<ActionTransaction>();
    u32 kind = data->kind;
    if (kind >= 4) {
        kind = 0;
    }
    SvFgNameWord item(&data->item);
    const bool isMoney = item.GetModelID() == item::MODEL_ID_MONEYBAG;
    const TransactionAnims* anims = &s_TransactionAnims[kind];
    const u32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    if (anims->pass1 == anim) {
        if (anim == HumanAnimName::MAIL_PASS_1) {
            if (m_Model.IsAnimFramePassed(9.0f, slot)) {
                PlaySe(SE_ACT_ITEM_CMN_PUT_OUT, false);
            }
            if (m_Model.IsAnimFramePassed(17.0f, slot)) {
                PlaySe(isMoney ? SE_ACT_ITEM_CMN_SHOW_MONEY : SE_ACT_ITEM_CMN_SHOW, false);
            }
        }
        if (m_Model.IsAnimFinished(slot)) {
            if (anims->pass2 < HumanAnimName::COUNT) {
                PlayAnim(anims->pass2, 0.0f, 0, 1.0f, 0, 4.0f, 4.0f, 4.0f, 15);
                if (anims->pass2 != HumanAnimName::MAIL_PASS_1) {
                    PlaySe(SE_ACT_ITEM_CMN_PUT_OUT, false);
                }
            } else {
                if (anims->passWait < HumanAnimName::COUNT) {
                    PlayAnim(anims->passWait, 0.0f, 1, 1.0f, 0, 4.0f, 4.0f, 4.0f, 1);
                }
                PlayNmlWaitAnim(4.0f);
                m_ActionFlags.On(ACTION_FLAG_UNKNOWN_90);
                m_ActionFlags.On(ACTION_FLAG_UNKNOWN_89);
            }
        }
    } else if (anims->pass2 == anim) {
        if (m_Model.IsAnimFinished(slot)) {
            if (anims->pass3 < HumanAnimName::COUNT) {
                PlayAnim(anims->pass3, 0.0f, 0, 1.0f, 0, 4.0f, GetPlayerConst887C50(), 4.0f, 15);
                PlaySe(isMoney ? SE_ACT_ITEM_CMN_SHOW_MONEY : SE_ACT_ITEM_CMN_SHOW, false);
            }
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_90);
        }
    } else if (anims->pass3 == anim) {
        if (m_Model.IsAnimFinished(slot)) {
            if (anims->passWait < HumanAnimName::COUNT) {
                PlayAnim(anims->passWait, 0.0f, 1, 1.0f, 0, 4.0f, 4.0f, 4.0f, 1);
            }
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_89);
        }
    }
}

// 0x006853B8
void AcPlayer::UpdatePutAwayFail()
{
    const ActionPutAwayFail* data = m_State.GetActionData<ActionPutAwayFail>();
    const u8 mode = data->mode;
    SvFgName item;
    item.SetWord(data->item);
    nn::math::VEC3 position;
    data->position.GetPositionOnSurface(&position);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    switch (m_ActionStep) {
    case PUT_AWAY_FAIL_STEP_MESSAGE:
        if (CanRequest()) {
            const s32 choice = m_Choice;
            if (choice == 0) {
                m_ActionStep = PUT_AWAY_FAIL_STEP_OPEN_MENU;
            } else if (choice == 1) {
                FinishPendingPlaceRequest();
                if (mode == 1) {
                    StartIdleOrRetrieveTool(8.0f, false);
                }
                m_ActionStep = PUT_AWAY_FAIL_STEP_DONE;
            }
            m_Choice = -1;
        }
        break;
    case PUT_AWAY_FAIL_STEP_OPEN_MENU:
        item.PrepareForInventory();
        if (mode == 0) {
            OpenItemChangeThrowSwap(&item);
        } else if (mode == 1) {
            OpenItemChangePending(&item);
        } else {
            bool isThrow;
            switch (item.GetKind()) {
            case item::KIND_FISH:
            case item::KIND_DIVE_FISH:
            case item::KIND_DIVE_FISH_EGG:
                isThrow = false;
                break;
            case item::KIND_INSECT:
            case item::KIND_FEATHER:
            case item::KIND_SNOW_CRYSTAL:
                isThrow = true;
                break;
            default:
                isThrow = mode == 2;
                break;
            }
            if (isThrow) {
                OpenItemChangeThrow(&item);
            } else {
                OpenItemChangeThrow2(&item, &position);
            }
        }
        m_ActionStep = PUT_AWAY_FAIL_STEP_MENU;
        break;
    case PUT_AWAY_FAIL_STEP_MENU:
        if (IsMenuIdle()) {
            bool isEnd = true;
            if (IsMenuResultZero()) {
                if (mode == 0) {
                    FinishPendingPlaceRequest();
                    isEnd = false;
                } else if (mode == 1) {
                    FinishPendingPlaceRequest();
                } else {
                    // (the original passes the kind - KIND_INSECT to a call that armlink removed)
                    static_cast<void>(item.GetKind() - item::KIND_INSECT);
                    StartThrowInsectfish(&item, &position, 0, BsShowMgr::IsInsectShown());
                    isEnd = false;
                }
            }
            if (isEnd) {
                StartIdleOrRetrieveTool(8.0f, false);
            }
            m_ActionStep = PUT_AWAY_FAIL_STEP_DONE;
        }
        break;
    }
}

// 0x00685658
void AcPlayer::UpdateChairSleepWait()
{
    UpdateSleep();
}

// 0x0068565C
void AcPlayer::UpdateChairSleep2()
{
    UpdateSleep();
}

// 0x00685660
void AcPlayer::EndExitConnectionWalkSlow(PlayerAction::Name, PlayerState*)
{
    EndAutoCampCamera();
    m_Model.SetBrightness(Func1AC174(&static_cast<const nn::math::VEC3&>(m_Position)));
    m_Model.SetScale(1.0f);
    m_Brightness = 1.0f;
}

// 0x006856A4
void AcPlayer::BeginFtrBedTurnPrepare(const PlayerState*)
{
    const ActionFtrBedPrepare* data = m_State.GetActionData<ActionFtrBedPrepare>();
    nn::math::VEC3 bed;
    data->position.GetPositionOnUnit(&bed);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    const bool isRightSide = data->unknown5 != 0;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // (the own player asks for the bed one unit beside it)
        math::Angle16 side = angle;
        side.value += isRightSide ? 0x4000 : 0xC000;
        nn::math::VEC3 target;
        Func64F96C(&target, &bed, side, FdInfo::UNIT_WORLD_SIZE_XF, true);
        const f32 height = FdInfo::GetHeightOrBgHeight(target, FIELD_NAME_CURRENT);
        const nn::math::VEC3 request(target.x, height, target.z);
        ftr::RequestSeat2(this, &request);
    }
    PlayAnim(isRightSide ? HumanAnimName::BED_TURN_L_R_1 : HumanAnimName::BED_TURN_R_L_1, 0.0f, 1, 1.0f, 0,
               static_cast<f32>(PLAYER_CONST_887C4C), static_cast<f32>(PLAYER_CONST_887C50),
               static_cast<f32>(PLAYER_CONST_887C50), 1);
}

// 0x006857B4
void AcPlayer::BeginFtrChairSitting(const PlayerState* state)
{
    if (state == NULL) {
        m_State.GetActionData<ActionFixed>()->Set(0.0f);
    } else if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // (with a state the player is put at its position and rotation)
        MoveToStatePosition();
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, true);
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
        nn::math::VEC3 position;
        m_State.position.GetPosition(&position);
        SetChairDistAt(&position);
    }
    m_Unknown1544 = m_State.flags2.Test(PlayerState::FLAG2_SITTING) ? m_State.chairDist : 0;
    m_Unknown1538 = CalcChairOffset(m_Unknown1544);
    const f32 frame = m_State.GetActionData<ActionFixed>()->Get();
    m_Model.PlayChairSitAnim(frame, frame, frame);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags.Clear(PlayerState::FLAG_SIT_SLEEP);
    }
    m_CreditsStandupSide = ActionFtrChairSitdown::SIDE_NUM;
}

// 0x006859C8
void AcPlayer::BeginFtrChairSitFail(const PlayerState*)
{
    const u8 waitFrames = m_State.GetActionData<ActionFtrChairSitFail>()->waitFrames;
    if (waitFrames != 0) {
        PlaySitWaitAnim(static_cast<f32>(waitFrames));
        {
            u16& frameCount = m_Unknown5BA[3];
            frameCount = waitFrames;
        }
    } else {
        PlayAnim(HumanAnimName::CHAIR_STANDUP_FAIL_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
                   GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    }
    PlaySe(SE_ACT_STANDUP_FAIL, false);
}

// 0x00685A6C
void AcPlayer::BeginBoatSitDown(const PlayerState*)
{
    PlayerGetBoatSeats()->Set(m_PlayerNo, m_State.GetActionData<ActionBoatSitDown>()->seat);
    m_BoatSitStartPosition = m_Position;
    m_BoatSitStartAngle = m_Rotation.y.value;
    const nn::math::VEC3 seat = GetBoatSeatPosition();
    const nn::math::VEC3 dock = GetBoatDockPosition();
    const f32 playerDistance = GetDistanceSquaredXZ(&m_Position, &seat);
    const f32 dockDistance = GetDistanceSquaredXZ(&dock, &seat);
    if (GetBoatSeat() == 3 && playerDistance < dockDistance) {
        // (the last seat: a player behind the place in front of the boat turns to the boat at once)
        m_ActionStep = BOAT_SIT_STEP_TURN_TO_BOAT;
    } else if (FdInfo::UNIT_WORLD_SIZE_HALF_XF * 0.5f <= std::sqrt(GetDistanceSquaredXZ(&m_Position, &dock))) {
        m_ActionStep = BOAT_SIT_STEP_TURN_TO_DOCK;
    } else {
        m_ActionStep = BOAT_SIT_STEP_TURN_TO_BOAT;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, true);
        m_State.chairDist = 0;
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, true);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
    }
}

// 0x00685BF0
void AcPlayer::BeginHandtoolBlow(const PlayerState*)
{
    if (m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        PlaySitWaitAnim(0.0f);
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_83);
    }
    PlayAnim(HumanAnimName::HANDTOOL_BLOW_1, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
    PlaySe(SE_ACT_BLOWOUTS, true);
}

// 0x00685C90
void AcPlayer::BeginFgSitting(const PlayerState* state)
{
    if (state == NULL) {
        m_State.GetActionData<ActionFixed>()->Set(0.0f);
    } else if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        MoveToStatePosition();
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, true);
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, true);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
        nn::math::VEC3 seat;
        m_State.position.GetPosition(&seat);
        SetChairDistAt(&seat);
    }
    const f32 morph = m_State.GetActionData<ActionFixed>()->Get();
    m_Model.PlayChairSitAnim(morph, morph, morph);
}

// 0x00685E5C
void AcPlayer::BeginFgStandupFail(const PlayerState*)
{
    PlayAnim(HumanAnimName::CHAIR_STANDUP_FAIL_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    PlaySe(SE_ACT_STANDUP_FAIL, false);
}

// 0x00685ED0
void AcPlayer::BeginUnknown7(const PlayerState* state)
{
    BeginIdle(state);
}

// 0x00685ED4 (name after the address)
void AcPlayer::Func685ED4(const SvFgName* item)
{
    BsTimeBelWindow::AddCount2();
    if (IsCurrentTour(isfactory::TOUR_TYPE_FISHING, TourData::TOUR_ANY)) {
        TourResult* result = TourResult::s_pInstance;
        if (result == NULL) {
            return;
        }
        result->ChangeScore(netgame::GetMyPlayerNo(), 1, *item);
        result->ReportTourItem(item);
        return;
    }
    if (!Func769060(item)) {
        Func24FAB8();
    }
}

// 0x00685F50 (name is ours)
void AcPlayer::NotifyFallToPitfall()
{
    if (BsNpcMgr::s_pInstance != NULL) {
        BsNpcMgr::s_pInstance->OnFallToPitfall();
    }
}

// 0x00685F6C (name is ours)
void AcPlayer::BeanHit(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl, f32 figureVelocityScale,
                       f32 directionalVelocityScale)
{
    if (emitter == NULL || ptcl == NULL) {
        return;
    }
    SeadParticleHandle handle;
    const f32 rangeSq = PLAYER_CONST_887B6C * PLAYER_CONST_887B6C;
    const nn::math::VEC3 local(ptcl->mPos.x, ptcl->mPos.y, ptcl->mPos.z);
    const nn::math::MTX34 srt = *sead::ptcl::EmitterCalc::getPtclSRT(emitter, ptcl);
    nn::math::VEC3 world;
    sead::Vector3CalcCtr<f32>::mul(world, srt, local);
    nn::math::VEC3 position;
    Func52EA98(&position, &world);

    // the user data of the effect is the thrower
    Actor* thrower = NULL;
    if (emitter->mEmitterSet != NULL) {
        thrower = reinterpret_cast<Actor*>(emitter->mEmitterSet->field_0xF8);
    }
    math::Angle16 angle;
    angle.value = 0;
    if (thrower != NULL) {
        angle = thrower->m_Rotation.y;
    }
    const math::Angle16Vec3 rotate = {{0}, {angle.value}, {0}};

    for (u32 i = 0; i < 4; i++) {
        AcPlayer* player = PlayerGetActorCopy(static_cast<netgame::PlayerNo>(i), false);
        if (player == NULL || player == thrower) {
            continue;
        }
        const f32 dx = player->m_Position.x - position.x;
        const f32 dz = player->m_Position.z - position.z;
        if (dx * dx + dz * dz > rangeSq || position.y > player->m_Position.y + 42.0f) {
            continue;
        }
        if (SeadParticle::Start(&handle, PARTICLE_CGU_ITM_BEAN_BOUND, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true,
                                SeadParticle::GROUP_DEFAULT)) {
            handle.SetTransform(&position, &rotate, true);
            handle.SetFigureVelocityScale(figureVelocityScale);
            handle.SetDirectionalVelocityScale(directionalVelocityScale);
        }
        player->m_Model.Func1ACC4C();
        OnBeanLand(thrower, static_cast<const nn::math::VEC3*>(&player->m_Position), ptcl, false);
        SeadParticle::GetInstance()->m_pSystem->removePtcl(emitter, ptcl);
        return;
    }

    BsNpcMgr* npcMgr = BsNpcMgr::s_pInstance;
    if (npcMgr != NULL) {
        for (u32 i = 0; i < npcMgr->m_Npcs.GetSize(); i++) {
            AcNpc* npc = i < npcMgr->m_Npcs.GetSize() ? npcMgr->m_Npcs.first[i] : NULL;
            if (npc == NULL || static_cast<Actor*>(npc) == thrower) {
                continue;
            }
            const f32 dx = npc->m_Position.x - position.x;
            const f32 dz = npc->m_Position.z - position.z;
            if (dx * dx + dz * dz > rangeSq || position.y > npc->m_Position.y + 42.0f) {
                continue;
            }
            if (SeadParticle::Start(&handle, PARTICLE_CGU_ITM_BEAN_BOUND, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true,
                                    SeadParticle::GROUP_DEFAULT)) {
                handle.SetTransform(&position, &rotate, true);
                handle.SetFigureVelocityScale(figureVelocityScale);
                handle.SetDirectionalVelocityScale(directionalVelocityScale);
            }
            const SvFgName beans(static_cast<SvFgName::ID>(SvFgName::NAME_BEANS));
            npc->vf_0xE8(&beans);
            OnBeanLand(thrower, static_cast<const nn::math::VEC3*>(&npc->m_Position), ptcl, false);
            SeadParticle::GetInstance()->m_pSystem->removePtcl(emitter, ptcl);
            return;
        }
    }

    if (GetAttribute95E93EAt(position, FIELD_NAME_CURRENT) != 0) {
        const f32 surface = FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT);
        if (surface > position.y) {
            // into the water
            const nn::math::VEC3 at(position.x, surface, position.z);
            OnBeanFallIntoWater(thrower, &at, ptcl);
            if (std::fabs(position.y - surface) < std::fabs(ptcl->mPosDiff.y) + 1.0f) {
                SeadParticle::Start(PARTICLE_CG_WATER, &at, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true,
                                    SeadParticle::GROUP_DEFAULT);
            }
            SeadParticle::GetInstance()->m_pSystem->removePtcl(emitter, ptcl);
            return;
        }
    }

    const f32 ground = ToolBank::GetGroundHeight(&position);
    if (position.y >= ground) {
        return;
    }
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, position);
    const SvFgName* fg = NULL;
    const Field* field = FdInfo::GetCurrentField();
    if (field != NULL) {
        fg = field->GetFg(x, z, 0);
    }
    nn::math::VEC3 center;
    FdInfo::ToCenterWorld(&center, position);
    center.y = FdInfo::GetHeightOrBgHeight(center, FIELD_NAME_CURRENT);
    if (fg == NULL || !fg->IsName(SvFgName::NAME_HOLE)) {
        // (on the ground when the bean is near it, else where it is)
        nn::math::VEC3 at;
        if (std::fabs(ptcl->mPosDiff.y) + 1.0f > std::fabs(position.y - ground)) {
            at = nn::math::VEC3(position.x, ground, position.z);
        } else {
            at = nn::math::VEC3(position.x, position.y, position.z);
        }
        if (SeadParticle::Start(&handle, PARTICLE_CGU_ITM_BEAN_BOUND, &at, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true,
                                SeadParticle::GROUP_DEFAULT)) {
            handle.SetTransform(&at, &rotate, true);
            handle.SetFigureVelocityScale(figureVelocityScale);
            handle.SetDirectionalVelocityScale(directionalVelocityScale);
            if (thrower != NULL) {
                thrower->OnThrownBeanLand(&at);
            }
            OnBeanLand(thrower, &center, ptcl, true);
        }
    }
    SeadParticle::GetInstance()->m_pSystem->removePtcl(emitter, ptcl);
}

// 0x006866D8
void AcPlayer::ApplySvHide(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006866DC
void AcPlayer::ApplySvWalk(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006866E0
void AcPlayer::ApplySvMenuShowOff(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006866E4
void AcPlayer::ApplySvSwimFast(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006866E8
void AcPlayer::ApplySvSlide(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006866EC
void AcPlayer::ApplySvIdle(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006866F0 (name is ours)
void AcPlayer::EndAutoCampCamera()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent()) &&
        !m_ActionFlags.Test(ACTION_FLAG_AUTO_CAMP_CAMERA_ENDED)) {
        camera::EndState26();
        m_ActionFlags.On(ACTION_FLAG_AUTO_CAMP_CAMERA_ENDED);
    }
}

// 0x00686748 (name is ours)
bool AcPlayer::EndEmoticonAction()
{
    if (m_CurrentAction != PlayerAction::EMOTICON) {
        return false;
    }
    switch (m_State.GetActionData<ActionEmoticon>()->endKind) {
    case 1:
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            return false;
        }
        StartRest(10.0f);
        break;
    case 2: {
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            return false;
        }
        PlayerState* state = GetScratchState();
        state->GetActionData<ActionFixed>()->Set(8.0f);
        DoAction(PlayerAction::THINK, state, false);
        break;
    }
    case 3:
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            return false;
        }
        Func6741B4(true);
        break;
    default:
        m_ActionFlags.On(ACTION_FLAG_EMOTE_DONE);
        if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            return false;
        }
        StartTalkAction();
        break;
    }
    return true;
}

// 0x0068690C (name is ours)
void AcPlayer::ResumeTalk(u8 pose)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        switch (pose) {
        case TALK_POSE_STAND:
            DoAction(PlayerAction::TALK, NULL, false);
            return;
        case TALK_POSE_SWIM:
            DoAction(PlayerAction::SWIM_TALK, NULL, false);
            return;
        case TALK_POSE_SIT:
            DoAction(PlayerAction::SIT_TALK, NULL, false);
            return;
        case TALK_POSE_LIE:
            DoAction(PlayerAction::LIE_TALK, NULL, false);
            return;
        case TALK_POSE_KEEP:
            return;
        default:
            StartRest(8.0f);
            return;
        }
    }
    switch (pose) {
    case TALK_POSE_STAND:
        PlayNmlWaitAnim(10.0f);
        break;
    case TALK_POSE_SWIM:
        PlayAnim(HumanAnimName::SWIM_WAIT_1, 0.0f, 1, 1.0f, 0, 10.0f, 10.0f, 10.0f, 1);
        break;
    case TALK_POSE_SIT:
        PlaySitWaitAnim(10.0f);
        break;
    case TALK_POSE_LIE:
        PlayAnim(HumanAnimName::BED_SLEEP_WAIT_1, 0.0f, 1, 1.0f, 0, 10.0f, 10.0f, 10.0f, 1);
        break;
    case TALK_POSE_KEEP:
        return;
    default:
        PlayWaitAnim(10.0f);
        break;
    }
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
}

// 0x00686854 (name is ours)
bool AcPlayer::StartRodFishShow(const math::Angle16* angle, s32 x, s32 z)
{
    PlayerState* state = GetScratchState();
    ActionRodFishShow* data = state->GetActionData<ActionRodFishShow>();
    data->angle = static_cast<s16>(angle->value) >> 8;
    data->unitX = x;
    data->unitZ = z;
    return DoAction(PlayerAction::ROD_FISH_SHOW, state, false);
}

// 0x00686898 (name is ours)
bool AcPlayer::StartPostOpen2(const nn::math::VEC3* position, math::Angle16 angle)
{
    PlayerState* state = GetScratchState();
    ActionPostOpen* data = state->GetActionData<ActionPostOpen>();
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle.value) >> 8;
    return DoAction(PlayerAction::POST_OPEN_2, state, false);
}

// 0x006868E0 (name is ours)
bool AcPlayer::StartFortuneSeiza2(u8 unknown0)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionFortuneSeiza2>()->unknown0 = unknown0;
    return DoAction(PlayerAction::FORTUNE_SEIZA_2, state, false);
}

// 0x00688214 (name is ours)
bool AcPlayer::StartPostClose2(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown)
{
    PlayerState* state = GetScratchState();
    ActionPostClose* data = GetScratchState()->GetActionData<ActionPostClose>();
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle.value) >> 8;
    state->GetActionData<ActionPostClose>()->unknown5 = unknown;
    return DoAction(PlayerAction::POST_CLOSE_2, state, false);
}

// 0x0068AE98 (name is ours)
bool AcPlayer::StartBarberRestoreOutfit(const SvFgName* hat, const SvFgName* accessory)
{
    PlayerState* state = GetScratchState();
    ActionBarberRestoreOutfit* data = state->GetActionData<ActionBarberRestoreOutfit>();
    std::memcpy(&data->hat, hat, sizeof(data->hat));
    std::memcpy(&data->accessory, accessory, sizeof(data->accessory));
    return DoAction(PlayerAction::BARBER_RESTORE_OUTFIT, state, false);
}

// 0x0066BC14 (name is ours)
bool AcPlayer::StartChangeOutfitWithoutItems(u8 isCameraAngle, u8 isAnimated, u8 isQuick, u8 isCounted)
{
    if (SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo)) == NULL) {
        return false;
    }
    PlayerState* state = GetScratchState();
    ActionChangeOutfit* data = state->GetActionData<ActionChangeOutfit>();
    data->isCameraAngle = isCameraAngle;
    data->itemNum = 0;
    data->isUncounted = isCounted ^ 1;
    data->isAnimated = isAnimated;
    data->isQuick = isQuick;
    return DoAction(PlayerAction::CHANGE_OUTFIT, state, false);
}

// 0x00686A88
void AcPlayer::UpdateRodFishShow()
{
    const math::Angle16 angle = {static_cast<u16>(m_State.GetActionData<ActionRodFishShow>()->angle << 8)};
    StepRotationYTo(angle);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        nn::math::VEC3 position;
        m_State.position.GetPosition(&position);
        StepTo(&position);
    }
    if (IsRemoteActionDone()) {
        return;
    }
    if (!m_Model.IsAnimFramePassed(8.0f, 0)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayNmlWaitAnim(5.0f);
        StartIdleOrRetrieveTool(8.0f, false);
        return;
    }
    PlayNmlWaitAnim(5.0f);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
}

// 0x00686B78
void AcPlayer::UpdatePostOpen2()
{
    UpdatePostOpenCommon();
}

// 0x00686C40
void AcPlayer::EndBarberChangeAppearance(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        ApplyAppearance();
    }
    ApplyBarberToSave(static_cast<netgame::PlayerNo>(m_PlayerNo), m_State.GetActionData<ActionBarberChangeAppearance>());
}

// 0x00686D14
void AcPlayer::EndChangeEquipSantaBag(PlayerAction::Name, PlayerState*)
{
    // (ApplySvChangeEquipSantaBag was not reached)
    if (TestAndClearFlagByte(m_ActionFlags, ACTION_FLAG_UNKNOWN_1)) {
        ApplySvChangeEquipSantaBag(static_cast<netgame::PlayerNo>(m_PlayerNo), &m_State);
    }
    if (TestAndClearFlagByte(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        SetToolScale(m_State.GetActionData<ActionChangeEquipSantaBag>()->isEquip ? 1.0f : 0.0f);
        ApplyAppearance();
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        Func5C7230();
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_51);
    }
}

// 0x00686DD8
void AcPlayer::EndSlingshotShootWait(PlayerAction::Name next, PlayerState*)
{
    u8& shots = m_SlingshotShotFlags.m_Bits;
    shots = 0;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && next == PlayerAction::IDLE) {
        EndCameraState();
    }
}

// 0x00686E08
void AcPlayer::EndSlingshotShootEnd(PlayerAction::Name next, PlayerState*)
{
    u8& shots = m_SlingshotShotFlags.m_Bits;
    shots = 0;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && next == PlayerAction::IDLE) {
        EndCameraState();
    }
}

// 0x00686E38
void AcPlayer::EndHammerBegin(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00686E3C
void AcPlayer::EndHammerFail(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00686E40
void AcPlayer::EndCook2(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00686E44
void AcPlayer::EndTransactionPass(PlayerAction::Name, PlayerState*)
{
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_89);
}

// 0x00686E5C
void AcPlayer::EndPutAwayFail(PlayerAction::Name, PlayerState*)
{
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
}

// 0x00686E74
void AcPlayer::EndChairSleepWait(PlayerAction::Name, PlayerState*)
{
    m_SleepEffect.Release();
}

// 0x00686E80
void AcPlayer::EndChairSleep2(PlayerAction::Name, PlayerState*)
{
    m_SleepEffect.Release();
}

// 0x00686E8C
void AcPlayer::EndEnterConnectionWalk2(PlayerAction::Name, PlayerState*)
{
    m_Model.SetBrightness(1.0f);
    m_Model.SetScale(1.0f);
    m_Brightness = 1.0f;
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
}

// 0x00686ED4
void AcPlayer::BeginFtrChairSitdownPrepare(const PlayerState*)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
    const ActionFtrChairSitdown* data = m_State.GetActionData<ActionFtrChairSitdown>();
    nn::math::VEC3 seat;
    data->position.GetPosition(&seat);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    // (the own player asks for the place in front of the seat)
    nn::math::VEC3 front;
    Func64F96C(&front, &seat, angle, s_Unknown94EF14, true);
    ftr::RequestSeat5(this, &front);
}

// 0x00686F60
void AcPlayer::BeginFtrChairStandupWait(const PlayerState*)
{
    const ActionFtrChairStandupWait* data = m_State.GetActionData<ActionFtrChairStandupWait>();
    const u8 waitFrames = data->waitFrames;
    const bool isStrc = m_State.flags2.Test(PlayerState::FLAG2_SITTING_STRC);
    nn::math::VEC3 seat;
    data->position.GetPositionOnUnit(&seat);
    seat.y = FdInfo::GetHeightOrBgHeight(seat, FIELD_NAME_CURRENT);
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = waitFrames;
    }
    PlaySitWaitAnim(10.0f);
    m_Unknown1544 = m_State.flags2.Test(PlayerState::FLAG2_SITTING) ? m_State.chairDist : 0;
    m_Unknown1538 = CalcChairOffset(m_Unknown1544);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
        s16 turn = 0;
        if (data->side < ActionFtrChairSitdown::SIDE_NUM && data->side != ActionFtrChairSitdown::SIDE_FRONT) {
            turn = data->side == ActionFtrChairSitdown::SIDE_LEFT ? 0x4000 : -0x4000;
        }
        const math::Angle16 standAngle = {static_cast<u16>(static_cast<s16>(turn + angle.value))};
        nn::math::VEC3 base;
        data->position.GetPositionOnUnit(&base);
        if (!isStrc) {
            const f32 offset = -GetSitdownOffset();
            const math::Angle16 seatAngle = {static_cast<u16>(data->angle << 8)};
            nn::math::VEC3 unit;
            data->position.GetPositionOnUnit(&unit);
            Func64F96C(&base, &unit, seatAngle, offset, true);
        }
        nn::math::VEC3 target;
        Func64F96C(&target, &base, standAngle, s_Unknown94EF14, true);
        const SvFgName* fg = GetFgAtPosition(&target, 0);
        if (fg != NULL &&
            (fg->IsName(SvFgName::NAME_SNOWMAN_SLOT_0) || fg->IsName(SvFgName::NAME_SNOWMAN_SLOT_1) ||
             fg->IsName(SvFgName::NAME_SNOWMAN_SLOT_2) || fg->IsName(SvFgName::NAME_SNOWMAN_SLOT_3))) {
            m_Unknown844 = -1;
        } else if (stage::IsOutdoorField()) {
            m_Unknown844 = RequestPitfallOrUnknown1EAt(&target);
        } else {
            ftr::RequestSeat4(this, &target);
        }
    }
    m_Position = seat;
    m_BackupPosition = seat;
    m_Unknown53C.Set(VEC3_ZERO);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    m_Rotation.y = angle;
    m_BackupRotation.y = angle;
}

// 0x006871F0
void AcPlayer::BeginUnknown5(const PlayerState*)
{
    ResetUnknown954F38();
}

// 0x00687270
void AcPlayer::BeginAnnouncement(const PlayerState*)
{
    ActionAnnouncement* data = m_State.GetActionData<ActionAnnouncement>();
    const u16 anim = data->lines[0].anim;
    const u32 cameraState = data->cameraState;
    const u8 waitFrames = data->waitFrames;
    const u8 extraFrames = data->extraFrames;
    u32 frames;
    if (data->lines[0].isLoop) {
        frames = 0;
    } else {
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, anim);
        const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
        frames = static_cast<u32>(frameSize * 0.8f);
    }
    data->isSecondStarted = 0;
    const bool isLoop = data->lines[0].isLoop;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        data->isAnimDone = 0;
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !data->lines[0].isLoop && data->isAnimDone) {
        // the copy of another player: the animation is already over
        const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, anim);
        const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
        PlayAnim(anim, frameSize - 1.0f, isLoop, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
    } else {
        const f32 morph = anim == HumanAnimName::MEGAPHONE_CANCEL_1 ? 12.0f : 5.0f;
        PlayAnim(anim, 0.0f, isLoop, 1.0f, 0, morph, morph, morph, data->lines[0].isLoop ? 1 : 15);
    }
    m_ActionFlags.Clear(ACTION_FLAG_MSG_1);
    m_ActionFlags.Clear(ACTION_FLAG_MSG_2);
    if (cameraState != 0) {
        m_Unknown5BA[3] = waitFrames != 0 ? waitFrames : 1;
    }
    {
        u16& frameCount = m_Unknown5BA[4];
        frameCount = extraFrames + frames;
    }
    {
        u16& frameCount = m_Unknown5BA[5];
        frameCount = 16;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        if (anim == HumanAnimName::LOAN_COMPLETE_1) {
            StartFanfareComplete(true, false);
        }
        if (BsDemoCancelMgr::s_pInstance != NULL) {
            BsDemoCancelMgr::s_pInstance->m_State = BsDemoCancelMgr::STATE_WAIT;
        }
    }
}

// 0x006874AC
void AcPlayer::BeginMessage(const PlayerState*)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    ActionMessage* data = m_State.GetActionData<ActionMessage>();
    const char* file = data->file < 3 ? s_AnnouncementFiles[data->file] : s_AnnouncementFiles[0];
    Request(true, file, data->message, -1, -1, -1, -1, 0, SvFgName::s_Empty, 0, -1, -1, -1, -1);
    data->message = 0;
    PlayNmlWaitAnim(8.0f);
}

// 0x00687564
void AcPlayer::BeginJellySting(const PlayerState*)
{
    PlayAnim(HumanAnimName::SWIM_STING_DOWN_2, 0.0f, 1, 1.0f, 0, 4.0f, 4.0f, 4.0f, 1);
    ResetStruggle();
}

// 0x006875B4
void AcPlayer::BeginBoatGetUp(const PlayerState*)
{
    m_BoatSitStartPosition = m_Position;
    m_BoatSitStartAngle = m_Rotation.y.value;
    m_ActionStep = BOAT_GET_UP_STEP_STAND_UP;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.chairDist = 0;
    }
    m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
}

// 0x00687694
void AcPlayer::BeginHammerSwing(const PlayerState*)
{
    PlayAnim(HumanAnimName::HUMMER_SWING_1, 0.0f, 0, 1.0f, 0, 2.0f, 2.0f, 2.0f, 15);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_91);
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::HUMMER_SWING_1);
    const f32 frames = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    // the frames of StepTo: half the swing
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = static_cast<u16>(frames * 0.5f);
    }
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
}

// 0x0068774C
void AcPlayer::BeginRodFail(const PlayerState*)
{
    const ActionRodFail* data = m_State.GetActionData<ActionRodFail>();
    PlayAnim(HumanAnimName::POLE_SUKA_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    ToolBank* bank = m_Model.GetToolBank();
    if (bank != NULL) {
        nn::math::MTX34 matrix;
        m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_R_HAND], false);
        nn::math::VEC3 position;
        data->position.GetPosition(&position);
        const nn::math::VEC3 floatPosition(data->floatPosition[0] * 0.25f, data->floatPosition[1] * 0.25f,
                                           data->floatPosition[2] * 0.25f);
        bank->ThrowFloat(this, &matrix, &floatPosition, &position);
    }
    SwayFgAtPosition(&m_MapPositionF, false);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
}

// 0x006878C8
void AcPlayer::BeginFgSitdownPrepare(const PlayerState*)
{
    PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        nn::math::VEC3 seat;
        m_State.GetActionData<ActionFgSitdown>()->position.GetPositionOnUnit(&seat);
        m_Unknown844 = RequestUnknown1DAt(&seat);
    }
}

// 0x00687928
void AcPlayer::BeginFgStandupWait(const PlayerState*)
{
    const ActionFgStandupWait* data = m_State.GetActionData<ActionFgStandupWait>();
    nn::math::VEC3 seat;
    data->seat.GetPositionOnUnit(&seat);
    seat.y = FdInfo::GetUnitOrBgHeight(seat, FIELD_NAME_CURRENT);
    PlaySitWaitAnim(10.0f);
    m_Unknown1544 = m_State.flags2.Test(PlayerState::FLAG2_SITTING) ? m_State.chairDist : 0;
    m_Unknown1538 = CalcChairOffset(m_Unknown1544);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // (the own player asks for the place it stands up to; not onto a snowman, not where the ground is uneven)
        nn::math::VEC3 target;
        data->target.GetPosition(&target);
        const SvFgName* fg = GetFgAtPosition(&target, 0);
        if (fg != NULL && (fg->IsName(SvFgName::NAME_SNOWMAN_SLOT_0) || fg->IsName(SvFgName::NAME_SNOWMAN_SLOT_1) ||
                           fg->IsName(SvFgName::NAME_SNOWMAN_SLOT_2) || fg->IsName(SvFgName::NAME_SNOWMAN_SLOT_3))) {
            m_Unknown844 = -1;
        } else {
            nn::math::VEC3 standup;
            data->target.GetPosition(&standup);
            if (!FdInfo::HasEqualHeights(standup, FIELD_NAME_CURRENT) ||
                FdInfo::HasPart95E93E(standup, FIELD_NAME_CURRENT)) {
                m_Unknown844 = -1;
            } else {
                m_Unknown844 = RequestPitfallOrUnknown1EAt(&standup);
            }
        }
    }
    m_Position = seat;
    m_BackupPosition = seat;
    m_Unknown53C.Set(VEC3_ZERO);
    const math::Angle16Vec3 rotation = {{0}, {static_cast<u16>(data->angle << 8)}, {0}};
    m_Rotation = rotation;
    m_BackupRotation = rotation;
}

// 0x00687B0C
void AcPlayer::BeginSuperMushroom(const PlayerState*)
{
    PlayNmlWaitAnim(8.0f);
    m_SuperMushroomFrame = 0;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        GetCensus()->AddFamousMushroomsEaten(1);
    }
}

// 0x00687E50 (name is ours)
void AcPlayer::NotifyEndEmoticon(u32 emoticon, s32 npcNotify)
{
    if (BsNpcMgr::s_pInstance != NULL) {
        BsNpcMgr::s_pInstance->OnPlayerEndEmoticon(emoticon, npcNotify);
    }
}

// 0x00687E6C (name is ours)
void AcPlayer::NotifyTourDigOut(s32, s32, const SvFgName* item, bool, bool isPair)
{
    if (!IsCurrentTour(isfactory::TOUR_TYPE_TREASURE_HUNT, TourData::TOUR_ANY) &&
        !IsCurrentTour(isfactory::TOUR_TYPE_FOSSIL_DIG, TourData::TOUR_ANY)) {
        return;
    }
    TourResult* result = TourResult::s_pInstance;
    if (result == NULL) {
        return;
    }
    if (isPair) {
        result->ChangeScore(netgame::GetMyPlayerNo(), 1, *item);
    }
    result->ReportTourItem(item);
}

// 0x00687FFC
void AcPlayer::ApplySvFtrBedLiedown(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x00688000
void AcPlayer::ApplySvUnknown4(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006885FC
void AcPlayer::UpdateBoatSitPrepare()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        const netgame::PlayerNo playerNo = static_cast<netgame::PlayerNo>(m_PlayerNo);
        if (!PlayerHasBoatSeat(playerNo)) {
            return;
        }
        const u32 seat = PlayerGetBoatSeat(playerNo);
        PlayerState* state = GetScratchState();
        state->GetActionData<ActionBoatSitDown>()->seat = seat & 3;
        DoAction(PlayerAction::BOAT_SIT_DOWN, state, false);
        return;
    }
    ChasePosition(NULL, 0.2f);
    TurnToward(NULL);
}

// (a nop entry that falls into UpdateBoatSitting)
// 0x00688680
void AcPlayer::UpdateBoatGetUpPrepare()
{
    UpdateBoatSitting();
}

// 0x00688684
void AcPlayer::UpdateBoatSitting()
{
    // (the player stays on the seat of the boat)
    const nn::math::VEC3 seat = GetBoatSeatPosition();
    m_Position = seat;
    m_BackupPosition = seat;
    m_Unknown53C.Set(VEC3_ZERO);
    const math::Angle16 angle = GetBoatAngleY();
    m_Rotation.y = angle;
    m_BackupRotation.y = angle;
    if (m_CurrentAction != PlayerAction::SIT_BOAT && m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) &&
        !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_50) && m_Stamps[2].unknown10[0] == 2) {
        PlayerState* state = GetScratchState();
        state->GetActionData<ActionBoatGetUp>()->isTalkAfter = false;
        DoAction(PlayerAction::BOAT_GET_UP, state, false);
    }
}

// 0x00688764
void AcPlayer::UpdatePickUpShowOff2()
{
    const ActionPickUpShowOff* data = m_State.GetActionData<ActionPickUpShowOff>();
    SvFgNameWord item(&data->item);
    m_Model.GetAnimFrame(0);
    const u8 placeType = data->placeType;
    const bool isFull = placeType == fgobj::PLACE_TYPE_PICK_UP_SPECIAL_FULL;
    const bool isRelease = placeType == fgobj::PLACE_TYPE_PICK_UP_SPECIAL_RELEASE;
    Func65234C();
    SetItem88CAtHand(item, GetHandItemOffset(), 1, 1.0f);
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (isRelease) {
        // (somebody dropped it: the item is not taken)
        if (CanRequest()) {
            FinishPendingPlaceRequest();
            StartIdleOrRetrieveTool(8.0f, false);
        }
    } else if (isFull) {
        // (the pockets are full: the answer to the question of the message)
        const s32 choice = m_Choice;
        if (CanRequest() && choice != -1) {
            if (choice != 0) {
                FinishPendingPlaceRequest();
                StartIdleOrRetrieveTool(8.0f, false);
            } else {
                StartPutAway(&item, 0, ActionPutAway::NEXT_FAIL, HumanAnimName::PICKUP_GET_2, 1, &VEC3_ZERO);
            }
            m_Choice = -1;
        }
    } else if (CanRequest()) {
        StartPutAway(&item, 1, ActionPutAway::NEXT_WAIT, HumanAnimName::PICKUP_GET_2, 1, &VEC3_ZERO);
    }
}

// 0x0068890C
void AcPlayer::EndRodFishShow(PlayerAction::Name, PlayerState*)
{
    const ActionRodFishShow* data = m_State.GetActionData<ActionRodFishShow>();
    AcStrc* strc = static_cast<AcStrc*>(FindStrcAtUnit(data->unitX, data->unitZ));
    if (strc != NULL) {
        strc->vf_0x8C();
    }
}

// 0x00688948
void AcPlayer::EndPostOpen2(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0068894C (name after the address)
void AcPlayer::Func68894C(const SvFgName* item)
{
    BsTimeBelWindow::AddCount0();
    if (IsCurrentTour(isfactory::TOUR_TYPE_INSECT_CATCHING, TourData::TOUR_ANY)) {
        TourResult* result = TourResult::s_pInstance;
        if (result == NULL) {
            return;
        }
        result->ChangeScore(netgame::GetMyPlayerNo(), 1, *item);
        result->ReportTourItem(item);
        return;
    }
    Func24FAB8();
}

// 0x006889C4
void AcPlayer::ApplySvAxeMiss(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006889C8
void AcPlayer::ApplySvFtrBedStandup(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006889CC
void AcPlayer::ApplySvDiveBegin(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006889D0
void AcPlayer::ApplySvDoorEnter(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006889D4
void AcPlayer::ApplySvPickUpMain(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006889D8
void AcPlayer::ApplySvRodFall(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x00688A8C (name is ours)
bool AcPlayer::StartUseMedicine(u8 isCured)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionUseMedicine>()->isCured = isCured;
    return DoAction(PlayerAction::USE_MEDICINE, state, false);
}

// 0x00688B24 (name is ours)
bool AcPlayer::StartTransactionPutaway(u8 kind, u8 isTalkAfter)
{
    PlayerState* state = GetScratchState();
    ActionTransactionPutaway* data = state->GetActionData<ActionTransactionPutaway>();
    data->kind = kind;
    data->isTalkAfter = isTalkAfter;
    return DoAction(PlayerAction::TRANSACTION_PUTAWAY, state, false);
}

// 0x00688B58 (name is ours)
bool AcPlayer::StartTransactionReceive(u8 kind, const nn::math::VEC3* target)
{
    PlayerState* state = GetScratchState();
    ActionTransactionReceive* data = state->GetActionData<ActionTransactionReceive>();
    if (target != NULL) {
        data->position.Set(*target);
        // (the player faces the target when it is not too near)
        if ((g_PlayerWork.flags.flags1 & UnknownAAEAD4::FLAG1_UNKNOWN_5) != 0 ||
            !(std::sqrt(GetDistanceSquaredXZ(target, &m_Position)) < 0.1f)) {
            data->angle = static_cast<s16>(Actor::CalcAngleY(&m_Position, target).value) >> 8;
        } else {
            data->angle = static_cast<s16>(m_Rotation.y.value) >> 8;
        }
    } else {
        data->position.Set(m_Position);
        data->angle = static_cast<s16>(m_Rotation.y.value) >> 8;
    }
    data->kind = kind;
    return DoAction(PlayerAction::TRANSACTION_RECEIVE_1, state, false);
}

// 0x00688C1C (name is ours)
bool AcPlayer::StartUmbrellaPutawayToBed(const nn::math::VEC3* position, math::Angle16 angle, u8 isRightSide,
                                         u8 unknown7)
{
    PlayerState* state = GetScratchState();
    ActionPutawayHeldItem* data = state->GetActionData<ActionPutawayHeldItem>();
    data->next = ActionPutawayHeldItem::NEXT_FTR_BED_LIEDOWN;
    data->position.Set(*position);
    data->angle = static_cast<s16>(angle.value) >> 8;
    data->isRightSide = isRightSide;
    data->unknown7 = unknown7;
    return DoAction(PlayerAction::UMBRELLA_PUTAWAY, state, false);
}

// 0x00688C7C
void AcPlayer::UpdateUseMedicine()
{
    const ActionUseMedicine* data = m_State.GetActionData<ActionUseMedicine>();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_Model.m_AnimIds[0] != HumanAnimName::MENU_CHANGE_1) {
        return;
    }
    if (m_Model.IsAnimFramePassed(0.0f, 0) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        nn::math::MTX34 matrix;
        if (m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_ROOT], false)) {
            SeadParticle::StartMatrix(PARTICLE_CG_CHG_KIRA, &matrix, SeadParticle::GROUP_DEFAULT);
        }
    }
    if (m_Model.IsAnimFramePassed(19.0f, 0) && !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_23)) {
        PutChangeEffect();
    }
    if (m_Model.IsAnimFramePassed(PLAYER_CONST_887C2C, 0)) {
        PlaySe(SE_ACT_CLOTHES_CMN_CHANGE, false);
    }
    if (m_Model.IsAnimFramePassed(PLAYER_CONST_887C30, 0)) {
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        ApplyAppearance();
    }
    if (m_Model.IsAnimFinished(0)) {
        EndByMode(data->endMode, 8.0f);
    }
}

// 0x00688DF0
void AcPlayer::UpdateAnimationLoop()
{
    const ActionAnimationLoop* data = m_State.GetActionData<ActionAnimationLoop>();
    const u16 anim = data->anim;
    const u16 loopAnim = data->loopAnim;
    const bool hasLoopAnim = loopAnim < HumanAnimName::COUNT;
    const u8 loopCount = data->loopCount;
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    const u8 pose = data->pose;
    if (data->isCancelable && m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && pose == TALK_POSE_REST &&
        m_ActionFrames >= 3 && TryInterruptByInput(false)) {
        return;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnTo(angle.value, 5, 10240, 512);
    } else {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
        if (IsRemoteActionDone()) {
            return;
        }
    }
    const u16 current = m_Model.m_AnimIds[0];
    if (current == anim) {
        if (m_Model.IsAnimFinished(0)) {
            if (hasLoopAnim && loopCount != 0) {
                PlayAnim(loopAnim, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
                m_AnimationLoops++;
            } else {
                ResumeTalk(pose);
            }
        }
    } else if (current == loopAnim && m_Model.IsAnimFinished(0)) {
        if (loopCount > m_AnimationLoops) {
            PlayAnim(loopAnim, 0.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
            m_AnimationLoops++;
        } else {
            ResumeTalk(pose);
        }
    }
    ToolBank::CountDown(&m_Unknown5BA[3]);
}

// 0x00689008
void AcPlayer::UpdateTransactionPutaway()
{
    const ActionTransactionPutaway* data = m_State.GetActionData<ActionTransactionPutaway>();
    const u32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (anim == HumanAnimName::MAIL_PUTAWAY_1) {
        if (m_Model.IsAnimFramePassed(9.0f, slot)) {
            PlaySe(SE_ACT_ITEM_CMN_PUT_OUT, false);
        }
    } else if (m_Model.IsAnimFramePassed(9.0f, slot)) {
        PlaySe(SE_ACT_ITEM_CMN_PUT_IN, false);
    }
    if (m_Model.IsAnimFinished(slot)) {
        if (data->isTalkAfter) {
            DoAction(PlayerAction::TALK, NULL, false);
        } else {
            StartIdleOrRetrieveTool(8.0f, false);
        }
    }
}

// 0x00689100
void AcPlayer::UpdateTransactionReceive1()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    const ActionTransactionReceive* data = m_State.GetActionData<ActionTransactionReceive>();
    u32 kind = data->kind;
    if (kind >= 4) {
        kind = 0;
    }
    const TransactionAnims* anims = &s_TransactionAnims[kind];
    const u16 anim = m_Model.m_AnimIds[m_Model.IsArmAnimPlaying()];
    nn::math::VEC3 target;
    data->position.GetPosition(&target);
    if (m_Unknown5BA[3] != 0) {
        {
            u16& frameCount = m_Unknown5BA[3];
            frameCount = m_Unknown5BA[3] >= 1 ? m_Unknown5BA[3] - 1 : 0;
        }
    }
    if (anims->receive1 == anim) {
        return;
    }
    // (the walk ends after 60 frames or at a wall)
    if (m_Unknown5BA[3] == 0 || m_MoveTest.IsHit(bgcheck::MoveTest::HIT_FRONT)) {
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        StopMove();
    }
    bool isTurned = false;
    if (m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        if (WalkTo(&target, NULL, WALK_KIND_DEFAULT, 0.0f, 0)) {
            m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
            StopMove();
        }
    } else if (TurnTo(static_cast<s16>(data->angle << 8), 9, 4096, 256)) {
        isTurned = true;
        StopMove();
    }
    if (isTurned || m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        PlayAnim(anims->receive1, 0.0f, 0, 1.0f, 0, 4.0f, 4.0f, 4.0f, 15);
    }
}

// 0x006892D0
void AcPlayer::UpdateEnterAutocamp()
{
    UpdateEnterConnectionWalk();
}

// 0x006892D4
void AcPlayer::EndPostClose2(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x006892D8
void AcPlayer::EndBoatSitPrepare(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x006892DC
void AcPlayer::EndBoatSitting(PlayerAction::Name, PlayerState*)
{
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_50);
}

// 0x006892F4
void AcPlayer::EndPickUpShowOff2(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        EndCameraState();
        EndFanfares(-1);
    }
    ResetUnknown84C();
}

// 0x0068932C
void AcPlayer::BeginBarberChangeAppearance(const PlayerState*)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        MoveToStatePosition();
    }
    PlayAnim(HumanAnimName::BARBER_SET_1, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
}

// 0x00689438
void AcPlayer::BeginChangeEquipSantaBag(const PlayerState*)
{
    ActionChangeEquipSantaBag* data = m_State.GetActionData<ActionChangeEquipSantaBag>();
    PlayAnim(HumanAnimName::MENU_CHANGE_1, 0.0f, 0, 1.0f, 0, 6.0f, GetPlayerConst887C50(),
               GetPlayerConst887C50(), 15);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        u8 endMode;
        if (demo::CheckOrder(demo::PLAYER_THINK, false)) {
            endMode = END_MODE_THINK;
        } else {
            endMode = IsRemoteOrInDemo() ? END_MODE_TALK : END_MODE_REST;
        }
        data->endMode = endMode;
    }
    if (data->isEquip) {
        m_Outfit.heldItem = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_SANTA_BAG));
    } else if (GetHeldItem()->IsName(SvFgName::NAME_SANTA_BAG)) {
        m_Outfit.heldItem = SvFgName::s_Empty;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_51);
    }
}

// 0x0068957C
void AcPlayer::BeginSlingshotShootWait(const PlayerState*)
{
    PlayAnim(HumanAnimName::SLING_SHOOT_WAIT_1, 0.0f, 1, 1.0f, 0, 4.0f, GetPlayerConst887C50(),
               GetPlayerConst887C50(), 1);
}

// 0x006895C4
void AcPlayer::BeginSlingshotShootEnd(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StopMove();
    }
    PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
}

// (the body of GetHammerBody; BeginHammerBegin embeds it)
inline void AcPlayer::GetHammerBodyInline(nn::math::VEC3* center, f32* radius, f32* height) const
{
    // 0x0094EF7C (guard 0x0094EF78)
    static const f32 s_HammerBodyBottom = FdInfo::UNIT_WORLD_SIZE_XF * 0.35f;
    // in front of the player, a bit to the side
    nn::math::VEC3 position;
    GetPositionTo(position, math::Angle16::Make(m_Rotation.y.value - 0x4000), PLAYER_CONST_887A68, true);
    Func64F96C(&position, &position, m_Rotation.y, PLAYER_CONST_887A6C, true);
    position.y = m_Position.y + s_HammerBodyBottom;
    *center = position;
    *radius = PLAYER_CONST_887A70;
    *height = FdInfo::UNIT_WORLD_SIZE_XF - s_HammerBodyBottom;
}

// 0x006895FC
void AcPlayer::BeginHammerBegin(const PlayerState*)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    StopMove();
    nn::math::VEC3 center;
    f32 radius;
    f32 height;
    GetHammerBodyInline(&center, &radius, &height);
    SetupToolBody(&center, radius, height);
    UpdateToolBody(NULL);
    {
        u16& frameCount = m_Unknown5BA[3];
        frameCount = 1;
    }
}

// 0x00766740 (name is ours)
void AcPlayer::GetHammerBody(nn::math::VEC3* center, f32* radius, f32* height) const
{
    GetHammerBodyInline(center, radius, height);
}

// 0x007651B8 (name is ours)
bool AcPlayer::IsHammerBlocked() const
{
    const f32 distance = FdInfo::UNIT_WORLD_SIZE_HALF_XF + FdInfo::UNIT_WORLD_SIZE_XF * 0.25f;
    nn::math::VEC3 ahead;
    CalcPositionAtAngle(&ahead, &m_Position, m_Rotation.y, distance);
    ahead.y = FdInfo::GetHeight(ahead, FIELD_NAME_CURRENT);
    ahead.y = m_Position.y;
    const FieldAttribute here = FdInfo::GetPartAttribute(m_Position, FIELD_NAME_CURRENT);
    const FieldAttribute there = FdInfo::GetPartAttribute(ahead, FIELD_NAME_CURRENT);
    if (ToolBank::GetFieldItemKind(&static_cast<const nn::math::VEC3&>(m_Position)) == 2) {
        // (the edge between stone or wood and other ground)
        const bool isHereSolid = here == FIELD_ATTRIBUTE_STONE_17 || here == FIELD_ATTRIBUTE_WOOD_18;
        if ((there == FIELD_ATTRIBUTE_STONE_17 || there == FIELD_ATTRIBUTE_WOOD_18) && !isHereSolid) {
            return true;
        }
        if (FdInfo::HasPart95E93E(ahead, FIELD_NAME_CURRENT) && isHereSolid) {
            return true;
        }
    }
    // (ground higher than half a unit above the player ahead, or ahead a bit to the side)
    if (ahead.y + FdInfo::UNIT_WORLD_SIZE_HALF_XF < ToolBank::GetGroundHeight(&ahead)) {
        return true;
    }
    nn::math::VEC3 side;
    CalcPositionAtAngle(&side, &m_Position, math::Angle16::Make(m_Rotation.y.value - 0x4000), FdInfo::UNIT_WORLD_SIZE_HALF_XF * 0.6f);
    side.y = FdInfo::GetHeight(side, FIELD_NAME_CURRENT);
    CalcPositionAtAngle(&side, &side, m_Rotation.y, distance);
    side.y = FdInfo::GetHeight(side, FIELD_NAME_CURRENT);
    side.y = m_Position.y;
    return ToolBank::GetGroundHeight(&side) > side.y + FdInfo::UNIT_WORLD_SIZE_HALF_XF;
}

// 0x0068A184 (name is ours)
bool AcPlayer::TryStartHammer(bool isCheckOnly)
{
    if (GetItemParamKind(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem()) !=
        item::PARAM_KIND_TOY_HAMMER) {
        return false;
    }
    if (netgame::IsMultiplePlayer()) {
        // another player in reach of the hammer is hit
        nn::math::VEC3 center;
        f32 radius;
        f32 height;
        GetHammerBody(&center, &radius, &height);
        for (u32 i = 0; i < 4; i++) {
            if (m_PlayerNo == i) {
                continue;
            }
            const AcPlayer* other = PlayerGetActor(static_cast<netgame::PlayerNo>(i), false);
            if (other == NULL) {
                continue;
            }
            const f32 dx = center.x - other->m_Position.x;
            const f32 dz = center.z - other->m_Position.z;
            const f32 reach = radius + 16.0f;
            if (!(reach * reach > dx * dx + dz * dz)) {
                continue;
            }
            const bool isAboveBottom = other->m_Position.y + 42.0f > center.y;
            const bool isAboveTop = other->m_Position.y > center.y + height;
            if (isAboveBottom != isAboveTop) {
                if (isCheckOnly) {
                    return true;
                }
                ApplyMove(0);
                return StartHammerSwing(0, i, &static_cast<const nn::math::VEC3&>(m_Position), m_Rotation.y);
            }
        }
    }
    if (IsHammerBlocked()) {
        if (isCheckOnly) {
            return true;
        }
        // (the hammer hits the obstacle)
        ApplyMove(0);
        return StartHammerSwing(4, 0, &static_cast<const nn::math::VEC3&>(m_Position), m_Rotation.y);
    }
    if (isCheckOnly) {
        return true;
    }
    return DoAction(PlayerAction::HAMMER_BEGIN, NULL, false);
}

// 0x0068A368 (name is ours)
bool AcPlayer::StartEnterDowntown(const nn::math::VEC3& position, const math::Angle16* angle, u8 unknown9)
{
    PlayerState* state = GetScratchState();
    ActionEnterConnectionWalk* data = state->GetActionData<ActionEnterConnectionWalk>();
    data->position.Set(position);
    data->angle = static_cast<s16>(angle->value) >> 8;
    data->unknown9 = unknown9;
    return DoAction(PlayerAction::ENTER_DOWNTOWN, state, false);
}

// 0x0068AED4 (name is ours)
void AcPlayer::SetUnkFlag2IfOutdoor()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || !stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return;
    }
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        if (m_CurrentAction == PlayerAction::DOOR_EXIT_WAIT) {
            return;
        }
    } else if (stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent())) {
        return;
    }
    g_PlayerWork.unkFlags.On(PlayerWork::UNK_FLAG_2);
}

// 0x0068BFA8 (name is ours)
bool AcPlayer::TryStartSwimFastOrDive(bool unknown)
{
    const bool slow = !unknown;
    if (m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_A)) {
        StartSwimFast(slow, 1);
        return true;
    }
    if (m_Stamps[2].stamp.unknownE.Test(Stamp::INPUT_Y)) {
        DoAction(PlayerAction::DIVE_BEGIN);
        return true;
    }
    return false;
}

// 0x0068D11C (name is ours)
void AcPlayer::FinishCatchMessage(const SvFgName* item, bool isPocketsFull, bool isNoRoom,
                                  const nn::math::VEC3* position)
{
    u16 anim;
    switch (item->GetKind()) {
    case item::KIND_INSECT:
    case item::KIND_FEATHER:
    case item::KIND_SNOW_CRYSTAL:
        anim = HumanAnimName::NET_PUTAWAY_1;
        break;
    case item::KIND_DIVE_FISH:
    case item::KIND_DIVE_FISH_EGG:
        anim = HumanAnimName::SWIM_PUTAWAY_1;
        break;
    default:
        anim = HumanAnimName::POLE_PUTAWAY_1;
        break;
    }
    if (isPocketsFull) {
        if (isNoRoom) {
            if (CanRequest()) {
                StartThrowInsectfish(item, position, 0, BsShowMgr::IsInsectShown());
            }
        } else {
            const s32 choice = m_Choice;
            if (!CanRequest() || choice == -1) {
                return;
            }
            if (choice != 0) {
                StartThrowInsectfish(item, position, 0, BsShowMgr::IsInsectShown());
            } else {
                BsShowMgr::End(item, m_PlayerNo);
                StartPutAway(item, 0, ActionPutAway::NEXT_FAIL, anim, anim == HumanAnimName::NET_PUTAWAY_1 ? 2 : 3,
                             position);
            }
            ReleaseMix();
            m_Choice = -1;
        }
    } else if (CanRequest()) {
        BsShowMgr::End(item, m_PlayerNo);
        StartPutAway(item, 1,
                     m_State.flags.Test(PlayerState::FLAG_SWIMMING) ? ActionPutAway::NEXT_SWIM : ActionPutAway::NEXT_WAIT,
                     anim, anim == HumanAnimName::NET_PUTAWAY_1 ? 2 : 3, position);
    }
}

// 0x0068D690 (name is ours)
bool AcPlayer::TryStartJellySting()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_53)) {
        return false;
    }
    nn::math::MTX34 matrix;
    if (!m_Model.GetBoneMatrix(&matrix, m_Model.m_BoneIndices[HumanModel::BONE_HEAD], false)) {
        return false;
    }
    const nn::math::VEC3 offset(PLAYER_CONST_887B50, PLAYER_CONST_887B54, PLAYER_CONST_887B58);
    nn::math::VEC3 world;
    sead::Vector3CalcCtr<f32>::mul(world, matrix, offset);
    nn::math::VEC3 position;
    Func52EA98(&position, &world);
    position.y = FdInfo::GetHeight(position, FIELD_NAME_CURRENT);
    BsFishFieldMgr* mgr = BsFishFieldMgr::s_pInstance;
    if (mgr == NULL || !mgr->IsJellyfishNear(&position, PLAYER_CONST_887950)) {
        return false;
    }
    mgr->HideJellyfish();
    DoAction(PlayerAction::JELLY_STING_BEGIN);
    return true;
}

// 0x0068DC48 (name is ours)
void AcPlayer::HoldSoundUnlessFinalizing(u32 se, bool setFlags)
{
    if ((m_UtlFlags & UTL_FLAG_FINALIZING) != 0) {
        return;
    }
    m_Audio.HoldSound(se);
    if (setFlags) {
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_17);
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_18);
    }
}

// 0x0068DC8C (name is ours)
void AcPlayer::UpdateModelTransform(bool unused)
{
    (void)unused;
    nn::math::VEC3 offset(0.0f, 0.0f, 0.0f);
    const f32 target = m_Unknown1544 > 0 ? static_cast<f32>(m_Unknown1544) - 16.0f : 0.0f;
    f32 frames = 20.0f;
    switch (m_Model.m_AnimIds[0]) {
    case HumanAnimName::CHAIR_SITDOWN_F_1:
    case HumanAnimName::CHAIR_SITDOWN_L_1:
    case HumanAnimName::CHAIR_SITDOWN_R_1:
    case HumanAnimName::CHAIR_STANDUP_F_1:
    case HumanAnimName::CHAIR_STANDUP_L_1:
    case HumanAnimName::CHAIR_STANDUP_R_1: {
        const nw::anim::res::ResAnim anim = Func770970(&g_HumanAnimTable, m_Model.m_AnimIds[0])->anim0;
        frames = (anim.IsValid() ? anim.GetFrameSize() : 0.0f) - 10.0f;
        if (frames <= 0.0f) {
            frames = 20.0f;
        }
        break;
    }
    default:
        break;
    }
    ssys::ma::Chase(&m_Unknown1538, target, 10.0f / frames);
    ssys::ma::Chase(&m_Unknown1548, m_Unknown154C, 0.8f);
    offset.x = 0.0f;
    offset.y = m_Unknown1538;
    offset.z = m_Unknown1548;
    ssys::ma::RotateY(&offset, m_Rotation.y);
    nn::math::VEC3 position;
    position.x = m_Position.x + offset.x;
    position.y = m_Position.y + offset.y;
    position.z = m_Position.z + offset.z;
    m_Model.SetTransform(&position, &m_Rotation, m_Unknown1524);
}

// 0x0068DEE8 (name is ours)
bool AcPlayer::UpdateInput()
{
    BsCamera* camera = BsCamera::s_pInstance;
    const bool isKept = m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_59);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_59);
    StampEntry* current = &m_Stamps[2];
    if (!isKept) {
        m_Stamps[0] = m_Stamps[1];
        m_Stamps[1] = m_Stamps[2];
        current->stamp.position.x = 0.0f;
        current->stamp.position.y = 0.0f;
        current->stamp.position.z = 0.0f;
        current->stamp.unknownC.value = 0;
        current->unknown10[0] = 0;
        current->unknown10[1] = 0;
        current->unknown10[2] = 0;
        current->stamp.unknownE.m_Bits = 0;
        current->stamp.unknownF.m_Bits = 0;
        current->unknown10[3] = 0;
    }
    if (Func5C7704() || m_CurrentAction == PlayerAction::DISAPPEAR) {
        m_Stamps[0] = m_Stamps[1];
        m_Stamps[1] = m_Stamps[2];
        return false;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_7) || !m_ActionFlags.Test(ACTION_FLAG_IS_ARRIVED) ||
        !m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_49)) {
        return false;
    }
    if (!isKept) {
        BitFlag7* pressed = &current->stamp.unknownE;
        BitFlag7* held = &current->stamp.unknownF;
        pressed->Set(Stamp::INPUT_B_L_R,
                     Controller::IsTrig(Controller::B) || Controller::IsTrig(Controller::L) || Controller::IsTrig(Controller::R));
        held->Set(Stamp::INPUT_B_L_R,
                  Controller::IsHold(Controller::B) || Controller::IsHold(Controller::L) || Controller::IsHold(Controller::R));
        pressed->Set(Stamp::INPUT_Y, Controller::IsTrig(Controller::Y));
        held->Set(Stamp::INPUT_Y, Controller::IsHold(Controller::Y));
        pressed->Set(Stamp::INPUT_A, Controller::IsTrig(Controller::A));
        held->Set(Stamp::INPUT_A, Controller::IsHold(Controller::A));
        pressed->Set(Stamp::INPUT_DPAD_UP, Controller::IsTrig(Controller::DPAD_UP));
        held->Set(Stamp::INPUT_DPAD_UP, Controller::IsHold(Controller::DPAD_UP));
        if (!Func5C2834() && !Func5C2244() &&
            !(TourData::s_pInstance != NULL &&
              TourData::s_pInstance->GetCurrentTourType() == isfactory::TOUR_TYPE_TREASURE_HUNT)) {
            pressed->Set(Stamp::INPUT_DPAD_RIGHT, Controller::IsTrig(Controller::DPAD_RIGHT));
            held->Set(Stamp::INPUT_DPAD_RIGHT, Controller::IsHold(Controller::DPAD_RIGHT));
            pressed->Set(Stamp::INPUT_DPAD_LEFT, Controller::IsTrig(Controller::DPAD_LEFT));
            held->Set(Stamp::INPUT_DPAD_LEFT, Controller::IsHold(Controller::DPAD_LEFT));
            pressed->Set(Stamp::INPUT_DPAD_DOWN, Controller::IsTrig(Controller::DPAD_DOWN));
            held->Set(Stamp::INPUT_DPAD_DOWN, Controller::IsHold(Controller::DPAD_DOWN));
        }
        const sead::Vector2<f32>& pad = Controller::GetCirclePad();
        current->stamp.position.x = pad.x;
        current->stamp.position.y = pad.y;
        const f32 x = current->stamp.position.x;
        const f32 y = -current->stamp.position.y;
        current->stamp.position.z = sqrtf(x * x + y * y);
        if (current->stamp.position.z > 1.0f) {
            current->stamp.position.z = 1.0f;
        }
        current->stamp.unknownC = math::Angle16::Atan2(x, y);
        if (camera != NULL) {
            current->stamp.unknownC.value +=
                Actor::CalcAngleY(&camera->m_pCamera->m_Target, &camera->m_pCamera->m_Eye).value;
        }
        if (current->stamp.position.z > 0.4f) {
            const s16 relative = static_cast<s16>(current->stamp.unknownC.value - m_Rotation.y.value + 0x2000);
            current->unknown10[0] = static_cast<u8>(1 + (static_cast<u16>(relative) >> 14));
            if (current->unknown10[0] != 3) {
                current->unknown10[1] = current->unknown10[0];
            } else {
                current->unknown10[1] = (static_cast<u16>(relative - 0x2000) >> 14) == 1 ? 2 : 4;
            }
        }
    }
    current->unknown10[3] = 1;
    return true;
}

// 0x0068E730 (name is ours)
bool AcPlayer::TryStartExit(bool isForced)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || m_ExitIndex >= 0) {
        return false;
    }
    if (!isForced && !Func5C67C4()) {
        return false;
    }
    nn::math::VEC3 position;
    position.x = m_Position.x + g_PlayerWork.stage.unk_0x1430.x;
    position.y = m_Position.y + g_PlayerWork.stage.unk_0x1430.y;
    position.z = m_Position.z + g_PlayerWork.stage.unk_0x1430.z;
    const s8 index = GetAttribute95E740At(position, FIELD_NAME_CURRENT);
    if (index < 0) {
        return false;
    }
    if (stage::GetTransitionMgr()->HasHandle(index)) {
        return false;
    }
    stage::ExitPoint point;
    if (!stage::GetTransitionMgr()->GetExitPoint(&point, index)) {
        return false;
    }
    const SvFgName item(*(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty
                                                                             : m_Model.GetToolItem()));
    const bool isVillageExit3 = stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) && index == 3;
    const bool isAutocamp = point.type == stage::ENTRANCE_TYPE_TO_AUTO_CAMP;
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) && !m_State.flags.Test(PlayerState::FLAG_RETRIEVE_TOOL) &&
        !CanKeepHeldItemAt(&item, stage::NAME_DOWNTOWN)) {
        const math::Angle16 angle = {0};
        if (GetItemParamKind(&item) == item::PARAM_KIND_UMBRELLA) {
            StartUmbrellaPutaway(ActionPutawayHeldItem::NEXT_IDLE, NULL, angle);
        } else {
            StartPutawayHeldItem(ActionPutawayHeldItem::NEXT_IDLE, NULL, angle);
        }
        return true;
    }
    if (!isForced && (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || !demo::MakeOrderWarp())) {
        return false;
    }
    if (!UpdateFossilDigTour()) {
        return false;
    }
    g_PlayerWork.flags.flags0 |= UnknownAAEAD4::FLAG0_EXITING;
    if (isVillageExit3) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            camera::StartState15();
            m_ActionFlags.On(ACTION_FLAG_CAMERA_CHANGED);
        }
    } else if (isAutocamp && m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        camera::SetSettingAtTarget();
        m_ActionFlags.On(ACTION_FLAG_CAMERA_CHANGED);
    }
    m_ExitIndex = index;
    switch (point.type) {
    case stage::ENTRANCE_TYPE_FLOOR_UP: {
        nn::math::VEC3 target(point.position);
        target.y = m_Position.y;
        const math::Angle16 angle = point.rotation.y;
        StartEnterConnectionStair(&target, &angle, true);
        break;
    }
    case stage::ENTRANCE_TYPE_FLOOR_DOWN: {
        nn::math::VEC3 target(point.position);
        target.y = m_Position.y;
        const math::Angle16 angle = point.rotation.y;
        StartEnterConnectionStair(&target, &angle, false);
        break;
    }
    case stage::ENTRANCE_TYPE_SAME_FLOOR: {
        const math::Angle16 angle = point.rotation.y;
        nn::math::VEC3 target(point.position);
        CalcPositionAtAngle(&target, &m_Position, angle, s_ExitWalkDistance);
        StartEnterConnectionWalk(target, target, &angle, 0, false, false);
        break;
    }
    case stage::ENTRANCE_TYPE_EXIT: {
        const math::Angle16 angle = point.rotation.y;
        nn::math::VEC3 target(point.position);
        CalcPositionAtAngle(&target, &m_Position, angle, s_ExitWalkDistance);
        StartEnterConnectionWalk(target, target, &angle, 1, false, false);
        break;
    }
    case stage::ENTRANCE_TYPE_TO_VILLAGE:
    case stage::ENTRANCE_TYPE_TO_AUTO_CAMP: {
        const math::Angle16 angle = point.rotation.y;
        nn::math::VEC3 target(point.position);
        CalcPositionAtAngle(&target, &m_Position, angle, s_ExitWalkDistance);
        nn::math::VEC3 remoteTarget(target);
        if (isAutocamp) {
            CalcPositionAtAngle(&remoteTarget, &m_Position, angle, PLAYER_CONST_887D14);
        }
        StartEnterConnectionWalk(target, remoteTarget, &angle, 1, true, isAutocamp);
        break;
    }
    case stage::ENTRANCE_TYPE_TO_DOWNTOWN: {
        const math::Angle16 angle = point.rotation.y;
        nn::math::VEC3 target(point.position);
        nn::math::VEC3 from(m_Position);
        nn::math::VEC3_ crossing;
        if (GetStructureUnitPosition(&crossing, STRUCTURE_RAILROAD_CROSSING_ARMS)) {
            from.x = crossing.x;
        }
        CalcPositionAtAngle(&target, &from, angle, PLAYER_CONST_887D14);
        StartEnterDowntown(target, &angle, 1);
        break;
    }
    default:
        DoAction(PlayerAction::TALK, NULL, false);
        stage::GetTransitionMgr()->TransitionByEntrance(m_ExitIndex, 0, 0, 1, 1);
        break;
    }
    return true;
}

// 0x0068E5F4 (name is ours)
bool AcPlayer::PlayAnim(u32 anim, f32 frame, u32 playMode, f32 speed, u8 morphType, f32 duration, f32 toolDuration,
                        f32 toolMorphFrames, u8 flags)
{
    if ((Func6E6268(m_Model.m_AnimIds[0])->flags2 & HumanAnimInfo::FLAG2_NO_MORPH_REMOTE) &&
        !m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        duration = 0.0f;
    }
    const bool result = m_Model.PlayAnimWithTool(anim, playMode, flags, frame, speed, duration, toolDuration,
                                                 toolMorphFrames, morphType);
    if (frame == 0.0f && m_Model.GetAnimPlayMode(0) == g3d::FrameController::PLAY_MODE_ONETIME && speed != 0.0f &&
        (Func6E6268(m_Model.m_AnimIds[0])->flags2 & HumanAnimInfo::FLAG2_SWAY_FG_AT_START)) {
        SwayFgAtPosition(&m_MapPositionF, true);
    }
    return result;
}

// 0x00689720
void AcPlayer::BeginHammerFail(const PlayerState*)
{
    PlayAnim(HumanAnimName::HUMMER_SUKA_1, 0.0f, 0, 1.0f, 0, 2.0f, GetPlayerConst887C50(),
               GetPlayerConst887C50(), 15);
    PlaySe(SE_ACT_HAMMER_SWING, false);
    SwayFgAtPosition(&m_MapPositionF, true);
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::HUMMER_SUKA_1);
    const f32 frames = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    m_Unknown5AC[2] = static_cast<u16>(frames * 0.5f);
    m_ActionFlags.On(ACTION_FLAG_UNKNOWN_30);
}

// 0x006897F4
void AcPlayer::BeginCook2(const PlayerState*)
{
    PlayAnim(HumanAnimName::TUK_COOKING_2, 0.0f, 1, 1.0f, 0, 3.0f, 3.0f, 3.0f, 1);
}

// 0x00689838
void AcPlayer::BeginTransactionPass(const PlayerState*)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    u32 kind = m_State.GetActionData<ActionTransaction>()->kind;
    if (kind >= 4) {
        kind = 0;
    }
    PlayAnim(s_TransactionAnims[kind].pass1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_89);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_90);
}

// 0x006898D0
void AcPlayer::BeginPutAwayFail(const PlayerState*)
{
    const u8 message = m_State.GetActionData<ActionPutAwayFail>()->message;
    PlayPutAwayAnim();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_ActionStep = PUT_AWAY_FAIL_STEP_DONE;
    } else if (message == 0) {
        m_ActionStep = PUT_AWAY_FAIL_STEP_OPEN_MENU;
    } else {
        m_ActionStep = PUT_AWAY_FAIL_STEP_MESSAGE;
        Request(true, "SYS_Player", message, -1, -1, -1, -1, 0, SvFgName::s_Empty, 0, -1, -1, -1, -1);
    }
    if (m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
    }
}

// 0x006899B4
void AcPlayer::BeginChairSleepWait(const PlayerState*)
{
    f32 morph;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        morph = m_State.GetActionData<ActionFixed>()->Get();
    } else {
        morph = 16.0f;
    }
    PlayAnim(HumanAnimName::CHAIR_SLEEP_WAIT_1, 0.0f, 1, 1.0f, 0, morph, morph, morph, 1);
    m_Unknown5BA[3] = 1;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, true);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
    }
}

// 0x00689AB0
void AcPlayer::BeginChairSleep2(const PlayerState*)
{
    f32 morph;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        morph = m_State.GetActionData<ActionFixed>()->Get();
    } else {
        morph = 16.0f;
    }
    PlayAnim(HumanAnimName::CHAIR_SLEEP_WAIT_1, 0.0f, 1, 1.0f, 0, morph, morph, morph, 1);
    m_Unknown5BA[3] = 1;
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, true);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, true);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.chairDist = 0;
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
    }
}

// 0x00689BB4 (name is ours)
void AcPlayer::NotifyStartEmoticon(u8 emoticon, s32 npcNotify)
{
    if (BsNpcMgr::s_pInstance != NULL) {
        BsNpcMgr::s_pInstance->OnPlayerStartEmoticon(emoticon, npcNotify);
    }
}

// 0x00689BD0
void AcPlayer::ApplySvFtrBedSleep(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x00689BD4
void AcPlayer::ApplySvDiveEnd(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x00689BD8
void AcPlayer::ApplySvDoorExit(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x00689BDC
void AcPlayer::ApplySvMoveFtr(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x00689BE0
void AcPlayer::ApplySvFtrPull(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x00689BE4
void AcPlayer::ApplySvFtrPush(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x00689BE8
void AcPlayer::ApplySvNetSlip(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x00689BEC
void AcPlayer::ApplySvNetIdle(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x00689BF0
void AcPlayer::ApplySvNetWalk(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x00689BF4
void AcPlayer::ApplySvThrowInsectfish(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x00689BF8 (name is ours)
bool AcPlayer::StartHalloweenChange(const SvFgName* item, u8 slot, u8 isRest)
{
    PlayerState* state = GetScratchState();
    ActionHalloweenChange* data = state->GetActionData<ActionHalloweenChange>();
    memcpy(&data->item, item, sizeof(data->item));
    data->slot = slot;
    data->isRest = isRest;
    return DoAction(PlayerAction::HALLOWEEN_CHANGE, state, false);
}

// 0x00689C38 (name is ours)
bool AcPlayer::StartChangeOutfitIndoorThink(u8 mannequin, u8 unknown1)
{
    PlayerState* state = GetScratchState();
    ActionChangeOutfitIndoorThink* data = state->GetActionData<ActionChangeOutfitIndoorThink>();
    data->mannequin = mannequin;
    data->unknown1 = unknown1;
    return DoAction(PlayerAction::CHANGE_OUTFIT_INDOOR_THINK, state, false);
}

// 0x00689C6C (name is ours)
bool AcPlayer::StartTransactionReceive2(u8 kind)
{
    PlayerState* state = GetScratchState();
    state->GetActionData<ActionTransactionReceive2>()->kind = kind;
    return DoAction(PlayerAction::TRANSACTION_RECEIVE_2, state, false);
}

// 0x00689C98
void AcPlayer::UpdateHalloweenChange()
{
    if (m_Model.IsAnimFramePassed(18.0f, 0)) {
        m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
        ApplyAppearance();
        PutHalloweenChangeEffect();
    }
    if (m_Model.IsAnimFinished(0)) {
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
            if (m_State.GetActionData<ActionHalloweenChange>()->isRest) {
                StartRest(10.0f);
            } else {
                StartTalkAction();
            }
        } else {
            PlayWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
        }
    }
}

// 0x00689D58
void AcPlayer::UpdateTransactionReceive2()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    u32 kind = m_State.GetActionData<ActionTransactionReceive2>()->kind;
    if (kind >= 4) {
        kind = 0;
    }
    const TransactionAnims* anims = &s_TransactionAnims[kind];
    const s32 slot = m_Model.IsArmAnimPlaying();
    const u16 anim = m_Model.m_AnimIds[slot];
    ToolBank::CountDown(&m_Unknown5BA[3]);
    if (anims->receive2 == anim && m_Model.IsAnimFinished(slot)) {
        if (anims->receiveWait < HumanAnimName::COUNT) {
            PlayAnim(anims->receiveWait, 0.0f, 1, 1.0f, 0, 4.0f, 4.0f, 4.0f, 1);
        }
        m_ActionFlags.On(ACTION_FLAG_UNKNOWN_89);
    }
}

// 0x00689E5C
void AcPlayer::UpdateExitAutocamp()
{
    UpdateExitConnectionWalk();
}

// 0x00689E60
void AcPlayer::UpdateExitConnectionRun()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !IsUnknown976400Busy()) {
        if (m_Unknown5BA[5] == 0) {
            g_PlayerWork.flags.flags1 |= UnknownAAEAD4::FLAG1_UNKNOWN_3;
        }
        ToolBank::CountDown(&m_Unknown5BA[5]);
    }
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
    }
    UpdateExitConnectionWalk();
}

// 0x00689EFC
void AcPlayer::EndUseMedicine(PlayerAction::Name, PlayerState*)
{
    // (UpdateUseMedicine did not reach the change)
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        ApplyAppearance();
    }
}

// 0x00689F20
void AcPlayer::EndAnimationLoop(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00689F24
void AcPlayer::EndTransactionPutaway(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x00689F28
void AcPlayer::EndTransactionReceive1(PlayerAction::Name, PlayerState*)
{
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_89);
    StopMove();
}

// 0x00689F40
void AcPlayer::EndEnterAutocamp(PlayerAction::Name, PlayerState*)
{
    m_Model.SetBrightness(1.0f);
    m_Model.SetScale(1.0f);
    m_Brightness = 1.0f;
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
}

// 0x00689F88
void AcPlayer::BeginRodFishShow(const PlayerState*)
{
    PlayAnim(HumanAnimName::KAGU_HOLD_1, 0.0f, 0, 1.0f, 0, 4.0f, GetPlayerConst887C50(),
               GetPlayerConst887C50(), 15);
    {
        u16& frameCount = m_Unknown5AC[5];
        frameCount = 4;
    }
    {
        u16& frameCount = m_Unknown5AC[2];
        frameCount = 4;
    }
}

// 0x0068A010
void AcPlayer::ApplySvAxeBreak(netgame::PlayerNo player, const PlayerState*)
{
    // (the broken axe leaves the hand)
    SvPlayer* sv = SvGetNetPlayerEntry(player);
    if (sv != NULL) {
        sv->playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
    }
}

// 0x0068A038
void AcPlayer::ApplySvAxeReady(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006829D8 (name is ours)
const nn::math::VEC3* AcPlayer::GetCampingCarHonkPosition(u32 structure, f32* range)
{
    nn::math::VEC3 position;
    const nn::math::VEC3* carPosition = NULL;
    if (GetStructureUnitPosition(&position, structure)) {
        s32 x;
        s32 z;
        FdInfo::ToUnit(x, z, position);
        Actor* car = NULL;
        if (BsStrcMgr::s_InitState == BsStrcMgr::INIT_STATE_READY) {
            if (BsStrcMgr::s_pInstance == NULL) {
                return NULL;
            }
            car = BsStrcMgr::s_pInstance->FindStrcAt(x, z);
        }
        if (car == NULL) {
            return NULL;
        }
        // 0x009866DC (guard 0x0094EF0C)
        static nn::math::VEC3 s_CarPosition;
        s_CarPosition = car->m_Position;
        s_CarPosition.x -= FdInfo::UNIT_WORLD_SIZE_XF;
        s_CarPosition.z += FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
        carPosition = &s_CarPosition;
    }
    if (carPosition == NULL) {
        return NULL;
    }
    // 0x009866E8 (guard 0x0094EF10)
    static nn::math::VEC3 s_HonkPosition;
    s_HonkPosition = *carPosition;
    s_HonkPosition.x -= PLAYER_CONST_887868;
    s_HonkPosition.z += PLAYER_CONST_887868;
    if (range != NULL) {
        *range = PLAYER_CONST_88786C;
    }
    return &s_HonkPosition;
}

// 0x0068A03C
void AcPlayer::ApplySvAutocampHonk(netgame::PlayerNo, const PlayerState* state)
{
    // (a player honks the horn in a camping car: the camping car outside honks, its NPCs react and the own player near
    // it is shocked)
    Actor* car;
    const nn::math::VEC3* position;
    f32 range;
    if (state->stage == stage::NAME_CAMPING_CAR_A) {
        car = FindStrcOfStructure(STRUCTURE_CAMPING_CAR_1);
        position = GetCampingCarHonkPosition(STRUCTURE_CAMPING_CAR_1, &range);
    } else if (state->stage == stage::NAME_CAMPING_CAR_B) {
        car = FindStrcOfStructure(STRUCTURE_CAMPING_CAR_2);
        position = GetCampingCarHonkPosition(STRUCTURE_CAMPING_CAR_2, &range);
    } else {
        return;
    }
    if (car == NULL || position == NULL) {
        return;
    }
    Func1502E0();
    s32 unknown = 0;
    Func1502E8(&unknown);
    AcStrcCampingCar* campingCar = static_cast<AcStrcCampingCar*>(static_cast<DemoActor*>(car));
    if (campingCar->m_UtlFlags & AcStrcCampingCar::UTL_FLAG_INITIALIZED) {
        campingCar->StartHonk(state->GetActionData<ActionAutocampHonk>()->unknown4);
    }
    AcPlayer* own = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (own == NULL || own->oml::framework::Process::m_State == oml::framework::Process::STATE_CREATED) {
        return;
    }
    if (range > sqrtf(GetDistanceSquaredXZ(&own->m_Position, position))) {
        PlayerDoEmoticon(EMOTICON_SHOCKED, 1, 0, NULL, 0);
    }
}

// 0x0068A140
void AcPlayer::ApplySvNetCatchPutaway(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A144
void AcPlayer::ApplySvApproachDoor(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A148
void AcPlayer::ApplySvTalk(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A14C
void AcPlayer::ApplySvWaitNpc(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A150
void AcPlayer::ApplySvWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A154
void AcPlayer::ApplySvDive(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A158
void AcPlayer::ApplySvRoomEdit(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A15C
void AcPlayer::ApplySvFillHoleMain(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A160
void AcPlayer::ApplySvAtchPose(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A164
void AcPlayer::ApplySvThink(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A168
void AcPlayer::ApplySvNetSwing(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A16C
void AcPlayer::ApplySvPostOpen(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A170
void AcPlayer::ApplySvRodBegin(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A174
void AcPlayer::ApplySvScoopMiss(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A178
void AcPlayer::ApplySvDigHole(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A17C
void AcPlayer::ApplySvSwimSlow(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A180
void AcPlayer::ApplySvRaiseWateringCan(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A3BC
void AcPlayer::UpdateEnterDowntown()
{
    UpdateEnterConnectionWalk();
}

// 0x0068A3C0
void AcPlayer::EndHalloweenChange(PlayerAction::Name, PlayerState*)
{
    // (the change was not reached in UpdateHalloweenChange)
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        ApplyAppearance();
        PutHalloweenChangeEffect();
    }
}

// 0x0068A3F4
void AcPlayer::EndTransactionReceive2(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A3F8
void AcPlayer::EndDigItemEnd(PlayerAction::Name, PlayerState*)
{
    EndDigOutItemCommon();
}

// 0x0068A508
void AcPlayer::EndExitAutocamp(PlayerAction::Name, PlayerState*)
{
    EndAutoCampCamera();
    m_Model.SetBrightness(Func1AC174(&static_cast<const nn::math::VEC3&>(m_Position)));
    m_Model.SetScale(1.0f);
    m_Brightness = 1.0f;
}

// 0x0068A54C
void AcPlayer::EndExitConnectionRun(PlayerAction::Name, PlayerState*)
{
    EndAutoCampCamera();
    m_Model.SetBrightness(Func1AC174(&static_cast<const nn::math::VEC3&>(m_Position)));
    m_Model.SetScale(1.0f);
    m_Brightness = 1.0f;
}

// 0x0068A590
void AcPlayer::BeginPostClose2(const PlayerState*)
{
    BeginPostCloseCommon();
}

// 0x0068A648
void AcPlayer::BeginBoatSitPrepare(const PlayerState*)
{
    PlayNmlWaitAnim(4.0f);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        PlayerRequestBoatSeat();
    }
}

// 0x0068A678
void AcPlayer::BeginBoatSitting(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, true);
        m_State.chairDist = 0;
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, true);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
    }
    PlaySitWaitAnim(4.0f);
}

// 0x0068A71C
void AcPlayer::BeginPickUpShowOff2(const PlayerState*)
{
    ActionPickUpShowOff* data = m_State.GetActionData<ActionPickUpShowOff>();
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        data->angle = GetCameraAngleY().value >> 8;
    }
    nn::math::VEC3 position;
    data->position.GetPosition(&position);
    const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
    // (the last frame of the pick up animation: the item is shown at once)
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, HumanAnimName::PICKUP_GET_1);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    PlayAnim(HumanAnimName::PICKUP_GET_1, frameSize - 1.0f, 0, 1.0f, 0, 0.0f, 0.0f, 0.0f, 15);
    m_Rotation.y = angle;
    m_Position = position;
    m_Position.y = FdInfo::GetHeightOrBgHeight(m_Position, FIELD_NAME_CURRENT);
    Func65234C();
}

// 0x0068A808
void AcPlayer::ApplySvStingBee(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A80C
void AcPlayer::ApplySvCoffeeServe1(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A810
void AcPlayer::ApplySvChestOpen(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A814
void AcPlayer::ApplySvUnknown227(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A818
void AcPlayer::ApplySvDoorKnock(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A81C
void AcPlayer::ApplySvInterruption(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A820
void AcPlayer::ApplySvPickUpFtr(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A824
void AcPlayer::ApplySvFtrTurn(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A828
void AcPlayer::ApplySvNetCatch(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A82C
void AcPlayer::ApplySvTrainWalkBegin(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A830
void AcPlayer::ApplySvJankenHoi(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A834
void AcPlayer::ApplySvPostClose(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A838
void AcPlayer::ApplySvScoopFillHole(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A83C
void AcPlayer::ApplySvFortuneSeiza1(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068A840
void AcPlayer::ApplySvShakeTreeMain(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// (the inline form of FindStrcAtUnit; name is ours)
static inline Actor* FindStrcAtUnitInline(s32 x, s32 z)
{
    if (BsStrcMgr::s_InitState != BsStrcMgr::INIT_STATE_READY || BsStrcMgr::s_pInstance == NULL) {
        return NULL;
    }
    return BsStrcMgr::s_pInstance->FindStrcAt(x, z);
}

// 0x0068A854 (name is ours)
bool AcPlayer::TryStartStrcAction(bool isCheckOnly)
{
    if (m_Model.m_ToolArmFlags & HumanModel::ARM_FLAG_LEFT) {
        return false;
    }
    // 0x0094EED4 (guard 0x0094EED0)
    static const f32 s_StrcDistance = FdInfo::UNIT_WORLD_SIZE_HALF_XF + 4.0f;
    nn::math::VEC3 front;
    CalcPositionAtAngle(&front, &m_Position, m_Rotation.y, s_StrcDistance);
    front.y = FdInfo::GetHeight(front, FIELD_NAME_CURRENT);
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, front);
    AcStrc* strc = static_cast<AcStrc*>(FindStrcAtUnitInline(x, z));
    if (strc == NULL) {
        return false;
    }
    // the structure must also lie ahead of a point to the left or to the right of the player
    const f32 side = FdInfo::UNIT_WORLD_SIZE_HALF_XF * 0.7f;
    nn::math::VEC3 target;
    nn::math::VEC3 left;
    CalcPositionAtAngle(&left, &m_Position, math::Angle16::Make(m_Rotation.y.value + 0x4000), side);
    left.y = FdInfo::GetHeight(left, FIELD_NAME_CURRENT);
    nn::math::VEC3 leftFront;
    CalcPositionAtAngle(&leftFront, &left, m_Rotation.y, s_StrcDistance);
    leftFront.y = FdInfo::GetHeight(leftFront, FIELD_NAME_CURRENT);
    s32 sideX;
    s32 sideZ;
    FdInfo::ToUnit(sideX, sideZ, leftFront);
    if (FindStrcAtUnitInline(sideX, sideZ) == strc) {
        target = leftFront;
    } else {
        nn::math::VEC3 right;
        CalcPositionAtAngle(&right, &m_Position, math::Angle16::Make(m_Rotation.y.value - 0x4000), side);
        right.y = FdInfo::GetHeight(right, FIELD_NAME_CURRENT);
        nn::math::VEC3 rightFront;
        CalcPositionAtAngle(&rightFront, &right, m_Rotation.y, s_StrcDistance);
        rightFront.y = FdInfo::GetHeight(rightFront, FIELD_NAME_CURRENT);
        FdInfo::ToUnit(sideX, sideZ, rightFront);
        if (FindStrcAtUnitInline(sideX, sideZ) != strc) {
            return false;
        }
        target = rightFront;
    }
    if (strc->vf_0x88()) {
        s32 unitX;
        s32 unitZ;
        FdInfo::ToUnit(unitX, unitZ, front);
        // the rotation rounded to a quarter
        math::Angle16 angle;
        angle.value = static_cast<s16>((m_Rotation.y.value + 0x2000) & 0xC000);
        if (!isCheckOnly) {
            StartRodFishShow(&angle, unitX, unitZ);
        }
        return true;
    }
    if (strc->vf_0x90()) {
        // the face cutout: the player stands on the floor unit below the standee
        const math::Angle16 angle = {0};
        const u8 face = m_FaceCutoutFace % 5;
        s32 boardX;
        s32 boardZ;
        FdInfo::ToUnit(boardX, boardZ, front);
        if (m_MapPosition.x != boardX || m_MapPosition.z != boardZ - 1 ||
            FdInfo::GetAttribute(boardX, boardZ, FIELD_NAME_CURRENT) != FIELD_ATTRIBUTE_FLOOR_F8) {
            FdInfo::ToUnit(boardX, boardZ, target);
            if (m_MapPosition.x != boardX || m_MapPosition.z != boardZ - 1 ||
                FdInfo::GetAttribute(boardX, boardZ, FIELD_NAME_CURRENT) != FIELD_ATTRIBUTE_FLOOR_F8) {
                return false;
            }
        }
        nn::math::VEC3 position;
        FdInfo::ToCenterWorldWithUnitHeight(&position, m_MapPosition.x, m_MapPosition.z);
        if (!isCheckOnly) {
            StartSignboardWait(position, angle, face);
            m_FaceCutoutFace++;
        }
        return true;
    }
    if (!stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        return false;
    }
    if (Func1500B0(strc) != STRUCTURE_FIRE_PIT || BsStrcMgr::s_InitState != BsStrcMgr::INIT_STATE_READY ||
        BsStrcMgr::s_pInstance == NULL) {
        return false;
    }
    Actor* firePit = BsStrcMgr::s_pInstance->m_pFirePit;
    if (firePit == NULL || !Func1502F0(firePit)) {
        return false;
    }
    nn::math::VEC3 toFire;
    toFire.x = (firePit->m_Position.x + FdInfo::UNIT_WORLD_SIZE_HALF_XF) - m_Position.x;
    toFire.y = firePit->m_Position.y - m_Position.y;
    toFire.z = (firePit->m_Position.z - FdInfo::UNIT_WORLD_SIZE_HALF_ZF) - m_Position.z;
    ssys::ma::NormalizeIfPossible(&toFire);
    const math::Angle16 angle = math::Angle16::Atan2(toFire.x, toFire.z);
    u16 angleValue = angle.value;
    // a player from a town outside Japan, or the day: warming at the fire, else the dance
    bool isWarming = false;
    if (netgame::IsMultiPlayer()) {
        for (u32 i = 0; i < 4; i++) {
            const netgame::PlayerNo player = static_cast<netgame::PlayerNo>(i);
            if (!netgame::ExistsPlayer(player)) {
                continue;
            }
            SvPlayer* sv = SvGetNetPlayer(player);
            if (sv == NULL || !sv->playerInfo.IsValid()) {
                continue;
            }
            if (GetRegionIndexOf(sv->playerInfo.townData.region) != REGION_INDEX_JAPAN) {
                time::GetCurrentDate();
                isWarming = true;
                break;
            }
        }
    }
    if (!isWarming) {
        const s32 hour = time::GetCurrentDate()->hour;
        if (hour < 6 || hour > 18) {
            math::Angle16 quarter;
            quarter.value = GetQuarterOfAngle(&angleValue) << 14;
            StartAutocampDance(m_Position, &quarter);
            return true;
        }
    }
    if (GetItemParamKind(m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty
                                                                            : m_Model.GetToolItem()) ==
        item::PARAM_KIND_PARTY_POPPER) {
        return false;
    }
    const math::Angle16 warmAngle = {static_cast<u16>(angleValue)};
    StartAnimationLoop(HumanAnimName::NPC_WARMING_2, HumanAnimName::NPC_WARMING_1, 4, 1, &warmAngle, 1);
    return true;
}

// 0x0068AF64
void AcPlayer::UpdateBarberRestoreOutfit()
{
    m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
    ApplyAppearance();
    DoAction(PlayerAction::SIT_TALK, NULL, false);
}

// 0x0068AF98
void AcPlayer::UpdateUnknown12()
{
    // (after the credits: the own player waits for the end of the sub music)
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && audio::bgm::CheckSubEnd()) {
        StartIdleOrRetrieveTool(8.0f, false);
        demo::EndCredits();
    }
}

// 0x0068AFDC
void AcPlayer::EndEnterDowntown(PlayerAction::Name, PlayerState*)
{
    m_Model.SetBrightness(1.0f);
    m_Model.SetScale(1.0f);
    m_Brightness = 1.0f;
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
}

// 0x0068B024
void AcPlayer::BeginUseMedicine(const PlayerState*)
{
    ActionUseMedicine* data = m_State.GetActionData<ActionUseMedicine>();
    PlayAnim(HumanAnimName::MENU_CHANGE_1, 0.0f, 0, 1.0f, 0, 6.0f, GetPlayerConst887C50(),
               GetPlayerConst887C50(), 15);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        u8 endMode;
        if (demo::CheckOrder(demo::PLAYER_THINK, false)) {
            endMode = END_MODE_THINK;
        } else {
            endMode = IsRemoteOrInDemo() ? END_MODE_TALK : END_MODE_REST;
        }
        data->endMode = endMode;
        data->cameraAngle = static_cast<s16>(GetCameraAngleY().value) >> 8;
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_INDOOR)) {
        const math::Angle16 angle = {static_cast<u16>(data->cameraAngle << 8)};
        TurnYTo(angle, 0x1400);
    } else {
        const math::Angle16 angle = {0};
        TurnYTo(angle, 0x1400);
    }
    m_HasBeeSting = !data->isCured;
    ApplySvUseMedicine(static_cast<netgame::PlayerNo>(m_PlayerNo), &m_State);
}

// 0x0068B178
void AcPlayer::BeginAnimationLoop(const PlayerState*)
{
    const ActionAnimationLoop* data = m_State.GetActionData<ActionAnimationLoop>();
    PlayAnim(data->anim, 0.0f, 0, 1.0f, 0, 6.0f, 6.0f, 6.0f, 15);
    m_AnimationLoops = 0;
}

// 0x0068B1E0
void AcPlayer::BeginTransactionPutaway(const PlayerState*)
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    u32 kind = m_State.GetActionData<ActionTransactionPutaway>()->kind;
    if (kind >= 4) {
        kind = 0;
    }
    PlayAnim(s_TransactionAnims[kind].putaway, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
               GetPlayerConst887C50(), GetPlayerConst887C50(), 15);
    m_Model.PlayToolAnim(m_Outfit.GetHeldItem(), false, false, 0.0f, true, true, true);
}

// 0x0068B2AC
void AcPlayer::BeginTransactionReceive1(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        {
            u16& frameCount = m_Unknown5BA[3];
            frameCount = 60;
        }
        m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_89);
    }
}

// 0x0068B2E0
void AcPlayer::BeginEnterAutocamp(const PlayerState* state)
{
    BeginEnterConnectionWalk(state);
}

// 0x0068B388
void AcPlayer::ApplySvAxeHit(netgame::PlayerNo player, const PlayerState* state)
{
    const ActionAxeHit* data = state->GetActionData<ActionAxeHit>();
    SvPlayer* sv = SvGetNetPlayer(player);
    if (sv != NULL) {
        const SvFgNameWord item(&data->item);
        sv->playerAppearance.playerOutfit.heldItem = item;
    }
}

// 0x0068B3C4
void AcPlayer::ApplySvAxeBounce(netgame::PlayerNo player, const PlayerState* state)
{
    const ActionAxeBounce* data = state->GetActionData<ActionAxeBounce>();
    const SvFgNameWord item(&data->item);
    if (!item.IsEmpty()) {
        SvPlayer* sv = SvGetNetPlayer(player);
        if (sv != NULL) {
            sv->playerAppearance.playerOutfit.heldItem = item;
        }
    }
}

// 0x0068B418
void AcPlayer::ApplySvFtrBedLiedownPrepare(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068B41C
void AcPlayer::ApplySvCoffeeServe2(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068B420
void AcPlayer::ApplySvBirthdayBlowout(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068B424
void AcPlayer::ApplySvChangeTool(netgame::PlayerNo player, const PlayerState* state)
{
    const ActionChangeTool* data = state->GetActionData<ActionChangeTool>();
    SvPlayer* sv = SvGetNetPlayer(player);
    if (sv != NULL) {
        SvFgNameWord item(&data->item);
        sv->playerAppearance.playerOutfit.heldItem = item;
    }
}

// 0x0068B460
void AcPlayer::ApplySvChestClose(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068B464
void AcPlayer::ApplySvEatEventItem(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068B468
void AcPlayer::ApplySvUnknown26(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068B46C
void AcPlayer::ApplySvHandtoolEat(netgame::PlayerNo player, const PlayerState*)
{
    // (the eaten item leaves the hand)
    SvPlayer* sv = SvGetNetPlayerEntry(player);
    if (sv != NULL) {
        sv->playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
    }
}

// 0x0068B494
void AcPlayer::ApplySvPickUpWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068B498
void AcPlayer::ApplySvExitHole(netgame::PlayerNo, const PlayerState* state)
{
    // (the hole the player climbs out of is filled)
    nn::math::VEC3 position;
    state->position.GetPosition(&position);
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, position);
    fgobj::FillHole(x, z, static_cast<stage::Name>(state->stage));
    stage::GetCurrent(); // (the result is not used)
}

// 0x0068B4DC
void AcPlayer::ApplySvRodCaught(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068B4E0
void AcPlayer::ApplySvRodCatchFall(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068B4E4
void AcPlayer::ApplySvRodOut(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068B4E8
void AcPlayer::ApplySvRodWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068B4EC
void AcPlayer::ApplySvScoopReady(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068B4F0
void AcPlayer::ApplySvBeans(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068B4F4 (name is ours)
bool AcPlayer::StartPutAway(const SvFgName* item, u8 isPutIntoPockets, u8 next, u16 anim, u8 mode,
                            const nn::math::VEC3* position)
{
    PlayerState* state = GetScratchState();
    ActionPutAway* data = state->GetActionData<ActionPutAway>();
    memcpy(&data->item, item, sizeof(data->item));
    data->anim = anim;
    data->next = next;
    data->isPutIntoPockets = isPutIntoPockets;
    data->mode = mode;
    data->position.x = static_cast<s16>(position->x * 4.0f);
    data->position.z = static_cast<s16>(position->z * 4.0f);
    return DoAction(PlayerAction::PUT_AWAY, state, false);
}

// 0x0068B588
void AcPlayer::UpdateFtrChairSitdownAsk()
{
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || !CanRequest()) {
        return;
    }
    const ActionFtrChairSitdownAsk* data = m_State.GetActionData<ActionFtrChairSitdownAsk>();
    switch (m_Choice) {
    case 0: {
        const u8 isStrc = data->isStrc != 0;
        u32 side = data->side;
        if (side >= 3) {
            side = 0;
        }
        const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
        nn::math::VEC3 position;
        data->position.GetPosition(&position);
        StartFtrChairSitdown(&position, angle, side, isStrc);
        break;
    }
    case 1:
        // (no: the player stands up again)
        ftr::ReleaseSeat2(this);
        StartIdleOrRetrieveTool(8.0f, false);
        break;
    default: {
        const u8 isStrc = data->isStrc != 0;
        u32 side = data->side;
        if (side >= 3) {
            side = 0;
        }
        const math::Angle16 angle = {static_cast<u16>(data->angle << 8)};
        nn::math::VEC3 position;
        data->position.GetPosition(&position);
        StartFtrChairSitdown(&position, angle, side, isStrc);
        break;
    }
    }
    m_Choice = -1;
}

// 0x0068B6B0
void AcPlayer::UpdatePutAway()
{
    const ActionPutAway* data = m_State.GetActionData<ActionPutAway>();
    nn::math::VEC3 position;
    data->position.GetPositionOnSurface(&position);
    const s32 slot = m_Model.IsArmAnimPlaying();
    SvFgNameWord item(&data->item);
    const u16 anim = data->anim;
    const HumanAnimEntry* entry = Func770970(&g_HumanAnimTable, anim);
    const f32 frameSize = entry->anim0.IsValid() ? entry->anim0.GetFrameSize() : 0.0f;
    const u8 lastFrame = static_cast<u32>(frameSize - 1.0f);
    const u8 mode = data->mode;
    // (insects, fish, amulets and SMP items are not moved by the offset of the hand)
    const nn::math::VEC3* offset;
    if (item.IsInsectOrFish() || item.GetKind() == item::KIND_AMULET || item.GetKind() == item::KIND_SMP) {
        offset = static_cast<const nn::math::VEC3*>(&VEC3_ZERO);
    } else {
        offset = GetHandItemOffset();
    }
    ItemMoveFrames frames;
    frames.moveBegin = 0;
    frames.moveEnd = 0;
    frames.scaleTo = lastFrame >> 4;
    frames.scaleFrom = lastFrame >> 1;
    const u8 isModeChoice = mode == 0 || mode == 1;
    nn::math::VEC3 itemPosition; // (not read: no moving frames)
    MoveItemToHand(&itemPosition, item, &frames, m_Model.GetAnimFrame(slot), GetShowItemOffset(), offset, isModeChoice);
    // the sound of the item going into the pockets
    switch (anim) {
    case HumanAnimName::SWIM_PUTAWAY_1:
        if (m_Model.IsAnimFramePassed(9.0f, slot)) {
            PlaySe(SE_ACT_SEA_PUT_IN, false);
        }
        break;
    case HumanAnimName::NET_PUTAWAY_1:
        if (m_Model.IsAnimFramePassed(9.0f, slot)) {
            PlaySe(SE_ACT_ITEM_CMN_PUT_IN, false);
        }
        break;
    case HumanAnimName::POLE_PUTAWAY_1:
        if (m_Model.IsAnimFramePassed(10.0f, slot)) {
            PlaySe(SE_ACT_ITEM_CMN_PUT_IN, false);
        }
        break;
    case HumanAnimName::SCOOP_PUTAWAY_1:
        if (m_Model.IsAnimFramePassed(10.0f, slot)) {
            PlaySe(SE_ACT_ITEM_CMN_PUT_IN, false);
        }
        break;
    case HumanAnimName::MENU_PUTAWAY_1:
        if (m_Model.IsAnimFramePassed(10.0f, slot)) {
            PlaySe(SE_ACT_ITEM_CMN_PUT_IN, false);
        }
        break;
    case HumanAnimName::PICKUP_GET_2:
        if (m_Model.IsAnimFramePassed(9.0f, slot)) {
            PlaySe(SE_ACT_ITEM_CMN_PUT_IN, false);
        }
        break;
    default:
        if (m_Model.IsAnimFramePassed(9.0f, slot)) {
            PlaySe(SE_ACT_ITEM_CMN_PUT_IN, false);
        }
        break;
    }
    if (!m_Model.IsAnimFinished(slot)) {
        return;
    }
    m_ActionFlags.Clear(ACTION_FLAG_NEED_PROCESS);
    if (data->isPutIntoPockets) {
        SvFgNameWord pocketItem(&data->item);
        PutIntoPockets(&pocketItem, static_cast<netgame::PlayerNo>(m_PlayerNo));
    }
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        switch (data->next) {
        case ActionPutAway::NEXT_FAIL: {
            PlayerState* state = GetScratchState();
            ActionPutAwayFail* fail = state->GetActionData<ActionPutAwayFail>();
            fail->message = 0;
            memcpy(&fail->item, &item, sizeof(fail->item));
            fail->mode = mode;
            fail->position.x = static_cast<s16>(position.x * 4.0f);
            fail->position.z = static_cast<s16>(position.z * 4.0f);
            DoAction(PlayerAction::PUT_AWAY_FAIL, state, false);
            break;
        }
        case ActionPutAway::NEXT_SWIM:
            DoAction(PlayerAction::SWIM_SLOW, NULL, false);
            break;
        case ActionPutAway::NEXT_THINK: {
            PlayerState* state = GetScratchState();
            state->GetActionData<ActionFixed>()->Set(8.0f);
            DoAction(PlayerAction::THINK, state, false);
            break;
        }
        default:
            StartIdleOrRetrieveTool(8.0f, false);
            break;
        }
    } else {
        switch (data->next) {
        case ActionPutAway::NEXT_FAIL:
            PlayPutAwayAnim();
            break;
        case ActionPutAway::NEXT_SWIM:
            PlayAnim(HumanAnimName::SWIM_WAIT_1, 0.0f, 1, 1.0f, 0, 16.0f, 16.0f, 16.0f, 1);
            break;
        case ActionPutAway::NEXT_THINK:
            PlayMenuThinkAnim(8.0f);
            break;
        default:
            PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
            break;
        }
    }
}

// 0x0068BBB0
void AcPlayer::UpdateUnknown8()
{
    UpdateIdle();
}

// 0x0068BBB4
void AcPlayer::EndBarberRestoreOutfit(PlayerAction::Name, PlayerState*)
{
    // (UpdateBarberRestoreOutfit was not reached)
    if (TestAndClearFlag(m_ActionFlags, ACTION_FLAG_NEED_PROCESS)) {
        ApplyAppearance();
    }
    ApplyBarberRestoreToSave(static_cast<netgame::PlayerNo>(m_PlayerNo),
                             m_State.GetActionData<ActionBarberRestoreOutfit>());
}

// 0x0068BC4C
void AcPlayer::EndUnknown12(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BC50
void AcPlayer::BeginHalloweenChange(const PlayerState*)
{
    PlayAnim(HumanAnimName::HALLOWEEN_CHANGE_1, 0.0f, 0, 1.0f, 0, 4.0f, 4.0f, 4.0f, 15);
    ApplyHalloweenToSave(static_cast<netgame::PlayerNo>(m_PlayerNo), m_State.GetActionData<ActionHalloweenChange>());
    SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player != NULL) {
        const SvPlayerOutfit& outfit = player->playerAppearance.playerOutfit;
        m_Outfit = outfit;
    }
    PlaySe(SE_ACT_HALLOWEEN_TRICK, true);
}

// 0x0068BE2C
void AcPlayer::BeginTransactionReceive2(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        u32 kind = m_State.GetActionData<ActionTransactionReceive2>()->kind;
        if (kind >= 4) {
            kind = 0;
        }
        PlayAnim(s_TransactionAnims[kind].receive2, 0.0f, 0, 1.0f, 0, 4.0f, 4.0f, 4.0f, 15);
        m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_89);
    }
}

// 0x0068BEA8
void AcPlayer::BeginExitAutocamp(const PlayerState* state)
{
    BeginExitConnectionWalk(state);
}

// 0x0068BEAC
void AcPlayer::BeginExitConnectionRun(const PlayerState* state)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        {
            u16& frameCount = m_Unknown5BA[5];
            frameCount = PLAYER_CONST_887C40;
        }
    }
    BeginExitConnectionWalk(state);
}

// 0x0068BEDC (name is ours)
void AcPlayer::CountSeaCreatureCatch(const SvFgName& item, bool)
{
    BsTimeBelWindow::AddCount1();
    if (IsCurrentTour(isfactory::TOUR_TYPE_DIVING, TourData::TOUR_ANY)) {
        TourResult* result = TourResult::s_pInstance;
        if (result != NULL) {
            result->ChangeScore(netgame::GetMyPlayerNo(), 1, item);
            result->ReportTourItem(&item);
        }
    } else if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_53)) {
        Func1502F8();
    }
}

// 0x0068BF58
void AcPlayer::ApplySvAxeDestroySnowball(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF5C
void AcPlayer::ApplySvFtrBedStandupPrepare(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF60
void AcPlayer::ApplySvFtrBedTurn(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF64
void AcPlayer::ApplySvBlowBubble(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF68
void AcPlayer::ApplySvLieTalk(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF6C
void AcPlayer::ApplySvDoorExitWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF70
void AcPlayer::ApplySvRoomEditEnd(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF74
void AcPlayer::ApplySvFaint(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF78
void AcPlayer::ApplySvFtrHoldWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF7C
void AcPlayer::ApplySvJankenPose(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF80
void AcPlayer::ApplySvJump(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF84
void AcPlayer::ApplySvUnknown228(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF88
void AcPlayer::ApplySvFallInHole(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF8C
void AcPlayer::ApplySvPutawayHeldItemTalk(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF90
void AcPlayer::ApplySvPutawayHeldItem(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF94
void AcPlayer::ApplySvTransactionMail(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF98
void AcPlayer::ApplySvScoopCancel(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BF9C
void AcPlayer::ApplySvChairSitTurn(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BFA0
void AcPlayer::ApplySvSleep(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BFA4
void AcPlayer::ApplySvExitConnectionWalk(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068BFF4
void AcPlayer::UpdateToolPutawayFull()
{
    ActionToolPutawayFull* data = m_State.GetActionData<ActionToolPutawayFull>();
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        TurnToward(NULL);
        ChasePosition(NULL, 0.2f);
        if (IsRemoteActionDone()) {
            return;
        }
    }
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && !m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS)) {
        return;
    }
    switch (data->phase) {
    case ActionToolPutawayFull::PHASE_PUT_AWAY: {
        PlayAnim(HumanAnimName::TOOL_PUTAWAY_1, 0.0f, 0, 1.0f, 0, GetPlayerConst887C4C(),
                   GetPlayerConst887C50(), GetPlayerConst887C50(), 1);
        const f32 frame = m_Model.GetAnimFrame(0);
        SetToolScale(frame >= 9.0f ? 0.0f : 1.0f - (frame + 1.0f) * (1.0f / 9.0f));
        if (m_Model.IsAnimFramePassed(9.0f, 0)) {
            PlaySe(SE_ACT_ITEM_CMN_PUT_IN, false);
        }
        if (m_Model.GetAnimFrame(0) > 17.0f) {
            PlayAnim(HumanAnimName::PUTAWAY_WAIT_1, 0.0f, 1, 1.0f, 0, GetPlayerConst887C4C(),
                       GetPlayerConst887C50(), GetPlayerConst887C50(), 1);
            if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
                Request(true, "SYS_Player", SYS_PLAYER_POCKETS_FULL_TOOL, -1, -1, -1, -1, 0, SvFgName::s_Empty, 0, -1, -1, -1,
                        -1);
                data->phase = ActionToolPutawayFull::PHASE_MESSAGE;
            }
        }
        break;
    }
    case ActionToolPutawayFull::PHASE_MESSAGE:
        SetToolScale(0.0f);
        PlayAnim(HumanAnimName::PUTAWAY_WAIT_1, 0.0f, 1, 1.0f, 0, GetPlayerConst887C4C(),
                   GetPlayerConst887C50(), GetPlayerConst887C50(), 1);
        if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && CanRequest()) {
            data->phase = ActionToolPutawayFull::PHASE_TAKE_OUT;
        }
        break;
    case ActionToolPutawayFull::PHASE_TAKE_OUT: {
        if (m_Model.m_AnimIds[0] != HumanAnimName::NML_WAIT_1) {
            PlayNmlWaitAnim(9.0f);
            m_ActionFlags.On(ACTION_FLAG_UNKNOWN_3);
            m_Unknown5BA[3] = 9;
            m_Model.PlayToolAnim(GetHeldItem(), false, true, 9.0f, false, false, false);
            PlaySe(SE_ACT_ITEM_CMN_PUT_OUT, false);
        }
        if (m_Unknown5BA[3] == 0) {
            SetToolScale(1.0f);
            DoAction(PlayerAction::IDLE, NULL, false);
            return;
        }
        const f32 total = static_cast<f32>(PLAYER_CONST_887C08);
        f32 rest = static_cast<f32>(m_Unknown5BA[3]) - static_cast<f32>(PLAYER_CONST_887C04);
        if (rest > total) {
            rest = total;
        }
        f32 scale = (total - rest) / total;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        SetToolScale(scale);
        ToolBank::CountDown(&m_Unknown5BA[3]);
        break;
    }
    default:
        break;
    }
}

// 0x0068C3DC
void AcPlayer::UpdateCeremonyComplete()
{
    TurnTo(0, 5, 0x2800, 0x200);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && CanRequest()) {
        StartIdleOrRetrieveTool(8.0f, false);
    }
}

// 0x0068C43C
void AcPlayer::EndFtrChairSitdownAsk(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && BsDemoCancelMgr::s_pInstance != NULL) {
        BsDemoCancelMgr::s_pInstance->Reset();
    }
}

// 0x0068C468
void AcPlayer::EndPutAway(PlayerAction::Name, PlayerState*)
{
    // (the end of the animation was not reached)
    if (m_ActionFlags.Test(ACTION_FLAG_NEED_PROCESS) && m_State.GetActionData<ActionPutAway>()->isPutIntoPockets) {
        SvFgName item;
        item.SetWord(m_State.GetActionData<ActionPutAway>()->item);
        PutIntoPockets(&item, static_cast<netgame::PlayerNo>(m_PlayerNo));
    }
    m_ActionFlags.Clear(ACTION_FLAG_WALK_DONE);
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_53);
}

// 0x0068C4F8
void AcPlayer::EndUnknown8(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        HideItemName();
        {
            u16& frameCount = m_Unknown5B8;
            frameCount = 300;
        }
    }
}

// 0x0068C52C
void AcPlayer::BeginEnterDowntown(const PlayerState* state)
{
    BeginEnterConnectionWalk(state);
}

// 0x0068C530 (name is ours)
void AcPlayer::BeanCallbackAutoCamp(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl)
{
    BeanHit(emitter, ptcl, PLAYER_CONST_887878, PLAYER_CONST_88787C);
}

// 0x0068C54C
void AcPlayer::ApplySvAxeWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C550
void AcPlayer::ApplySvBlowDandelion2(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C554
void AcPlayer::ApplySvFtrChairSitdown(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C558
void AcPlayer::ApplySvFtrChairStandup(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C55C
void AcPlayer::ApplySvChangeOutfit(netgame::PlayerNo player, const PlayerState* state)
{
    const ActionChangeOutfit* data = state->GetActionData<ActionChangeOutfit>();
    SvPlayer* svPlayer = SvGetNetPlayer(player);
    if (svPlayer == NULL) {
        return;
    }
    SvPlayerOutfit* outfit = &svPlayer->playerAppearance.playerOutfit;
    const u32 num = data->itemNum;
    for (u32 i = 0; i < num; i++) {
        SvFgName item;
        // (the packed item is copied as a word)
        memcpy(static_cast<void*>(&item), &data->items[i].item, sizeof(item));
        switch (data->items[i].slot) {
        case SvPlayerOutfit::SLOT_HAT:
            outfit->hat = item;
            break;
        case SvPlayerOutfit::SLOT_ACCESSORY:
            outfit->accessory = item;
            break;
        case SvPlayerOutfit::SLOT_TOP_WEAR:
            outfit->SetTopWear(item);
            break;
        case SvPlayerOutfit::SLOT_UNDER_TOP_WEAR:
            outfit->underTopWear = item;
            break;
        case SvPlayerOutfit::SLOT_BOTTOM_WEAR:
            outfit->bottomWear = item;
            break;
        case SvPlayerOutfit::SLOT_SOCKS:
            outfit->socks = item;
            break;
        case SvPlayerOutfit::SLOT_SHOES:
            outfit->shoes = item;
            break;
        case SvPlayerOutfit::SLOT_HELD_ITEM:
            outfit->heldItem = item;
            break;
        }
    }
}

// 0x0068C668
void AcPlayer::ApplySvSwimTalk(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C66C
void AcPlayer::ApplySvGoSwim(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C670
void AcPlayer::ApplySvFtrPullBegin(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C674
void AcPlayer::ApplySvFtrPushBegin(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C678
void AcPlayer::ApplySvDrink(netgame::PlayerNo player, const PlayerState* state)
{
    SvPlayer* svPlayer = SvGetNetPlayer(player);
    if (svPlayer == NULL) {
        return;
    }
    SvPlayerOutfit* outfit = &svPlayer->playerAppearance.playerOutfit;
    if (state->GetActionData<ActionDrink>()->isLast) {
        // the drink is used up
        outfit->heldItem = SvFgName::s_Empty;
        return;
    }
    SvFgName item(*outfit->GetHeldItem());
    if (GetItemParamKind(&item) == item::PARAM_KIND_DRINK) {
        item.AddDrinkSip();
        outfit->heldItem = item;
    }
}

// 0x0068C6FC
void AcPlayer::ApplySvJellyStingEnd(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C700
void AcPlayer::ApplySvLeaveWater(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C704
void AcPlayer::ApplySvMegaphoneFail(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C708
void AcPlayer::ApplySvSlingshotEnd(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C70C
void AcPlayer::ApplySvSlingshotShoot(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C710
void AcPlayer::ApplySvBeginFallInHole(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C714
void AcPlayer::ApplySvPullMain(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C718
void AcPlayer::ApplySvScoopHit(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C71C
void AcPlayer::ApplySvTrainWalkContinue(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C720
void AcPlayer::ApplySvFgSitdown(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C724
void AcPlayer::ApplySvFgStandup(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C728
void AcPlayer::ApplySvEnterConnectionWalk(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C72C
void AcPlayer::ApplySvStarPray(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C730
void AcPlayer::EndToolPutawayFull(PlayerAction::Name, PlayerState*)
{
    SetToolScale(1.0f);
}

// 0x0068C73C
void AcPlayer::EndCeremonyComplete(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C740
void AcPlayer::BeginBarberRestoreOutfit(const PlayerState*)
{
    const ActionBarberRestoreOutfit* data = m_State.GetActionData<ActionBarberRestoreOutfit>();
    const SvFgNameWord hat(&data->hat);
    const SvFgNameWord accessory(&data->accessory);
    m_Outfit.hat = hat;
    m_Outfit.accessory = accessory;
    SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player != NULL) {
        m_HairStyle = GetValidHairStyle(&player->playerAppearance);
    }
    if (hat.IsEmpty() && accessory.IsEmpty()) {
        PlaySe(SE_ACT_BARBER_GOODS_OFF, false);
    } else {
        PlaySe(SE_ACT_BARBER_GOODS_ON, false);
    }
}

// 0x0068C824
void AcPlayer::BeginUnknown12(const PlayerState*)
{
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_15);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        StopMove();
        PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
        audio::bgm::EndSub();
    }
}

// 0x0068C87C
void AcPlayer::ApplySvBlowDandelion1(netgame::PlayerNo player, const PlayerState*)
{
    // (the dandelion puffs leave the hand)
    SvPlayer* sv = SvGetNetPlayerEntry(player);
    if (sv != NULL) {
        sv->playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
    }
}

// 0x0068C8A4
void AcPlayer::ApplySvAutocampDance(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C8A8
void AcPlayer::ApplySvChestWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C8AC
void AcPlayer::ApplySvSitTalk(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C8B0
void AcPlayer::ApplySvFillHoleWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C8B4
void AcPlayer::ApplySvSignboardWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C8B8
void AcPlayer::ApplySvCrackerSetoff(netgame::PlayerNo player, const PlayerState*)
{
    // (the party popper is used up)
    SvPlayer* sv = SvGetNetPlayerEntry(player);
    if (sv != NULL) {
        sv->playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
    }
}

// 0x0068C8E0
void AcPlayer::ApplySvStingMosquito(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C8E4
void AcPlayer::ApplySvSlingshotBegin(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C8E8
void AcPlayer::ApplySvPickUpShowOff(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C8EC
void AcPlayer::ApplySvRodCatch(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C8F0
void AcPlayer::ApplySvBuryItem(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C8F4
void AcPlayer::ApplySvScoopDestroySnowball(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C8F8
void AcPlayer::ApplySvFortuneSeizaWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C8FC
void AcPlayer::ApplySvRoomEditBegin(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C900
void AcPlayer::ApplySvSitStump(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068C904
void AcPlayer::BeginFtrChairSitdownAsk(const PlayerState*)
{
    PlayNmlWaitAnim(4.0f);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        Request(true, "SYS_Player", m_State.GetActionData<ActionFtrChairSitdownAsk>()->message, -1, -1, -1, -1, 0,
                SvFgName::s_Empty, 0, -1, -1, -1, -1);
    }
}

// 0x0068C9A4
void AcPlayer::BeginPutAway(const PlayerState*)
{
    const u16 anim = m_State.GetActionData<ActionPutAway>()->anim;
    const bool isSwimming = m_State.flags.Test(PlayerState::FLAG_SWIMMING);
    const f32 morphFrames = isSwimming ? 3.0f : 6.0f;
    if (isSwimming) {
        // (the body keeps swimming, the arms put away)
        if (m_Model.GetAnimPlayMode(0) == 1) {
            PlayAnim(HumanAnimName::SWIM_GET_WAIT_1, m_Model.GetAnimFrame(0), 1, 1.0f, 0, 2.0f,
                       GetPlayerConst887C50(), GetPlayerConst887C50(), 1);
        } else {
            PlayAnim(HumanAnimName::SWIM_GET_WAIT_1, 0.0f, 1, 1.0f, 0, 7.0f, GetPlayerConst887C50(),
                       GetPlayerConst887C50(), 1);
        }
    }
    PlayAnim(anim, 0.0f, 0, 1.0f, 0, morphFrames, GetPlayerConst887C50(),
               GetPlayerConst887C50(), 15);
    if (m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        m_ActionFlags.On(ACTION_FLAG_WALK_DONE);
    }
}

// 0x0068CB20
void AcPlayer::BeginUnknown8(const PlayerState* state)
{
    BeginIdle(state);
}

// 0x0068CB24
void AcPlayer::ApplySvEmoticon(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CB28
void AcPlayer::ApplySvDiveCatch(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CB2C
void AcPlayer::ApplySvJellyStingBegin(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CB30
void AcPlayer::ApplySvUseMegaphone(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CB34
void AcPlayer::ApplySvUmbrellaRotate(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CB38
void AcPlayer::ApplySvScoopWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CB3C
void AcPlayer::ApplySvFireSetoff(netgame::PlayerNo player, const PlayerState*)
{
    // (the firework is used up)
    SvPlayer* sv = SvGetNetPlayerEntry(player);
    if (sv != NULL) {
        sv->playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
    }
}

// 0x0068CB64
void AcPlayer::ApplySvEnterConnectionStair(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CB68
void AcPlayer::ApplySvShakeTreeWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CB6C
void AcPlayer::ApplySvCeremonyTreeHold(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CB70
void AcPlayer::UpdateBuryAsk()
{
    // the choice of SYS_PLAYER_BURY_ASK: 0 bury it, else keep it
    if (!m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) || !CanRequest()) {
        return;
    }
    const s32 choice = m_Choice;
    if (!CanRequest() || choice == -1) {
        return;
    }
    if (choice != 0) {
        CancelPendingPlaceRequest();
        StartRest(8.0f);
    } else {
        FinishPendingPlaceRequest();
    }
    m_Choice = -1;
}

// 0x0068CBF0
void AcPlayer::BeginToolPutawayFull(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.GetActionData<ActionToolPutawayFull>()->phase = ActionToolPutawayFull::PHASE_PUT_AWAY;
    }
}

// 0x0068CC10
void AcPlayer::BeginCeremonyComplete(const PlayerState*)
{
    PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        Request(true, "SYS_Player", SYS_PLAYER_CAN_NOW_SAVE_AND_QUIT, -1, -1, -1, -1, 0, SvFgName::s_Empty, 0, -1, -1,
                -1, -1);
    }
}

// 0x0068CCBC
void AcPlayer::ApplySvFtrBedFail(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCC0
void AcPlayer::ApplySvFaintWake(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCC4
void AcPlayer::ApplySvGoSwimFail(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCC8
void AcPlayer::ApplySvAnimation(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCCC
void AcPlayer::ApplySvInHole(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCD0
void AcPlayer::ApplySvCeremonyTreePut(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCD4
void AcPlayer::ApplySvCook(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCD8
void AcPlayer::ApplySvUmbrellaOpen(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCDC
void AcPlayer::ApplySvUmbrellaPutaway(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCE0
void AcPlayer::ApplySvUnknown2(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCE4
void AcPlayer::ApplySvDigOutItem(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCE8
void AcPlayer::ApplySvExitConnectionStairUp(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCEC
void AcPlayer::ApplySvSwimSleep(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCF0
void AcPlayer::ApplySvRecover(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCF4
void AcPlayer::ApplySvUnknown11(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCF8
void AcPlayer::ApplySvGreet(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CCFC
void AcPlayer::ApplySvGreet2(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD00
void AcPlayer::EndBuryAsk(PlayerAction::Name, PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD04
void AcPlayer::ApplySvFtrBedTurnPrepare(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD08
void AcPlayer::ApplySvFtrChairSitting(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD0C
void AcPlayer::ApplySvFtrChairSitFail(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD10
void AcPlayer::ApplySvBoatSitDown(netgame::PlayerNo player, const PlayerState* state)
{
    PlayerGetBoatSeats()->Set(player, state->GetActionData<ActionBoatSitDown>()->seat);
}

// 0x0068CD30
void AcPlayer::ApplySvHandtoolBlow(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD34
void AcPlayer::ApplySvResetCenterVoiceRecognitionInit(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD38
void AcPlayer::ApplySvFgSitting(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD3C
void AcPlayer::ApplySvFgStandupFail(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD40
void AcPlayer::ApplySvUnknown7(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD44
void AcPlayer::UpdateSitBoat()
{
    UpdateBoatSitting();
}

// 0x0068CD48
void AcPlayer::ApplySvFtrChairSitdownPrepare(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD4C
void AcPlayer::ApplySvFtrChairStandupWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD50
void AcPlayer::ApplySvUnknown5(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD54
void AcPlayer::ApplySvDoorExitBegin(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD58
void AcPlayer::ApplySvFtrSwitchHigh(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD5C
void AcPlayer::ApplySvAnnouncement(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD60
void AcPlayer::ApplySvMessage(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD64
void AcPlayer::ApplySvJellySting(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD68
void AcPlayer::ApplySvBoatGetUp(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD6C
void AcPlayer::ApplySvHammerSwing(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD70
void AcPlayer::ApplySvRodFail(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD74
void AcPlayer::ApplySvExitConnectionStairDown(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD78
void AcPlayer::ApplySvFgSitdownPrepare(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD7C
void AcPlayer::ApplySvFgStandupWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD80
void AcPlayer::ApplySvSuperMushroom(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CD84
void AcPlayer::EndBoatGetUpPrepare(PlayerAction::Name, PlayerState*)
{
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_50);
}

// 0x0068CD9C
void AcPlayer::EndSitBoat(PlayerAction::Name, PlayerState*)
{
    m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_50);
}

// 0x0068CDB4
void AcPlayer::BeginBuryAsk(const PlayerState*)
{
    PlayNmlWaitAnim(static_cast<f32>(PLAYER_CONST_887C4C));
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // (the item in the first pocket; an apple without pockets)
        SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_APPLE));
        SvPlayerInventory* inventory = GetInventoryOf(static_cast<netgame::PlayerNo>(m_PlayerNo));
        if (inventory != NULL) {
            item = *inventory->GetItem(0);
        }
        Request(true, "SYS_Player", SYS_PLAYER_BURY_ASK, -1, -1, -1, -1, 0, item, 0, -1, -1, -1, -1);
    }
}

// 0x0068CEA4
void AcPlayer::ApplySvTrainWalkPause(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CEA8
void AcPlayer::ApplySvDisappear(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068CEAC
void AcPlayer::ApplySvExitConnectionWalkSlow(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x006828AC (name is ours)
void GetDoorEnterFrames(f32* start, f32* end, u32 kind)
{
    switch (kind) {
    case 0:
        *start = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_0[0]);
        *end = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_0[1]);
        break;
    case 1:
        *start = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_1[0]);
        *end = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_1[1]);
        break;
    case 2:
        *start = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_2[0]);
        *end = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_2[1]);
        break;
    case 4:
        *start = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_4[0]);
        *end = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_4[1]);
        break;
    case 5:
        *start = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_5[0]);
        *end = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_5[1]);
        break;
    default:
        *start = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_3[0]);
        *end = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_3[1]);
        break;
    }
}

// 0x006865AC (name is ours)
void GetDoorExitFrames(f32* start, f32* end, u32 kind)
{
    switch (kind) {
    case 0:
        *start = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_0[0]);
        *end = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_0[1]);
        break;
    case 2:
        *start = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_2[0]);
        *end = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_2[1]);
        break;
    case 3:
        *start = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_3[0]);
        *end = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_3[1]);
        break;
    case 4:
        *start = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_4[0]);
        *end = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_4[1]);
        break;
    case 5:
        *start = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_5[0]);
        *end = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_5[1]);
        break;
    default:
        *start = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_1[0]);
        *end = static_cast<f32>(PLAYER_DOOR_EXIT_FRAMES_1[1]);
        break;
    }
}

// 0x00682890 (name is ours)
bool AcPlayer::WishOnShootingStar()
{
    if (BsShootingStarMgr::s_pInstance == NULL) {
        return false;
    }
    return BsShootingStarMgr::s_pInstance->StartBigStar();
}

// 0x0068CEB0 (name is ours)
bool AcPlayer::IsMuseumExhibitionRoom()
{
    if (!stage::IsKind(stage::KIND_MUSEUM, stage::GetCurrent())) {
        return false;
    }
    return stage::GetCurrent() != stage::NAME_MUSEUM_ENTRANCE && !stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage::GetCurrent());
}

// 0x0068CEFC
void AcPlayer::UpdateUnknown9()
{
    UpdateIdle();
}

// 0x0068CF00
void AcPlayer::ApplySvBarberChangeAppearance(netgame::PlayerNo player, const PlayerState* state)
{
    ApplyBarberToSave(player, state->GetActionData<ActionBarberChangeAppearance>());
}

// 0x0068CFBC
void AcPlayer::ApplySvChangeEquipSantaBag(netgame::PlayerNo player, const PlayerState* state)
{
    const bool isEquip = state->GetActionData<ActionChangeEquipSantaBag>()->isEquip != 0;
    SvPlayer* sv = SvGetNetPlayerEntry(player);
    if (sv == NULL) {
        return;
    }
    SvPlayerOutfit* outfit = &sv->playerAppearance.playerOutfit;
    if (isEquip) {
        // the item in the hand goes into the pockets
        const SvFgName held(*outfit->GetHeldItem());
        outfit->heldItem = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_SANTA_BAG));
        if (held.IsUsual()) {
            Func2BFDE0(&sv->inventory, &held, 0, 1);
        }
    } else {
        // the bag goes away from the hand and the pockets
        if (outfit->GetHeldItem()->IsName(SvFgName::NAME_SANTA_BAG)) {
            outfit->heldItem = SvFgName::s_Empty;
        }
        for (u32 slot = 0; slot < SvPlayerInventory::SIZE; slot++) {
            if (sv->inventory.GetItem(slot)->IsName(SvFgName::NAME_SANTA_BAG)) {
                Func2BFF98(&sv->inventory, slot, &SvFgName::s_Empty, 0, 1);
            }
        }
    }
}

// 0x0068D0F4
void AcPlayer::ApplySvSlingshotShootWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D0F8
void AcPlayer::ApplySvSlingshotShootEnd(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D0FC
void AcPlayer::ApplySvHammerBegin(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D100
void AcPlayer::ApplySvHammerFail(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D104
void AcPlayer::ApplySvCook2(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D108
void AcPlayer::ApplySvTransactionPass(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D10C
void AcPlayer::ApplySvPutAwayFail(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D110
void AcPlayer::ApplySvChairSleepWait(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D114
void AcPlayer::ApplySvChairSleep2(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D118
void AcPlayer::ApplySvEnterConnectionWalk2(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D2C0
void AcPlayer::EndUnknown9(PlayerAction::Name, PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        HideItemName();
        {
            u16& frameCount = m_Unknown5B8;
            frameCount = 300;
        }
    }
}

// 0x0068D2F4
void AcPlayer::BeginBoatGetUpPrepare(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, true);
        m_State.chairDist = 0;
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, true);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
    }
    PlaySitWaitAnim(4.0f);
}

// 0x0068D398
void AcPlayer::BeginSitBoat(const PlayerState*)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, true);
        m_State.chairDist = 0;
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, true);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
    }
    PlaySitWaitAnim(4.0f);
}

// 0x0068D43C
void AcPlayer::ApplySvRodFishShow(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D440
void AcPlayer::ApplySvPostOpen2(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D444
void AcPlayer::ApplySvFortuneSeiza2(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D448
void AcPlayer::ApplySvResetCenterVoiceRecognition(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D680
void AcPlayer::ApplySvPostClose2(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D684
void AcPlayer::ApplySvBoatSitPrepare(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D688
void AcPlayer::ApplySvBoatSitting(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D68C
void AcPlayer::ApplySvPickUpShowOff2(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D798
void AcPlayer::BeginUnknown9(const PlayerState* state)
{
    BeginIdle(state);
}

// 0x0068D79C
void AcPlayer::ApplySvUseMedicine(netgame::PlayerNo player, const PlayerState* state)
{
    const bool hasBeeSting = !state->GetActionData<ActionUseMedicine>()->isCured;
    SvPlayer* sv = SvGetNetPlayerEntry(player);
    if (sv != NULL) {
        sv->playerFlags.hasBeeSting = hasBeeSting;
    }
}

// 0x0068D7D8
void AcPlayer::ApplySvAnimationLoop(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D7DC
void AcPlayer::ApplySvTransactionPutaway(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D7E0
void AcPlayer::ApplySvTransactionReceive1(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D7E4
void AcPlayer::ApplySvEnterAutocamp(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D7E8
void AcPlayer::ApplySvHalloweenChange(netgame::PlayerNo player, const PlayerState* state)
{
    ApplyHalloweenToSave(player, state->GetActionData<ActionHalloweenChange>());
}

// 0x0068D8E4
void AcPlayer::ApplySvChangeOutfitIndoorThink(netgame::PlayerNo player, const PlayerState* state)
{
    const ActionChangeOutfitIndoorThink* data = state->GetActionData<ActionChangeOutfitIndoorThink>();
    const u32 index = data->mannequin;
    const bool flag = data->unknown1 != 0;
    SvPlayer* sv = SvGetNetPlayer(player);
    if (sv != NULL && index < 4) {
        sv->playerAppearance.playerOutfit.SwapWithMannequin(sv->mannequins.Get(index), flag);
    }
}

// 0x0068D93C
void AcPlayer::ApplySvTransactionReceive2(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D940
void AcPlayer::ApplySvDigItemEnd(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D944
void AcPlayer::ApplySvExitAutocamp(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068D948
void AcPlayer::ApplySvExitConnectionRun(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068DA3C
void AcPlayer::ApplySvEnterDowntown(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068DA40
void AcPlayer::ApplySvBarberRestoreOutfit(netgame::PlayerNo player, const PlayerState* state)
{
    ApplyBarberRestoreToSave(player, state->GetActionData<ActionBarberRestoreOutfit>());
}

// 0x0068DAB8
void AcPlayer::ApplySvUnknown12(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068DABC
void AcPlayer::ApplySvFtrChairSitdownAsk(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068DAC0
void AcPlayer::ApplySvPutAway(netgame::PlayerNo player, const PlayerState* state)
{
    const ActionPutAway* data = state->GetActionData<ActionPutAway>();
    if (data->isPutIntoPockets) {
        SvFgNameWord item(&data->item);
        PutIntoPockets(&item, player);
    }
}

// 0x0068DB20
void AcPlayer::ApplySvUnknown8(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068DB24
void AcPlayer::ApplySvToolPutawayFull(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068DB28
void AcPlayer::ApplySvCeremonyComplete(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068DB2C
void AcPlayer::ApplySvBuryAsk(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068DB30
void AcPlayer::ApplySvBoatGetUpPrepare(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068DB34
void AcPlayer::ApplySvSitBoat(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}

// 0x0068DB38
void AcPlayer::ApplySvUnknown9(netgame::PlayerNo, const PlayerState*)
{
    // empty (in the original too)
}
