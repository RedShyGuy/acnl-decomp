#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"

// the units around a unit that pass a test (the four sides, or all eight with the corners); the insects look for a
// unit to fly to with them (class and member names are ours)

// the test of a unit: at x, z for something at height
typedef bool (*NeighborUnitTest)(s32 x, s32 z, f32 height);

class NeighborUnits4
{
public:
    static const s32 NUM = 4;

    explicit NeighborUnits4(NeighborUnitTest test); // 0x005D2CE8
    ~NeighborUnits4(); // 0x005D2CF8

    // tests the four units around the unit of position (at its height)
    void Setup(const nn::math::VEC3& position); // 0x005D2BC4
    // the angle from the unit to the neighbour index (false: no such neighbour)
    bool GetAngle(math::Angle16* angle, u8 index) const; // 0x005D2B44
    // the center of the neighbour index
    bool GetWorld(nn::math::VEC3* world, u8 index) const; // 0x005D2C50
    bool GetUnit(s32* x, s32* z, u8 index) const; // 0x005D2C9C

    // no neighbour passed the test (inline, the copy lies in the shared code)
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsAllBlocked() const // 0x0075A92C
    {
        s32 num = 0;
        for (s32 i = 0; i < NUM; i++) {
            if (m_IsFree[i]) {
                num++;
            }
        }
        return num == 0;
    }

    // the offsets of the neighbours: +z, -x, -z, +x
    static s32 s_OffsetX[NUM];
    static s32 s_OffsetZ[NUM];

    NeighborUnitTest m_Test; // 0x00
    s32 m_UnitX;             // 0x04
    s32 m_UnitZ;             // 0x08
    bool m_IsFree[NUM];      // 0x0C
};
ASSERT_SIZE(NeighborUnits4, 0x10);

class NeighborUnits8
{
public:
    static const s32 NUM = 8;

    explicit NeighborUnits8(NeighborUnitTest test); // 0x005D2EB4
    ~NeighborUnits8(); // 0x005D2EC4

    // tests the eight units around the unit of position (at its height); isCornerBlocked: a corner counts as blocked
    // when both sides next to it are
    void Setup(const nn::math::VEC3& position, bool isCornerBlocked); // 0x005D2D7C
    bool GetAngle(math::Angle16* angle, u8 index) const; // 0x005D2CFC
    bool GetWorld(nn::math::VEC3* world, u8 index) const; // 0x005D2E68

    s32 GetFreeNum() const
    {
        s32 num = 0;
        for (s32 i = 0; i < NUM; i++) {
            if (m_IsFree[i]) {
                num++;
            }
        }
        return num;
    }
    // (inline, the copies lie in the shared code)
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsAllBlocked() const { return GetFreeNum() == 0; } // 0x0075A970
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsOnlyOneFree() const { return GetFreeNum() == 1; } // 0x0075A9D8
    // all four sides are blocked
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsAllSidesBlocked() const // 0x0075AA3C
    {
        return !m_IsFree[0] && !m_IsFree[2] && !m_IsFree[4] && !m_IsFree[6];
    }

    // the offsets of the neighbours, turning from +z over -x (the even ones are the sides, the odd ones the corners)
    static s32 s_OffsetX[NUM];
    static s32 s_OffsetZ[NUM];

    NeighborUnitTest m_Test; // 0x00
    s32 m_UnitX;             // 0x04
    s32 m_UnitZ;             // 0x08
    bool m_IsFree[NUM];      // 0x0C
};
ASSERT_SIZE(NeighborUnits8, 0x14);
