#include "bgcheck/dMoveTest.h"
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
sead::FixedObjArray<collision::World::Hit, 10>::FixedObjArray()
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
