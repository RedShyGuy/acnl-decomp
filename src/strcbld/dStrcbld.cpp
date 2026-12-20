#include "strcbld/dStrcbld.h"
#include "Other/dAddressBook.h"
#include "field/dBgJmpData.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/dFieldAttribute.h"
#include "field/dFieldQuery.h"
#include "field/dJmpBlock.h"
#include "field/field_Extern.h"
#include "Item/item_Api.h"
#include "Other/dStrcPlaceCheck.h"
#include "Other/dToolBankExtern.h"
#include "Player/player_Extern.h"
#include "script/dScriptExtern.h"
#include "sead/seadRandom.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "field/dStrcMap.h"

namespace {
// (inline) the absolute value of a difference, taken as a float
DECOMP_ALWAYS_INLINE s32 AbsAsFloat(s32 value)
{
    const f32 f = static_cast<f32>(value);
    return static_cast<s32>(f > 0.0f ? f : -f);
}

// (inline) the rectangle of the units of a structure relative to its position
DECOMP_ALWAYS_INLINE FieldRect GetFootprintRect(u8 structure)
{
    const s8* footprint = GetStructureFootprint(structure);
    return FieldRect(Vector2i(footprint[0], footprint[1]), Vector2i(footprint[2], footprint[3]));
}

// (inline) a pattern lies on one of the units of area in the town
DECOMP_ALWAYS_INLINE bool HasPatternIn(const FieldRect& area)
{
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    const FieldRect::iterator end = area.end();
    for (FieldRect::iterator it = area.begin(); it != end; ++it) {
        if (field == NULL) {
            continue;
        }
        const SvFgName* fg = field->GetFg((*it).x, (*it).y, 0);
        if (fg != NULL && fg->IsPattern()) {
            return true;
        }
    }
    return false;
}

// (inline) the value of the item at a unit of the town for PlaceStructureInBlockBest (0 nothing worth keeping, 1 usual,
// 2 rare, 3 the most valuable: rare flowers, patterns and the units of Func6FBAB8)
DECOMP_ALWAYS_INLINE u32 GetItemValue(Field* field, s32 x, s32 z, u16 townFruit)
{
    if (field == NULL) {
        return 0;
    }
    const SvFgName* fg = field->GetFg(x, z, 0);
    if (fg == NULL) {
        return 0;
    }
    if (Func6FBAB8(x, z)) {
        return 3;
    }
    if (fg->IsEmpty()) {
        return 0;
    }
    if (fg->IsUsual()) {
        return Func769060(fg) ? 0 : 1;
    }
    if (!fg->IsFg()) {
        return 0;
    }
    const u8 kind = fg->GetFgKind();
    if (kind == SvFgName::FG_KIND_WEED || kind == SvFgName::FG_KIND_CLOVER || kind == SvFgName::FG_KIND_WILTED_PLANT) {
        return 0;
    }
    if (kind == SvFgName::FG_KIND_WILTED_FLOWER || SvFgName::IsFlowerFgKind(kind)) {
        if (fg->IsName(SvFgName::NAME_JACOBS_LADDER_00C8) || fg->IsName(SvFgName::NAME_JACOBS_LADDER_WILTED) ||
            fg->IsName(SvFgName::NAME_GOLD_ROSES_00BA) || fg->IsName(SvFgName::NAME_GOLD_ROSES_WILTED) ||
            fg->IsName(SvFgName::NAME_BLUE_ROSES_00B9) || fg->IsName(SvFgName::NAME_BLUE_ROSES_WILTED)) {
            return 3;
        }
        return fg->IsBaseColorFlower() ? 1 : 2;
    }
    if (kind == SvFgName::FG_KIND_TREE_SAPLING || kind == SvFgName::FG_KIND_TREE) {
        if (fg->HasPerfectFruit() || fg->IsMoneyTree()) {
            return 2;
        }
        const u16 fruit = fg->Func76A2FC();
        if (fruit == SvFgName::NAME_EMPTY || fruit == townFruit) {
            return 1;
        }
        return 2;
    }
    if (fg->IsName(SvFgName::NAME_HOLE) || fg->IsName(SvFgName::NAME_DEAD_PERFECT_TREE) ||
        fg->IsName(SvFgName::NAME_RAFFLESIA) || fg->IsName(SvFgName::NAME_RAFFLESIA_WILTED)) {
        return 0;
    }
    if (fg->IsPattern()) {
        return 3;
    }
    return fg->IsPatternedStump() ? 2 : 1;
}

// (inline) the first object of [first, last) that the predicate accepts (like std::find_if)
template <typename T>
DECOMP_ALWAYS_INLINE AddressBook::Iterator FindObject(AddressBook::Iterator first, AddressBook::Iterator last, T predicate)
{
    for (; first != last; ++first) {
        if (predicate(*first)) {
            break;
        }
    }
    return first;
}

// (inline) a villager house in the block
struct VillagerHouseInBlock {
    explicit VillagerHouseInBlock(const Vector2i& block) : m_X(block.x), m_Z(block.y) {}
    bool operator()(const AddressBook::Entry& entry) const
    {
        if (!IsVillagerHouseStructure(entry.structure)) {
            return false;
        }
        s32 blockX = 0;
        s32 blockZ = 0;
        FdInfo::ToBlock(blockX, blockZ, entry.unitX, entry.unitZ);
        return m_X == blockX && m_Z == blockZ;
    }
    s32 m_X;
    s32 m_Z;
};
} // namespace

namespace strcbld {
// 0x0062DB38 (name is ours)
bool IsDiagonalBlock(const Vector2i& a, const Vector2i& b)
{
    if (!IsInnerTownBlock(a.x, a.y) || !IsInnerTownBlock(b.x, b.y)) {
        return false;
    }
    return AbsAsFloat(a.x - b.x) == 1 && AbsAsFloat(a.y - b.y) == 1;
}

// 0x0062DBCC (name is ours)
bool CanPlaceStructure(const Vector2i& unit, u8 structure, u8 mode)
{
    if (IsBridgeStructure(structure)) {
        const FieldAttribute attribute =
            FdInfo::GetAttribute(unit.x, unit.y, mode == 1 ? FIELD_NAME_TOWN : FIELD_NAME_CURRENT);
        if (!IsBridgeAttribute(attribute)) {
            return false;
        }
        return GetBridgeStructureOfAttribute(attribute, GetBridgeDesign(structure)) == structure;
    }
    const FieldRect footprint = GetFootprintRect(structure);
    return CanPlaceRect(unit, footprint, mode);
}

// 0x0062DCBC (name is ours)
bool CanPlaceRect(const Vector2i& unit, const FieldRect& rect, u8 mode)
{
    StrcPlaceCheck check(unit.x, unit.y, &rect, mode);
    if (check.IsOnOtherGround() || check.Func24956C() || check.Func249CE4() || check.IsInAcreKind1() || check.Func249758() ||
        check.Func24A688() || check.Func24A4A8() || check.IsOnRock() || check.Func24938C()) {
        return false;
    }
    return true;
}

// 0x0062DD90 (name is ours)
bool PlaceTownBridgeInBlock(const Vector2i& block, u16 bgName, u8 design, sead::Random* random)
{
    const JmpUnit* units = BgJmpData::GetInstance()->GetOutdoorUnits(bgName);
    if (units == NULL) {
        return false;
    }
    sead::FixedObjArray<Vector2i, 256> crossings;
    const FieldRect& rect = BgInfo::GetLocalUnitRect();
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        if (IsBridgeAttribute(units[(*it).y * UNIT_BASE_NUM + (*it).x].GetAttributeInline())) {
            crossings.pushBack(Vector2i(*it));
        }
    }
    crossings.shuffle(random);
    if (crossings.size() <= 0) {
        return false;
    }
    const Vector2i* local = crossings.front();
    const Vector2i unit = FdInfo::ToUnit(block, *local);
    const FieldAttribute attribute = units[local->y * UNIT_BASE_NUM + local->x].GetAttributeInline();
    PlaceTownStructure(unit.x, unit.y, GetBridgeStructureOfAttribute(attribute, design));
    crossings.erase(0);
    return true;
}

// 0x0062DFB8 (name is ours)
const FieldRect& GetInnerBlockRect()
{
    // 0x0095C6F4 (guard 0x0095C6F0)
    static const Vector2i s_InnerBlockMin(1, 1);
    // 0x0095C6FC (guard 0x0095C6EC)
    static const Vector2i s_InnerBlockMax(5, 4);
    // 0x00AC4548 (guard 0x0095C6E8)
    static const FieldRect s_InnerBlockRect(s_InnerBlockMin, s_InnerBlockMax);
    return s_InnerBlockRect;
}

// 0x0062E0B4 (name is ours)
bool HasVillagerHouseInBlock(const Vector2i& block)
{
    AddressBook* list = GetAddressBook(ADDRESS_BOOK_VILLAGE);
    const AddressBook::Iterator first(list);
    const AddressBook::Iterator last = GetAddressBookEnd(list);
    return FindObject(first, last, VillagerHouseInBlock(block)) != last;
}

// 0x0062E214 (name is ours)
bool PlaceStructureInBlock(const Vector2i& block, u8 structure, sead::Random* random)
{
    if (!IsInnerTownBlock(block.x, block.y)) {
        return false;
    }
    if (CountStructuresInBlock(block.x, block.y, 0) >= 5) {
        return false;
    }
    sead::FixedObjArray<Vector2i, 256> units;
    const FieldRect rect(BgInfo::GetLocalUnitRect());
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        units.pushBack(FdInfo::ToUnit(block, *it));
    }
    if (units.size() > 0) {
        units.shuffle(random);
        for (const Vector2i* unit = units.front(); unit != NULL; unit = units.front()) {
            if (CanPlaceStructure(*unit, structure, 1)) {
                PlaceTownStructure(unit->x, unit->y, structure);
                return true;
            }
            units.erase(0);
        }
    }
    return false;
}

// 0x0062E448 (name is ours)
bool PlaceStructureInBlockBest(const Vector2i& block, u8 structure, sead::Random* random, bool avoidPatterns)
{
    if (!IsInnerTownBlock(block.x, block.y)) {
        return false;
    }
    if (CountStructuresInBlock(block.x, block.y, 0) >= 5) {
        return false;
    }
    sead::FixedObjArray<Vector2i, 256> units;
    const FieldRect rect(BgInfo::GetLocalUnitRect());
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        units.pushBack(FdInfo::ToUnit(block, *it));
    }
    sead::FixedObjArray<Vector2i, 256> places;
    if (units.size() > 0) {
        u32 num = 0;
        units.shuffle(random);
        for (const Vector2i* unit = units.front(); unit != NULL && num < 256; unit = units.front()) {
            bool canPlace = CanPlaceStructure(*unit, structure, 1);
            if (canPlace) {
                if (avoidPatterns) {
                    const FieldRect around(Vector2i(-1, -1), Vector2i(1, 1));
                    const Vector2i position(*unit);
                    FieldRect area(around);
                    area += position;
                    if (HasPatternIn(area)) {
                        canPlace = false;
                    }
                }
                if (canPlace) {
                    places.pushBack(*unit);
                    num++;
                }
            }
            units.erase(0);
        }
    }
    if (places.size() <= 0) {
        return false;
    }
    const Vector2i* best = NULL;
    u32 bestValue = 0xFFFFFFFF;
    const FieldRect footprint = GetFootprintRect(structure);
    for (s32 i = 0; i < places.size(); i++) {
        const Vector2i position(*places.get(i));
        FieldRect area(footprint);
        area += position;
        Field* field = stage::GetField(FIELD_NAME_TOWN);
        const u16 townFruit = GetGardenPlus()->data.townData.dayInfo.townFruit.GetFgNameId();
        u32 value = 0;
        const FieldRect::iterator areaEnd = area.end();
        for (FieldRect::iterator it = area.begin(); it != areaEnd; ++it) {
            value += GetItemValue(field, (*it).x, (*it).y, townFruit);
        }
        if (value < bestValue) {
            bestValue = value;
            best = places.get(i);
        }
    }
    if (best == NULL) {
        return false;
    }
    PlaceTownStructure(best->x, best->y, structure);
    return true;
}

// 0x0062ED2C (name is ours)
bool PlaceTourBridgeInBlock(const Vector2i& block, u16 bgName, sead::Random* random)
{
    const JmpUnit* units = BgJmpData::GetInstance()->GetOutdoorUnits(bgName);
    if (units == NULL) {
        return false;
    }
    sead::FixedObjArray<Vector2i, 256> crossings;
    const FieldRect& rect = BgInfo::GetLocalUnitRect();
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        if (IsBridgeAttribute(units[(*it).y * UNIT_BASE_NUM + (*it).x].GetAttributeInline())) {
            crossings.pushBack(Vector2i(*it));
        }
    }
    crossings.shuffle(random);
    if (crossings.size() <= 0) {
        return false;
    }
    const Vector2i* local = crossings.front();
    const Vector2i unit = FdInfo::ToUnit(block, *local);
    const FieldAttribute attribute = units[local->y * UNIT_BASE_NUM + local->x].GetAttributeInline();
    PlaceTourStructure(unit.x, unit.y, GetBridgeStructureOfAttribute(attribute, 0));
    crossings.erase(0);
    return true;
}

// 0x0062EF54 (name is ours)
bool PlaceTourStructureInBlock(const Vector2i& block, u8 structure, sead::Random* random)
{
    sead::FixedObjArray<Vector2i, 256> units;
    const FieldRect rect(BgInfo::GetLocalUnitRect());
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        if ((*it).x >= 2 && (*it).x < 14 && (*it).y >= 2 && (*it).y < 14) {
            units.pushBack(FdInfo::ToUnit(block, *it));
        }
    }
    if (units.size() > 0) {
        units.shuffle(random);
        for (const Vector2i* unit = units.front(); unit != NULL; unit = units.front()) {
            if (CanPlaceStructure(*unit, structure, 3)) {
                PlaceTourStructure(unit->x, unit->y, structure);
                return true;
            }
            units.erase(0);
        }
    }
    return false;
}

// 0x0062F1A8 (name is ours)
bool CanPlaceVillagerHouseInBlock(const Vector2i& block)
{
    if (!IsInnerTownBlock(block.x, block.y)) {
        return false;
    }
    if (CountStructuresInBlock(block.x, block.y, 0) >= 5) {
        return false;
    }
    sead::FixedObjArray<Vector2i, 256> units;
    const FieldRect rect(BgInfo::GetLocalUnitRect());
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        units.pushBack(FdInfo::ToUnit(block, *it));
    }
    bool hasPlace = false;
    if (units.size() > 0) {
        const Vector2i* unit = units.front();
        const FieldRect footprint = GetFootprintRect(STRUCTURE_VILLAGER_1_HOUSE);
        for (; unit != NULL; unit = units.front()) {
            if (CanPlaceStructure(*unit, STRUCTURE_VILLAGER_1_HOUSE, 1)) {
                FieldRect area(footprint);
                area += *unit;
                if (!HasPatternIn(area)) {
                    return true;
                }
                hasPlace = true;
            }
            units.erase(0);
        }
    }
    return hasPlace;
}

// 0x0062F550 (name is ours)
bool PlaceHutPair(const Vector2i& block, u8 first, u8 second, sead::Random* random)
{
    const FieldRect pair(Vector2i(-4, -2), Vector2i(5, 3));
    sead::FixedObjArray<Vector2i, 256> units;
    const FieldRect rect(BgInfo::GetLocalUnitRect());
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        if ((*it).x >= 2 && (*it).x < 14 && (*it).y >= 2 && (*it).y < 14) {
            units.pushBack(FdInfo::ToUnit(block, *it));
        }
    }
    if (units.size() > 0) {
        units.shuffle(random);
        for (const Vector2i* unit = units.front(); unit != NULL; unit = units.front()) {
            if (CanPlaceRect(*unit, pair, 3)) {
                PlaceTourStructure(unit->x - 2, unit->y, first);
                PlaceTourStructure(unit->x + 3, unit->y, second);
                return true;
            }
            units.erase(0);
        }
    }
    return false;
}
} // namespace strcbld

// 0x00811BA0 (name is ours)
template <>
sead::FixedObjArray<Vector2i, 20>::FixedObjArray()
{
    this->mFreeList.init(mWork, sizeof(Vector2i), 20);
    this->setBuffer(20, mPtrWork);
}

// 0x00811C1C (name is ours)
template <>
sead::FixedObjArray<Vector2i, 256>::FixedObjArray()
{
    this->mFreeList.init(mWork, sizeof(Vector2i), 256);
    this->setBuffer(256, mPtrWork);
}
