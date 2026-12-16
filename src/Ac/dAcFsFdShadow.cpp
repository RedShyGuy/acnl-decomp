#include "Ac/dAcFsFdShadow.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsFishFieldMgr.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Bs/dBsShowMgr.h"
#include "Camera/dCameraBase.h"
#include "Item/item_FishId.h"
#include "Other/dSeadParticle.h"
#include "Other/dToolBank.h"
#include "Particle/dParticleId.h"
#include "Player/dPlayerApi.h"
#include "Player/dPlayerWork.h"
#include "Sound/dSoundLabel.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "field/field_Extern.h"
#include "math/dAngle16.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_Api.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Extern.h"
#include "weather/weather_Api.h"
#include <cfloat>
#include <cmath>

// 0x008C994C
const AcFsFdShadow::State AcFsFdShadow::s_States[STATE_NUM] = {
    {"SpeedUp", &AcFsFdShadow::EnterSpeedUp, &AcFsFdShadow::UpdateSpeedUp, &AcFsFdShadow::ExitSpeedUp},
    {"MoveS", &AcFsFdShadow::EnterMoveS, &AcFsFdShadow::UpdateMoveS, &AcFsFdShadow::ExitMoveS},
    {"MoveR", &AcFsFdShadow::EnterMoveR, &AcFsFdShadow::UpdateMoveR, &AcFsFdShadow::ExitMoveR},
    {"SpeedDown", &AcFsFdShadow::EnterSpeedDown, &AcFsFdShadow::UpdateSpeedDown, &AcFsFdShadow::ExitSpeedDown},
    {"DriftS", &AcFsFdShadow::EnterDriftS, &AcFsFdShadow::UpdateDriftS, &AcFsFdShadow::ExitDriftS},
    {"DriftR", &AcFsFdShadow::EnterDriftR, &AcFsFdShadow::UpdateDriftR, &AcFsFdShadow::ExitDriftR},
    {"Escape", &AcFsFdShadow::EnterEscape, &AcFsFdShadow::UpdateEscape, &AcFsFdShadow::ExitEscape},
    {"Pick", &AcFsFdShadow::EnterPick, &AcFsFdShadow::UpdatePick, &AcFsFdShadow::ExitPick},
    {"Hit", &AcFsFdShadow::EnterHit, &AcFsFdShadow::UpdateHit, &AcFsFdShadow::ExitHit},
    {"Pass", &AcFsFdShadow::EnterPass, &AcFsFdShadow::UpdatePass, &AcFsFdShadow::ExitPass},
    {"Leave", &AcFsFdShadow::EnterLeave, &AcFsFdShadow::UpdateLeave, &AcFsFdShadow::ExitLeave},
    {"Delete", &AcFsFdShadow::EnterDelete, &AcFsFdShadow::UpdateDelete, &AcFsFdShadow::ExitDelete},
    {"Create", &AcFsFdShadow::EnterCreate, &AcFsFdShadow::UpdateCreate, &AcFsFdShadow::ExitCreate},
};

// 0x007C8934
template void ObjectState<AcFsFdShadow>::ChangeState(s32 state);

namespace {

// the categories of FishParam::category (the place of a fish; names are ours)
enum FishCategory
{
    FISH_CATEGORY_RIVER = 0,        // a river (on the plain, not near a water fall)
    FISH_CATEGORY_RIVER_1 = 1,      // (river acres of Func6CFF9C)
    FISH_CATEGORY_RIVER_MOUTH = 2,  // (river acres of Func6D010C)
    FISH_CATEGORY_RIVER_3 = 3,      // (river acres of Func6CFF40, low near a water fall)
    FISH_CATEGORY_WATER_FALL = 4,   // near a water fall, low (river acres of Func6D00C8)
    FISH_CATEGORY_SEA = 5,          // the sea
    FISH_CATEGORY_SEA_RAIN = 6,     // the sea, only in rain
    FISH_CATEGORY_ANY = 7,          // any water
    FISH_CATEGORY_NUM = 8,
};

// the attribute of the current (GetAttribute95E83FAt) without a direction
const u8 CURRENT_NONE = 8;
// the attributes of the water parts (GetAttribute95E93EAt) a fish swims in
const u8 WATER_PART_1 = 1;
const u8 WATER_PART_3 = 3;
// the most a water part may lie above or below the fish
const f32 MAX_SURFACE_DISTANCE = 32.0f;
// the height of the surface of a river on the plain / the most of a river near a water fall
const f32 RIVER_SURFACE_HEIGHT = 96.0f;
const f32 LOW_RIVER_SURFACE_HEIGHT = 64.0f;
// the distance to the target at which a move ends (squared)
const f32 TARGET_REACHED_DISTANCE_SQ = 256.0f;
// the frames of the states
const s32 MOVE_FRAMES = 150;
const s32 DRIFT_FRAMES = 90;
const s32 ESCAPE_FRAMES = 60;
const s32 PASS_FRAMES = 30;
const s32 LEAVE_FRAMES = 24;
// the speed a fish swims back from the float while it nibbles
const f32 NIBBLE_BACK_SPEED = -0.56f;

// (inline) an angle from a signed value
DECOMP_ALWAYS_INLINE math::Angle16 MakeAngle(s32 value)
{
    math::Angle16 angle;
    angle.value = static_cast<u16>(value);
    return angle;
}

// (inline) the angle against the current at position (the attribute is the direction in eighths of a turn)
DECOMP_ALWAYS_INLINE s16 GetAngleOfCurrent(const nn::math::VEC3& position)
{
    return static_cast<s16>(static_cast<s16>(GetAttribute95E83FAt(position, FIELD_NAME_CURRENT) << 13) - 0x8000);
}

// (inline) a river part a fish can swim in at position: a water part 1 or 3 no more than 32 above or below y
DECOMP_ALWAYS_INLINE bool IsRiverWaterAt(const nn::math::VEC3& position, f32 y)
{
    const u8 part = GetAttribute95E93EAt(position, FIELD_NAME_CURRENT);
    if (part != WATER_PART_1 && part != WATER_PART_3) {
        return false;
    }
    return fabsf(FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT) - y) <= MAX_SURFACE_DISTANCE;
}

// (inline) a random value in [min, max]
DECOMP_ALWAYS_INLINE s32 GetRandomInRange(s32 min, s32 max)
{
    return static_cast<s32>(GetRandomF(static_cast<f32>(max + 1 - min)) + static_cast<f32>(min));
}

// (inline) any unit mark is set
DECOMP_ALWAYS_INLINE bool IsAnyUnitMarkSet()
{
    return g_PlayerWork.stage.IsAnyUnitMarkSet();
}

// (inline) the unit x, z is marked in one of the unit marks
DECOMP_ALWAYS_INLINE bool IsUnitMarked(s32 x, s32 z)
{
    return g_PlayerWork.stage.IsUnitMarked(x, z);
}

// (inline) the units x, z and the four around it are water (IsAttributeIn89167A)
DECOMP_ALWAYS_INLINE bool IsWaterCross(s32 x, s32 z)
{
    return FdInfo::IsAttributeIn89167A(x, z, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn89167A(x - 1, z, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn89167A(x + 1, z, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn89167A(x, z - 1, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn89167A(x, z + 1, FIELD_NAME_CURRENT);
}

// (inline) the units x, z, z - 1 and z + 1 are water (IsAttributeIn89167A)
DECOMP_ALWAYS_INLINE bool IsWaterColumn(s32 x, s32 z)
{
    return FdInfo::IsAttributeIn89167A(x, z, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn89167A(x, z - 1, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn89167A(x, z + 1, FIELD_NAME_CURRENT);
}

// (inline) the same with IsAttribute10
DECOMP_ALWAYS_INLINE bool IsAttribute10Column(s32 x, s32 z)
{
    return FdInfo::IsAttribute10(x, z, FIELD_NAME_CURRENT) && FdInfo::IsAttribute10(x, z - 1, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttribute10(x, z + 1, FIELD_NAME_CURRENT);
}

// (inline) the attribute of the unit is the open sea (water or the attributes 0x34..0x3B)
DECOMP_ALWAYS_INLINE bool IsSeaAttribute(s32 x, s32 z)
{
    const FieldAttribute attribute = FdInfo::GetAttribute(x, z, FIELD_NAME_CURRENT);
    return attribute == FIELD_ATTRIBUTE_WATER ||
           static_cast<u32>(attribute - FIELD_ATTRIBUTE_UNKNOWN_34) <= FIELD_ATTRIBUTE_UNKNOWN_3B - FIELD_ATTRIBUTE_UNKNOWN_34;
}

// (inline) a unit of the sea: the open sea three units away in one direction and the units around it in the shape of a
// diamond of IsAttributeIn891672
DECOMP_ALWAYS_INLINE bool IsSeaUnit(s32 x, s32 z)
{
    if (!IsSeaAttribute(x + 3, z) && !IsSeaAttribute(x - 3, z) && !IsSeaAttribute(x, z + 3) &&
        !IsSeaAttribute(x, z - 3)) {
        return false;
    }
    return FdInfo::IsAttributeIn891672(x, z, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn891672(x + 1, z + 1, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn891672(x - 1, z + 1, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn891672(x + 1, z - 1, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn891672(x - 1, z - 1, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn891672(x + 2, z, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn891672(x - 2, z, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn891672(x, z + 2, FIELD_NAME_CURRENT) &&
           FdInfo::IsAttributeIn891672(x, z - 2, FIELD_NAME_CURRENT);
}

// (inline) a part of the sea at position + (x, 0, z)
DECOMP_ALWAYS_INLINE bool IsSeaAt(const nn::math::VEC3& position, f32 x, f32 z)
{
    const nn::math::VEC3 at(position.x + x, position.y + 0.0f, position.z + z);
    return FdInfo::IsPart95E93E2(at, FIELD_NAME_CURRENT);
}

} // namespace

// 0x001E96EC (name is ours)
bool AcFsFdShadow::IsFishUnit(const s32* units, u8 /* id */, u8 category)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, units[0], units[1], units[2], units[3]);
    nn::math::VEC3 position;
    switch (category) {
    case FISH_CATEGORY_RIVER:
        FdInfo::ToCenterWorld(&position, x, z);
        if (FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT) != RIVER_SURFACE_HEIGHT) {
            return false;
        }
        if (IsNearWaterFall(&position)) {
            return false;
        }
        return IsWaterCross(x, z);
    case FISH_CATEGORY_RIVER_1:
        if (!Func6CFF9C(units[0], units[1], FIELD_NAME_CURRENT)) {
            return false;
        }
        return IsAttribute10Column(x, z);
    case FISH_CATEGORY_RIVER_MOUTH:
        if (!Func6D010C(units[0], units[1], FIELD_NAME_CURRENT)) {
            return false;
        }
        return IsWaterCross(x, z);
    case FISH_CATEGORY_RIVER_3:
        if (!Func6CFF40(units[0], units[1], FIELD_NAME_CURRENT)) {
            return false;
        }
        FdInfo::ToCenterWorld(&position, x, z);
        if (IsNearWaterFall(&position) &&
            FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT) > LOW_RIVER_SURFACE_HEIGHT) {
            return false;
        }
        return IsWaterCross(x, z);
    case FISH_CATEGORY_WATER_FALL:
        FdInfo::ToCenterWorld(&position, x, z);
        if (!IsNearWaterFall(&position)) {
            return false;
        }
        if (FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT) > LOW_RIVER_SURFACE_HEIGHT) {
            return false;
        }
        if (!Func6D00C8(units[0], units[1], FIELD_NAME_CURRENT)) {
            return false;
        }
        return IsWaterCross(x, z);
    case FISH_CATEGORY_SEA_RAIN:
        if (weather::GetCurrentWeather() < weather::WEATHER_RAIN) {
            return false;
        }
        // fall through
    case FISH_CATEGORY_SEA:
        return IsSeaUnit(x, z);
    case FISH_CATEGORY_ANY:
        FdInfo::ToCenterWorld(&position, x, z);
        if (IsWaterCross(x, z)) {
            return true;
        }
        if (Func6D010C(units[0], units[1], FIELD_NAME_CURRENT) && IsWaterCross(x, z)) {
            return true;
        }
        if (Func6CFF40(units[0], units[1], FIELD_NAME_CURRENT)) {
            if (IsNearWaterFall(&position) &&
                FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT) > LOW_RIVER_SURFACE_HEIGHT) {
                return false;
            }
            if (IsWaterCross(x, z)) {
                return true;
            }
        }
        if (Func6D00C8(units[0], units[1], FIELD_NAME_CURRENT) && IsWaterColumn(x, z)) {
            return true;
        }
        if (Func6CFF9C(units[0], units[1], FIELD_NAME_CURRENT) && IsAttribute10Column(x, z)) {
            return true;
        }
        return IsSeaUnit(x, z);
    default:
        return false;
    }
}

// 0x001EA180 slot 0xBC
void AcFsFdShadow::SetupShadow()
{
    m_TurnBend2 = 0;
    m_TurnBend = 0;
    m_TargetSpeed = 0.0f;
    m_FadeAlpha = 0;
    m_Alpha = 0;
    m_WasVisible = false;
    m_IsBlocked = false;
    m_NibbleCount = 0;
    m_LifeTimer.Set(static_cast<s32>((60.0f - GetRandomF(20.0f)) * 30.0f));
    m_PlayerCheckTimer.Set(static_cast<s32>((GetRandomF(20.0f) + 10.0f) * 30.0f));
    // (categories 5 to 7 are the sea)
    m_IsSeaFish = g_FishParams[m_FishId].category / 5;
    m_TargetAngle = GetAngleOfCurrent(m_BasePosition);
    m_HasFinWave = g_FishParams[m_FishId].shadowResource == 1;
    m_SpeedUpCount = 1;
    if (m_HasFinWave) {
        nn::math::VEC3 position = m_BasePosition;
        position.y = FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT);
        SeadParticle::Start(&m_FinWave, PARTICLE_CGU_FSH_FINWAVE, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
        m_PositionOffset.y = -8.0f;
        m_IsResetOffsets = false;
    }
    switch (g_FishParams[m_FishId].category) {
    case FISH_CATEGORY_RIVER:
    case FISH_CATEGORY_RIVER_MOUTH:
    case FISH_CATEGORY_RIVER_3:
    case FISH_CATEGORY_WATER_FALL:
        m_DriftStep = -0.3f;
        m_LookAhead = 48.0f;
        m_SideOffset = 21.0f;
        break;
    case FISH_CATEGORY_RIVER_1:
        m_SideOffset = 21.0f;
        m_DriftStep = -0.2f;
        m_LookAhead = 32.0f;
        break;
    case FISH_CATEGORY_ANY:
        m_IsSeaFish = FdInfo::IsPart95E93E2(m_BasePosition, FIELD_NAME_CURRENT);
        if (m_IsSeaFish != 1) {
            m_DriftStep = -0.3f;
            m_LookAhead = 48.0f;
            m_SideOffset = 21.0f;
            break;
        }
        // fall through
    case FISH_CATEGORY_SEA:
    case FISH_CATEGORY_SEA_RAIN:
        m_DriftStep = -0.3f;
        m_LookAhead = 64.0f;
        m_SideOffset = 53.0f;
        break;
    }
    m_HitAngle = 0;
    m_HolderPlayer = netgame::PLAYER_NO_MAX;
    m_IsSplashed = false;
}

// 0x001EA3D4 slot 0xC0
void AcFsFdShadow::CleanupShadow()
{
    KillFinWave();
}

// 0x001EA3FC (name is ours)
void AcFsFdShadow::UpdateHit()
{
    netgame::PlayerNo holder = netgame::PLAYER_NO_0;
    if (IsMyFish()) {
        holder = static_cast<netgame::PlayerNo>(m_HolderPlayer);
    } else {
        BsFishFieldMgr::NetFishState* net = GetNetState();
        if (net != NULL) {
            holder = static_cast<netgame::PlayerNo>(net->owner);
        }
    }
    nn::math::VEC3 floatPosition;
    ToolBank::GetFloatPositionOfPlayer(holder, &floatPosition);
    const f32 radius = BsFishFieldMgr::Func255A50();
    m_BasePosition.x = floatPosition.x + nn::math::CosIdx(static_cast<u16>(m_HitAngle)) * radius;
    m_BasePosition.z = floatPosition.z + nn::math::SinIdx(static_cast<u16>(m_HitAngle)) * radius;
    m_PrevRotation.y.value = static_cast<u16>(-m_HitAngle);
    ToolBank::SetHookedTargetOfPlayer(holder, &m_BasePosition);
    m_HitAngle += BsFishFieldMgr::Func255F18();
    m_Timer.Update();
    if (IsMyFish()) {
        ToolBank::FishHandle* handle = ToolBank::GetFloatHandleOfPlayer(holder);
        if (handle != NULL && handle->m_pFish == NULL) {
            ChangeState(STATE_ESCAPE);
        }
    }
}

// 0x001EA530 (name is ours)
void AcFsFdShadow::UpdatePass()
{
    ssys::ma::Chase(&m_FadeAlpha, 0, 16);
    SetMainAlpha(m_FadeAlpha, m_HasFinWave, false);
    if (m_Timer.Update()) {
        ChangeStateIfMine(STATE_DELETE);
    }
}

// 0x001EA5A4 (name is ours)
void AcFsFdShadow::UpdatePick()
{
    const netgame::PlayerNo holder = static_cast<netgame::PlayerNo>(m_HolderPlayer);
    ToolBank::FishHandle* handle = ToolBank::GetFloatHandleOfPlayer(holder);
    if (handle != NULL && handle->m_pFish == NULL) {
        // the float holds no fish any more (its handle was cleared): the fish flees (from the player in the sea,
        // else against the current)
        if (!m_IsSeaFish) {
            m_TargetAngle = GetAngleOfCurrent(m_BasePosition);
        } else {
            const nn::math::VEC3* player = PlayerGetActorPosition(m_HolderPlayer, true);
            if (player != NULL) {
                nn::math::VEC3 away(m_BasePosition.x - player->x, m_BasePosition.y - player->y,
                                    m_BasePosition.z - player->z);
                ssys::ma::NormalizeIfPossible(&away);
                const f32 distance = FdInfo::UNIT_WORLD_SIZE_XF * 2.0f;
                away.x *= distance;
                away.y *= distance;
                away.z *= distance;
                m_TargetPosition = nn::math::VEC3(m_BasePosition.x + away.x, m_BasePosition.y + away.y,
                                                  m_BasePosition.z + away.z);
                m_TargetAngle = GetTargetAngle();
            }
        }
        ChangeStateIfMine(STATE_ESCAPE);
        return;
    }
    ToolBank::GetFloatPositionOfPlayer(holder, &m_TargetPosition);
    const nn::math::VEC3 diff(m_TargetPosition.x - m_BasePosition.x, m_TargetPosition.y - m_BasePosition.y,
                              m_TargetPosition.z - m_BasePosition.z);
    switch (m_PickStep) {
    case PICK_STEP_APPROACH:
        if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z < 64.0f) {
            const u8 random = netgame::Func2FF63C(100);
            if (random < m_NibbleCount * 20) {
                if (ToolBank::BiteFloatOfPlayer(holder)) {
                    const s32 level = g_FishParams[static_cast<u8>(GetArg())].biteLevel;
                    m_BiteFrames = GetRodFrames(ToolBank::GetRodKindOfPlayer(holder), level);
                    m_PickStep = PICK_STEP_BITE;
                }
            } else {
                const u8 random2 = netgame::Func2FF63C(100);
                if (m_NibbleCount == 1 && random2 >= 95) {
                    ChangeStateIfMine(STATE_LEAVE);
                    ReleaseNetState(m_NetIndex);
                } else {
                    m_Speed = NIBBLE_BACK_SPEED;
                    m_TargetSpeed = 0.0f;
                    m_SpeedStep = 0.02f;
                    ToolBank::PlayFloatSplashOfPlayer(holder);
                    m_NibbleCount++;
                    m_PickStep++;
                }
            }
        }
        break;
    case PICK_STEP_WAIT:
        if (m_Speed == m_TargetSpeed) {
            m_Timer.Set(static_cast<s32>(BsFishFieldMgr::Func252E1C() * 30.0f));
            m_PickStep++;
        }
        break;
    case PICK_STEP_BACK:
        if (m_Timer.Update()) {
            m_TargetSpeed = 1.2f;
            m_SpeedStep = 0.02f;
            m_PickStep = PICK_STEP_APPROACH;
        }
        break;
    case PICK_STEP_BITE:
        if (m_BiteFrames != 0) {
            m_TargetSpeed = 0.0f;
            m_Speed = 0.0f;
            m_BiteFrames--;
        } else {
            ChangeStateIfMine(STATE_PASS);
        }
        break;
    }
    ssys::ma::Chase(&m_Speed, m_TargetSpeed, m_SpeedStep);
    m_TargetAngle = GetTargetAngle();
    ChaseRotation(m_TargetAngle, m_TurnStep);
}

// 0x001EAAEC (name is ours)
void AcFsFdShadow::ExitHit()
{
    m_HitAngle = 0;
}

// 0x001EAAFC (name is ours)
void AcFsFdShadow::FleeFromPlayer(u8 player)
{
    const s32 state = m_State;
    if (IsOthersFish()) {
        return;
    }
    if (state == STATE_PICK || state == STATE_PASS || state == STATE_ESCAPE || state == STATE_CREATE ||
        state == STATE_HIT || state == STATE_DELETE) {
        return;
    }
    const nn::math::VEC3* position = PlayerGetActorPosition(player, true);
    if (position == NULL) {
        return;
    }
    nn::math::VEC3 away(m_BasePosition.x - position->x, m_BasePosition.y - position->y,
                        m_BasePosition.z - position->z);
    const f32 range = FdInfo::UNIT_WORLD_SIZE_XF * 2.5f * 2.5f * FdInfo::UNIT_WORLD_SIZE_XF;
    if (range <= away.x * away.x + away.y * away.y + away.z * away.z) {
        return;
    }
    ssys::ma::NormalizeIfPossible(&away);
    const f32 distance = FdInfo::UNIT_WORLD_SIZE_XF * 2.0f;
    away.x *= distance;
    away.y *= distance;
    away.z *= distance;
    m_TargetPosition = nn::math::VEC3(m_BasePosition.x + away.x, m_BasePosition.y + away.y, m_BasePosition.z + away.z);
    m_TargetAngle = GetTargetAngle();
    KillFinWave();
    ChangeState(STATE_ESCAPE);
}

// 0x001EAC80 (name is ours)
void AcFsFdShadow::UpdateLeave()
{
    const netgame::PlayerNo holder = static_cast<netgame::PlayerNo>(m_HolderPlayer);
    ToolBank::FishHandle* handle = ToolBank::GetFloatHandleOfPlayer(holder);
    if (!m_Timer.Update() && handle != NULL && ToolBank::GetFreeFloatPositionOfPlayer(holder, NULL)) {
        ToolBank::GetFloatPositionOfPlayer(holder, &m_TargetPosition);
        const nn::math::VEC3 diff(m_TargetPosition.x - m_BasePosition.x, m_TargetPosition.y - m_BasePosition.y,
                                  m_TargetPosition.z - m_BasePosition.z);
        if (!m_IsSplashed && diff.x * diff.x + diff.y * diff.y + diff.z * diff.z < 144.0f) {
            ToolBank::PlayFloatSplashOfPlayer(holder);
            m_IsSplashed = true;
            if (!m_IsSeaFish) {
                ChangeStateIfMine(STATE_SPEED_UP);
            }
        }
        m_TargetAngle = GetTargetAngle();
        ChaseRotation(m_TargetAngle, m_TurnStep);
        return;
    }
    ChangeStateIfMine(STATE_SPEED_UP);
    m_IsBlocked = true;
}

// 0x001EADDC (name is ours)
void AcFsFdShadow::UpdateMoveR()
{
    if (TryTakeFloat()) {
        ChangeStateIfMine(STATE_PICK);
        return;
    }
    m_TargetAngle = GetTargetAngle();
    const s32 random = netgame::Func2FF63C(100);
    if (random < 3) {
        SpawnRipple(&m_BasePosition);
    }
    const nn::math::VEC3 diff(m_TargetPosition.x - m_BasePosition.x, m_TargetPosition.y - m_BasePosition.y,
                              m_TargetPosition.z - m_BasePosition.z);
    if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z < TARGET_REACHED_DISTANCE_SQ || m_Timer.Update()) {
        ChangeStateIfMine(STATE_SPEED_DOWN);
        return;
    }
    ChaseRotation(m_TargetAngle, m_TurnStep);
    // the water ahead and to both sides
    nn::math::VEC3 ahead(0.0f, 0.0f, m_LookAhead);
    ssys::ma::RotateY(&ahead, m_PrevRotation.y);
    ahead.x += m_BasePosition.x;
    ahead.y += m_BasePosition.y;
    ahead.z += m_BasePosition.z;
    nn::math::VEC3 left(m_SideOffset, 0.0f, 0.0f);
    ssys::ma::RotateY(&left, m_PrevRotation.y);
    nn::math::VEC3 right = left;
    left.x += m_BasePosition.x;
    left.y += m_BasePosition.y;
    left.z += m_BasePosition.z;
    ssys::ma::RotateY(&right, MakeAngle(0x8000));
    right.x += m_BasePosition.x;
    right.y += m_BasePosition.y;
    right.z += m_BasePosition.z;
    if (IsRiverWaterAt(ahead, m_BasePosition.y) && IsRiverWaterAt(left, m_BasePosition.y) &&
        IsRiverWaterAt(right, m_BasePosition.y)) {
        return;
    }
    ChangeStateIfMine(STATE_SPEED_DOWN);
}

// 0x001EB0EC (name is ours)
void AcFsFdShadow::UpdateMoveS()
{
    if (TryTakeFloat()) {
        ChangeStateIfMine(STATE_PICK);
        return;
    }
    m_TargetAngle = GetTargetAngle();
    const s32 random = netgame::Func2FF63C(100);
    if (random < 3) {
        SpawnRipple(&m_BasePosition);
    }
    const nn::math::VEC3 diff(m_TargetPosition.x - m_BasePosition.x, m_TargetPosition.y - m_BasePosition.y,
                              m_TargetPosition.z - m_BasePosition.z);
    if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z < TARGET_REACHED_DISTANCE_SQ || m_Timer.Update()) {
        ChangeStateIfMine(STATE_SPEED_DOWN);
        return;
    }
    ChaseRotation(m_TargetAngle, m_TurnStep);
    // the sea ahead and to both sides
    nn::math::VEC3 ahead(0.0f, 0.0f, m_LookAhead);
    ssys::ma::RotateY(&ahead, m_PrevRotation.y);
    nn::math::VEC3 left(m_SideOffset, 0.0f, 0.0f);
    nn::math::VEC3 right(m_SideOffset, 0.0f, 0.0f);
    ssys::ma::RotateY(&left, MakeAngle(m_PrevRotation.y.value - 0x2000));
    ssys::ma::RotateY(&right, MakeAngle(m_PrevRotation.y.value + 0x4000));
    const nn::math::VEC3 aheadPosition(m_BasePosition.x + ahead.x, m_BasePosition.y + ahead.y,
                                       m_BasePosition.z + ahead.z);
    if (FdInfo::IsPart95E93E2(aheadPosition, FIELD_NAME_CURRENT)) {
        const nn::math::VEC3 leftPosition(m_BasePosition.x + left.x, m_BasePosition.y + left.y,
                                          m_BasePosition.z + left.z);
        if (FdInfo::IsPart95E93E2(leftPosition, FIELD_NAME_CURRENT)) {
            const nn::math::VEC3 rightPosition(m_BasePosition.x + right.x, m_BasePosition.y + right.y,
                                               m_BasePosition.z + right.z);
            if (FdInfo::IsPart95E93E2(rightPosition, FIELD_NAME_CURRENT)) {
                return;
            }
        }
    }
    ChangeStateIfMine(STATE_SPEED_DOWN);
}

// 0x001EB368 (name is ours)
void AcFsFdShadow::ExitPass()
{
    // empty (in the original too)
}

// 0x001EB36C (name is ours)
void AcFsFdShadow::ExitPick()
{
    m_NibbleCount = 0;
    m_BiteFrames = 0;
}

// 0x001EB380 (name is ours)
bool AcFsFdShadow::Place(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id, bool isRiver)
{
    s32 unit[2];
    if (!FindFishUnit(unit, &IsFishUnit, id, isRiver, 10)) {
        return false;
    }
    FdInfo::ToCenterWorld(position, unit[0], unit[1]);
    rotation->x.value = 0;
    rotation->y.value = 0;
    rotation->z.value = 0;
    rotation->y.value = static_cast<u16>(GetAngleOfCurrent(*position));
    return true;
}

// 0x001EB3F4 slot 0xA8
bool AcFsFdShadow::IsAtFloat()
{
    return m_State == STATE_PICK || m_State == STATE_HIT || m_State == STATE_PASS || m_State == STATE_LEAVE;
}

// 0x001EB41C slot 0xA0
bool AcFsFdShadow::Land()
{
    if (m_State == STATE_HIT && m_Timer.IsDone() && IsMyFish()) {
        const SvFgName item = GetCaughtItem();
        BsShowMgr::Show(item, static_cast<const nn::math::VEC3&>(m_Position));
        ChangeStateIfMine(STATE_DELETE);
        return true;
    }
    return false;
}

// 0x001EB4A8 (name is ours)
void AcFsFdShadow::UpdateCreate()
{
    if (m_IsVisible) {
        bool isDone = true;
        if (m_HasFinWave) {
            const bool isAlphaDone = ssys::ma::Chase(&m_Alpha, 255, 16);
            SetMainAlpha(m_Alpha, m_HasFinWave, false);
            isDone = ssys::ma::Chase(&m_PositionOffset.y, 0.0f, 0.5f) & isAlphaDone;
        }
        BsCamera* camera = BsCamera::s_pInstance;
        if (camera == NULL) {
            return;
        }
        const f32 fadeDistance = BsFishFieldMgr::Func251EE8();
        const f32 distance = camera->m_pCamera->m_Eye.z - m_Position.z;
        if (distance > 0.0f && distance < fadeDistance) {
            isDone = ssys::ma::Chase(&m_FadeAlpha,
                                     static_cast<s32>((fadeDistance - distance) / fadeDistance * 255.0f), 16) &
                     isDone;
            SetMainAlphaOfBuffer(m_FadeAlpha);
            if (isDone) {
                m_PositionOffset.y = 0.0f;
                ChangeStateIfMine(STATE_SPEED_UP);
            }
            return;
        }
        m_Alpha = 255;
        m_PositionOffset.y = 0.0f;
        SetMainAlpha(255, m_HasFinWave, false);
        SetMainAlphaOfBuffer(0);
        ChangeStateIfMine(STATE_SPEED_UP);
        return;
    }
    m_PositionOffset.y = 0.0f;
    SetMainAlpha(255, m_HasFinWave, false);
    SetMainAlphaOfBuffer(0);
    ChangeStateIfMine(STATE_SPEED_UP);
}

// 0x001EB658 (name is ours)
void AcFsFdShadow::UpdateDelete()
{
    if (ssys::ma::Chase(&m_FadeAlpha, 0, 48)) {
        m_Unknown11A = true;
        StopIfControlled();
    }
    SetMainAlpha(m_FadeAlpha, m_HasFinWave, false);
}

// 0x001EB6A8 (name is ours)
void AcFsFdShadow::UpdateDriftR()
{
    if (TryTakeFloat()) {
        ChangeStateIfMine(STATE_PICK);
        return;
    }
    if (m_Timer.Update()) {
        ChangeStateIfMine(STATE_SPEED_UP);
        return;
    }
    const u8 current = GetAttribute95E83FAt(m_BasePosition, FIELD_NAME_CURRENT);
    nn::math::VEC3 move(0.0f, 0.0f, m_DriftStep);
    if (current == CURRENT_NONE) {
        ssys::ma::RotateY(&move, m_PrevRotation.y);
    } else {
        m_TargetAngle = static_cast<s16>((current << 13) - 0x8000);
        ssys::ma::RotateY(&move, MakeAngle(m_TargetAngle));
        ChaseRotation(m_TargetAngle, m_TurnStep);
    }
    m_BasePosition.x += move.x;
    m_BasePosition.y += move.y;
    m_BasePosition.z += move.z;
    // the water behind the fish
    nn::math::VEC3 behind(0.0f, 0.0f, -MAX_SURFACE_DISTANCE);
    ssys::ma::RotateY(&behind, m_PrevRotation.y);
    behind.x += m_BasePosition.x;
    behind.y += m_BasePosition.y;
    behind.z += m_BasePosition.z;
    if (IsRiverWaterAt(behind, m_BasePosition.y) &&
        m_BasePosition.y - FdInfo::GetSurfaceHeightEx(behind, FIELD_NAME_CURRENT) <= MAX_SURFACE_DISTANCE) {
        return;
    }
    ChangeStateIfMine(STATE_SPEED_UP);
    m_IsBlocked = true;
}

// 0x001EB900 (name is ours)
void AcFsFdShadow::UpdateDriftS()
{
    if (TryTakeFloat()) {
        ChangeStateIfMine(STATE_PICK);
        return;
    }
    if (m_Timer.Update()) {
        ChangeStateIfMine(STATE_SPEED_UP);
        return;
    }
    nn::math::VEC3 move(0.0f, 0.0f, m_DriftStep);
    m_TargetAngle = GetAngleOfCurrent(m_BasePosition);
    ssys::ma::RotateY(&move, MakeAngle(m_TargetAngle));
    m_BasePosition.x += move.x;
    m_BasePosition.y += move.y;
    m_BasePosition.z += move.z;
    ChaseRotation(m_TargetAngle, m_TurnStep);
    // the sea behind the fish
    nn::math::VEC3 behind(0.0f, 0.0f, -16.0f);
    ssys::ma::RotateY(&behind, m_PrevRotation.y);
    behind.x += m_BasePosition.x;
    behind.y += m_BasePosition.y;
    behind.z += m_BasePosition.z;
    if (FdInfo::IsPart95E93E2(behind, FIELD_NAME_CURRENT)) {
        return;
    }
    ChangeStateIfMine(STATE_SPEED_UP);
    m_IsBlocked = true;
}

// 0x001EBAC0 (name is ours)
void AcFsFdShadow::UpdateEscape()
{
    ChaseRotation(m_TargetAngle, 0x1555);
    ssys::ma::Chase(&m_FadeAlpha, 0, 16);
    SetMainAlpha(m_FadeAlpha, m_HasFinWave, false);
    if (m_HasFinWave) {
        m_BasePosition.y -= 0.5f;
    }
    if (m_Timer.Update()) {
        ChangeStateIfMine(STATE_DELETE);
    }
}

// 0x001EBB70 (name is ours)
void AcFsFdShadow::ExitMoveR()
{
    // empty (in the original too)
}

// 0x001EBB74 (name is ours)
void AcFsFdShadow::ExitMoveS()
{
    // empty (in the original too)
}

// 0x001EBB78 (name is ours)
void AcFsFdShadow::EnterHit()
{
    m_Timer.Set(static_cast<s32>(BsFishFieldMgr::Func255A78() * 30.0f));
    m_Speed = 0.0f;
    m_HitAngle = static_cast<s16>(m_PrevRotation.y.value);
    UpdateNetState(m_State);
}

// 0x001EBBCC slot 0xC4
void AcFsFdShadow::SyncNetState()
{
    BsFishFieldMgr::NetFishState* net = GetNetState();
    const s32 state = net->state;
    if (m_State == state) {
        return;
    }
    if (m_State == STATE_PICK && state == STATE_PASS) {
        // the fish of another console was not hooked
        m_Audio.SetPosition(&m_BasePosition);
        m_Audio.StartSound(SE_OBJ_ROD_FLOAT_SINK);
    }
    ChangeState(state);
    m_TargetPosition.x = static_cast<f32>(static_cast<u32>(net->posX * 4));
    m_TargetPosition.z = static_cast<f32>(static_cast<u32>(net->posZ * 4));
    m_NetDirection = net->direction;
}

// 0x001EBC8C slot 0x9C
bool AcFsFdShadow::Hook()
{
    if (m_State == STATE_PICK && CanLand() && m_BiteFrames != 0) {
        if (netgame::GetMyPlayerNo() == m_HolderPlayer) {
            m_Audio.SetIsUseHeight(false);
        }
        ChangeStateIfMine(STATE_HIT);
        return true;
    }
    return false;
}

// 0x001EBD10 (name is ours)
void AcFsFdShadow::SpawnRipple(const nn::math::VEC3* position)
{
    if (m_Ripple.IsAlive()) {
        return;
    }
    nn::math::VEC3 at = *position;
    at.y = FdInfo::GetSurfaceHeightEx(at, FIELD_NAME_CURRENT);
    // the size of the ripple by FishShadowSize (the image 0x0083F5E4)
    const f32 scales[8] = {1.0f, 1.4f, 1.7f, 1.9f, 2.0f, 2.2f, 1.2f, 2.3f};
    const f32 scale = scales[GetShadowSize(m_FishId)];
    const nn::math::VEC3 scale3(scale, scale, scale);
    SeadParticle::Start(&m_Ripple, PARTICLE_CGU_FSH_MOVE, &at, &ANGLE16_VEC3_ZERO, &scale3, true, 0);
}

// 0x001EBDBC (name is ours)
void AcFsFdShadow::UpdateSpeedUp()
{
    ChaseRotation(m_TargetAngle, 0x38E);
    m_Timer.Update();
    if (ssys::ma::Chase(&m_Speed, m_TargetSpeed, m_SpeedStep) && m_Timer.IsDone()) {
        if (m_IsSeaFish) {
            ChangeStateIfMine(STATE_MOVE_S);
        } else {
            ChangeStateIfMine(STATE_MOVE_R);
        }
    }
}

// 0x001EBE68 (name is ours)
void AcFsFdShadow::ExitCreate()
{
    // empty (in the original too)
}

// 0x001EBE6C (name is ours)
void AcFsFdShadow::ExitDelete()
{
    // empty (in the original too)
}

// 0x001EBE70 (name is ours)
void AcFsFdShadow::ExitDriftR()
{
    // empty (in the original too)
}

// 0x001EBE74 (name is ours)
void AcFsFdShadow::ExitDriftS()
{
    // empty (in the original too)
}

// 0x001EBE78 (name is ours)
void AcFsFdShadow::ExitEscape()
{
    // empty (in the original too)
}

// 0x001EBE7C (name is ours)
void AcFsFdShadow::EnterPass()
{
    ReleaseHolder();
    m_Speed = 1.5f;
    m_Timer.Set(PASS_FRAMES);
    UpdateNetState(m_State);
}

// 0x001EBEB4 (name is ours)
void AcFsFdShadow::EnterPick()
{
    ToolBank::GetFloatPositionOfPlayer(static_cast<netgame::PlayerNo>(m_HolderPlayer), &m_TargetPosition);
    m_TargetAngle = GetTargetAngle();
    m_Speed = 0.0f;
    m_TurnStep = 1456;
    m_TargetSpeed = 1.2f;
    m_SpeedStep = 0.02f;
    m_PickStep = PICK_STEP_APPROACH;
    m_NibbleCount = 1;
    UpdateNetState(m_State);
}

// 0x001EBF38 (name is ours)
void AcFsFdShadow::ExitSpeedUp()
{
    // empty (in the original too)
}

// 0x001EBF3C (name is ours)
void AcFsFdShadow::EnterLeave()
{
    const netgame::PlayerNo holder = static_cast<netgame::PlayerNo>(m_HolderPlayer);
    ToolBank::FishHandle* handle = ToolBank::GetFloatHandleOfPlayer(holder);
    if (handle != NULL && handle->m_pFish != NULL) {
        ToolBank::GetFloatPositionOfPlayer(holder, &m_TargetPosition);
        m_TargetAngle = GetTargetAngle();
        m_Speed = 1.0f;
    }
    m_Timer.Set(LEAVE_FRAMES);
    m_IsSplashed = false;
    m_TurnStep = 1456;
    UpdateNetState(m_State);
    ClearFloatHandle(static_cast<netgame::PlayerNo>(m_HolderPlayer));
}

// 0x001EBFD0 (name is ours)
void AcFsFdShadow::EnterMoveS()
{
    m_TargetAngle = GetTargetAngle();
    m_Timer.Set(MOVE_FRAMES);
    UpdateNetState(m_State);
}

// 0x001EC008 slot 0x70
void AcFsFdShadow::SetupModel()
{
    ChangeState(STATE_CREATE);
}

// 0x001EC01C (name is ours)
void AcFsFdShadow::UpdateSpeedDown()
{
    if (TryTakeFloat()) {
        ChangeStateIfMine(STATE_PICK);
        return;
    }
    ChaseRotation(m_TargetAngle, 45);
    if (ssys::ma::Chase(&m_Speed, m_TargetSpeed, m_SpeedStep)) {
        if (m_IsSeaFish) {
            ChangeStateIfMine(STATE_DRIFT_S);
        } else {
            ChangeStateIfMine(STATE_DRIFT_R);
        }
    }
}

// 0x001EC0CC (name is ours)
void AcFsFdShadow::EnterCreate()
{
    m_Speed = 0.0f;
    UpdateNetState(m_State);
    UpdateVisibility();
}

// 0x001EC0FC (name is ours)
void AcFsFdShadow::EnterDriftR()
{
    m_Timer.Set(DRIFT_FRAMES);
    m_TargetAngle = GetAngleOfCurrent(m_BasePosition);
    m_TurnStep = 182;
    UpdateNetState(m_State);
}

// 0x001EC14C (name is ours)
void AcFsFdShadow::EnterDriftS()
{
    m_Timer.Set(DRIFT_FRAMES);
    m_TargetAngle = GetAngleOfCurrent(m_BasePosition);
    m_TurnStep = 45;
    UpdateNetState(m_State);
}

// 0x001EC19C (name is ours)
void AcFsFdShadow::EnterEscape()
{
    ReleaseHolder();
    KillFinWave();
    SpawnRipple(&m_BasePosition);
    m_Timer.Set(ESCAPE_FRAMES);
    m_Speed = 2.0f;
    UpdateNetState(m_State);
}

// 0x001EC200 slot 0xAC
void AcFsFdShadow::TakeOver()
{
    m_HolderPlayer = netgame::GetMyPlayerNo();
    ChangeStateIfMine(STATE_SPEED_UP);
    const netgame::PlayerNo holder = static_cast<netgame::PlayerNo>(m_HolderPlayer);
    ToolBank::FishHandle* handle = ToolBank::GetFloatHandleOfPlayer(holder);
    if (handle != NULL && handle->m_pFish == NULL && ToolBank::GetFreeFloatPositionOfPlayer(holder, NULL)) {
        handle->m_pFish = this;
        ChangeState(STATE_PICK);
        return;
    }
    ChangeStateIfMine(STATE_LEAVE);
    ReleaseNetState(m_NetIndex);
}

// 0x001EC2C8 (name is ours)
void AcFsFdShadow::ExitSpeedDown()
{
    // empty (in the original too)
}

// 0x001EC2CC (name is ours)
void AcFsFdShadow::EnterSpeedUp()
{
    if (--m_SpeedUpCount == 0) {
        ChooseTarget();
        m_SpeedUpCount = static_cast<u8>(GetRandomInRange(3, 5));
    }
    if (GetAttribute95E83FAt(m_BasePosition, FIELD_NAME_CURRENT) == CURRENT_NONE) {
        m_TargetSpeed = 0.5f;
    } else {
        m_TargetSpeed = 0.8f;
    }
    m_IsBlocked = false;
    m_SpeedStep = 0.1f;
    UpdateNetState(m_State);
}

// 0x001EC370 slot 0xB0
void AcFsFdShadow::GiveBack(u8 player)
{
    ClearFloatHandle(static_cast<netgame::PlayerNo>(player));
    const s32 state = GetNetState()->state;
    if (m_State != state) {
        ChangeState(state);
    }
}

// 0x001EC3AC (name is ours)
void AcFsFdShadow::EnterSpeedDown()
{
    m_TargetSpeed = 0.0f;
    m_SpeedStep = 0.05f;
    UpdateNetState(m_State);
}

// 0x001EC3CC (name is ours)
void AcFsFdShadow::ChooseTarget()
{
    // (squared: 3 units in the sea, 4 in a river)
    const f32 maxDistance = m_IsSeaFish ? 9216.0f : 16384.0f;
    if (!FdInfo::IsPart95E93E2(m_BasePosition, FIELD_NAME_CURRENT) && !IsRiverWaterAt(m_BasePosition, m_BasePosition.y)) {
        // out of the water
        ChangeStateIfMine(STATE_DELETE);
        return;
    }
    const f32 dx = m_BasePosition.x - m_StartPosition.x;
    const f32 dy = m_BasePosition.y - m_StartPosition.y;
    const f32 dz = m_BasePosition.z - m_StartPosition.z;
    if (dx * dx + dy * dy + dz * dz >= maxDistance || (m_IsSeaFish && m_IsBlocked)) {
        m_TargetPosition = m_StartPosition;
        m_TargetAngle = GetTargetAngle();
        return;
    }
    if (m_IsSeaFish) {
        // ahead within 60 degrees to both sides
        m_TargetPosition.x = 0.0f;
        m_TargetPosition.y = 0.0f;
        m_TargetPosition.z = 96.0f;
        m_TargetAngle = static_cast<s16>(m_PrevRotation.y.value - 0x2AAB);
        m_TargetAngle += s_Random.getU32(0x5555);
        ssys::ma::RotateY(&m_TargetPosition, MakeAngle(m_TargetAngle));
    } else if (GetAttribute95E83FAt(m_BasePosition, FIELD_NAME_CURRENT) == CURRENT_NONE) {
        // any direction with water two units away
        m_TargetPosition.y = 0.0f;
        bool isWater;
        do {
            m_TargetPosition.x = 0.0f;
            m_TargetPosition.z = FdInfo::UNIT_WORLD_SIZE_XF * 2.0f;
            m_TargetAngle = netgame::Func2FF63C(0x10000);
            ssys::ma::RotateY(&m_TargetPosition, MakeAngle(m_TargetAngle));
            const nn::math::VEC3 position(m_TargetPosition.x + m_BasePosition.x, m_TargetPosition.y + m_BasePosition.y,
                                          m_TargetPosition.z + m_BasePosition.z);
            isWater = IsRiverWaterAt(position, m_BasePosition.y);
        } while (!isWater);
    } else if (m_BasePosition.y == RIVER_SURFACE_HEIGHT && IsNearWaterFall(&m_BasePosition)) {
        m_TargetPosition = m_StartPosition;
        m_TargetAngle = GetTargetAngle();
        return;
    } else {
        // three units ahead within 30 degrees to both sides
        m_TargetPosition.x = 0.0f;
        m_TargetPosition.y = 0.0f;
        m_TargetPosition.z = FdInfo::UNIT_WORLD_SIZE_XF * 3.0f;
        m_TargetAngle = static_cast<s16>(m_PrevRotation.y.value - 0x1555);
        m_TargetAngle += s_Random.getU32(0x2AAB);
        ssys::ma::RotateY(&m_TargetPosition, MakeAngle(m_TargetAngle));
    }
    m_TargetPosition.x += m_BasePosition.x;
    m_TargetPosition.y += m_BasePosition.y;
    m_TargetPosition.z += m_BasePosition.z;
}

// 0x001EC740 slot 0x64
void AcFsFdShadow::Move()
{
    const s32 state = m_State;
    if (IsMyFish()) {
        UpdateVelocity();
        m_BasePosition.x += m_Velocity.x;
        m_BasePosition.y += m_Velocity.y;
        m_BasePosition.z += m_Velocity.z;
        m_Position = m_BasePosition;
        m_Position.x += m_PositionOffset.x;
        m_Position.y += m_PositionOffset.y;
        m_Position.z += m_PositionOffset.z;
        m_GroundHeight = GetGroundHeight();
        m_CurveAngle = GetWorldCurvePosition(&m_CurvedPosition, static_cast<const nn::math::VEC3&>(m_Position)).value;
        UpdateVisibility();
        if (m_IsVisible) {
            nn::math::MTX34 matrix;
            GetModelMatrix(&matrix);
            Update(matrix);
        } else if (m_IsUpdateFramesHidden) {
            UpdateFrames();
        }
        BsFishFieldMgr::NetFishState* net = GetNetState();
        net->posX = static_cast<u32>(m_Position.x) >> 2;
        net->posZ = static_cast<u32>(m_Position.z) >> 2;
        m_NetDirection = static_cast<s16>(m_PrevRotation.y.value) >> 12;
        net->direction = m_NetDirection;
        m_IsNetStateWritten = true;
        BsCamera* camera = BsCamera::s_pInstance;
        if (state == STATE_CREATE || state == STATE_ESCAPE || state == STATE_PASS) {
            return;
        }
        if (state == STATE_DELETE) {
            m_IsVisible = false;
            return;
        }
        if (camera != NULL) {
            const f32 fadeDistance = BsFishFieldMgr::Func251EE8();
            const f32 distance = camera->m_pCamera->m_Eye.z - m_Position.z;
            if (distance > 0.0f && distance < fadeDistance) {
                m_FadeAlpha = static_cast<s32>((fadeDistance - distance) / fadeDistance * 255.0f);
                SetMainAlphaOfBuffer(m_FadeAlpha);
            }
        }
        return;
    }
    if (state != STATE_HIT) {
        BsCamera* camera = BsCamera::s_pInstance;
        if (camera != NULL) {
            const f32 fadeDistance = BsFishFieldMgr::Func251EE8();
            const f32 distance = camera->m_pCamera->m_Eye.z - m_Position.z;
            if (distance > 0.0f && distance < fadeDistance) {
                ssys::ma::Chase(&m_FadeAlpha, static_cast<s32>((fadeDistance - distance) / fadeDistance * 255.0f), 16);
                SetMainAlphaOfBuffer(m_FadeAlpha);
            }
        }
        // the fish follows its net state
        f32 maxStep = 0.1f;
        switch (state) {
        case STATE_DRIFT_S:
        case STATE_DRIFT_R:
            ChaseRotation(m_NetAngle, 45);
            maxStep = -0.05f - m_DriftStep;
            break;
        case STATE_PICK:
            ChaseRotation(m_NetAngle, 0x222);
            maxStep = 0.56f;
            break;
        case STATE_ESCAPE:
        case STATE_PASS:
            KillFinWave();
            if (m_HasFinWave) {
                m_BasePosition.y -= 0.5f;
            }
            ssys::ma::Chase(&m_FadeAlpha, 0, 48);
            SetMainAlpha(m_FadeAlpha, m_HasFinWave, false);
            ChaseRotation(m_NetAngle, 0x11C7);
            maxStep = 2.0f;
            break;
        case STATE_DELETE:
            KillFinWave();
            ssys::ma::Chase(&m_FadeAlpha, 0, 48);
            SetMainAlpha(m_FadeAlpha, m_HasFinWave, false);
            ChaseRotation(m_NetAngle, 0x222);
            break;
        case STATE_CREATE:
            maxStep = 0.0f;
            ChaseRotation(m_NetAngle, 0x222);
            break;
        default:
            if (m_HasFinWave) {
                ssys::ma::Chase(&m_Alpha, 255, 16);
                SetMainAlpha(m_Alpha, m_HasFinWave, false);
                ssys::ma::Chase(&m_PositionOffset.y, 0.0f, 0.5f);
                SetMainAlphaOfBuffer(m_FadeAlpha);
            }
            ChaseRotation(m_NetAngle, 0x1C7);
            maxStep = 0.6f;
            break;
        }
        ChaseXZ(&m_BasePosition, &m_TargetPosition, 1.0f, maxStep);
    }
    m_Position = m_BasePosition;
    m_Position.x += m_PositionOffset.x;
    m_Position.y += m_PositionOffset.y;
    m_Position.z += m_PositionOffset.z;
    m_GroundHeight = GetGroundHeight();
    UpdateWorldCurve();
    UpdateVisibility();
    if (m_IsVisible) {
        nn::math::MTX34 matrix;
        GetModelMatrix(&matrix);
        Update(matrix);
    } else {
        UpdateFrames();
    }
    if (state == STATE_DELETE) {
        m_IsVisible = false;
    }
}

// 0x001ECD08 slot 0x60
void AcFsFdShadow::PreMove()
{
    const s32 state = m_State;
    if (IsMyFish()) {
        UpdateState();
        if (m_IsVisible) {
            m_LifeTimer.count = 0;
            m_WasVisible = true;
        } else if (m_WasVisible) {
            if (m_LifeTimer.Update()) {
                ChangeStateIfMine(STATE_DELETE);
            }
        } else if (m_PlayerCheckTimer.Update()) {
            // the fish ends when all players are farther than 48 units
            const f32 range = static_cast<f32>(48u) * FdInfo::UNIT_WORLD_SIZE_XF;
            const f32 rangeSq = range * range;
            bool hasPlayer = false;
            bool isAllFar = true;
            for (s32 i = 0; i < 4; i++) {
                const nn::math::VEC3* position = PlayerGetActorPosition(static_cast<u8>(i), true);
                if (position != NULL) {
                    hasPlayer = true;
                    const f32 dx = m_BasePosition.x - position->x;
                    const f32 dy = m_BasePosition.y - position->y;
                    const f32 dz = m_BasePosition.z - position->z;
                    if (dx * dx + dy * dy + dz * dz < rangeSq) {
                        isAllFar = false;
                    }
                }
            }
            if (hasPlayer & isAllFar) {
                ChangeStateIfMine(STATE_DELETE);
            }
            m_PlayerCheckTimer.count = 0;
        }
        if (IsAnyUnitMarkSet() && state != STATE_PICK && state != STATE_PASS && state != STATE_CREATE &&
            state != STATE_ESCAPE && state != STATE_HIT && state != STATE_DELETE) {
            // the fish flees from a marked unit around it (away from the nearest player)
            const s8 offsetsX[9] = {-1, 0, 1, -1, 0, 1, -1, 0, 1};
            const s8 offsetsZ[9] = {-1, -1, -1, 0, 0, 0, 1, 1, 1};
            s32 x;
            s32 z;
            FdInfo::ToUnit(x, z, m_BasePosition);
            for (u32 i = 0; i < 9; i++) {
                if (!IsUnitMarked(offsetsX[i] + x, offsetsZ[i] + z)) {
                    continue;
                }
                nn::math::VEC3 away(0.0f, 0.0f, 0.0f);
                for (s32 player = 0; player < 4; player++) {
                    const nn::math::VEC3* position = PlayerGetActorPosition(static_cast<u8>(player), true);
                    if (position == NULL) {
                        continue;
                    }
                    const nn::math::VEC3 diff(m_BasePosition.x - position->x, m_BasePosition.y - position->y,
                                              m_BasePosition.z - position->z);
                    const f32 lengthSq = away.x * away.x + away.y * away.y + away.z * away.z;
                    if (fabsf(lengthSq) <= FLT_EPSILON ||
                        diff.x * diff.x + diff.y * diff.y + diff.z * diff.z < lengthSq) {
                        away = diff;
                    }
                }
                ssys::ma::NormalizeIfPossible(&away);
                const f32 distance = FdInfo::UNIT_WORLD_SIZE_XF * 2.0f;
                away.x *= distance;
                away.y *= distance;
                away.z *= distance;
                m_TargetPosition = nn::math::VEC3(m_BasePosition.x + away.x, m_BasePosition.y + away.y,
                                                  m_BasePosition.z + away.z);
                m_TargetAngle = GetTargetAngle();
                KillFinWave();
                ChangeStateIfMine(STATE_ESCAPE);
                break;
            }
        }
    } else {
        // the fish of another console follows its net state
        BsFishFieldMgr::NetFishState* net = GetNetState();
        m_TargetPosition.x = static_cast<f32>(static_cast<u32>(net->posX * 4));
        m_TargetPosition.z = static_cast<f32>(static_cast<u32>(net->posZ * 4));
        m_NetDirection = net->direction;
        m_NetAngle = static_cast<s16>(m_NetDirection << 12);
        const f32 dx = m_Position.x - m_BackupPosition.x;
        const f32 dy = m_Position.y - m_BackupPosition.y;
        const f32 dz = m_Position.z - m_BackupPosition.z;
        m_Speed = sqrtf(dx * dx + dy * dy + dz * dz) * 50.0f;
        switch (state) {
        case STATE_MOVE_S:
        case STATE_MOVE_R: {
            const s32 random = netgame::Func2FF63C(100);
            if (random < 3) {
                SpawnRipple(&m_BasePosition);
            }
            break;
        }
        case STATE_DRIFT_S:
        case STATE_DRIFT_R:
            m_Speed = 0.0f;
            break;
        case STATE_ESCAPE:
            m_Speed = 2.0f;
            break;
        case STATE_PICK: {
            BsFishFieldMgr::NetFishState* pickNet = GetNetState();
            if (pickNet == NULL) {
                break;
            }
            const netgame::PlayerNo owner = static_cast<netgame::PlayerNo>(pickNet->owner);
            const nn::math::VEC3 diff(m_TargetPosition.x - m_BasePosition.x, m_TargetPosition.y - m_BasePosition.y,
                                      m_TargetPosition.z - m_BasePosition.z);
            nn::math::VEC3 forward(0.0f, 0.0f, 1.0f);
            ssys::ma::RotateY(&forward, m_PrevRotation.y);
            if (forward.x * diff.x + forward.z * diff.z <= 0.0f) {
                // at the float (it swam past it)
                m_Speed = 0.0f;
                if (!m_IsSplashed) {
                    m_IsSplashed = true;
                    ToolBank::PlayFloatSplashOfPlayer(owner);
                }
            } else {
                ToolBank::GetFloatPositionOfPlayer(owner, &m_TargetPosition);
                m_Speed = 1.0f;
                m_IsSplashed = false;
            }
            break;
        }
        case STATE_HIT:
        case STATE_PASS:
        case STATE_LEAVE:
        case STATE_DELETE:
            UpdateState();
            break;
        }
    }
    if (m_Speed > 0.0f) {
        SetAnimSpeed(m_Speed + 0.1f);
    } else {
        SetAnimSpeed(0.3f);
    }
    if (state == STATE_HIT) {
        // the hooked fish struggles in the water
        u32 sound = SE_OBJ_FISH_STRUGGLE_WATER_S;
        switch (GetShadowSize(m_FishId)) {
        case 2:
        case 6:
            sound = SE_OBJ_FISH_STRUGGLE_WATER_M;
            break;
        case 3:
        case 4:
            sound = SE_OBJ_FISH_STRUGGLE_WATER_L;
            break;
        case 5:
        case 7:
            sound = SE_OBJ_FISH_STRUGGLE_WATER_XL;
            break;
        }
        m_Audio.SetPosition(&m_BasePosition);
        m_Audio.HoldSound(sound);
    } else if (m_FishId == item::FISH_ID_FROG) {
        m_Audio.SetPosition(&m_BasePosition);
        m_Audio.HoldSound(SE_INSECT_FROG);
    }
    if (m_FinWave.GetEmitterSet() != NULL) {
        // the fin wave on the surface behind the fish
        nn::math::VEC3 offset(0.0f, 0.0f, -10.0f);
        ssys::ma::RotateY(&offset, m_PrevRotation.y);
        nn::math::VEC3 position(m_BasePosition.x + offset.x, m_BasePosition.y + offset.y, m_BasePosition.z + offset.z);
        position.y = FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT);
        m_FinWave.SetTransform(&position, &m_PrevRotation, GetShadowScale(GetShadowSize(m_FishId)), true);
    }
}

// 0x001ED654 (name is ours)
bool AcFsFdShadow::TryTakeFloat()
{
    if (IsOthersFish()) {
        return false;
    }
    for (u32 i = 0; i < 4; i++) {
        const netgame::PlayerNo player = static_cast<netgame::PlayerNo>(i);
        nn::math::VEC3 floatPosition;
        if (!ToolBank::GetFreeFloatPositionOfPlayer(player, &floatPosition)) {
            continue;
        }
        if (m_IsSeaFish) {
            // (a sea fish only takes a float with the sea all around it)
            if (!IsSeaAt(floatPosition, -32.0f, -32.0f) || !IsSeaAt(floatPosition, 0.0f, -32.0f) ||
                !IsSeaAt(floatPosition, 32.0f, -32.0f) || !IsSeaAt(floatPosition, -32.0f, 0.0f) ||
                !IsSeaAt(floatPosition, 32.0f, 0.0f) || !IsSeaAt(floatPosition, -32.0f, 32.0f) ||
                !IsSeaAt(floatPosition, 0.0f, 32.0f) || !IsSeaAt(floatPosition, 32.0f, 32.0f)) {
                return false;
            }
        }
        const f32 dx = floatPosition.x - m_BasePosition.x;
        const f32 dy = floatPosition.y - m_BasePosition.y;
        const f32 dz = floatPosition.z - m_BasePosition.z;
        const u32 rod = ToolBank::GetRodKindOfPlayer(player);
        const s32 level = g_FishParams[static_cast<u8>(GetArg())].hookLevel;
        const f32 range = GetRodRange(rod, level) * FdInfo::UNIT_WORLD_SIZE_XF;
        if (range * range <= dx * dx + dy * dy + dz * dz) {
            continue;
        }
        const s16 maxAngle = GetRodAngle(rod, level);
        ToolBank::FishHandle* handle = ToolBank::GetFloatHandleOfPlayer(player);
        if (handle == NULL) {
            continue;
        }
        const math::Angle16 angle = math::Angle16::Atan2(dx, dz);
        s32 turn = static_cast<s16>(angle.value - m_PrevRotation.y.value);
        if (turn < 0) {
            turn = -turn;
        }
        if (turn < maxAngle) {
            m_HolderPlayer = static_cast<u8>(i);
            handle->m_pFish = this;
            RequestOwnership(static_cast<netgame::PlayerNo>(m_HolderPlayer), m_NetIndex);
            return true;
        }
    }
    return false;
}

// 0x001ED99C (name is ours)
AcFsFdShadow::AcFsFdShadow() : m_TargetAngle(0)
{
    // (m_Alpha is set by OnModelCreated)
}

// (both entries call the body with the VTT argument at 0x001EDA60 (0x001EDA58 falls into it), which GCC writes as the
// base-object destructor; check.py does not compare that variant)
// 0x001EDA58 slot 0x00
// 0x001EDA44 slot 0x04 (deleting dtor)
AcFsFdShadow::~AcFsFdShadow()
{
    // (only the members and the bases are destroyed)
}

// 0x0027DA34 (name is ours)
void AcFsFdShadow::ExitLeave()
{
    m_Timer.Set(PASS_FRAMES);
    m_IsSplashed = false;
    ReleaseHolder();
}

// 0x0027DD14 (name is ours)
void AcFsFdShadow::EnterMoveR()
{
    m_TargetAngle = GetTargetAngle();
    m_Timer.Set(MOVE_FRAMES);
    UpdateNetState(m_State);
}

// 0x0027E110 (name is ours)
void AcFsFdShadow::EnterDelete()
{
    KillFinWave();
    UpdateNetState(m_State);
    ReleaseOwnNetState();
}

// 0x002FDF5C slot 0x6C
void AcFsFdShadow::OnModelCreated()
{
    AcFishFieldBase::OnModelCreated();
    m_FadeAlpha = 0;
    m_Alpha = 0;
    SetMainAlpha(m_Alpha, m_HasFinWave, false);
}

// 0x00712574 slot 0x48
const char* AcFsFdShadow::vf_0x48()
{
    return GetStateName();
}

// 0x00712598 slot 0xA4
SvFgName AcFsFdShadow::GetCaughtItem() const
{
    return GetItem();
}
