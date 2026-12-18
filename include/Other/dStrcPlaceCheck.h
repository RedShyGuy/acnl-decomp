#pragma once

#include "decomp.h"

namespace nn {
namespace math {
struct VEC3;
} // namespace math
} // namespace nn
struct FieldRect;

// the check whether a structure can be built at a unit (the tests give the reasons why it cannot; game code that is not
// decompiled yet, only what the special NPCs use; class and function names are ours)
class StrcPlaceCheck
{
public:
    // the unit in front of position where a structure is built (always true)
    static bool GetPlaceUnit(s32* x, s32* z, const nn::math::VEC3* position, u8 structure); // 0x002492F0

    // the structure (stage StructureId) at the unit (mode 0..3, other values like 4)
    StrcPlaceCheck(s32 x, s32 z, u8 structure, u8 mode); // 0x0024A874
    // the units of rect (relative to the unit) instead of those of a structure
    StrcPlaceCheck(s32 x, s32 z, const FieldRect* rect, u8 mode); // 0x0024AA18
    ~StrcPlaceCheck(); // 0x0052F90C

    // the reasons why the structure cannot be built (true: the reason applies; the meanings are unknown)
    bool Func715484(); // 0x00715484
    bool Func24938C(); // 0x0024938C
    bool Func715BC4(); // 0x00715BC4
    bool Func715690(); // 0x00715690
    bool Func24956C(); // 0x0024956C
    bool Func71589C(); // 0x0071589C
    bool Func24A4A8(); // 0x0024A4A8
    bool Func24A688(); // 0x0024A688
    bool Func249CE4(); // 0x00249CE4
    bool Func715DD0(); // 0x00715DD0
    bool Func7162D0(); // 0x007162D0
    bool Func249758(); // 0x00249758
    bool Func715F3C(); // 0x00715F3C
    // (after Func24938C, Func249CE4 and Func249758)
    bool Func2496C8(); // 0x002496C8

    u8 _0[0x12];
    u8 m_Unknown12; // 0x12 (STRUCTURE_EMPTY_SPACE at first; some tests set a structure)
    u8 _13[0x2C - 0x13];
};
ASSERT_SIZE(StrcPlaceCheck, 0x2C);
