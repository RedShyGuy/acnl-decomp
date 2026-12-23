#include "Ac/dAcInsectCommon.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include <math.h>

namespace {

// the actors of the fear (AcInsectCommon::Setup)
const u8 FEAR_FLAGS = InsectFear::FLAG_PLAYER_ACTION_NEAR | InsectFear::FLAG_MARKED_UNIT | InsectFear::FLAG_NPCS;

} // namespace

// 0x0024F9BC (name is ours)
AcInsectCommon::AcInsectCommon()
    : m_InsectId(0), m_IsFearUpdated(true), m_ViewRadiusSq(0.0f), m_Radius(0.0f), m_Unknown11C(0)
{
}

// 0x0024FA60 slot 0x00
// 0x0024FA20 slot 0x04 (deleting dtor)
AcInsectCommon::~AcInsectCommon()
{
    // (only the members and the bases are destroyed)
}

// 0x0024F7F4 slot 0x20
bool AcInsectCommon::CanCalc() const
{
    if (!Actor::CanCalc()) {
        return false;
    }
    if (m_IsFearUpdated) {
        const_cast<InsectFear&>(m_Fear).Update();
    }
    return true;
}

// 0x007191BC slot 0x44 (name is ours)
SvFgName AcInsectCommon::GetItem() const
{
    return MakeInsectItem(m_InsectId, m_ItemUnique);
}

// 0x002D5F2C slot 0x50
void AcInsectCommon::OnCalc()
{
    m_Audio.SetPosition(static_cast<const nn::math::VEC3*>(&m_Position));
}

// 0x0024F8CC slot 0x58
void AcInsectCommon::Setup()
{
    const u8 id = static_cast<u8>(GetArg());
    m_InsectId = id;
    const BsInsectFieldMgr::InsectParam& param = g_InsectParams[id];
    m_ShadowSize = param.shadowSize;
    m_ShadowSize2 = param.shadowSize;
    m_ViewSphere.radius = param.viewRadius;
    m_ViewRadiusSq = param.viewRadius * param.viewRadius;
    m_Fear.Setup(static_cast<f32>(param.fearRadius), this, param.calmLevel, param.scaredLevel);
    m_Fear.m_Flags = FEAR_FLAGS;
    m_Radius = static_cast<f32>(g_InsectParams[m_InsectId].fearRadius);
    SetupInsect();
}

// 0x0024F95C slot 0x5C
void AcInsectCommon::Cleanup()
{
    CleanupInsect();
    if (m_InitState == INIT_STATE_DONE) {
        m_Audio.Stop();
    }
}

// 0x007191D0 slot 0x84
f32 AcInsectCommon::GetShadowOffset() const
{
    return -m_Position.y;
}

// 0x007191B4 slot 0x90 (name is ours)
bool AcInsectCommon::IsAtUnit(s32, s32)
{
    return false;
}

// 0x007191C8 slot 0x94
bool AcInsectCommon::vf_0x94()
{
    return false;
}

// 0x0024F820 (name is ours)
bool AcInsectCommon::MoveToTarget(f32 step)
{
    if (m_BasePosition.x == m_TargetPosition.x && m_BasePosition.y == m_TargetPosition.y &&
        m_BasePosition.z == m_TargetPosition.z) {
        return true;
    }
    const f32 dx = m_TargetPosition.x - m_BasePosition.x;
    const f32 dy = m_TargetPosition.y - m_BasePosition.y;
    const f32 dz = m_TargetPosition.z - m_BasePosition.z;
    const f32 distance = std::sqrt(dx * dx + dy * dy + dz * dz);
    if (distance <= step) {
        m_BasePosition = m_TargetPosition;
        return true;
    }
    const f32 scale = step / distance;
    m_BasePosition.x += dx * scale;
    m_BasePosition.y += dy * scale;
    m_BasePosition.z += dz * scale;
    return false;
}

// 0x007191DC (name is ours)
bool AcInsectCommon::IsTargetInViewRadius() const
{
    const f32 dx = m_TargetPosition.x - m_Position.x;
    const f32 dz = m_TargetPosition.z - m_Position.z;
    return dx * dx + dz * dz <= m_ViewRadiusSq;
}

// 0x0024F990 (name is ours)
bool AcInsectCommon::PlaceAtZero(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8)
{
    position->x = 0.0f;
    position->y = 0.0f;
    position->z = 0.0f;
    rotation->x.value = 0;
    rotation->y.value = 0;
    rotation->z.value = 0;
    return true;
}
