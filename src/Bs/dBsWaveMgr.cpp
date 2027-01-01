#include "Bs/dBsWaveMgr.h"
#include "ssys/ma/dVec3.h"
#include "field/dFdInfo.h"
#include <math.h>

// 0x0095182C
BsWaveMgr* BsWaveMgr::s_pInstance;

namespace {
const f32 SQRT_2 = 1.4142135f;
const f32 TWO_PI = 6.2831855f;

// (inline) whether offset lies within radius of the corner (x, z) in the plane
inline bool IsInCorner(const ssys::ma::Vec3& offset, f32 x, f32 z, f32 radius)
{
    const ssys::ma::Vec3 diff(offset.x - x, offset.y - 0.0f, offset.z - z);
    return std::sqrt(diff.x * diff.x + diff.z * diff.z) < radius;
}
} // namespace

// 0x006E16E4 slot 0x48 (name is ours)
bool BsWaveMgr::EndInitialize()
{
    s_pInstance = this;
    return true;
}

// 0x006E16F8 slot 0x44 (name is ours)
oml::framework::Result BsWaveMgr::UpdateInitialize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x006E1700 slot 0x40 (name is ours)
bool BsWaveMgr::StartInitialize()
{
    return true;
}

// 0x006E1708 (name is ours)
FieldAttribute BsWaveMgr::GetShoreAttribute(FieldAttribute attribute, const ssys::ma::Vec3& offset) const
{
    const f32 halfX = FdInfo::UNIT_WORLD_SIZE_HALF_XF;
    const f32 halfZ = FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
    bool isWet;
    if (attribute == FIELD_ATTRIBUTE_UNKNOWN_36) {
        isWet = offset.z >= halfZ - FdInfo::UNIT_WORLD_SIZE_ZF * m_Level;
    } else if (attribute == FIELD_ATTRIBUTE_UNKNOWN_34) {
        isWet = offset.z <= halfZ - FdInfo::UNIT_WORLD_SIZE_ZF * (1.0f - m_Level);
    } else if (attribute == FIELD_ATTRIBUTE_UNKNOWN_37) {
        isWet = offset.x >= halfX - FdInfo::UNIT_WORLD_SIZE_XF * m_Level;
    } else if (attribute == FIELD_ATTRIBUTE_UNKNOWN_35) {
        isWet = offset.x <= halfX - FdInfo::UNIT_WORLD_SIZE_XF * (1.0f - m_Level);
    } else if (attribute == FIELD_ATTRIBUTE_UNKNOWN_3C) {
        isWet = IsInCorner(offset, halfX, halfZ, m_Level * (FdInfo::UNIT_WORLD_SIZE_XF * SQRT_2));
    } else if (attribute == FIELD_ATTRIBUTE_UNKNOWN_3D) {
        isWet = IsInCorner(offset, -halfX, halfZ, m_Level * (FdInfo::UNIT_WORLD_SIZE_XF * SQRT_2));
    } else if (attribute == FIELD_ATTRIBUTE_UNKNOWN_3E) {
        isWet = IsInCorner(offset, halfX, -halfZ, m_Level * (FdInfo::UNIT_WORLD_SIZE_XF * SQRT_2));
    } else if (attribute == FIELD_ATTRIBUTE_UNKNOWN_3F) {
        isWet = IsInCorner(offset, -halfX, -halfZ, m_Level * (FdInfo::UNIT_WORLD_SIZE_XF * SQRT_2));
    } else if (attribute == FIELD_ATTRIBUTE_UNKNOWN_38) {
        isWet = IsInCorner(offset, halfX, halfZ, m_Level * (halfX * SQRT_2));
    } else if (attribute == FIELD_ATTRIBUTE_UNKNOWN_39) {
        isWet = IsInCorner(offset, -halfX, halfZ, m_Level * (halfX * SQRT_2));
    } else if (attribute == FIELD_ATTRIBUTE_UNKNOWN_3A) {
        isWet = IsInCorner(offset, halfX, -halfZ, m_Level * (halfX * SQRT_2));
    } else if (attribute == FIELD_ATTRIBUTE_UNKNOWN_3B) {
        isWet = IsInCorner(offset, -halfX, -halfZ, m_Level * (halfX * SQRT_2));
    } else {
        isWet = true;
    }
    return isWet ? FIELD_ATTRIBUTE_WATER : FIELD_ATTRIBUTE_SAND_16;
}

// 0x006E1AF4 slot 0x54 (name is ours)
bool BsWaveMgr::EndFinalize()
{
    s_pInstance = NULL;
    return true;
}

// 0x006E1B0C (name is ours)
BsWaveMgr* BsWaveMgr::GetInstance()
{
    return s_pInstance;
}

// 0x006E1B1C slot 0x50 (name is ours)
oml::framework::Result BsWaveMgr::UpdateFinalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x006E1B24 slot 0x4C (name is ours)
bool BsWaveMgr::StartFinalize()
{
    return true;
}

// 0x006E1B2C (name is ours)
void BsWaveMgr::SetTime(f32 time)
{
    m_Time = time;
}

// 0x006E1B34 (name is ours)
oml::framework::Result BsWaveMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x006E1B3C (name is ours)
oml::framework::Result BsWaveMgr::Calc()
{
    m_Level = static_cast<f32>(static_cast<s32>(m_Time) % WAVE_PERIOD) * (1.0f / WAVE_PERIOD);
    m_Level = (std::cos(TWO_PI * m_Level) + 1.0f) * 0.5f;
    return oml::framework::RESULT_SUCCESS;
}

// 0x006E1BBC (name is ours)
BsWaveMgr::BsWaveMgr() : m_Time(0.0f), m_Level(0.0f)
{
}

// 0x006E1BFC slot 0x00
// 0x006E1BEC (deleting dtor)
BsWaveMgr::~BsWaveMgr()
{
    // empty (in the original too)
}
