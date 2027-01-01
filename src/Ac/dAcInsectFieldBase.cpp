#include "Ac/dAcInsectFieldBase.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include "Bs/dBsShowMgr.h"
#include "Other/dSeadParticle.h"
#include "Other/dWorldCurve.h"
#include "nn/math/math_MTX34.h"
#include "Particle/dParticleId.h"
#include "Sound/dSoundLabel.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvFgName.h"
#include "field/dFdInfo.h"
#include "field/dFieldTypes.h"
#include "math/dAngle16.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_Api.h"
#include "nw/gfx/gfx_Material.h"
#include "script/dScriptExtern.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include <math.h>

namespace {

// the bits of the argument of the process (AcObjectBase::MakeCreateArg)
const u32 ARG_SERIAL_SHIFT = 8;
const u32 ARG_INDEX_SHIFT = 16;
const u32 ARG_INDEX_MASK = 0xF;
const u32 ARG_WITHOUT_MODEL_SHIFT = 20;

// the random part of the frames out of view
const u32 INVISIBLE_FRAMES_RANDOM = 600;

// GetSpeedToTarget: at most this speed
const f32 MAX_SPEED_TO_TARGET = 3.0f;

// Func2C3494: the fg kind and the range of ids of the kinds 4 and 2
const u32 FG_KIND_6 = 6;
const u32 KIND_2_FIRST_ID = 112;
const u32 KIND_2_LAST_ID = 123;

} // namespace

// 0x002C413C (name is ours)
AcInsectFieldBase::AcInsectFieldBase()
    : m_Flags(0), m_Unknown19C(0), m_IsSplashed(false), m_Unknown1A8(0), m_pNetState(NULL), m_pLinks(NULL),
      m_pCatcher(NULL), m_InvisibleFrames(0), m_InvisibleFramesLimit(0), m_IsEscaping(false), m_Unknown1CE(0)
{
}

// (both entries call the body with the VTT argument)
// 0x002C41B8 (vtt body)
// 0x002C41A8 slot 0x00
// 0x002C4194 slot 0x04 (deleting dtor)
AcInsectFieldBase::~AcInsectFieldBase()
{
    // (only the members and the bases are destroyed)
}

// (both entries call the body with the VTT argument)

// 0x002C2E7C slot 0x20
bool AcInsectFieldBase::CanCalc() const
{
    if (!AcInsectCommon::CanCalc()) {
        return false;
    }
    if (m_IsWithoutModel) {
        return true;
    }
    if (m_State == STATE_LEAVING) {
        if (netgame::IsMultiPlayerEntry(this) && netgame::IsStageControlEntry(this)) {
            const_cast<AcInsectFieldBase*>(this)->Stop();
        }
        return false;
    }
    if (m_State != STATE_FREE) {
        return false;
    }
    if (netgame::IsMultiPlayerEntry(this) && !netgame::IsStageControlEntry(this) && !m_IsHeld) {
        const_cast<AcInsectFieldBase*>(this)->SyncNetState();
    }
    return true;
}

// 0x002C2F3C slot 0xA8 (name is ours)
void AcInsectFieldBase::GoAway()
{
    // empty (in the original too)
}

// 0x002C3070 slot 0x98 (name is ours)
void AcInsectFieldBase::SetupInsect()
{
    m_IsWithoutModel = (GetArg() >> ARG_WITHOUT_MODEL_SHIFT) & 1;
    if (!m_IsWithoutModel) {
        m_Position.y += FdInfo::GetHeight(ssys::ma::Vec3(m_Position.x, 0.0f, m_Position.z));
    }
    m_BasePosition = m_Position;
    m_TargetPosition = m_Position;
    m_GroundHeight = GetGroundHeight();
    m_ItemUnique = MakeRandomInsectSize(m_InsectId);
    m_SizeScale = GetInsectSizeScale(m_ItemUnique, m_InsectId);
    m_Serial = static_cast<u8>(GetArg() >> ARG_SERIAL_SHIFT);
    m_NetIndex = static_cast<u8>((GetArg() >> ARG_INDEX_SHIFT) & ARG_INDEX_MASK);
    m_ViewRadius = VIEW_RADIUS;
    const s32 random = GetRandom(INVISIBLE_FRAMES_RANDOM);
    const s32 limit = stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()) ? BsInsectFieldMgr::Func2ACB9C()
                                                                                 : INVISIBLE_FRAMES_LIMIT;
    m_InvisibleFramesLimit = limit - random;
    m_InvisibleFrames = 0;
    if (!m_IsWithoutModel && netgame::IsMultiPlayerEntry(this) && !netgame::IsStageControlEntry(this) && GetNetState()->isShown) {
        m_State = STATE_SHOWN;
        m_IsCatchable = false;
    }
    m_IsCatchable = true;
    if (netgame::IsMultiPlayerEntry(this) && !netgame::IsStageControlEntry(this)) {
        m_IsFearUpdated = false;
    }
    m_BufferOption = nw::gfx::Material::BUFFER_MATERIAL_COLOR;
    OnSetup();
    FdInfo::ToUnit(m_UnitX, m_UnitZ, static_cast<const ssys::ma::Vec3&>(m_Position));
    Func307340(&m_BlockX, &m_BlockZ, &m_Position);
    m_IsOnGround = false;
}

// 0x002C3280 slot 0xD0 (name is ours)
void AcInsectFieldBase::OnSetup()
{
    // empty (in the original too)
}

// 0x002C3284 slot 0x9C (name is ours)
void AcInsectFieldBase::CleanupInsect()
{
    OnCleanup();
    for (Link* link = m_pLinks; link != NULL;) {
        Link* next = link->pNext;
        link->pInsect = NULL;
        link->pNext = NULL;
        link = next;
    }
    ReleaseCatcher();
    if (!m_IsWithoutModel) {
        if (g_InsectParams[m_InsectId].isPermanent) {
            BsInsectFieldMgr::s_pInstance->ClearPermanentEntry(this);
        } else {
            BsInsectFieldMgr::s_pInstance->RemoveInsect(this);
        }
    }
}

// 0x002C3320 slot 0xD4 (name is ours)
void AcInsectFieldBase::OnCleanup()
{
    // empty (in the original too)
}

// 0x002C3324 (name is ours)
void AcInsectFieldBase::EnterLink(Link* link)
{
    if (link == NULL) {
        return;
    }
    link->pNext = m_pLinks;
    m_pLinks = link;
    link->pInsect = this;
}

// 0x002C3340 slot 0xC0 (name is ours)
bool AcInsectFieldBase::RequestResource(const char* path)
{
    BsInsectFieldMgr* mgr = BsInsectFieldMgr::s_pInstance;
    return mgr->RequestResource(m_InsectId, path);
}

// 0x002C335C slot 0x28
void AcInsectFieldBase::HandleCalcResult(oml::framework::Result result)
{
    if (!m_IsWithoutModel) {
        if (netgame::IsMultiPlayerEntry(this) && netgame::IsStageControlEntry(this)) {
            BsInsectFieldMgr::s_pInstance->ShareNetState(m_NetIndex);
        }
        if (m_IsCatchable && !m_IsStopped) {
            ssys::ma::Vec3 center(m_Position);
            center.y += GetCollisionHeight();
            EnterInsectCollision(&center, this, m_ViewSphere.radius);
        }
    }
    Actor::HandleCalcResult(result);
}

// 0x002C341C slot 0x7C
void AcInsectFieldBase::UpdateVisibility()
{
    const bool isVisible = IsVisible();
    m_IsVisible = isVisible;
    if (isVisible) {
        m_InvisibleFrames = 0;
        return;
    }
    if (m_InvisibleFramesLimit > m_InvisibleFrames) {
        m_InvisibleFrames++;
    }
    if (m_InvisibleFramesLimit > m_InvisibleFrames) {
        return;
    }
    if (IsControlledHere()) {
        Stop();
    }
}

// 0x002C3494 (name is ours)
u32 AcInsectFieldBase::Func2C3494(const SvFgName* item)
{
    if (!Func76A8D8(item)) {
        return 0;
    }
    if (item->GetFgKind() == FG_KIND_6) {
        return 4;
    }
    return item->GetFgNameId() - KIND_2_FIRST_ID > KIND_2_LAST_ID - KIND_2_FIRST_ID ? 1 : 2;
}

// 0x002C34D8 (name is ours)
void AcInsectFieldBase::StartEscape(bool keepDirection, bool fast)
{
    m_IsCatchable = false;
    if (m_IsWithoutModel || m_IsHeld || keepDirection) {
        m_PrevRotation.y = m_Rotation.y;
    } else {
        m_PrevRotation.y.value = GetEscapeTurn();
    }
    m_PrevRotation.x.value = 0;
    m_PrevRotation.z.value = 0;
    m_IsEscaping = true;
    const InsectEscapeParam* param = g_pInsectEscapeParam;
    m_EscapeFrames = param->escapeFrames;
    m_IsFearUpdated = false;
    m_Speed = fast ? param->speedFast : param->speed;
    m_FallSpeed = 0.0f;
    m_Acceleration = 0.0f;
}

// 0x002C35A0 (name is ours)
void AcInsectFieldBase::LeaveLink(Link* link)
{
    if (link == NULL) {
        return;
    }
    Link* prev = NULL;
    for (Link* it = m_pLinks; it != NULL; it = it->pNext) {
        if (it == link) {
            if (prev != NULL) {
                prev->pNext = it->pNext;
            } else {
                m_pLinks = it->pNext;
            }
            break;
        }
        prev = it;
    }
    link->pInsect = NULL;
    link->pNext = NULL;
}

// 0x002C35F8 (name is ours)
void AcInsectFieldBase::WriteNetState(u32 value)
{
    if (!netgame::IsMultiPlayerEntry(this) || !netgame::IsStageControlEntry(this)) {
        return;
    }
    BsInsectFieldMgr::NetInsectState* state = GetNetState();
    state->posX = static_cast<u32>(m_TargetPosition.x) >> 2;
    state->posZ = static_cast<u32>(m_TargetPosition.z) >> 2;
    state->state = value;
    state->_unk42 = m_Unknown18E;
}

// 0x002C3704 (name is ours)
void AcInsectFieldBase::Leave()
{
    if (!m_IsWithoutModel && netgame::IsMultiPlayerEntry(this) && !netgame::IsStageControlEntry(this)) {
        m_State = STATE_LEAVING;
        m_IsCatchable = false;
    } else {
        Stop();
    }
}

// 0x002C3758 slot 0xC8 (name is ours)
bool AcInsectFieldBase::UpdateGround()
{
    const f32 height = GetFieldHeight();
    if ((m_Flags & FLAG_TEST_WATER) &&
        FdInfo::IsPart95E93ENonZero(static_cast<const ssys::ma::Vec3&>(m_Position), FIELD_NAME_CURRENT)) {
        const f32 half = FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
        bool isInWater;
        if (height > half) {
            isInWater = !(m_Position.y > height + half);
        } else {
            isInWater = !(m_Position.y > half);
        }
        if (isInWater) {
            SplashDown();
            Leave();
            return true;
        }
    }

    s32 x, z;
    FdInfo::ToUnit(x, z, static_cast<const ssys::ma::Vec3&>(m_Position));
    bool isLanded = false;
    const bool isControlled = IsControlledHere();
    const bool isSpecial = FdInfo::IsAttribute02_03_04_A2_A5_F8(x, z, FIELD_NAME_CURRENT);
    if ((isControlled || (!isSpecial && !m_Unknown19C)) && m_Position.y < height) {
        if (m_GroundHeight >= height ||
            (!FdInfo::IsFlat(x, z, FIELD_NAME_CURRENT) &&
             m_GroundHeight + (m_Velocity.x < m_Velocity.z ? m_Velocity.z : m_Velocity.x) * 0.5f >= height)) {
            m_Position.y = height;
            isLanded = true;
        } else {
            // blocked: back to the last position (on x / z)
            m_Position.x = m_BackupPosition.x;
            m_Position.z = m_BackupPosition.z;
            const f32 y = m_Position.y < m_GroundHeight ? m_GroundHeight : m_Position.y;
            m_Position.y = y;
            m_IsOnGround = y == m_GroundHeight;
            return true;
        }
    }
    m_UnitX = x;
    m_UnitZ = z;
    m_GroundHeight = (isSpecial && !isControlled)
                         ? FdInfo::GetBgHeight(static_cast<const ssys::ma::Vec3&>(m_Position), FIELD_NAME_CURRENT)
                         : height;
    m_IsOnGround = m_Position.y == height;
    return isLanded;
}

// 0x002C39D8 (name is ours)
void AcInsectFieldBase::UpdateFlyAway()
{
    if (--m_EscapeFrames != 0) {
        const InsectEscapeParam* param = g_pInsectEscapeParam;
        ssys::ma::ChaseAngle(reinterpret_cast<s16*>(&m_PrevRotation.x.value), param->flyAwayPitch,
                             param->flyAwayPitchStep);
        m_RotationOffset.x.value = -m_PrevRotation.x.value;
        return;
    }
    Leave();
    m_Speed = 0.0f;
}

// 0x002C3A8C slot 0xB4 (name is ours)
u32 AcInsectFieldBase::GetNetStateValue()
{
    return 0;
}

// 0x002C3A94 slot 0xDC (name is ours)
void AcInsectFieldBase::SyncNetState()
{
    // empty (in the original too)
}

// 0x002C3A98 slot 0xD8 (name is ours)
void AcInsectFieldBase::SplashDown()
{
    if (m_IsSplashed) {
        return;
    }
    m_IsSplashed = true;
    m_Audio.StartSound(SE_OBJ_CMN_SPLASH_DOWN_XS);
    const ssys::ma::Vec3 position(
        m_Position.x, FdInfo::GetSurfaceHeightEx(static_cast<const ssys::ma::Vec3&>(m_Position), FIELD_NAME_CURRENT),
        m_Position.z);
    SeadParticle::Start(PARTICLE_CG_WATER, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
}

// 0x002C3B1C slot 0xB8 (name is ours)
bool AcInsectFieldBase::IsRemovedWithNetState()
{
    return true;
}

// 0x002C3B24 (name is ours)
void AcInsectFieldBase::UpdateDropAway()
{
    if (--m_EscapeFrames != 0) {
        if (m_Position.y <= GetGroundHeight()) {
            m_FallSpeed = 0.0f;
        } else {
            const InsectEscapeParam* param = g_pInsectEscapeParam;
            f32 speed = m_FallSpeed + param->dropAcceleration;
            if (speed < param->dropMaxSpeed) {
                speed = param->dropMaxSpeed;
            }
            m_FallSpeed = speed;
            m_BasePosition.y += speed;
        }
        return;
    }
    Leave();
    m_Speed = 0.0f;
}

// 0x002C3C10 slot 0xC4 (name is ours)
bool AcInsectFieldBase::LoadFile(const char* path)
{
    if (m_IsWithoutModel) {
        return true;
    }
    if (!RequestResource(path)) {
        return false;
    }
    BsInsectFieldMgr* mgr = BsInsectFieldMgr::s_pInstance;
    mgr->GetResource(&m_pResourceLoader, m_InsectId);
    return true;
}

// 0x002C3C6C (name is ours)
f32 AcInsectFieldBase::GetEscapeFadeRatio() const
{
    const InsectEscapeParam* param = g_pInsectEscapeParam;
    const u16 total = param->escapeFrames;
    const f32 elapsed = static_cast<f32>(total) - static_cast<f32>(m_EscapeFrames);
    const f32 start = static_cast<f32>(param->fadeStartFrames);
    const f32 totalSq = static_cast<f32>(static_cast<s32>(total * total));
    const f32 scale = 1.0f / (start * start - totalSq);
    if (elapsed >= start) {
        return -(totalSq * scale) + scale * elapsed * elapsed;
    }
    return 1.0f;
}

// 0x002C3CE4 slot 0x88
bool AcInsectFieldBase::HasModel() const
{
    return !m_IsWithoutModel;
}

// 0x002C3CF8 (name is ours)
bool AcInsectFieldBase::FadeOutShadow(f32 ratio)
{
    return ssys::ma::Chase(&m_ShadowOpacity, 0.0f, ratio / static_cast<f32>(g_pInsectEscapeParam->escapeFrames));
}

// 0x002C3D24 (name is ours)
void AcInsectFieldBase::HoldAt(const ssys::ma::Vec3* position)
{
    if (m_IsHeld) {
        return;
    }
    m_IsHeld = true;
    m_State = STATE_FREE;
    m_BasePosition = *position;
    m_Position = *position;
    m_BackupPosition = *position;
    const math::Angle16Vec3 zero = {0, 0, 0};
    m_PrevRotation = zero;
    m_Rotation = zero;
    GoAway();
}

// 0x002C3DE4 slot 0xAC (name is ours)
void AcInsectFieldBase::OnStateChanged()
{
    // empty (in the original too)
}

// 0x002C3DE8 (name is ours)
void AcInsectFieldBase::PlaceAtNetPosition(ssys::ma::Vec3* position, math::Angle16Vec3* rotation, u8)
{
    position->y = 0.0f;
    rotation->x.value = 0;
    rotation->y.value = 0;
    rotation->z.value = 0;
}

// 0x002C3E08 (name is ours)
s16 AcInsectFieldBase::GetEscapeTurn() const
{
    if (m_Fear.m_ThreatDistanceSq >= m_Fear.m_RadiusSq) {
        return 0;
    }
    s16 turn = g_pInsectEscapeParam->escapeTurn;
    if (m_BasePosition.x < m_Fear.m_ThreatPosition.x) {
        turn = -turn;
    }
    return turn;
}

// 0x002C3E4C slot 0x80
void AcInsectFieldBase::UpdateVelocity()
{
    m_Velocity.x = 0.0f;
    m_Velocity.y = 0.0f;
    m_Velocity.z = 0.0f;
    m_Speed += m_Acceleration;
    m_Sin = nn::math::SinIdx(m_PrevRotation.y.value);
    m_Cos = nn::math::CosIdx(m_PrevRotation.y.value);
    if (m_Speed == 0.0f) {
        return;
    }
    if (m_PrevRotation.x.value != 0) {
        m_Velocity.z = m_Speed;
        m_Velocity.x = 0.0f;
        m_Velocity.y = 0.0f;
        ssys::ma::RotateX(&m_Velocity, m_PrevRotation.x);
        ssys::ma::RotateY(&m_Velocity, m_PrevRotation.y);
        return;
    }
    m_Velocity.x = m_Sin * m_Speed;
    m_Velocity.z = m_Cos * m_Speed;
}

// 0x002C3F14 slot 0xBC (name is ours)
f32 AcInsectFieldBase::GetCollisionHeight()
{
    return 0.0f;
}

// 0x002C3F20 (name is ours)
void AcInsectFieldBase::ReleaseCatcher()
{
    if (m_pCatcher != NULL) {
        m_pCatcher->pInsect = NULL;
        m_pCatcher = NULL;
    }
}

// 0x002C3F3C slot 0xCC (name is ours)
f32 AcInsectFieldBase::GetFieldHeight()
{
    return FdInfo::GetHeight(static_cast<const ssys::ma::Vec3&>(m_Position));
}

// 0x002C3F44 slot 0xB0 (name is ours)
void AcInsectFieldBase::OnPlayerNear(const ssys::ma::Vec3*, u8)
{
    // empty (in the original too)
}

// 0x002C3F48 slot 0x64
void AcInsectFieldBase::Move()
{
    UpdateVelocity();
    m_BasePosition.x += m_Velocity.x;
    m_BasePosition.y += m_Velocity.y;
    m_BasePosition.z += m_Velocity.z;
    m_Position = m_BasePosition;
    m_Position.x += m_PositionOffset.x;
    m_Position.y += m_PositionOffset.y;
    m_Position.z += m_PositionOffset.z;
    if (UpdateGround()) {
        m_BasePosition = m_Position;
        m_BasePosition.x -= m_PositionOffset.x;
        m_BasePosition.y -= m_PositionOffset.y;
        m_BasePosition.z -= m_PositionOffset.z;
    }
    UpdateWorldCurve();
    UpdateVisibility();
    if (m_IsVisible) {
        nn::math::MTX34 matrix;
        GetModelMatrix(&matrix);
        Update(matrix);
    } else if (m_IsUpdateFramesHidden) {
        UpdateFrames();
    }
}

// 0x002C40EC slot 0x2C
bool AcInsectFieldBase::CanDraw() const
{
    if (!AcObjectBase::CanDraw()) {
        return false;
    }
    return m_State == STATE_FREE;
}

// 0x002C4114 slot 0xA0
void AcInsectFieldBase::vf_0xA0()
{
    Stop();
}

// 0x00521750 slot 0xA4
void AcInsectFieldBase::vf_0xA4(g3d::ResourceLoader*)
{
    Stop();
}

// 0x002C4118 slot 0x78
void AcInsectFieldBase::UpdateWorldCurve()
{
    m_CurveAngle = GetWorldCurvePosition(&m_CurvedPosition, static_cast<const ssys::ma::Vec3&>(m_Position)).value;
}

// 0x002D5EF0 slot 0x4C
void AcInsectFieldBase::OnInitialized()
{
    m_Audio.Start(static_cast<const ssys::ma::Vec3*>(&m_Position), m_InsectId, m_SizeScale);
    m_Audio.SetIsIgnoreMaster((GetArg() >> ARG_WITHOUT_MODEL_SHIFT) & 1);
}

// 0x002AC8E8 slot 0x68
const char* AcInsectFieldBase::GetModelPath() const
{
    return g_InsectParams[m_InsectId].path;
}

// 0x0071F7CC slot 0x90 (name is ours)
bool AcInsectFieldBase::IsAtUnit(s32 x, s32 z)
{
    return vf_0x94() && m_UnitX == x && m_UnitZ == z;
}

// 0x0071F818 (name is ours)
f32 AcInsectFieldBase::GetSpeedToTarget(f32 speed, f32 radius) const
{
    const f32 radiusSq = radius * radius;
    const ssys::ma::Vec3 diff(m_TargetPosition.x - m_Position.x, m_TargetPosition.y - m_Position.y,
                              m_TargetPosition.z - m_Position.z);
    const f32 distanceSq = diff.x * diff.x + diff.z * diff.z;
    if (radiusSq >= distanceSq) {
        return speed;
    }
    const f32 faster = speed * std::sqrt(distanceSq / radiusSq);
    return faster <= MAX_SPEED_TO_TARGET ? faster : MAX_SPEED_TO_TARGET;
}

// 0x0071F89C slot 0x84
f32 AcInsectFieldBase::GetShadowOffset() const
{
    return m_GroundHeight - m_Position.y;
}

// 0x0071F8AC (name is ours)
s16 AcInsectFieldBase::GetEscapeAngle(bool always) const
{
    if (always || m_Fear.m_ThreatDistanceSq < m_Fear.m_RadiusSq) {
        const math::Angle16 angle =
            math::Angle16::Atan2(m_Position.x - m_Fear.m_ThreatPosition.x, m_Position.z - m_Fear.m_ThreatPosition.z);
        return angle.value;
    }
    return m_PrevRotation.y.value;
}

// 0x002C2F40 (name is ours)
SvFgName InsectCatcher::GetItem() const
{
    if (pInsect != NULL) {
        return pInsect->GetItem();
    }
    return SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
}

// 0x002C2F64 (name is ours)
void InsectCatcher::Catch(AcInsectFieldBase* insect, bool checkState)
{
    if (insect == NULL) {
        return;
    }
    if (checkState) {
        const u32 state = insect->vf_0x8C();
        if (state == 1 || state == 3 || state == 4) {
            return;
        }
    }
    if (pInsect != NULL || insect->m_pCatcher != NULL) {
        return;
    }
    insect->m_pCatcher = this;
    pInsect = insect;
    if (insect->m_State == AcInsectFieldBase::STATE_FREE) {
        insect->m_State = AcInsectFieldBase::STATE_SHOW_REQUESTED;
        insect->m_IsCatchable = false;
        insect->OnStateChanged();
    }
    if (!netgame::IsMultiPlayer()) {
        insect->m_State = AcInsectFieldBase::STATE_SHOWN;
        insect->m_IsCatchable = false;
        insect->OnStateChanged();
    }
    BsShowMgr::RequestInsect(1, insect->m_Serial);
}

// 0x002C3030 (name is ours)
u8 InsectCatcher::GetShowStep() const
{
    if (pInsect == NULL || pInsect->m_IsStopped) {
        return BsShowMgr::InsectPacket::STEP_REFUSE;
    }
    return BsShowMgr::GetInsectStep(1, pInsect->m_Serial);
}
