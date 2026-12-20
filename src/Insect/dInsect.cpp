#include "Insect/dInsect.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Camera/camera_Api.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/field_Extern.h"
#include "Item/item_Api.h"
#include "nn/fnd/fnd_DateTime.h"
#include "Other/dTourData.h"
#include "script/dScriptExtern.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPlayer.h"
#include "time/time_Api.h"

namespace {

// the contest ranks of ChooseContestInsect: at most this many insects of the rank
const u32 CONTEST_INSECT_MAX = 30;

// the scale of the model of an insect within these
const f32 SIZE_SCALE_MIN = 0.7f;
const f32 SIZE_SCALE_MAX = 1.3f;

// the units on both sides in x of a unit (the tests of the ground insects; the x offsets are copied from the image
// 0x0086D2FC)
inline bool HasOpenSide(s32 x, s32 z)
{
    const s32 dx[2] = {-1, 1};
    const s32 dz[2] = {0, 0};
    for (s32 i = 0; i < 2; i++) {
        if (!FdInfo::IsAttribute02_03_04_A2_A5_F8(x + dx[i], z + dz[i], FIELD_NAME_CURRENT)) {
            return true;
        }
    }
    return false;
}

// the random size of an insect parameter entry (MakeRandomInsectSize, inline in MakeInsectItem)
inline u16 MakeRandomSize(u8 insect)
{
    if (insect >= item::INSECT_ID_NUM) {
        insect = 0;
    }
    const BsInsectFieldMgr::InsectParam& param = g_InsectParams[insect];
    const f32 deviation = param.sizeDeviation;
    const u16 mean = param.size;
    u16 size = GetRandomNormal(mean, deviation);
    const s32 max = static_cast<s32>(static_cast<f32>(mean) + deviation * 3.0f - 1.0f);
    const s32 min = static_cast<s32>(static_cast<f32>(mean) - deviation * 3.0f + 2.0f);
    if (size > max) {
        size = max;
    } else if (min > size) {
        size = min;
    }
    return size;
}

// an insect of the spawn table and its share of s_SpawnRateTotal (GetFrequentInsects)
struct InsectShare
{
    InsectShare() : id(0), share(0) {}

    u8 id;
    u16 share;
};

// the three insects with the largest shares of the spawn table of the current date, ascending by share (inline in
// GetFrequentInsects and MakeFrequentInsectItem)
inline void CollectFrequentInsects(InsectShare* top)
{
    const BsInsectFieldMgr::SpawnEntry* entry = GetInsectSpawnTable(time::GetCurrentDate());
    u32 previous = 0;
    for (;;) {
        const u32 rate = entry->rate;
        const u32 share = rate - previous;
        for (s32 i = 2; i >= 0; i--) {
            if (top[i].share < share && entry->id < item::INSECT_ID_NUM) {
                for (s32 j = 0; j < i; j++) {
                    top[j].share = top[j + 1].share;
                    top[j].id = top[j + 1].id;
                }
                top[i].share = share;
                top[i].id = entry->id;
                break;
            }
        }
        if (rate == BsInsectFieldMgr::s_SpawnRateTotal) {
            break;
        }
        entry++;
        if (entry->id == item::INSECT_ID_INVALID) {
            break;
        }
        previous = rate;
    }
}

// the values of CalcHumpCurve at x = i / 20: (1 - cos(2 pi x)) / 2
// 0x0087290C
const f32 s_HumpCurveValues[21] = {
    0.0f, 0x1.90f1ec0000000p-6f, 0x1.87221a0000000p-4f, 0x1.a61ba00000000p-3f,
    0x1.61c8860000000p-2f, 0.5f, 0x1.4f1bbc0000000p-1f, 0x1.9679180000000p-1f,
    0x1.cf1bbc0000000p-1f, 0x1.f378700000000p-1f, 1.0f, 0x1.f378700000000p-1f,
    0x1.cf1bbc0000000p-1f, 0x1.9679180000000p-1f, 0x1.4f1bbc0000000p-1f, 0.5f,
    0x1.61c8860000000p-2f, 0x1.a61ba00000000p-3f, 0x1.87221a0000000p-4f, 0x1.90f1ec0000000p-6f,
    0.0f,
};

} // namespace

// (in the rodata of this file: the functions here compare with 1000, BsInsectFieldMgr loads it)
// 0x0086D2F8
const u32 BsInsectFieldMgr::s_SpawnRateTotal = 1000;

// 0x00701008 (name is ours)
u32 GetInsectContestRank(u8* points, f32* sizeScale, const SvFgName* item)
{
    const s32 index = item::GetIndex(*item);
    if (static_cast<u32>(index) < item::INSECT_ID_NUM) {
        const u32 contestPoints = g_InsectParams[index].contestPoints;
        if (points != NULL) {
            *points = contestPoints;
        }
        if (sizeScale != NULL) {
            *sizeScale = GetInsectSizeScale(Func76981C(*item), index);
        }
        if (contestPoints >= 20) {
            if (contestPoints <= 39) {
                return 1;
            }
            if (contestPoints <= 59) {
                return 2;
            }
            if (contestPoints <= 79) {
                return 3;
            }
            if (contestPoints <= 99) {
                return 4;
            }
            return 5;
        }
    }
    return 0;
}

// 0x007010A8 (name is ours)
DECOMP_NOINLINE f32 GetInsectSizeScale(u16 size, u8 insect)
{
    f32 scale = 1.0f;
    if (insect < item::INSECT_ID_NUM) {
        const BsInsectFieldMgr::InsectParam& param = g_InsectParams[insect];
        const f32 mean = param.size;
        const f32 deviation = param.sizeDeviation;
        if (deviation != 0.0f) {
            scale = (static_cast<f32>(size) - mean) / (deviation * 10.0f) + scale;
            if (scale < SIZE_SCALE_MIN) {
                scale = SIZE_SCALE_MIN;
            } else if (scale > SIZE_SCALE_MAX) {
                scale = SIZE_SCALE_MAX;
            }
        }
    }
    return scale;
}

// 0x00701144 (name is ours)
u32 TraceUnitLine(nn::math::VEC3* to, const nn::math::VEC3* from, NeighborUnitTest test)
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return UNIT_LINE_BLOCKED;
    }
    s32 fromX;
    s32 fromZ;
    FdInfo::ToUnit(fromX, fromZ, *from);
    s32 toX;
    s32 toZ;
    FdInfo::ToUnit(toX, toZ, *to);
    // the line z = slope * x + intercept
    const f32 dx = to->x - from->x;
    bool isVertical;
    f32 slope;
    if (dx == 0.0f) {
        slope = 0.0f;
        isVertical = true;
    } else {
        isVertical = false;
        slope = (to->z - from->z) / dx;
    }
    const s32 stepX = from->x < to->x ? 1 : -1;
    const f32 intercept = from->z - slope * from->x;
    const s32 stepZ = from->z < to->z ? 1 : -1;
    u32 result = 0;
    s32 lastX = fromX;
    s32 lastZ = fromZ;
    s32 x = fromX;
    s32 z = fromZ;
    for (;;) {
        // the last unit of the line in this column
        s32 endZ;
        if (x == toX) {
            endZ = toZ;
        } else {
            nn::math::VEC3 edge;
            FdInfo::ToCenterWorld(&edge, x, z);
            const f32 edgeX = edge.x + FdInfo::UNIT_WORLD_SIZE_HALF_XF * static_cast<f32>(stepX);
            edge.z = intercept + edgeX * slope;
            FdInfo::ToUnit(x, endZ, edge);
        }
        for (;;) {
            if ((x != fromX && !(x >= 0 && (field->GetBlockWidth() << 4) > x)) ||
                (z != fromZ && !(z >= 0 && (field->GetBlockHeight() << 4) > z)) || !test(x, z, from->y)) {
                if (lastX == x) {
                    result = stepZ > 0 ? UNIT_LINE_BLOCKED_Z_PLUS : UNIT_LINE_BLOCKED_Z_MINUS;
                } else {
                    result = stepX > 0 ? UNIT_LINE_BLOCKED_X_PLUS : UNIT_LINE_BLOCKED_X_MINUS;
                }
                goto stop;
            }
            lastX = x;
            lastZ = z;
            if (z == endZ) {
                break;
            }
            z += stepZ;
        }
        z = endZ;
        if (lastX == toX) {
            break;
        }
        x = lastX + stepX;
    }
stop:
    if (lastX == toX && lastZ == toZ) {
        return UNIT_LINE_REACHED;
    }
    if (lastX == fromX && lastZ == fromZ) {
        return result;
    }
    nn::math::VEC3 last;
    FdInfo::ToCenterWorld(&last, lastX, lastZ);
    if (isVertical) {
        to->z = last.z;
    } else {
        // the middle of the part of the line in the last unit
        f32 zLow;
        f32 zHigh;
        if (slope > 0.0f) {
            zLow = intercept + (last.x - FdInfo::UNIT_WORLD_SIZE_HALF_XF) * slope;
            zHigh = intercept + (last.x + FdInfo::UNIT_WORLD_SIZE_HALF_XF) * slope;
        } else {
            zLow = intercept + (last.x + FdInfo::UNIT_WORLD_SIZE_HALF_XF) * slope;
            zHigh = intercept + (last.x - FdInfo::UNIT_WORLD_SIZE_HALF_XF) * slope;
        }
        const f32 unitLow = last.z - FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
        const f32 unitHigh = last.z + FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
        to->z = zLow < unitLow ? unitLow : zLow;
        if (unitHigh < zHigh) {
            to->z = (to->z + unitHigh) * 0.5f;
        } else {
            to->z = (to->z + zHigh) * 0.5f;
        }
        if (slope == 0.0f) {
            to->x = last.x;
        } else {
            to->x = (to->z - intercept) / slope;
        }
    }
    return UNIT_LINE_STOPPED;
}

// 0x007014C4 (name is ours)
u8 GetInsectPeriod(const nn::fnd::DateTimeParameters* date)
{
    const s32 hour = date->hour;
    if (static_cast<u32>(hour - 4) < 4) {
        return INSECT_PERIOD_MORNING;
    }
    if (static_cast<u32>(hour - 8) < 8) {
        return INSECT_PERIOD_DAY;
    }
    if (hour == 16) {
        return INSECT_PERIOD_AFTERNOON;
    }
    if (static_cast<u32>(hour - 17) < 2) {
        return INSECT_PERIOD_EVENING;
    }
    if (static_cast<u32>(hour - 19) < 4) {
        return INSECT_PERIOD_LATE_EVENING;
    }
    return INSECT_PERIOD_NIGHT;
}

// 0x00701518 (name is ours)
void ChooseContestInsect(SvFgName* item, u8* points, f32* sizeScale, u32 rank, const nn::fnd::DateTimeParameters* date)
{
    u32 fewest = 100;
    u8 insect = 0;
    const u32 min = g_ContestPointsMin[rank];
    const u32 max = g_ContestPointsMax[rank];
    u32 insects[CONTEST_INSECT_MAX] = {};
    u32 num = 0;
    const BsInsectFieldMgr::SpawnEntry* entry = GetInsectSpawnTable(date);
    do {
        const u8 id = entry->id;
        const BsInsectFieldMgr::InsectParam& param = g_InsectParams[id];
        const u32 contestPoints = param.contestPoints;
        if (fewest > contestPoints) {
            fewest = contestPoints;
            insect = id;
        }
        if (min <= contestPoints && contestPoints <= max && param.isContestInsect && num < CONTEST_INSECT_MAX) {
            insects[num++] = id;
        }
        if (entry->rate == BsInsectFieldMgr::s_SpawnRateTotal) {
            break;
        }
        entry++;
    } while (entry->id != item::INSECT_ID_INVALID);
    if (num != 0) {
        insect = insects[GetRandom(num)];
    }
    *item = MakeInsectItem(insect, 0);
    if (points != NULL) {
        *points = g_InsectParams[insect].contestPoints;
    }
    if (sizeScale != NULL) {
        *sizeScale = GetInsectSizeScale(Func76981C(*item), insect);
    }
}

// 0x0070162C (name is ours)
u8 GetInsectId(const SvFgName& item)
{
    return item::ToInsectFishID(item);
}

// 0x0070163C (name is ours)
bool IsInsectFlyUnit(s32 x, s32 z, f32 height)
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL || !field->IsInside(x, z)) {
        return false;
    }
    if (FdInfo::IsNorthPart0F(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (FdInfo::IsAttribute02_03_04_A2_A5_F8(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT) > height) {
        return false;
    }
    nn::math::VEC3 position;
    FdInfo::ToCenterWorld(&position, x, z);
    if (IsNearWaterFall(&position)) {
        return false;
    }
    Field* current = FdInfo::GetCurrentField();
    if (current == NULL) {
        return false;
    }
    const SvFgName* fg = current->GetFg(x, z, 0);
    if (fg == NULL) {
        return false;
    }
    return !fg->IsGrownTree();
}

// 0x00701724 (name is ours)
bool IsInsectSwimUnit(s32 x, s32 z, f32 height)
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL || !field->IsInside(x, z)) {
        return false;
    }
    if (FdInfo::IsNorthPart0F(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (FdInfo::IsAttribute02_03_04_A2_A5_F8(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT) > height) {
        return false;
    }
    if (!FdInfo::IsAttributeIn89167A(x, z, FIELD_NAME_CURRENT) && !FdInfo::IsAttribute10(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (FdInfo::HasPartIn891697(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    nn::math::VEC3 position;
    FdInfo::ToCenterWorld(&position, x, z);
    return !IsNearWaterFall(&position);
}

// 0x0070182C (name is ours)
DECOMP_NOINLINE bool IsInsectGroundUnit(s32 x, s32 z)
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL || !field->IsInside(x, z)) {
        return false;
    }
    if (FdInfo::IsNorthPart0F(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (FdInfo::IsAttribute02_03_04_A2_A5_F8(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    Field* current = FdInfo::GetCurrentField();
    if (current == NULL) {
        return false;
    }
    const SvFgName* fg = current->GetFg(x, z, 0);
    if (fg == NULL || fg->IsGrownTree() || fg->IsBush() || fg->Func769DE0(false)) {
        return false;
    }
    if (fg->GetFgKind() == 10) {
        return false;
    }
    return !fg->IsName(SvFgName::NAME_HOLE);
}

// 0x0070190C (name is ours)
bool FindFgAround(nn::math::VEC3* position, u32* id, const nn::math::VEC3* center, bool (*test)(const SvFgName* fg))
{
    Field* field = FdInfo::GetCurrentField();
    s32 centerX;
    s32 centerZ;
    FdInfo::ToUnit(centerX, centerZ, *center);
    for (s32 x = centerX - 1; x <= centerX + 1; x++) {
        for (s32 z = centerZ - 1; z <= centerZ + 1; z++) {
            const SvFgName* fg = field->GetFg(x, z, 0);
            if (fg != NULL && test(fg)) {
                if (id != NULL) {
                    *id = fg->GetFgNameId();
                }
                FdInfo::ToCenterWorld(position, x, z);
                return true;
            }
        }
    }
    return false;
}

// 0x007019DC (name is ours)
bool IsLineBlocked(const nn::math::VEC3* from, math::Angle16 angle, f32 distance, NeighborUnitTest test)
{
    nn::math::VEC3 offset(0.0f, 0.0f, distance);
    ssys::ma::RotateY(&offset, angle);
    offset.x += from->x;
    offset.y += from->y;
    offset.z += from->z;
    nn::math::VEC3 to = offset;
    return TraceUnitLine(&to, from, test) != UNIT_LINE_REACHED;
}

// 0x00701A70 (name is ours)
bool IsInsectBeyondCamera(const nn::math::VEC3* position)
{
    if (BsCamera::s_pInstance != NULL && camera::IsBeyondDepthRotated(position, 8.0f)) {
        return true;
    }
    return false;
}

// 0x00701AA8 (name is ours)
const BsInsectFieldMgr::SpawnEntry* GetInsectSpawnTable(const nn::fnd::DateTimeParameters* date)
{
    if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
        return g_IslandInsectSpawnTables[0][GetInsectPeriod(date)];
    }
    if (stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent())) {
        const s32 kind = Func76FB7C(&TourData::s_pInstance->m_Seed);
        return g_IslandInsectSpawnTables[kind][GetInsectPeriod(date)];
    }
    return g_TownInsectSpawnTables[static_cast<u8>(date->month - 1)][GetInsectPeriod(date)];
}

// 0x00701C48 (name is ours)
bool GetInsectBookTexts(s32* season, s32* time, const SvFgName* item)
{
    if (item->GetKind() != item::KIND_INSECT) {
        return false;
    }
    const BsInsectFieldMgr::InsectParam& param = g_InsectParams[GetInsectId(*item)];
    *season = param.bookSeason;
    *time = param.bookTime;
    return true;
}

// 0x00701CA0 (name is ours)
u16 MakeRandomInsectSize(u8 insect)
{
    return MakeRandomSize(insect);
}

// 0x00701D38 (name is ours)
u32 GetCaughtInsectSize(const SvFgName* item)
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL || item->GetKind() != item::KIND_INSECT || !player->unlockedItems.IsUnlocked(*item)) {
        return 0;
    }
    return player->GetCreatureSize(*item);
}

// 0x00701DA8 (name is ours)
bool IsScaredLocustUnit(s32 x, s32 z, f32 height)
{
    if (!IsInsectGroundUnit(x, z)) {
        return false;
    }
    if (!FdInfo::HasPartIn891697(x, z, FIELD_NAME_CURRENT) &&
        FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT) > height + 16.0f) {
        return false;
    }
    if (HasAttributeFlag02At(x, z, FIELD_NAME_CURRENT) || HasOpenSide(x, z)) {
        return true;
    }
    return FdInfo::HasPart95E93E(x, z, FIELD_NAME_CURRENT);
}

// 0x00701EB0 (name is ours)
bool IsLocustUnit(s32 x, s32 z, f32 height)
{
    if (!IsInsectGroundUnit(x, z)) {
        return false;
    }
    if (!FdInfo::HasPartIn891697(x, z, FIELD_NAME_CURRENT) &&
        FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT) > height + FdInfo::UNIT_WORLD_SIZE_HALF_ZF) {
        return false;
    }
    nn::math::VEC3 position;
    FdInfo::ToCenterWorld(&position, x, z);
    if (!FdInfo::HasEqualHeights(position, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (FdInfo::HasPart95E93E(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (!HasAttributeFlag02At(x, z, FIELD_NAME_CURRENT) && !HasOpenSide(x, z)) {
        return false;
    }
    return !(FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT) + FdInfo::UNIT_WORLD_SIZE_ZF < height);
}

// 0x00702014 (name is ours)
bool IsInsectOfTourGroup(const SvFgName* item, u32 group)
{
    if (group == 0 || group - 1 >= 13) {
        return false;
    }
    const item::Kind kind = item->GetKind();
    if (kind != item::KIND_INSECT && kind != item::KIND_SNOW_CRYSTAL && kind != item::KIND_FEATHER &&
        kind != item::KIND_AMULET && kind != item::KIND_SMP) {
        return false;
    }
    const u8 insect = item::ToInsectFishID(*item);
    if (insect >= item::INSECT_ID_NUM) {
        return false;
    }
    return g_TourInsectGroups[group - 1][insect];
}

// 0x00702088 (name is ours)
bool IsCrawlingInsectUnit(s32 x, s32 z, f32 height)
{
    if (!IsInsectGroundUnit(x, z)) {
        return false;
    }
    if (!FdInfo::HasPartIn891697(x, z, FIELD_NAME_CURRENT) &&
        FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT) > height + 8.0f) {
        return false;
    }
    if (!HasAttributeFlag02At(x, z, FIELD_NAME_CURRENT) && !HasOpenSide(x, z) && !FdInfo::HasPart95E93E(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (FdInfo::IsStoneF9(x, z, FIELD_NAME_CURRENT)) {
        return false;
    }
    return !(FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT) + FdInfo::UNIT_WORLD_SIZE_ZF < height);
}

// 0x007021D8 (name is ours; it falls into MakeInsectItem)
SvFgName MakeFleaItem()
{
    return MakeInsectItem(item::INSECT_ID_FLEA, 0);
}

// 0x007021E4 (name is ours)
DECOMP_NOINLINE SvFgName MakeInsectItem(u8 insect, u16 unique)
{
    u8 kind = item::KIND_INSECT;
    u32 index = insect;
    if (insect < item::INSECT_ID_SNOWFLAKE) {
    } else if (index < item::INSECT_ID_RED_FEATHER) {
        kind = item::KIND_SNOW_CRYSTAL;
        index -= item::INSECT_ID_SNOWFLAKE;
    } else if (index < item::INSECT_ID_GOOD_LUCK_CHARM) {
        kind = item::KIND_FEATHER;
        index -= item::INSECT_ID_RED_FEATHER;
    } else if (index < item::INSECT_ID_UNKNOWN_82) {
        kind = item::KIND_AMULET;
        index -= item::INSECT_ID_GOOD_LUCK_CHARM;
    } else if (index < item::INSECT_ID_NUM) {
        index -= item::INSECT_ID_UNKNOWN_82;
        kind = item::KIND_SMP;
    } else {
        index = 0;
    }
    SvFgName item = SvFgName::MakeOfKind(kind, index);
    if (unique == 0) {
        unique = MakeRandomSize(insect);
    }
    item.SetUnique(unique);
    return item;
}

// 0x007022F8 (name is ours)
const MuseumRoomList* GetInsectMuseumRoomList(u32 index)
{
    if (index >= 3) {
        return g_InsectMuseumRoomLists[0];
    }
    return g_InsectMuseumRoomLists[index];
}

// 0x00702348 (name is ours)
SvFgName MakeFrequentInsectItem()
{
    InsectShare top[3];
    CollectFrequentInsects(top);
    u8 insects[3];
    insects[0] = top[0].id;
    insects[1] = top[1].id;
    insects[2] = top[2].id;
    return MakeInsectItem(insects[GetRandom(3)], 0);
}

// 0x00702450 (name is ours)
void GetFrequentInsects(u8* insects)
{
    InsectShare top[3];
    CollectFrequentInsects(top);
    insects[0] = top[0].id;
    insects[1] = top[1].id;
    insects[2] = top[2].id;
}

// 0x00702540 (name is ours)
void GetInsectItemKind(s32* index, s32* kind, s32 insect)
{
    s32 itemKind = item::KIND_INSECT;
    if (insect < item::INSECT_ID_SNOWFLAKE) {
    } else if (insect < item::INSECT_ID_RED_FEATHER) {
        itemKind = item::KIND_SNOW_CRYSTAL;
        insect -= item::INSECT_ID_SNOWFLAKE;
    } else if (insect < item::INSECT_ID_GOOD_LUCK_CHARM) {
        itemKind = item::KIND_FEATHER;
        insect -= item::INSECT_ID_RED_FEATHER;
    } else if (insect < item::INSECT_ID_UNKNOWN_82) {
        itemKind = item::KIND_AMULET;
        insect -= item::INSECT_ID_GOOD_LUCK_CHARM;
    } else if (insect < item::INSECT_ID_NUM) {
        insect -= item::INSECT_ID_UNKNOWN_82;
        itemKind = item::KIND_SMP;
    } else {
        insect = 0;
    }
    *index = insect;
    *kind = itemKind;
}

// 0x00702598 (name is ours)
bool ChaseValueByRate(f32* value, f32 target, f32 rate, f32 maxStep)
{
    const f32 MIN_STEP = 0.05f;
    const f32 current = *value;
    if (current == target) {
        return true;
    }
    if (target > current) {
        const f32 distance = target - current;
        const f32 step = distance * rate;
        f32 move;
        if (step < MIN_STEP) {
            move = MIN_STEP;
        } else {
            move = maxStep >= step ? step : maxStep;
        }
        if (move >= distance) {
            move = distance;
        }
        *value = current + move;
    } else {
        const f32 distance = current - target;
        const f32 step = distance * rate;
        f32 move;
        if (step < MIN_STEP) {
            move = MIN_STEP;
        } else {
            move = maxStep >= step ? step : maxStep;
        }
        if (move >= distance) {
            move = distance;
        }
        *value = current - move;
    }
    return *value == target;
}

// 0x00702660 (name is ours)
f32 CalcHumpCurve(f32 x)
{
    if (x <= 0.0f) {
        return 0.0f;
    }
    if (x >= 1.0f) {
        return 1.0f;
    }
    // (the slopes between the points, built once)
    // 0x00A192A8 (guard 0x00954228)
    static const f32 s_HumpCurveSlopes[20] = {
        s_HumpCurveValues[1] - s_HumpCurveValues[0],   s_HumpCurveValues[2] - s_HumpCurveValues[1],
        s_HumpCurveValues[3] - s_HumpCurveValues[2],   s_HumpCurveValues[4] - s_HumpCurveValues[3],
        s_HumpCurveValues[5] - s_HumpCurveValues[4],   s_HumpCurveValues[6] - s_HumpCurveValues[5],
        s_HumpCurveValues[7] - s_HumpCurveValues[6],   s_HumpCurveValues[8] - s_HumpCurveValues[7],
        s_HumpCurveValues[9] - s_HumpCurveValues[8],   s_HumpCurveValues[10] - s_HumpCurveValues[9],
        s_HumpCurveValues[11] - s_HumpCurveValues[10], s_HumpCurveValues[12] - s_HumpCurveValues[11],
        s_HumpCurveValues[13] - s_HumpCurveValues[12], s_HumpCurveValues[14] - s_HumpCurveValues[13],
        s_HumpCurveValues[15] - s_HumpCurveValues[14], s_HumpCurveValues[16] - s_HumpCurveValues[15],
        s_HumpCurveValues[17] - s_HumpCurveValues[16], s_HumpCurveValues[18] - s_HumpCurveValues[17],
        s_HumpCurveValues[19] - s_HumpCurveValues[18], s_HumpCurveValues[20] - s_HumpCurveValues[19],
    };
    const f32 position = x * 20.0f;
    const s32 i = static_cast<s32>(position);
    return s_HumpCurveValues[i] + s_HumpCurveSlopes[i] * (position - static_cast<f32>(i));
}
