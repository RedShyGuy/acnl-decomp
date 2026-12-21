#include "bgcheck/dMoveTest.h"
#include "Ac/dAcFtr.h"
#include "Other/dActor.h"
#include "bgcheck/dDynamicCylinder.h"
#include "bgcheck/dMoveBg.h"
#include "collision/dSphere.h"
#include "field/field_Extern.h"
#include "math/dAngle16.h"
#include "collision/dCylinder.h"
#include "collision/dTriangle.h"
#include "collision/dWorld.h"
#include "collision/dWorld_Body.h"
#include "fgobj/dProc.h"
#include "fgobj/fgobj_Api.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/dFieldAttribute.h"
#include "field/dFieldRect.h"
#include "field/dJmpBlock.h"
#include "ssys/ma/dVec3i.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvTown.h"
#include "sead/seadObjArray.h"
#include <cmath>
#include <float.h>

// The movement test of the actors (bgcheck): the cylinder of an actor that moves from one position to another is tested
// against the field objects, the walls between the units of different heights, the boxes of the background (MoveBg) and
// the cylinders of the other actors. All names are ours.

namespace bgcheck {

// the bodies of the field objects around a movement (AddFgCylinders)
// 0x00987BE0
collision::World g_FgObjectWorld;
// the walls between units of different heights around a movement (AddGroundWalls)
// 0x00987D78
collision::World g_GroundWallWorld;

} // namespace bgcheck

namespace {

// the collision groups of the bodies of the movement test (names are ours)
const u32 GROUP_FG_OBJECT = 0x04;
const u32 GROUP_WALL = 0x10;
const u32 GROUP_WALL_UPPER = 0x20; // the wall above the higher unit (raised by 16)
const u32 MASK_ALL = 0x7FFFFFFF;

// the height of the triangles of a unit outside of the blocks of the field
const s32 OUTSIDE_HEIGHT = 10000;
// how far a wall reaches below the lower unit
const s32 WALL_DEPTH = 16;
// the height of a cylinder of a field object starts below the ground
const f32 CYLINDER_DEPTH = 100.0f;

const u32 FG_CYLINDER_NUM = 32;
const u32 WALL_TRIANGLE_NUM = 128;

} // namespace

// the cylinders of the field objects and their bodies
// 0x00988240
collision::Cylinder s_MoveTestFgCylinders[32];
// 0x009885C0
collision::World::Body s_MoveTestFgBodies[32];
// the triangles of the walls and their bodies
// 0x009887C0
collision::Triangle s_MoveTestWallTriangles[128];
// 0x0098A3C0
collision::World::Body s_MoveTestWallBodies[128];

// 0x00811D14 (name is ours)
template <>
DECOMP_NOIPA sead::FixedObjArray<collision::World::Hit, 10>::FixedObjArray()
{
    this->mFreeList.init(mWork, sizeof(collision::World::Hit), 10);
    this->setBuffer(10, mPtrWork);
}

namespace {

// 0x00708104 (name is ours)
// the triangle of a side (JmpUnit::Side) of the unit in world units; outside of the blocks of the field a flat
// triangle at OUTSIDE_HEIGHT (its center keeps x and z 0, as in the original)
void GetUnitTriangle(ssys::ma::Vec3i* points, Field* field, const Vector2i& unit, u32 side)
{
    const Vector2i block = FdInfo::ToBlock(unit);
    const Vector2i local = FdInfo::ToLocalUnit(unit);
    JmpBlock* jmpBlock = field->GetJmpBlock(block.x, block.y);
    if (jmpBlock != NULL) {
        switch (side) {
        case JmpUnit::SIDE_NORTH:
            jmpBlock->GetWorldTriangleNorth(points, local.x, local.y);
            break;
        case JmpUnit::SIDE_WEST:
            jmpBlock->GetWorldTriangleWest(points, local.x, local.y);
            break;
        case JmpUnit::SIDE_SOUTH:
            jmpBlock->GetWorldTriangleSouth(points, local.x, local.y);
            break;
        case JmpUnit::SIDE_EAST:
            jmpBlock->GetWorldTriangleEast(points, local.x, local.y);
            break;
        }
        return;
    }
    switch (side) {
    case JmpUnit::SIDE_NORTH:
        points[0].x = 0;
        points[0].y = OUTSIDE_HEIGHT;
        points[0].z = 0;
        points[1].x = unit.x * FdInfo::UNIT_WORLD_SIZE_X + FdInfo::UNIT_WORLD_SIZE_HALF_X;
        points[1].y = OUTSIDE_HEIGHT;
        points[1].z = unit.y * FdInfo::UNIT_WORLD_SIZE_Z - FdInfo::UNIT_WORLD_SIZE_HALF_Z;
        points[2].x = unit.x * FdInfo::UNIT_WORLD_SIZE_X - FdInfo::UNIT_WORLD_SIZE_HALF_X;
        points[2].y = OUTSIDE_HEIGHT;
        points[2].z = unit.y * FdInfo::UNIT_WORLD_SIZE_Z - FdInfo::UNIT_WORLD_SIZE_HALF_Z;
        break;
    case JmpUnit::SIDE_WEST:
        points[0].x = 0;
        points[0].y = OUTSIDE_HEIGHT;
        points[0].z = 0;
        points[1].x = unit.x * FdInfo::UNIT_WORLD_SIZE_X - FdInfo::UNIT_WORLD_SIZE_HALF_X;
        points[1].y = OUTSIDE_HEIGHT;
        points[1].z = unit.y * FdInfo::UNIT_WORLD_SIZE_Z - FdInfo::UNIT_WORLD_SIZE_HALF_Z;
        points[2].x = unit.x * FdInfo::UNIT_WORLD_SIZE_X - FdInfo::UNIT_WORLD_SIZE_HALF_X;
        points[2].y = OUTSIDE_HEIGHT;
        points[2].z = unit.y * FdInfo::UNIT_WORLD_SIZE_Z + FdInfo::UNIT_WORLD_SIZE_HALF_Z;
        break;
    case JmpUnit::SIDE_SOUTH:
        points[0].x = 0;
        points[0].y = OUTSIDE_HEIGHT;
        points[0].z = 0;
        points[1].x = unit.x * FdInfo::UNIT_WORLD_SIZE_X - FdInfo::UNIT_WORLD_SIZE_HALF_X;
        points[1].y = OUTSIDE_HEIGHT;
        points[1].z = unit.y * FdInfo::UNIT_WORLD_SIZE_Z + FdInfo::UNIT_WORLD_SIZE_HALF_Z;
        points[2].x = unit.x * FdInfo::UNIT_WORLD_SIZE_X + FdInfo::UNIT_WORLD_SIZE_HALF_X;
        points[2].y = OUTSIDE_HEIGHT;
        points[2].z = unit.y * FdInfo::UNIT_WORLD_SIZE_Z + FdInfo::UNIT_WORLD_SIZE_HALF_Z;
        break;
    case JmpUnit::SIDE_EAST:
        points[0].x = 0;
        points[0].y = OUTSIDE_HEIGHT;
        points[0].z = 0;
        points[1].x = unit.x * FdInfo::UNIT_WORLD_SIZE_X + FdInfo::UNIT_WORLD_SIZE_HALF_X;
        points[1].y = OUTSIDE_HEIGHT;
        points[1].z = unit.y * FdInfo::UNIT_WORLD_SIZE_Z + FdInfo::UNIT_WORLD_SIZE_HALF_Z;
        points[2].x = unit.x * FdInfo::UNIT_WORLD_SIZE_X + FdInfo::UNIT_WORLD_SIZE_HALF_X;
        points[2].y = OUTSIDE_HEIGHT;
        points[2].z = unit.y * FdInfo::UNIT_WORLD_SIZE_Z - FdInfo::UNIT_WORLD_SIZE_HALF_Z;
        break;
    }
}

} // namespace

namespace bgcheck {

// 0x007083EC (name is ours)
// the cylinders of the field objects in rect into world: the items with a collision radius (FgModel) and the snowmen
void AddFgCylinders(collision::World* world, const FieldRect* rect)
{
    if (world == NULL) {
        return;
    }
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return;
    }
    u32 num = 0;
    const FieldRect::iterator end = rect->end();
    for (FieldRect::iterator it = rect->begin(); it != end; ++it) {
        const Vector2i& unit = *it;
        const SvFgName* item = field->GetFg(unit.x, unit.y, 0);
        if (item == NULL) {
            continue;
        }
        if (item->IsFg()) {
            const fgobj::FgModel* model = fgobj::GetFgModelOf(item);
            if (model == NULL || model->collisionRadius <= 0) {
                continue;
            }
            nn::math::VEC3 center;
            FdInfo::ToCenterWorld(&center, unit);
            center.y = FdInfo::GetUnitHeight(unit.x, unit.y, FIELD_NAME_CURRENT) - CYLINDER_DEPTH;
            collision::Cylinder* cylinder = &s_MoveTestFgCylinders[num];
            cylinder->Set(&center, model->collisionRadius, model->collisionHeight + CYLINDER_DEPTH);
            s_MoveTestFgBodies[num].Set(cylinder, GROUP_FG_OBJECT, MASK_ALL);
            num++;
        } else if (item->IsName(SvFgName::NAME_SNOWMAN_SLOT_0) || item->IsName(SvFgName::NAME_SNOWMAN_SLOT_1) ||
                   item->IsName(SvFgName::NAME_SNOWMAN_SLOT_2) || item->IsName(SvFgName::NAME_SNOWMAN_SLOT_3)) {
            s32 index = item->GetFgNameId() - SvFgName::NAME_SNOWMAN_SLOT_0;
            if (index >= 4) {
                index = 0;
            }
            const SvSnowman* snowman = &GetGardenPlus()->data.townData.snowmen[index];
            if (!(snowman->topSnowBallSize & SNOWMAN_FLAG_BUILT)) {
                continue;
            }
            nn::math::VEC3 center;
            FdInfo::ToCenterWorld(&center, unit);
            center.y = FdInfo::GetUnitHeight(unit.x, unit.y, FIELD_NAME_CURRENT) - CYLINDER_DEPTH;
            const f32 height = snowman->GetCollisionHeight() + CYLINDER_DEPTH;
            collision::Cylinder* cylinder = &s_MoveTestFgCylinders[num];
            cylinder->Set(&center, FdInfo::UNIT_WORLD_SIZE_HALF_XF, height);
            s_MoveTestFgBodies[num].Set(cylinder, GROUP_FG_OBJECT, MASK_ALL);
            num++;
        }
    }
    for (u32 i = 0; i < num; i++) {
        world->Add(&s_MoveTestFgBodies[i]);
    }
}

} // namespace bgcheck

namespace {

// 0x00708A0C (name is ours)
// a wall of two triangles a-b-c and c-d-a: the edge a-b WALL_DEPTH lower, the edge c-d WALL_DEPTH higher for
// GROUP_WALL_UPPER; returns the next free index
u32 AddWall(const ssys::ma::Vec3i* a, const ssys::ma::Vec3i* b, const ssys::ma::Vec3i* c, const ssys::ma::Vec3i* d,
            u32 group, u32 index)
{
    const nn::math::VEC3 pa(static_cast<f32>(a->x), static_cast<f32>(a->y - WALL_DEPTH), static_cast<f32>(a->z));
    const nn::math::VEC3 pb(static_cast<f32>(b->x), static_cast<f32>(b->y - WALL_DEPTH), static_cast<f32>(b->z));
    const s32 raise = group == GROUP_WALL_UPPER ? WALL_DEPTH : 0;
    const nn::math::VEC3 pc(static_cast<f32>(c->x), static_cast<f32>(c->y + raise), static_cast<f32>(c->z));
    const nn::math::VEC3 pd(static_cast<f32>(d->x), static_cast<f32>(d->y + raise), static_cast<f32>(d->z));
    collision::Triangle* triangle = &s_MoveTestWallTriangles[index];
    ssys::ma::SetTriangle(triangle, pa, pb, pc);
    s_MoveTestWallBodies[index].Set(triangle, group, MASK_ALL);
    index++;
    triangle = &s_MoveTestWallTriangles[index];
    ssys::ma::SetTriangle(triangle, pc, pd, pa);
    s_MoveTestWallBodies[index].Set(triangle, group, MASK_ALL);
    return index + 1;
}

// (inline) the walls between two neighbouring triangles of one unit: where the triangle b is more than 1 higher (lower)
// than a along their common edge (the corners 0 and 2 of a meet 0 and 1 of b), a wall up to b (to a); with isUpper
// also the wall above it
DECOMP_ALWAYS_INLINE u32 AddInnerWalls(const ssys::ma::Vec3i* a, const ssys::ma::Vec3i* b, bool isUpper, u32 index)
{
    const s32 dy0 = b[0].y - a[0].y;
    const s32 dy1 = b[1].y - a[2].y;
    if (dy0 > 1 || dy1 > 1) {
        index = AddWall(&a[0], &a[2], &b[1], &b[0], GROUP_WALL, index);
        if (isUpper) {
            index = AddWall(&a[2], &a[0], &b[0], &b[1], GROUP_WALL_UPPER, index);
        }
    } else if (dy0 < -1 || dy1 < -1) {
        index = AddWall(&b[1], &b[0], &a[0], &a[2], GROUP_WALL, index);
        if (isUpper) {
            index = AddWall(&b[0], &b[1], &a[2], &a[0], GROUP_WALL_UPPER, index);
        }
    }
    return index;
}

// (inline) the wall between a triangle of the unit and the facing triangle of the neighbouring unit (the corners 1 and
// 2 of each meet): up to the neighbour if it is higher and isLower, down from it if it is lower and isUpper
DECOMP_ALWAYS_INLINE u32 AddOuterWall(const ssys::ma::Vec3i* own, const ssys::ma::Vec3i* other, bool isLower,
                                      bool isUpper, u32 index)
{
    const s32 dy0 = other[1].y - own[2].y;
    const s32 dy1 = other[2].y - own[1].y;
    if (dy0 > 1 || dy1 > 1) {
        if (isLower) {
            index = AddWall(&own[2], &own[1], &other[2], &other[1], GROUP_WALL, index);
        }
    } else if (dy0 < -1 || dy1 < -1) {
        if (isUpper) {
            index = AddWall(&other[1], &other[2], &own[1], &own[2], GROUP_WALL_UPPER, index);
        }
    }
    return index;
}

} // namespace

namespace bgcheck {

// 0x00708B50 (name is ours)
// the walls of the units in rect into world (the units on the border of rect only next to its corners): first the walls
// between the four triangles of a unit that is not flat, then, when that gave none, the walls towards its neighbours;
// returns their number (flags is not read)
u32 AddGroundWalls(collision::World* world, const FieldRect* rect, u32 flags)
{
    if (world == NULL) {
        return 0;
    }
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return 0;
    }
    u32 num = 0;
    ssys::ma::Vec3i north[3];
    ssys::ma::Vec3i west[3];
    ssys::ma::Vec3i south[3];
    ssys::ma::Vec3i east[3];
    ssys::ma::Vec3i westOfEast[3];
    ssys::ma::Vec3i eastOfWest[3];
    ssys::ma::Vec3i northOfSouth[3];
    ssys::ma::Vec3i southOfNorth[3];
    const Vector2i min(rect->min);
    const Vector2i max(rect->max);
    const FieldRect::iterator end = rect->end();
    for (FieldRect::iterator it = rect->begin(); it != end; ++it) {
        const Vector2i& unit = *it;
        if (unit.x == min.x || unit.y == min.y || unit.x == max.x || unit.y == max.y) {
            const s32 x = unit.x;
            const s32 y = unit.y;
            if (!(min.x + 1 == x && min.y == y) && !(min.x == x && min.y + 1 == y) &&
                !(max.x - 1 == x && max.y == y) && !(max.x == x && max.y + 1 == y) &&
                !(min.x + 1 == x && max.y == y) && !(min.x == x && max.y - 1 == y) &&
                !(max.x - 1 == x && min.y == y) && !(max.x == x && min.y + 1 == y)) {
                continue;
            }
        }
        const u32 prevNum = num;
        GetUnitTriangle(north, field, unit, JmpUnit::SIDE_NORTH);
        GetUnitTriangle(west, field, unit, JmpUnit::SIDE_WEST);
        GetUnitTriangle(south, field, unit, JmpUnit::SIDE_SOUTH);
        GetUnitTriangle(east, field, unit, JmpUnit::SIDE_EAST);
        if (!FdInfo::IsFlat(unit.x, unit.y, FIELD_NAME_CURRENT)) {
            const bool isUpper =
                FdInfo::GetAttribute(unit.x, unit.y, FIELD_NAME_CURRENT) != FIELD_ATTRIBUTE_UNKNOWN_FD;
            num = AddInnerWalls(east, north, isUpper, num);
            num = AddInnerWalls(north, west, isUpper, num);
            num = AddInnerWalls(west, south, isUpper, num);
            num = AddInnerWalls(south, east, isUpper, num);
        }
        if (prevNum == num) {
            const Vector2i eastUnit(unit.x + 1, unit.y);
            const Vector2i westUnit(unit.x - 1, unit.y);
            const Vector2i northUnit(unit.x, unit.y - 1);
            const Vector2i southUnit(unit.x, unit.y + 1);
            GetUnitTriangle(westOfEast, field, eastUnit, JmpUnit::SIDE_WEST);
            GetUnitTriangle(eastOfWest, field, westUnit, JmpUnit::SIDE_EAST);
            GetUnitTriangle(northOfSouth, field, southUnit, JmpUnit::SIDE_NORTH);
            GetUnitTriangle(southOfNorth, field, northUnit, JmpUnit::SIDE_SOUTH);
            const bool isLower = FdInfo::Get95E93E(unit.x, unit.y, FIELD_NAME_CURRENT) != 1;
            const FieldAttribute attribute = FdInfo::GetAttribute(unit.x, unit.y, FIELD_NAME_CURRENT);
            bool isUpper;
            if (attribute == FIELD_ATTRIBUTE_FLOOR_02 || attribute == FIELD_ATTRIBUTE_UNKNOWN_03 ||
                attribute == FIELD_ATTRIBUTE_UNKNOWN_04 || attribute == FIELD_ATTRIBUTE_FLOOR_F8 ||
                attribute == FIELD_ATTRIBUTE_STONE_AA) {
                isUpper = false;
            } else {
                isUpper = true;
            }
            if ((stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) &&
                 !stage::IsKind(stage::KIND_CLUB, stage::GetCurrent())) ||
                stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
                isUpper = false;
            }
            num = AddOuterWall(east, westOfEast, isLower, isUpper, num);
            num = AddOuterWall(west, eastOfWest, isLower, isUpper, num);
            num = AddOuterWall(south, northOfSouth, isLower, isUpper, num);
            num = AddOuterWall(north, southOfNorth, isLower, isUpper, num);
        }
    }
    for (u32 i = 0; i < num; i++) {
        world->Add(&s_MoveTestWallBodies[i]);
    }
    return num;
}

} // namespace bgcheck

namespace {

// the direction along the axis whose quarter (around the axis) the normal points into: +x, -z, -x or +z
DECOMP_ALWAYS_INLINE nn::math::VEC3 GetAxisDirection(const nn::math::VEC3& normal)
{
    const math::Angle16 angle = math::Angle16::Atan2(normal.x, normal.z);
    switch (static_cast<s16>((angle.value - 0x2000) & 0xC000)) {
    case 0:
        return nn::math::VEC3(1.0f, 0.0f, 0.0f);
    case 0x4000:
        return nn::math::VEC3(0.0f, 0.0f, -1.0f);
    case -0x8000:
        return nn::math::VEC3(-1.0f, 0.0f, 0.0f);
    default:
        return nn::math::VEC3(0.0f, 0.0f, 1.0f);
    }
}

// the collision groups of the bodies that FilterHits sorts (names are ours; GROUP_FG_OBJECT, GROUP_WALL and
// GROUP_WALL_UPPER above)
const u32 GROUP_MOVE_BG = 0x08;
const u32 GROUP_GUARD = 0x100;
// the group of the moving body that the island hut stages and the rooms with parts treat apart (Test, FilterHits)
const u32 GROUP_SPECIAL = 0x80;

// the start height of the cylinder of a test
const f32 TEST_CYLINDER_HEIGHT = 64.0f;

typedef sead::FixedObjArray<collision::World::Hit, 10> HitArray;

// the two values are equal (up to FLT_EPSILON)
DECOMP_ALWAYS_INLINE bool IsNearlyEqual(f32 a, f32 b)
{
    return fabsf(a - b) <= FLT_EPSILON;
}

DECOMP_ALWAYS_INLINE f32 Dot(const nn::math::VEC3& a, const nn::math::VEC3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// the normal points neither along nor across x
DECOMP_ALWAYS_INLINE bool IsNotAxisX(const nn::math::VEC3& normal)
{
    const f32 d = fabsf(Dot(normal, nn::math::VEC3(1.0f, 0.0f, 0.0f)));
    return !IsNearlyEqual(d, 0.0f) && !IsNearlyEqual(d, 1.0f);
}

// the normal points diagonally in x and z
DECOMP_ALWAYS_INLINE bool IsDiagonal(const nn::math::VEC3& normal)
{
    const f32 x = fabsf(Dot(normal, nn::math::VEC3(1.0f, 0.0f, 0.0f)));
    const f32 z = fabsf(Dot(normal, nn::math::VEC3(0.0f, 0.0f, 1.0f)));
    return x >= 0.0003f && z >= 0.0003f;
}

// takes the hits out whose contact (index) has a diagonal normal
DECOMP_ALWAYS_INLINE void EraseDiagonal(HitArray& hits, s32 contact)
{
    for (u32 i = 0, num = hits.size(); i < num; i++) {
        if (IsDiagonal(hits.get(i)->contacts[contact].normal)) {
            hits.erase(i);
            num--;
            i--;
        }
    }
}

// takes the hits out whose first contact has a normal neither along nor across x
DECOMP_ALWAYS_INLINE void EraseNotAxisX(HitArray& hits)
{
    for (u32 i = 0, num = hits.size(); i < num; i++) {
        if (IsNotAxisX(hits.get(i)->contacts[0].normal)) {
            hits.erase(i);
            num--;
            i--;
        }
    }
}

// a unit of the 3x3 units around center has the attribute
DECOMP_ALWAYS_INLINE bool IsAttributeAround(const nn::math::VEC3* center, FieldAttribute attribute)
{
    FieldRect rect(Vector2i(-1, -1), Vector2i(1, 1));
    rect += FdInfo::ToUnit(*center);
    Field* field = FdInfo::GetCurrentField();
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        const Vector2i& unit = *it;
        if (field == NULL) {
            continue;
        }
        const Vector2i block = FdInfo::ToBlock(unit);
        JmpBlock* jmpBlock = field->GetJmpBlock(block.x, block.y);
        if (jmpBlock == NULL) {
            continue;
        }
        const Vector2i local = FdInfo::ToLocalUnit(unit);
        const bool isFound = jmpBlock->GetAttribute(local.x, local.y) == attribute;
        if (isFound) {
            return true;
        }
    }
    return false;
}

// copies the hits to out at index; the new index
DECOMP_ALWAYS_INLINE s32 CopyHits(collision::World::Hit* out, s32 index, const HitArray& hits)
{
    for (u32 i = 0; i < static_cast<u32>(hits.size()); i++) {
        out[index] = *hits.get(i);
        index++;
    }
    return index;
}

} // namespace

namespace bgcheck {

// 0x006153A4
void MoveTest::Reset()
{
    m_Flags = 0;
    m_PrevFlags = 0;
    m_HitNum = 0;
}

// 0x006153B8
DECOMP_NOIPA MoveTest::Hit::Hit()
{
    // empty (in the original too; ARMCC calls it for the array after the zeroing of MoveTest)
}

// 0x006153BC
MoveTest::MoveTest() : m_Flags(0), m_PrevFlags(0), m_HitNum(0), m_Hits()
{
}

// 0x00615238
u32 MoveTest::GetDefaultMask()
{
    return 0x1D7C;
}

// 0x0075EC1C
bool MoveTest::IsHit(u32 mask) const
{
    return (m_Flags & mask) != 0;
}

// 0x006150A4 (name is ours)
FieldRect MakeTestRect(const nn::math::VEC3* from, const nn::math::VEC3* to)
{
    nn::math::VEC3 step = *to - *from;
    ssys::ma::NormalizeIfPossible(&step);
    step.x *= 0.5f;
    step.y *= 0.5f;
    step.z *= 0.5f;
    const nn::math::VEC3 start = *from - step;
    const nn::math::VEC3 goal = *to + step;
    Vector2i min = FdInfo::ToUnit(start);
    Vector2i max = FdInfo::ToUnit(goal);
    if (max.x < min.x) {
        const s32 x = max.x;
        max.x = min.x;
        min.x = x;
    }
    if (max.y < min.y) {
        const s32 y = max.y;
        max.y = min.y;
        min.y = y;
    }
    min.x--;
    min.y--;
    max.x++;
    max.y++;
    return FieldRect(min, max);
}

// 0x007086E8 (name is ours)
void ResolveHits(nn::math::VEC3* out, const collision::World::Hit* hits, u32 size, s32 num,
                 const nn::math::VEC3* center, u32 group)
{
    collision::World::Hit filtered[10];
    const s32 filteredNum = FilterHits(filtered, sizeof(filtered), hits, size, num, center, group);
    if (filteredNum == 0) {
        *out = nn::math::VEC3(0.0f, 0.0f, 0.0f);
        return;
    }
    // the deepest contact per normal
    collision::Contact contacts[10];
    u32 contactNum = 0;
    for (u32 i = 0; i < static_cast<u32>(filteredNum); i++) {
        const collision::Contact contact = filtered[i].contacts[0];
        u32 j;
        for (j = 0; j < contactNum; j++) {
            if (contacts[j].normal.x == contact.normal.x && contacts[j].normal.y == contact.normal.y &&
                contacts[j].normal.z == contact.normal.z) {
                break;
            }
        }
        if (j < contactNum) {
            if (contacts[j].depth < contact.depth) {
                contacts[j] = contact;
            }
        } else {
            contacts[contactNum++] = contact;
        }
    }
    nn::math::VEC3 push(0.0f, 0.0f, 0.0f);
    if (contactNum == 1) {
        const nn::math::VEC3 single = contacts[0].normal * contacts[0].depth;
        push.x = single.x;
        push.z = single.z;
        push.y = 0.0f;
    } else {
        nn::math::VEC3 minPush(FLT_MAX, 0.0f, FLT_MAX);
        nn::math::VEC3 maxPush(-FLT_MAX, 0.0f, -FLT_MAX);
        f32 maxDepth = 0.0f;
        for (u32 i = 0; i < contactNum; i++) {
            const f32 x = contacts[i].normal.x * contacts[i].depth;
            const f32 z = contacts[i].normal.z * contacts[i].depth;
            if (minPush.x >= x) {
                minPush.x = x;
            }
            if (minPush.z >= z) {
                minPush.z = z;
            }
            if (maxPush.x <= x) {
                maxPush.x = x;
            }
            if (maxPush.z <= z) {
                maxPush.z = z;
            }
            if (contacts[i].depth > maxDepth) {
                maxDepth = contacts[i].depth;
            }
        }
        const nn::math::VEC3 middle = minPush + maxPush;
        push.x = middle.x;
        push.z = middle.z;
        push.y = 0.0f;
        ssys::ma::NormalizeIfPossible(&push);
        push.x *= maxDepth;
        push.y *= maxDepth;
        push.z *= maxDepth;
    }
    *out = push;
}

// 0x007095C4 (name is ours)
s32 FilterHits(collision::World::Hit* out, u32 outSize, const collision::World::Hit* hits, u32 size, s32 num,
               const nn::math::VEC3* center, u32 group)
{
    (void)outSize;
    (void)size;
    const stage::Name current = stage::GetCurrent();
    HitArray fgObjects;
    HitArray moveBgs;
    HitArray guards;
    HitArray walls;
    HitArray upperWalls;
    HitArray others;

    // a unit with attribute 0x0D is around center (only in the blocks of acre kind 4)
    bool isNearStone = false;
    Field* field = FdInfo::GetCurrentField();
    if (field != NULL) {
        const Vector2i block = FdInfo::ToBlock(*center);
        BgInfo* bg = field->GetBg(block.x, block.y);
        if (bg != NULL && Func6060E8(bg->GetNameInline()) == 4) {
            isNearStone = IsAttributeAround(center, FIELD_ATTRIBUTE_STONE_0D);
        }
    }

    for (u32 i = 0; i < static_cast<u32>(num); i++) {
        const collision::World::Hit& hit = hits[i];
        const u32 hitGroup = hit.pBody->m_Group;
        if (hitGroup == GROUP_FG_OBJECT) {
            fgObjects.pushBack(hit);
        } else if (hitGroup == GROUP_MOVE_BG) {
            moveBgs.pushBack(hit);
        } else if (hitGroup == GROUP_GUARD) {
            guards.pushBack(hit);
        } else if (hitGroup == GROUP_WALL) {
            walls.pushBack(hit);
        } else if (hitGroup == GROUP_WALL_UPPER) {
            upperWalls.pushBack(hit);
        } else {
            others.pushBack(hit);
        }
    }

    // in the stages that are neither outdoors, the club nor the train station only the low parts of the background count
    if (!stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, stage::GetCurrent()) &&
        !stage::IsKind(stage::KIND_CLUB, stage::GetCurrent()) &&
        !stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        for (u32 i = 0, n = moveBgs.size(); i < n; i++) {
            if (moveBgs.get(i)->contacts[0].point.y > 7.0f) {
                moveBgs.erase(i);
                n--;
                i--;
            }
        }
    }
    // the club: up to z 256 the upper walls replace the walls, behind it only the walls count
    if (stage::IsKind(stage::KIND_CLUB, stage::GetCurrent())) {
        if (center->z < 256.0f) {
            if (walls.size() > 0 && upperWalls.size() > 0) {
                walls.clear();
            }
        } else {
            upperWalls.clear();
        }
    }
    if (!isNearStone) {
        if (static_cast<u32>(moveBgs.size() + guards.size()) > 1) {
            EraseNotAxisX(moveBgs);
            EraseNotAxisX(guards);
        }
    }
    if (isNearStone || stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent())) {
        if ((walls.size() > 0 || upperWalls.size() > 0) && guards.size() > 0) {
            EraseDiagonal(guards, 0);
            EraseDiagonal(walls, 1);
            EraseDiagonal(upperWalls, 1);
        }
    }
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_NPC_HOUSE, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_MODEL_HOUSE, stage::GetCurrent()) || current == stage::NAME_DREAM ||
        current == stage::NAME_CAMP_NPC || current == stage::NAME_RECYCLE_SHOP || current == stage::NAME_TOUR_DESK) {
        if (walls.size() > 0 && moveBgs.size() > 0) {
            EraseDiagonal(moveBgs, 0);
            EraseDiagonal(walls, 1);
        }
    }
    if (group != GROUP_SPECIAL) {
        for (u32 i = 0, n = fgObjects.size(); i < n; i++) {
            if (fgObjects.get(i)->contacts[0].depth > 12.0f) {
                fgObjects.erase(i);
                n--;
                i--;
            }
        }
    }
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        if (IsAttributeAround(center, FIELD_ATTRIBUTE_STONE_F9)) {
            if (group == GROUP_SPECIAL) {
                if (center->y > 105.0f) {
                    for (u32 i = 0, n = walls.size(); i < n; i++) {
                        const collision::Contact& contact = walls.get(i)->contacts[0];
                        const nn::math::VEC3 point = contact.point - contact.normal + nn::math::VEC3(0.0f, 0.0f, 5.0f);
                        if (FdInfo::GetAttribute(point, FIELD_NAME_CURRENT) == FIELD_ATTRIBUTE_STONE_F9) {
                            walls.erase(i);
                            n--;
                            i--;
                        }
                    }
                }
            } else if (walls.size() > 0 && upperWalls.size() > 0) {
                if (center->y < 64.0f) {
                    upperWalls.clear();
                } else {
                    walls.clear();
                }
            }
        }
    }
    if (FdInfo::GetAttribute(*center, FIELD_NAME_CURRENT) == FIELD_ATTRIBUTE_UNKNOWN_AD &&
        FdInfo::GetHeight(*center, FIELD_NAME_CURRENT) > 44.0f) {
        for (u32 i = 0, n = upperWalls.size(); i < n; i++) {
            const collision::Contact& contact = upperWalls.get(i)->contacts[0];
            if (contact.point.y < 35.0f && fabsf(contact.normal.z) > 0.99f) {
                upperWalls.erase(i);
                n--;
                i--;
            }
        }
        for (u32 i = 0, n = walls.size(); i < n; i++) {
            const collision::Contact& contact = walls.get(i)->contacts[0];
            if (contact.point.y < 35.0f && fabsf(contact.normal.z) > 0.99f) {
                walls.erase(i);
                n--;
                i--;
            }
        }
    }
    if (stage::IsKind(stage::KIND_EXHIBITION, stage::GetCurrent())) {
        const f32 maxHeight = group == 1 ? 100.0f : 109.0f;
        for (u32 i = 0, n = walls.size(); i < n; i++) {
            if (walls.get(i)->contacts[0].point.y > maxHeight) {
                walls.erase(i);
                n--;
                i--;
            }
        }
    }
    if (stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent())) {
        Field* downtown = FdInfo::GetCurrentField();
        if (downtown != NULL) {
            const Vector2i block = FdInfo::ToBlock(*center);
            BgInfo* bg = downtown->GetBg(block.x, block.y);
            if (bg != NULL && bg->GetNameInline() == 232 && walls.size() > 0 && moveBgs.size() > 0) {
                EraseDiagonal(moveBgs, 0);
                EraseDiagonal(walls, 1);
            }
        }
    }

    s32 outNum = 0;
    outNum = CopyHits(out, outNum, fgObjects);
    outNum = CopyHits(out, outNum, moveBgs);
    outNum = CopyHits(out, outNum, guards);
    outNum = CopyHits(out, outNum, walls);
    outNum = CopyHits(out, outNum, upperWalls);
    outNum = CopyHits(out, outNum, others);
    return outNum;
}

// 0x0061553C
void MoveTest::Test(nn::math::VEC3* to, const nn::math::VEC3* from, Actor* actor, f32 radius, u32 group, u32 mask,
                    u32 unknown3)
{
    m_PrevFlags = m_Flags;
    m_Flags = 0;
    m_HitNum = 0;
    bool isTouchingMoveBg = true;
    if ((group & GROUP_SPECIAL) != 0 &&
        (FdInfo::HasPartIn891697(*from, FIELD_NAME_CURRENT) || FdInfo::HasPartIn891697(*to, FIELD_NAME_CURRENT))) {
        mask |= GROUP_WALL_UPPER;
    }
    collision::Cylinder cylinder(*from, radius, TEST_CYLINDER_HEIGHT);
    collision::Sphere sphere(*from, radius);
    collision::World::Body body(&cylinder, group, mask);
    const nn::math::VEC3 delta = *to - *from;
    nn::math::VEC3 dir = delta;
    const f32 lengthXZ = sqrtf(delta.x * delta.x + delta.z * delta.z);
    f32 length = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    ssys::ma::NormalizeIfPossible(&dir);
    const FieldRect rect = MakeTestRect(from, to);
    g_FgObjectWorld.Clear();
    if ((mask & GROUP_FG_OBJECT) != 0) {
        AddFgCylinders(&g_FgObjectWorld, &rect);
    }
    g_GroundWallWorld.Clear();
    if (actor == NULL || fabsf(delta.x * delta.x + delta.z * delta.z) > 0.001f || unknown3 != 0) {
        AddGroundWalls(&g_GroundWallWorld, &rect, mask);
    } else if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        // standing still indoors: the background bodies that a slightly taller cylinder touches get OnTouch
        AddGroundWalls(&g_GroundWallWorld, &rect, mask);
        const f32 height = cylinder.m_Height;
        cylinder.m_Height = height + 1.0f;
        collision::World::Hit touches[10];
        const s32 touchNum = g_MoveBgWorld.Test(touches, sizeof(touches), &body);
        if (touchNum > 0) {
            for (u32 i = 0; i < static_cast<u32>(touchNum); i++) {
                if (touches[i].pBody->m_Group == GROUP_MOVE_BG) {
                    MoveBg* moveBg = static_cast<MoveBg*>(touches[i].pBody);
                    nn::math::VEC3 direction = GetAxisDirection(touches[i].contacts[0].normal);
                    moveBg->OnTouch(&direction, actor, group, radius);
                }
            }
        }
        isTouchingMoveBg = false;
        cylinder.m_Height = height;
        if (!g_IsFtrAppearing) {
            body.m_Mask = mask & ~GROUP_MOVE_BG;
        }
    } else {
        to->x = from->x;
        to->z = from->z;
    }

    collision::World::Hit hits[20];
    f32 step = radius - 1.0f;
    if (lengthXZ > 6.0f) {
        step = 1.5f;
    }
    while (length > 0.0f) {
        if (step < length) {
            cylinder.Translate(dir * step);
            sphere.Translate(dir * step);
        } else {
            cylinder.Translate(dir * length);
            sphere.Translate(dir * length);
        }
        s32 hitNum = g_FgObjectWorld.Test(hits, sizeof(hits), &body);
        hitNum += g_CylinderWorld.Test(&hits[hitNum], (20 - hitNum) * sizeof(collision::World::Hit), &body);
        hitNum += g_MoveBgWorld.Test(&hits[hitNum], (20 - hitNum) * sizeof(collision::World::Hit), &body);
        body.m_pShape = &sphere;
        hitNum += g_GroundWallWorld.Test(&hits[hitNum], (20 - hitNum) * sizeof(collision::World::Hit), &body);
        body.m_pShape = &cylinder;
        if (hitNum > 0) {
            for (u32 i = 0; i < static_cast<u32>(hitNum); i++) {
                collision::World::Hit* hit = &hits[i];
                const u32 hitGroup = hit->pBody->m_Group;
                if (hitGroup == GROUP_MOVE_BG || hitGroup == GROUP_GUARD) {
                    MoveBg* moveBg = static_cast<MoveBg*>(hit->pBody);
                    nn::math::VEC3 direction = GetAxisDirection(hit->contacts[0].normal);
                    if (hitGroup == GROUP_MOVE_BG) {
                        if (isTouchingMoveBg) {
                            moveBg->OnTouch(&direction, actor, group, radius);
                        }
                    } else if (hitGroup == GROUP_GUARD) {
                        moveBg->OnGuard(&hit->contacts[0].point, group, actor);
                    }
                }
                if (m_HitNum < 4) {
                    m_Hits[m_HitNum].normal = hit->contacts[0].normal;
                    m_Hits[m_HitNum].group = hitGroup;
                    m_HitNum++;
                }
            }
            math::Angle16 facing;
            facing.value = 0;
            if (actor != NULL) {
                facing = actor->m_Rotation.y;
            }
            for (u32 i = 0; i < static_cast<u32>(hitNum); i++) {
                const nn::math::VEC3& normal = hits[i].contacts[0].normal;
                const math::Angle16 angle = math::Angle16::Atan2(normal.x, normal.z);
                const u16 side = static_cast<u16>(angle.value - facing.value - 0x8000);
                u32 flag;
                if (static_cast<u16>(side - 0x2100) >= 0xBE00) {
                    flag = HIT_FRONT;
                } else if (side < 0x6000) {
                    flag = HIT_SIDE_PLUS;
                } else if (side < 0xA000) {
                    flag = HIT_BACK;
                } else {
                    flag = HIT_SIDE_MINUS;
                }
                m_Flags |= flag;
            }
            nn::math::VEC3 push;
            ResolveHits(&push, hits, sizeof(hits), hitNum, &sphere.m_Center, group);
            *to = sphere.m_Center + push;
            if (group == GROUP_SPECIAL && sqrtf(push.x * push.x + push.z * push.z) < 0.003f) {
                Reset();
            }
            break;
        }
        length -= step;
    }
    g_FgObjectWorld.Clear();
    g_GroundWallWorld.Clear();
    if ((mask & 0x40) != 0) {
        const f32 height = FdInfo::GetHeight(*to, FIELD_NAME_CURRENT);
        if (height > to->y) {
            to->y = height;
            m_Flags |= RAISED_TO_GROUND;
        }
    }
}

} // namespace bgcheck
