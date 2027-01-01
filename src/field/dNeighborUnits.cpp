#include "field/dNeighborUnits.h"
#include "ssys/ma/dVec3.h"
#include "field/dFdInfo.h"

// 0x00953DAC
s32 NeighborUnits4::s_OffsetX[NeighborUnits4::NUM] = {0, -1, 0, 1};
// 0x00953DBC
s32 NeighborUnits4::s_OffsetZ[NeighborUnits4::NUM] = {1, 0, -1, 0};
// 0x00953DCC
s32 NeighborUnits8::s_OffsetX[NeighborUnits8::NUM] = {0, -1, -1, -1, 0, 1, 1, 1};
// 0x00953DEC
s32 NeighborUnits8::s_OffsetZ[NeighborUnits8::NUM] = {1, 1, 0, -1, -1, -1, 0, 1};

// 0x005D2B44 (name is ours)
bool NeighborUnits4::GetAngle(math::Angle16* angle, u8 index) const
{
    if (index >= NUM) {
        return false;
    }
    ssys::ma::Vec3 center;
    FdInfo::ToCenterWorld(&center, m_UnitX, m_UnitZ);
    ssys::ma::Vec3 neighbor;
    FdInfo::ToCenterWorld(&neighbor, m_UnitX + s_OffsetX[index], m_UnitZ + s_OffsetZ[index]);
    *angle = math::GetAngleY(&center, &neighbor);
    return true;
}

// 0x005D2BC4 (name is ours)
void NeighborUnits4::Setup(const ssys::ma::Vec3& position)
{
    s32 x, z;
    FdInfo::ToUnit(x, z, position);
    const f32 height = position.y;
    for (s32 i = 0; i < NUM; i++) {
        m_IsFree[i] = false;
    }
    m_UnitX = x;
    m_UnitZ = z;
    for (s32 i = 0; i < NUM; i++) {
        if (m_Test(x + s_OffsetX[i], z + s_OffsetZ[i], height)) {
            m_IsFree[i] = true;
        }
    }
}

// 0x005D2C50 (name is ours)
bool NeighborUnits4::GetWorld(ssys::ma::Vec3* world, u8 index) const
{
    if (index >= NUM) {
        return false;
    }
    FdInfo::ToCenterWorld(world, m_UnitX + s_OffsetX[index], m_UnitZ + s_OffsetZ[index]);
    return true;
}

// 0x005D2C9C (name is ours)
bool NeighborUnits4::GetUnit(s32* x, s32* z, u8 index) const
{
    if (index >= NUM) {
        return false;
    }
    *x = m_UnitX + s_OffsetX[index];
    *z = m_UnitZ + s_OffsetZ[index];
    return true;
}

// 0x005D2CE8 (name is ours)
NeighborUnits4::NeighborUnits4(NeighborUnitTest test) : m_Test(test), m_UnitX(0), m_UnitZ(0)
{
}

// 0x005D2CF8 (name is ours)
NeighborUnits4::~NeighborUnits4()
{
    // empty (in the original too)
}

// 0x005D2CFC (name is ours)
bool NeighborUnits8::GetAngle(math::Angle16* angle, u8 index) const
{
    if (index >= NUM) {
        return false;
    }
    ssys::ma::Vec3 center;
    FdInfo::ToCenterWorld(&center, m_UnitX, m_UnitZ);
    ssys::ma::Vec3 neighbor;
    FdInfo::ToCenterWorld(&neighbor, m_UnitX + s_OffsetX[index], m_UnitZ + s_OffsetZ[index]);
    *angle = math::GetAngleY(&center, &neighbor);
    return true;
}

// 0x005D2D7C (name is ours)
void NeighborUnits8::Setup(const ssys::ma::Vec3& position, bool isCornerBlocked)
{
    s32 x, z;
    FdInfo::ToUnit(x, z, position);
    const f32 height = position.y;
    for (s32 i = 0; i < NUM; i++) {
        m_IsFree[i] = false;
    }
    m_UnitX = x;
    m_UnitZ = z;
    for (s32 i = 0; i < NUM; i++) {
        if (m_Test(x + s_OffsetX[i], z + s_OffsetZ[i], height)) {
            m_IsFree[i] = true;
        }
    }
    if (isCornerBlocked) {
        if (!m_IsFree[0]) {
            if (!m_IsFree[2]) {
                m_IsFree[1] = false;
            }
            if (!m_IsFree[6]) {
                m_IsFree[7] = false;
            }
        }
        if (!m_IsFree[4]) {
            if (!m_IsFree[2]) {
                m_IsFree[3] = false;
            }
            if (!m_IsFree[6]) {
                m_IsFree[5] = false;
            }
        }
    }
}

// 0x005D2E68 (name is ours)
bool NeighborUnits8::GetWorld(ssys::ma::Vec3* world, u8 index) const
{
    if (index >= NUM) {
        return false;
    }
    FdInfo::ToCenterWorld(world, m_UnitX + s_OffsetX[index], m_UnitZ + s_OffsetZ[index]);
    return true;
}

// 0x005D2EB4 (name is ours)
NeighborUnits8::NeighborUnits8(NeighborUnitTest test) : m_Test(test), m_UnitX(0), m_UnitZ(0)
{
}

// 0x005D2EC4 (name is ours)
NeighborUnits8::~NeighborUnits8()
{
    // empty (in the original too)
}

// 0x0075A92C
bool NeighborUnits4::IsAllBlocked() const
{
    s32 num = 0;
    for (s32 i = 0; i < NUM; i++) {
        if (m_IsFree[i]) {
            num++;
        }
    }
    return num == 0;
}
