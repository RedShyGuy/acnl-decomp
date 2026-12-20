#pragma once

#include "decomp.h"
#include "field/dFieldRect.h"
#include "field/dFieldTypes.h"

namespace nn {
namespace math {
struct VEC3;
} // namespace math
} // namespace nn
struct StrcFileData;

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

    // the reasons why the structure cannot be built (true: the reason applies). The tests at 0x0071xxxx are out-of-line
    // copies of inline functions; they look at the units of m_Rect that the structure covers (CoversUnit; the units of
    // its data file with an attribute, all units without a data file)
    // a covered unit has a side of attribute group 2 (GetAttribute95E93E) on m_FieldName
    DECOMP_NOINLINE bool IsOnAttributeGroup2(); // 0x00715484
    bool Func24938C(); // 0x0024938C
    // ... of attribute group 1
    DECOMP_NOINLINE bool IsOnAttributeGroup1(); // 0x00715BC4
    // ... of attribute group 3
    DECOMP_NOINLINE bool IsOnAttributeGroup3(); // 0x00715690
    bool Func24956C(); // 0x0024956C
    // a covered unit (not of attribute FIELD_ATTRIBUTE_UNKNOWN_BC on the current field) has a side of attribute
    // FIELD_ATTRIBUTE_UNKNOWN_0F or FIELD_ATTRIBUTE_SAND_16 on m_FieldName, or is of attribute FIELD_ATTRIBUTE_STONE_F9
    DECOMP_NOINLINE bool IsOnAttribute0F16F9(); // 0x0071589C
    bool Func24A4A8(); // 0x0024A4A8
    bool Func24A688(); // 0x0024A688
    bool Func249CE4(); // 0x00249CE4
    // a covered unit of m_FieldName has a rock (SvFgName::FG_KIND_ROCK)
    DECOMP_NOINLINE bool IsOnRock(); // 0x00715DD0
    // a covered unit lies in a block whose acre has the kind 1 (Func6060E8; meaning unknown)
    DECOMP_NOINLINE bool IsInAcreKind1(); // 0x007162D0
    bool Func249758(); // 0x00249758
    // a covered unit has another attribute than FIELD_ATTRIBUTE_SOIL_14 and FIELD_ATTRIBUTE_UNKNOWN_31..33; for a player
    // house on the town field, unless a structure stands there for which Func6CCE54 holds
    DECOMP_NOINLINE bool IsOnOtherGround(); // 0x00715F3C
    // (after Func24938C, Func249CE4 and Func249758)
    bool Func2496C8(); // 0x002496C8

    // (inline) the structure covers the unit (see above)
    bool CoversUnit(const Vector2i& unit) const;

    FieldRect m_Rect;           // 0x00 the units to test
    u8 m_Mode;                  // 0x10
    FieldName m_FieldName;      // 0x11 by the mode: 0 FIELD_NAME_CURRENT, 1 FIELD_NAME_TOWN, 2 30, 3 31, others 42
    u8 m_Unknown12;             // 0x12 (STRUCTURE_EMPTY_SPACE at first; some tests set a structure)
    Vector2i m_Unknown14;       // 0x14
    u8 m_Structure;             // 0x1C
    u8 m_Unknown1D;             // 0x1D (STRUCTURE_EMPTY_SPACE at first)
    const StrcFileData* m_pData; // 0x20 the data file of the structure (player houses, plans), NULL for the others
    Vector2i m_Origin;          // 0x24 the unit of the data file's unit [0][0]
};
ASSERT_OFFSET(StrcPlaceCheck, m_FieldName, 0x11);
ASSERT_OFFSET(StrcPlaceCheck, m_Structure, 0x1C);
ASSERT_OFFSET(StrcPlaceCheck, m_pData, 0x20);
ASSERT_SIZE(StrcPlaceCheck, 0x2C);
