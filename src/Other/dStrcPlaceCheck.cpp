// The tests of StrcPlaceCheck that are out-of-line copies of inline functions in the collection area (the class and
// all names are ours). Each one walks over the units of the rectangle and stops at the first unit that its test
// accepts and that the structure covers.
#include "Other/dStrcPlaceCheck.h"

#include "Bs/dBsStrcMgrExtern.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/dFieldAttribute.h"
#include "field/dJmpBlock.h"
#include "field/dStrcMap.h"
#include "field/field_Extern.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvFgName.h"

namespace {
// (inline) the first unit of the rectangle that test accepts and the structure covers
template <typename T>
DECOMP_ALWAYS_INLINE bool FindCoveredUnit(const StrcPlaceCheck* check, const T& test)
{
    for (FieldRect::iterator it = check->m_Rect.begin(); it != check->m_Rect.end(); ++it) {
        if (test(*it) && check->CoversUnit(*it)) {
            return true;
        }
    }
    return false;
}

// (inline) the four sides of a unit in the order north, south, west, east (the triangles of FieldAttributeParts)
struct UnitSides {
    explicit UnitSides(FieldAttribute attribute)
    {
        const FieldAttributeParts parts = GetAttributeParts(attribute);
        sides[0] = parts.parts[JmpUnit::SIDE_NORTH];
        sides[1] = parts.parts[JmpUnit::SIDE_SOUTH];
        sides[2] = parts.parts[JmpUnit::SIDE_WEST];
        sides[3] = parts.parts[JmpUnit::SIDE_EAST];
    }

    FieldAttribute sides[JmpUnit::SIDE_NUM];
};

// (inline) the attribute of a unit of field from its jump block; false without a field or block
DECOMP_ALWAYS_INLINE bool GetUnitAttribute(FieldAttribute* out, Field* field, const Vector2i& unit)
{
    if (field == NULL) {
        return false;
    }
    const Vector2i block = FdInfo::ToBlock(unit);
    JmpBlock* jmp = field->GetJmpBlock(block.x, block.y);
    if (jmp == NULL) {
        return false;
    }
    const Vector2i local = FdInfo::ToLocalUnit(unit);
    *out = jmp->GetAttribute(local.x, local.y);
    return true;
}

// (inline) a side of the unit has an attribute of the group (GetAttribute95E93E)
struct AttributeGroupTest {
    AttributeGroupTest(u8 group_, FieldName name) : group(group_), field(stage::GetField(name)) {}
    bool operator()(const Vector2i& unit) const
    {
        FieldAttribute attribute;
        if (!GetUnitAttribute(&attribute, field, unit)) {
            return false;
        }
        const UnitSides sides(attribute);
        for (u32 i = 0; i < JmpUnit::SIDE_NUM; i++) {
            if (GetAttribute95E93E(sides.sides[i]) == group) {
                return true;
            }
        }
        return false;
    }

    u8 group;
    Field* field;
};

// (inline) a side of the unit has the attribute
struct AttributeSideTest {
    AttributeSideTest(FieldAttribute attribute_, FieldName name) : attribute(attribute_), field(stage::GetField(name)) {}
    bool operator()(const Vector2i& unit) const
    {
        FieldAttribute unitAttribute;
        if (!GetUnitAttribute(&unitAttribute, field, unit)) {
            return false;
        }
        const UnitSides sides(unitAttribute);
        for (u32 i = 0; i < JmpUnit::SIDE_NUM; i++) {
            if (sides.sides[i] == attribute) {
                return true;
            }
        }
        return false;
    }

    FieldAttribute attribute;
    Field* field;
};

// (inline) the attribute is one of the grounds a structure can stand on
inline bool IsBuildableGround(FieldAttribute attribute)
{
    return attribute == FIELD_ATTRIBUTE_SOIL_14 || attribute == FIELD_ATTRIBUTE_UNKNOWN_31 ||
           attribute == FIELD_ATTRIBUTE_UNKNOWN_32 || attribute == FIELD_ATTRIBUTE_UNKNOWN_33;
}
} // namespace

inline bool StrcPlaceCheck::CoversUnit(const Vector2i& unit) const
{
    if (m_pData == NULL) {
        return true;
    }
    const Vector2i offset = unit - m_Origin;
    JmpUnit part;
    part = m_pData->units[offset.y][offset.x];
    return part.GetAttributeInline() != FIELD_ATTRIBUTE_UNKNOWN_00;
}

// 0x00715484
bool StrcPlaceCheck::IsOnAttributeGroup2()
{
    const AttributeGroupTest test(2, m_FieldName);
    return FindCoveredUnit(this, test);
}

// 0x00715690
bool StrcPlaceCheck::IsOnAttributeGroup3()
{
    const AttributeGroupTest test(3, m_FieldName);
    return FindCoveredUnit(this, test);
}

namespace {
struct Attribute0F16F9Test {
    explicit Attribute0F16F9Test(FieldName name_)
        : test0F(FIELD_ATTRIBUTE_UNKNOWN_0F, name_), test16(FIELD_ATTRIBUTE_SAND_16, name_), name(name_)
    {
    }
    bool operator()(const Vector2i& unit) const
    {
        if (FdInfo::GetAttribute(unit.x, unit.y, FIELD_NAME_CURRENT) == FIELD_ATTRIBUTE_UNKNOWN_BC) {
            return false;
        }
        if (test0F(unit) || test16(unit)) {
            return true;
        }
        return FdInfo::GetAttribute(unit.x, unit.y, name) == FIELD_ATTRIBUTE_STONE_F9;
    }

    AttributeSideTest test0F;
    AttributeSideTest test16;
    FieldName name;
};
} // namespace

// 0x0071589C
bool StrcPlaceCheck::IsOnAttribute0F16F9()
{
    const Attribute0F16F9Test test(m_FieldName);
    return FindCoveredUnit(this, test);
}

// 0x00715BC4
bool StrcPlaceCheck::IsOnAttributeGroup1()
{
    const AttributeGroupTest test(1, m_FieldName);
    return FindCoveredUnit(this, test);
}

namespace {
struct RockTest {
    explicit RockTest(FieldName name) : field(stage::GetField(name)) {}
    bool operator()(const Vector2i& unit) const
    {
        if (field == NULL) {
            return false;
        }
        const SvFgName* fg = field->GetFg(unit.x, unit.y, 0);
        return fg != NULL && fg->GetFgKind() == SvFgName::FG_KIND_ROCK;
    }

    Field* field;
};

// (for a player house on the town field) a unit that is no buildable ground, unless a structure stands there that
// Func6CCE54 accepts
struct HouseGroundTest {
    HouseGroundTest() : field(stage::GetField(FIELD_NAME_TOWN)) {}
    bool operator()(const Vector2i& unit) const
    {
        FieldAttribute attribute;
        if (!GetUnitAttribute(&attribute, field, unit)) {
            return true;
        }
        if (IsBuildableGround(attribute)) {
            return false;
        }
        const AddressBook::Entry entry = GetStrcEntryAt(unit.x, unit.y, STRC_UNIT_MAP_TOWN);
        if (entry.structure < STRUCTURE_EMPTY_SPACE && Func6CCE54(entry.unitX, entry.unitZ, entry.structure)) {
            return false;
        }
        return true;
    }

    Field* field;
};

// a unit that is no buildable ground
struct GroundTest {
    explicit GroundTest(FieldName name) : field(stage::GetField(name)) {}
    bool operator()(const Vector2i& unit) const
    {
        FieldAttribute attribute;
        if (!GetUnitAttribute(&attribute, field, unit)) {
            return true;
        }
        return !IsBuildableGround(attribute);
    }

    Field* field;
};
} // namespace

// 0x00715DD0
bool StrcPlaceCheck::IsOnRock()
{
    const RockTest test(m_FieldName);
    return FindCoveredUnit(this, test);
}

// 0x00715F3C
bool StrcPlaceCheck::IsOnOtherGround()
{
    if (IsPlayerHouseStructure(m_Structure)) {
        const HouseGroundTest test;
        return FindCoveredUnit(this, test);
    }
    const GroundTest test(m_FieldName);
    return FindCoveredUnit(this, test);
}

namespace {
struct AcreKind1Test {
    explicit AcreKind1Test(FieldName name_) : name(name_) {}
    bool operator()(const Vector2i& unit) const
    {
        const Vector2i block = FdInfo::ToBlock(unit);
        Field* field = stage::GetField(name);
        if (field == NULL) {
            return false;
        }
        BgInfo* bg = field->GetBg(block.x, block.y);
        if (bg == NULL) {
            return false;
        }
        return Func6060E8(bg->GetNameInline()) == 1;
    }

    FieldName name;
};
} // namespace

// 0x007162D0
bool StrcPlaceCheck::IsInAcreKind1()
{
    const AcreKind1Test test(m_FieldName);
    return FindCoveredUnit(this, test);
}
