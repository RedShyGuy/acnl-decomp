#include "field/dFieldQuery.h"

#include "Ac/dAcFtrExtern.h"
#include "Ac/dAcNpcSpShopExtern.h"
#include "bg/bg_Extern.h"
#include "Bs/dBsBgSeMgr.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSnowBallMgrExtern.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Camera/camera_Extern.h"
#include "fgobj/dProc.h"
#include "fgobj/fgobj_Api.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/dFieldAttribute.h"
#include "field/dJmpBlock.h"
#include "field/field_Extern.h"
#include "ftr/dFtrApi.h"
#include "ftr/ftr_Extern.h"
#include "g3d/dResourceLoader.h"
#include "Item/item_Api.h"
#include "Other/dSaveProcess.h"
#include "Other/dTextureImage.h"
#include "Other/dToolBankExtern.h"
#include "nn/nstd/nstd_String.h"
#include "Other/dOrderList.h"
#include "Other/dTourData.h"
#include "script/dScriptExtern.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvMuseum.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvProcExtern.h"
#include "field/dBgJmpData.h"
#include "netgame/netgame_Api.h"
#include "Sv/dSvTown.h"
#include "Player/dPlayerWork.h"
#include "Other/dAddressBook.h"
#include "Ac/dAcFtr.h"
#include "Sv/dSvNpc.h"
#include "stage/stage_Api.h"
#include "Other/dHelpers2F.h"
#include "decomp.h"
#include "script/dWordFix.h"

// The fields of the field table (Field::s_pFields) and their stages, rooms and houses (all names are ours; the tables
// lie in .data, the code never writes them).

// the stage of a field (NAME_MAX: none fixed; the field of the tours is that of the current tour)
// 0x00953728
u8 g_FieldStages[42] = {
    stage::NAME_MAX, 0,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15,  16,  17,  18,  19,  20,  21,
    22,              23, 24, 25, 26, 86, 87, 88, 89, 104, stage::NAME_MAX, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138,
};
// the room of a field of a player house (0..5)
// 0x00953752
u8 g_FieldRooms[42] = {
    0, 0, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
// the player (house) of a field of a player house (0..3)
// 0x0095377C
u8 g_FieldHouses[42] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

// (the rooms of the player houses: the fields FIELD_NAME_PLAYER_HOUSE_0_1F.. and their count)
namespace {
const u32 PLAYER_HOUSE_FIELD_NUM = FIELD_NAME_PLAYER_HOUSE_3_BACK - FIELD_NAME_PLAYER_HOUSE_0_1F + 1;

DECOMP_ALWAYS_INLINE bool IsPlayerHouseField(u32 field)
{
    return field - FIELD_NAME_PLAYER_HOUSE_0_1F < PLAYER_HOUSE_FIELD_NUM;
}

// the center and eight points at radius around it (north first, clockwise seen from above)
DECOMP_ALWAYS_INLINE void MakeCirclePoints(nn::math::VEC3* points, const nn::math::VEC3& center, f32 radius)
{
    const f32 diagonal = radius * 0.70710677f;
    points[0] = center;
    points[1] = nn::math::VEC3(center.x, center.y, center.z + radius);
    points[2] = nn::math::VEC3(center.x + diagonal, center.y, center.z + diagonal);
    points[3] = nn::math::VEC3(center.x + radius, center.y, center.z);
    points[4] = nn::math::VEC3(center.x + diagonal, center.y, center.z - diagonal);
    points[5] = nn::math::VEC3(center.x, center.y, center.z - radius);
    points[6] = nn::math::VEC3(center.x - diagonal, center.y, center.z - diagonal);
    points[7] = nn::math::VEC3(center.x - radius, center.y, center.z);
    points[8] = nn::math::VEC3(center.x - diagonal, center.y, center.z + diagonal);
}

const u32 CIRCLE_POINT_NUM = 9;

// (inline) the acre of the town with the way to the campground is at x, z
DECOMP_ALWAYS_INLINE bool IsAutoCampAcre(const u16* acre)
{
    return *acre == AUTO_CAMP_ACRE_WEST || *acre == AUTO_CAMP_ACRE_EAST;
}

// (inline) the town has the acre of Func6FA888
DECOMP_ALWAYS_INLINE bool HasAutoCampAcreInline()
{
    u8* townMap = &GetGardenPlus()->data.townData.townMap.oceanSide;
    for (s32 z = 0; z < 6; z++) {
        for (s32 x = 0; x < 7; x++) {
            if (IsAutoCampAcre(Func75EBB4(townMap, x, z))) {
                return true;
            }
        }
    }
    return false;
}

// (inline) the owner of the house of a stage (GetHouseOwner; 4: no player house)
DECOMP_ALWAYS_INLINE u32 GetHouseOwnerOf(stage::Name name)
{
    const FieldName field = GetFieldName(name);
    return IsPlayerHouseField(field) ? g_FieldHouses[field] : 4;
}

// the rooms of a house (SvRoomIndex)
const u32 ROOM_NUM = 6;

// (inline) the first position of [first, last) whose block the predicate accepts (like std::find_if)
template <typename T>
DECOMP_ALWAYS_INLINE FieldRect::iterator FindBlock(FieldRect::iterator first, FieldRect::iterator last, T predicate)
{
    for (; first != last; ++first) {
        if (predicate(*first)) {
            break;
        }
    }
    return first;
}

// (inline) a block of field whose acre is one of the kinds 1, 5, 7 and 97 of Func6060E8 (meaning unknown)
struct TourStartBlockFinder {
    explicit TourStartBlockFinder(Field* field) : m_pField(field) {}
    bool operator()(const Vector2i& block) const
    {
        if (m_pField == NULL) {
            return false;
        }
        BgInfo* bg = m_pField->GetBg(block.x, block.y);
        if (bg == NULL) {
            return false;
        }
        const u8 kind = Func6060E8(bg->GetName());
        return kind == 1 || kind == 5 || kind == 7 || kind == 97;
    }
    Field* m_pField;
};

// (inline) a block of field whose acre is of the kind 1 of Func6060E8 (meaning unknown)
struct TownBlockFinder {
    explicit TownBlockFinder(Field* field) : m_pField(field) {}
    bool operator()(const Vector2i& block) const
    {
        if (m_pField == NULL) {
            return false;
        }
        BgInfo* bg = m_pField->GetBg(block.x, block.y);
        if (bg == NULL) {
            return false;
        }
        return Func6060E8(bg->GetName()) == 1;
    }
    Field* m_pField;
};
} // namespace

// (inline; a copy for the game; name is ours) value limited to min..max
// 0x003180AC (name is ours)
DECOMP_EMIT_COPY inline s32 ClampValue(s32 value, s32 min, s32 max)
{
    if (value < min) {
        return min;
    }
    if (max < value) {
        return max;
    }
    return value;
}

// 0x006F9090 (name is ours)
u16 Func6F9090(const u32* direction)
{
    math::Angle16 angle = {static_cast<u16>(*direction << 14)};
    return angle.value;
}

// 0x006F90AC (name is ours)
void RestoreDefaultJmpUnits(const FieldRect* rect, FieldName field)
{
    Field* fieldObj = stage::GetField(field);
    const FieldRect::iterator end = rect->end();
    for (FieldRect::iterator it = rect->begin(); it != end; ++it) {
        if (fieldObj == NULL) {
            continue;
        }
        const Vector2i block = FdInfo::ToBlock(*it);
        JmpBlock* jmpBlock = fieldObj->GetJmpBlock(block.x, block.y);
        BgInfo* bg = fieldObj->GetBg(block.x, block.y);
        if (jmpBlock == NULL || bg == NULL) {
            continue;
        }
        const Vector2i unit = FdInfo::ToLocalUnit(*it);
        const SvBgName name = bg->GetName();
        const JmpUnit* units = BgJmpData::GetInstance()->GetOutdoorUnits(name);
        if (units != NULL) {
            jmpBlock->SetUnit(unit.x, unit.y, units[unit.y * UNIT_BASE_NUM + unit.x]);
        }
    }
}

// 0x006F91F4 (name is ours)
SvPlayer* Func6F91F4(u32 stage)
{
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, static_cast<stage::Name>(stage))) {
        const u8 players[4] = {0, 1, 2, 3};
        u32 player = 0;
        const FieldName field = GetFieldName(static_cast<stage::Name>(stage));
        if (IsPlayerHouseField(field)) {
            const u32 house = g_FieldHouses[field];
            if (house < 4) {
                player = players[house];
            }
        }
        return GetGardenData()->players.Get(player);
    }
    if (stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, static_cast<stage::Name>(stage))) {
        const u8 index = stage - stage::NAME_MUSEUM_SHOWROOM_1;
        const s8 owner = GetGardenData()->townData.museum.GetExhibit(index)->playerIndex;
        if (owner >= 0) {
            return GetGardenData()->players.Get(static_cast<u8>(owner));
        }
    }
    return NULL;
}

// 0x006F92D4
bool IsNearWaterFall(const nn::math::VEC3* position)
{
    BsBgSeMgr* mgr = BsBgSeMgr::GetInstance();
    if (mgr == NULL) {
        return false;
    }
    const nn::math::VEC3 fall = mgr->GetNearestFallPosition(position);
    // 0x00953720 (guard 0x0095371C)
    static f32 s_MaxDistanceSq = (FdInfo::UNIT_WORLD_SIZE_XF * 4.0f) * (FdInfo::UNIT_WORLD_SIZE_XF * 4.0f);
    const f32 dx = position->x - fall.x;
    const f32 dz = position->z - fall.z;
    return dx * dx + dz * dz < s_MaxDistanceSq;
}

// 0x006F9384 (name is ours)
bool IsNearPart95E93EValue1(const nn::math::VEC3* position, s32 unitRadius)
{
    const Vector2i unit = FdInfo::ToUnit(*position);
    Vector2i min(unit);
    Vector2i max(unit);
    min.x -= unitRadius;
    min.y -= unitRadius;
    max.x += unitRadius;
    max.y += unitRadius;
    const FieldRect rect(min, max);
    // (a local object of the search: the value and the current field)
    struct {
        u8 value;
        Field* field;
    } search;
    search.value = 1;
    search.field = stage::GetField(FIELD_NAME_CURRENT);
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        if (search.field == NULL) {
            continue;
        }
        const Vector2i block = FdInfo::ToBlock(*it);
        JmpBlock* jmpBlock = search.field->GetJmpBlock(block.x, block.y);
        if (jmpBlock == NULL) {
            continue;
        }
        const Vector2i local = FdInfo::ToLocalUnit(*it);
        const FieldAttributeParts parts = GetAttributeParts(jmpBlock->GetAttribute(local.x, local.y));
        const FieldAttribute sides[4] = {parts.parts[0], parts.parts[2], parts.parts[1], parts.parts[3]};
        for (u32 i = 0; i < 4; i++) {
            if (GetAttribute95E93E(sides[i]) == search.value) {
                return true;
            }
        }
    }
    return false;
}

// 0x006F95A8 (name is ours)
bool Func6F95A8(nn::math::VEC3* out, const nn::math::VEC3* position, math::Angle16 angle, u32 steps, f32 distance,
                f32 radius)
{
    if (steps == 0) {
        return false;
    }
    const f32 step = distance / static_cast<f32>(steps);
    nn::math::VEC3 direction(0.0f, 0.0f, 1.0f);
    ssys::ma::RotateY(&direction, angle);
    for (s32 i = steps; i >= 0; i--) {
        const f32 offset = step * static_cast<f32>(i);
        nn::math::VEC3 center(position->x + direction.x * offset, position->y + direction.y * offset,
                              position->z + direction.z * offset);
        nn::math::VEC3 points[CIRCLE_POINT_NUM];
        MakeCirclePoints(points, center, radius);
        u32 j;
        for (j = 0; j < CIRCLE_POINT_NUM; j++) {
            const nn::math::VEC3 point = points[j];
            if (!FdInfo::IsPart95E93ENonZero(point, FIELD_NAME_CURRENT)) {
                break;
            }
        }
        if (j == CIRCLE_POINT_NUM) {
            *out = center;
            out->y = FdInfo::GetSurfaceHeight(center, FIELD_NAME_CURRENT);
            return true;
        }
    }
    return false;
}

// 0x006F9774
SvPlayerHouse* GetHouseOfStage(stage::Name name)
{
    const FieldName field = GetFieldName(name);
    if (IsPlayerHouseField(field)) {
        return GetGardenData()->townData.playerHouses.Get(g_FieldHouses[field]);
    }
    if (stage::IsKind(stage::KIND_MODEL_HOUSE, name)) {
        ModelHouseData* house = static_cast<ModelHouseData*>(Func6CC658(stage::GetLastStructure()));
        if (house != NULL) {
            return &house->house;
        }
    }
    return NULL;
}

// 0x006F97EC (name is ours)
void Func6F97EC(nn::math::VEC3* min, nn::math::VEC3* max)
{
    // the rectangles {min z, max z, min x, max x}: the town with the sea on the left / on the right, the tours in the
    // states 2 and 1, the island
    // (image 0x008607B0)
    const f32 rects[5][4] = {
        {512.0f, 2912.0f, 192.0f, 3072.0f}, {512.0f, 2912.0f, 512.0f, 3392.0f}, {240.0f, 2912.0f, 192.0f, 3392.0f},
        {-1.0f, 2912.0f, 512.0f, 3072.0f},  {240.0f, 1888.0f, 192.0f, 1856.0f},
    };
    u32 index;
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        index = GetGardenPlus()->data.townData.townMap.oceanSide == 0 ? 0 : 1;
    } else if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
        TourData* tour = TourData::s_pInstance;
        if (tour == NULL) {
            return;
        }
        if (tour->m_State == 0) {
            index = tour->m_OceanSide == 0 ? 0 : 1;
        } else if (tour->m_State == 1) {
            index = 3;
        } else if (tour->m_State == 2) {
            index = 2;
        } else {
            return;
        }
    } else if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
        index = 4;
    } else {
        min->x = -10000.0f;
        min->y = 0.0f;
        min->z = -10000.0f;
        max->x = 10000.0f;
        max->y = 0.0f;
        max->z = 10000.0f;
        return;
    }
    min->x = rects[index][2];
    min->y = 0.0f;
    min->z = rects[index][0];
    max->x = rects[index][3];
    max->y = 0.0f;
    max->z = rects[index][1];
}

// 0x006F9A08 (name is ours)
FieldRect Func6F9A08()
{
    return FieldRect(Vector2i(18, 10), Vector2i(18, 11));
}

// 0x006F9A68
void Func6F9A68(Field* field, g3d::ResourceLoader* loader)
{
    if (field == NULL) {
        return;
    }
    if (field->GetGrassInUse() == NULL || loader == NULL) {
        return;
    }
    TextureImage8 grass(field->GetGrassInUse()->data, 128, 128);
    const FieldRect& blocks = field->GetBlockBounds();
    const FieldRect::iterator blocksEnd = blocks.end();
    const FieldRect& units = BgInfo::GetLocalUnitRect();
    const FieldRect::iterator unitsEnd = units.end();
    for (FieldRect::iterator it = blocks.begin(); it != blocksEnd; ++it) {
        BgInfo* bg = field->GetBg((*it).x, (*it).y);
        if (bg == NULL) {
            continue;
        }
        const u16 name = bg->GetName();
        JmpBlock* jmpBlock = field->GetJmpBlock((*it).x, (*it).y);
        if (name >= BG_NAME_NUM || jmpBlock == NULL) {
            continue;
        }
        const char* textureName = GetBgNameString(name);
        const void* texture = loader->GetGraphicsFile().ptr()->textures.GetData(textureName);
        if (texture == NULL) {
            continue;
        }
        s32 baseX = 0;
        s32 baseZ = 0;
        FdInfo::ToUnit(baseX, baseZ, (*it).x, (*it).y, 0, 0);
        TextureImage8 image(texture);
        for (FieldRect::iterator unit = units.begin(); unit != unitsEnd; ++unit) {
            const FieldAttribute attribute = jmpBlock->GetAttribute((*unit).x, (*unit).y);
            s32 value = image.GetPixel((*unit).x, (*unit).y);
            const s32 limit = GetAttribute89155C(attribute);
            value = ClampValue(value, 0, limit);
            grass.SetPixel(baseX + (*unit).x, baseZ + (*unit).y, value);
        }
    }
}

// 0x006F9D80
bool Func6F9D80(const nn::math::VEC3* position, f32 radius)
{
    nn::math::VEC3 points[CIRCLE_POINT_NUM];
    MakeCirclePoints(points, *position, radius);
    for (u32 i = 0; i < CIRCLE_POINT_NUM; i++) {
        const nn::math::VEC3 point = points[i];
        if (!FdInfo::IsPart95E93ENonZero(point, FIELD_NAME_CURRENT)) {
            return false;
        }
    }
    return true;
}

// 0x006F9E80 (name is ours)
void Func6F9E80(s32 x, s32 z)
{
    const Vector2i position(x, z);
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field != NULL) {
        const Vector2i block = FdInfo::ToBlock(position);
        JmpBlock* jmpBlock = field->GetJmpBlock(block.x, block.y);
        if (jmpBlock != NULL) {
            const Vector2i unit = FdInfo::ToLocalUnit(position);
            JmpUnit jmpUnit;
            jmpBlock->CopyUnit(&jmpUnit, unit.x, unit.y);
            jmpUnit.AddHeight(32);
            jmpBlock->SetUnit(unit.x, unit.y, jmpUnit);
        }
    }
    field = stage::GetField(FIELD_NAME_TOWN);
    if (field != NULL) {
        const Vector2i block = FdInfo::ToBlock(position);
        JmpBlock* jmpBlock = field->GetJmpBlock(block.x, block.y);
        if (jmpBlock != NULL) {
            const Vector2i unit = FdInfo::ToLocalUnit(position);
            JmpUnit jmpUnit;
            jmpBlock->CopyUnit(&jmpUnit, unit.x, unit.y);
            jmpUnit.SetAttribute(FIELD_ATTRIBUTE_FLOOR_02);
            jmpBlock->SetUnit(unit.x, unit.y, jmpUnit);
        }
    }
}

// 0x006F9FE4
u8 Func6F9FE4(u8 field)
{
    return g_FieldStages[field];
}

// 0x006F9FF4 (name is ours)
void GetAutoCampAcrePositionIfAny(nn::math::VEC3* position)
{
    if (position == NULL) {
        return;
    }
    u8* townMap = &GetGardenPlus()->data.townData.townMap.oceanSide;
    for (s32 z = 0; z < 6; z++) {
        for (s32 x = 0; x < 7; x++) {
            if (IsAutoCampAcre(Func75EBB4(townMap, x, z))) {
                nn::math::VEC3 found;
                FindAutoCampAcrePosition(&found);
                *position = found;
                return;
            }
        }
    }
}

// 0x006FA0A0
stage::Name GetAutoCampStage()
{
    return GetGardenPlus()->data.townData.townMap.oceanSide == 1 ? stage::NAME_AUTO_CAMP_L : stage::NAME_AUTO_CAMP_R;
}

// 0x006FA0C4
f32 Func6FA0C4()
{
    return 112.0f;
}

// 0x006FA0D0 (name is ours)
FieldRect Func6FA0D0()
{
    if (GetGardenData()->townData.townMap.oceanSide != 0) {
        return FieldRect(Vector2i(6, 9), Vector2i(6, 10));
    }
    return FieldRect(Vector2i(58, 9), Vector2i(58, 10));
}

// 0x006FA188
FieldName GetFieldName(stage::Name name)
{
    if (stage::IsKind(stage::KIND_VILLAGE, name)) {
        return FIELD_NAME_TOWN;
    }
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, name)) {
        for (u32 field = FIELD_NAME_PLAYER_HOUSE_0_1F; field < FIELD_NAME_MUSEUM_SHOWROOM_1; field++) {
            if (name == g_FieldStages[static_cast<u8>(field)]) {
                return static_cast<FieldName>(field);
            }
        }
        return FIELD_NAME_CURRENT;
    }
    if (stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, name)) {
        for (u32 field = FIELD_NAME_MUSEUM_SHOWROOM_1; field < FIELD_NAME_LOBBY_ISLAND; field++) {
            if (name == g_FieldStages[static_cast<u8>(field)]) {
                return static_cast<FieldName>(field);
            }
        }
        return FIELD_NAME_CURRENT;
    }
    if (name == stage::NAME_LOBBY_ISLAND) {
        return FIELD_NAME_LOBBY_ISLAND;
    }
    if (stage::IsKind(stage::KIND_ISLAND_HUT, name)) {
        for (u32 field = FIELD_NAME_ISLAND_HUT_0; field <= FIELD_NAME_ISLAND_HUT_9; field++) {
            if (name == g_FieldStages[static_cast<u8>(field)]) {
                return static_cast<FieldName>(field);
            }
        }
        return FIELD_NAME_CURRENT;
    }
    if (stage::IsKind(stage::KIND_TOUR, name)) {
        return FIELD_NAME_TOUR;
    }
    return FIELD_NAME_CURRENT;
}

// 0x006FA28C (name is ours)
void FindAutoCampAcrePosition(nn::math::VEC3* out)
{
    if (out == NULL) {
        return;
    }
    if (!HasAutoCampAcreInline()) {
        return;
    }
    u8* townMap = &GetGardenPlus()->data.townData.townMap.oceanSide;
    for (s32 z = 0; z < 6; z++) {
        for (s32 x = 0; x < 7; x++) {
            const u16* acre = Func75EBB4(townMap, x, z);
            if (*acre == AUTO_CAMP_ACRE_WEST) {
                nn::math::VEC3 position;
                FdInfo::ToWorldOfBlock(&position, x, z);
                position.z += FdInfo::BLOCK_WORLD_SIZE_HALF_ZF;
                *out = position;
                return;
            }
            if (*acre == AUTO_CAMP_ACRE_EAST) {
                nn::math::VEC3 position;
                FdInfo::ToWorldOfBlock(&position, x, z);
                position.x += FdInfo::BLOCK_WORLD_SIZE_XF;
                position.z += FdInfo::BLOCK_WORLD_SIZE_HALF_ZF;
                *out = position;
                return;
            }
        }
    }
}

// 0x006FA420 (name is ours)
bool GetFixedRoomUnitBounds(s32* minX, s32* minZ, s32* maxX, s32* maxZ)
{
    *minX = 5;
    *minZ = 8;
    *maxX = 10;
    *maxZ = 13;
    return true;
}

// 0x006FA450 (name is ours)
void Func6FA450(s32 x, s32 z, Field* field)
{
    if (field == NULL) {
        return;
    }
    const SvFgName* item = field->GetFg(x, z, 0);
    if (item == NULL || !item->IsFg()) {
        return;
    }
    const item::ParamFgEntry* param = item::GetParamFgEntry(*item);
    if (param == NULL || !(param->unk_0xF & 8)) {
        return;
    }
    if (fgobj::Proc::Exists()) {
        fgobj::ClearUnit(x, z);
    }
}

// 0x006FA4C8 (name is ours)
void ClampFieldGrass(Field* field)
{
    if (field == NULL) {
        return;
    }
    if (field->GetGrassInUse() == NULL) {
        return;
    }
    TextureImage8 grass(field->GetGrassInUse()->data, 128, 128);
    const FieldRect& blocks = field->GetBlockBounds();
    const FieldRect::iterator blocksEnd = blocks.end();
    const FieldRect& units = BgInfo::GetLocalUnitRect();
    const FieldRect::iterator unitsEnd = units.end();
    for (FieldRect::iterator it = blocks.begin(); it != blocksEnd; ++it) {
        BgInfo* bg = field->GetBg((*it).x, (*it).y);
        if (bg == NULL) {
            continue;
        }
        const u16 name = bg->GetName();
        JmpBlock* jmpBlock = field->GetJmpBlock((*it).x, (*it).y);
        if (name >= BG_NAME_NUM || jmpBlock == NULL) {
            continue;
        }
        s32 baseX = 0;
        s32 baseZ = 0;
        FdInfo::ToUnit(baseX, baseZ, (*it).x, (*it).y, 0, 0);
        for (FieldRect::iterator unit = units.begin(); unit != unitsEnd; ++unit) {
            const FieldAttribute attribute = jmpBlock->GetAttribute((*unit).x, (*unit).y);
            s32 value = grass.GetPixel(baseX + (*unit).x, baseZ + (*unit).y);
            const s32 limit = GetAttribute89155C(attribute);
            value = ClampValue(value, 0, limit);
            grass.SetPixel(baseX + (*unit).x, baseZ + (*unit).y, value);
        }
    }
}

// 0x006FA758
SvRoom* Func6FA758(u32 stage)
{
    const FieldName field = GetFieldName(static_cast<stage::Name>(stage));
    if (IsPlayerHouseField(field)) {
        const u8 house = g_FieldHouses[field];
        const u8 room = g_FieldRooms[field];
        return GetGardenData()->townData.playerHouses.Get(house)->GetRoom(room);
    }
    if (stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, static_cast<stage::Name>(stage))) {
        const u8 index = stage - stage::NAME_MUSEUM_SHOWROOM_1;
        if (index < 4) {
            return GetGardenData()->townData.museum.GetExhibit(index)->GetRoom();
        }
    }
    if (stage::IsKind(stage::KIND_MODEL_HOUSE, static_cast<stage::Name>(stage))) {
        ModelHouseData* house = static_cast<ModelHouseData*>(Func6CC658(stage::GetLastStructure()));
        if (house != NULL) {
            u8 room = 0;
            switch (stage) {
            case stage::NAME_MODEL_HOUSE_2F:
                room = 1;
                break;
            case stage::NAME_MODEL_HOUSE_BF:
                room = 2;
                break;
            case stage::NAME_MODEL_HOUSE_RIGHT:
                room = 3;
                break;
            case stage::NAME_MODEL_HOUSE_LEFT:
                room = 4;
                break;
            case stage::NAME_MODEL_HOUSE_BACK:
                room = 5;
                break;
            }
            return house->house.GetRoom(room);
        }
    }
    return NULL;
}

// 0x006FA888
bool Func6FA888()
{
    u8* townMap = &GetGardenPlus()->data.townData.townMap.oceanSide;
    for (s32 z = 0; z < 6; z++) {
        for (s32 x = 0; x < 7; x++) {
            if (IsAutoCampAcre(Func75EBB4(townMap, x, z))) {
                return true;
            }
        }
    }
    return false;
}

// 0x006FA904
u32 ftr::GetMuseumShowroomIndex(FieldName field)
{
    if (field == FIELD_NAME_MUSEUM_SHOWROOM_1) {
        return 0;
    }
    if (field == FIELD_NAME_MUSEUM_SHOWROOM_2) {
        return 1;
    }
    if (field == FIELD_NAME_MUSEUM_SHOWROOM_3) {
        return 2;
    }
    if (field == FIELD_NAME_MUSEUM_SHOWROOM_4) {
        return 3;
    }
    return 0;
}

// 0x006FA938
f32 Func6FA938()
{
    return -1.0f;
}

// 0x006FA944 (name is ours)
void Func6FA944(s32 x, s32 z, Field* field)
{
    if (field == NULL) {
        return;
    }
    const SvFgName* item = field->GetFg(x, z, 0);
    if (item == NULL || !item->IsFg()) {
        return;
    }
    const item::ParamFgEntry* param = item::GetParamFgEntry(*item);
    if (param == NULL || !(param->unk_0xF & 8)) {
        return;
    }
    field->PlaceItem(SvFgName::s_Empty, x, z, 0);
    if (fgobj::Proc::Exists()) {
        fgobj::RefreshUnit(x, z, true);
    }
}

// 0x006FA9E4
void Func6FA9E4(u32 value)
{
    Field* field = stage::GetField(static_cast<FieldName>(value));
    for (s32 z = 0; z < 6; z++) {
        for (s32 x = 0; x < 7; x++) {
            BgInfo* bg = field->GetBg(x, z);
            JmpBlock* jmpBlock = field->GetJmpBlock(x, z);
            if (jmpBlock == NULL || bg == NULL) {
                continue;
            }
            const SvBgName name = bg->GetName();
            const JmpUnit* units = BgJmpData::GetInstance()->GetOutdoorUnits(name);
            if (units != NULL) {
                jmpBlock->SetUnits(units, sizeof(JmpUnit) * UNIT_BASE_NUM * UNIT_BASE_NUM);
            }
        }
    }
    Func6FAA84(field);
}

// 0x006FAA84
void Func6FAA84(Field* field)
{
    BgInfo* bg = field->GetBg(0, 1);
    const u16 name = bg != NULL ? static_cast<u16>(bg->GetName()) : static_cast<u16>(BG_NAME_NONE);
    s32 blockX;
    s32 unitX;
    if (Func6060F8(name) == 14) {
        blockX = 1;
        unitX = 0;
    } else {
        blockX = 5;
        unitX = 15;
    }
    for (s32 blockZ = 0; blockZ < 6; blockZ++) {
        JmpBlock* jmpBlock = field->GetJmpBlock(blockX, blockZ);
        if (jmpBlock == NULL) {
            continue;
        }
        for (s32 unitZ = 0; unitZ < static_cast<s32>(UNIT_BASE_NUM); unitZ++) {
            switch (jmpBlock->GetAttribute(unitX, unitZ)) {
            case FIELD_ATTRIBUTE_SOIL_14:
                jmpBlock->SetAttribute(unitX, unitZ, FIELD_ATTRIBUTE_UNKNOWN_32);
                break;
            case FIELD_ATTRIBUTE_SAND_16:
                jmpBlock->SetAttribute(unitX, unitZ, FIELD_ATTRIBUTE_UNKNOWN_80);
                break;
            default:
                break;
            }
        }
    }
    for (s32 x = 0; x < 7; x++) {
        JmpBlock* jmpBlock = field->GetJmpBlock(x, 1);
        if (jmpBlock == NULL) {
            continue;
        }
        for (s32 unit = 0; unit < static_cast<s32>(UNIT_BASE_NUM); unit++) {
            switch (jmpBlock->GetAttribute(unit, 0)) {
            case FIELD_ATTRIBUTE_SOIL_14:
                jmpBlock->SetAttribute(unit, 0, FIELD_ATTRIBUTE_UNKNOWN_32);
                break;
            case FIELD_ATTRIBUTE_SAND_16:
                jmpBlock->SetAttribute(unit, 0, FIELD_ATTRIBUTE_UNKNOWN_80);
                break;
            default:
                break;
            }
        }
    }
}

// 0x006FABF0
SvFgName Func6FABF0(s32 x, s32 z)
{
    Field* field = FdInfo::GetCurrentField();
    if (field != NULL) {
        const SvFgName* item = field->GetFg(x, z, 0);
        if (item != NULL && item->GetKind() != item::KIND_SOLD_OUT) {
            if (Func76B044(item)) {
                return *ftr::GetFgAt(x, z, 0, field, false);
            }
            if (item->IsUsual() || item->Func769190()) {
                return *item;
            }
        }
    }
    return SvFgName::s_Empty;
}

// 0x006FACB8 (name is ours)
bool GetRoomUnitBounds(s32* minX, s32* minZ, s32* maxX, s32* maxZ, stage::Name stage)
{
    bool result = false;
    const SvRoom* room = Func6FA758(stage);
    if (room != NULL) {
        const s32* bounds = s_RoomUnitBounds[Func6FBB80(stage)][room->flags.roomSize];
        if (bounds[0] != 0 && bounds[1] != 0 && bounds[2] != 0 && bounds[3] != 0) {
            *minX = bounds[0];
            *minZ = bounds[1];
            *maxX = bounds[2];
            result = true;
            *maxZ = bounds[3];
        }
    }
    return result;
}

// 0x0086085C
const s32 s_RoomUnitBounds[6][5][4] = {
    {{6, 9, 9, 12}, {0, 0, 0, 0}, {6, 9, 9, 12}, {5, 7, 10, 12}, {4, 5, 11, 12}},
    {{0, 0, 0, 0}, {0, 0, 0, 0}, {6, 9, 9, 12}, {5, 7, 10, 12}, {4, 5, 11, 12}},
    {{0, 0, 0, 0}, {0, 0, 0, 0}, {6, 9, 9, 12}, {5, 7, 10, 12}, {4, 5, 11, 12}},
    {{0, 0, 0, 0}, {0, 0, 0, 0}, {4, 9, 7, 12}, {4, 7, 9, 12}, {4, 5, 11, 12}},
    {{0, 0, 0, 0}, {0, 0, 0, 0}, {8, 9, 11, 12}, {6, 7, 11, 12}, {4, 5, 11, 12}},
    {{0, 0, 0, 0}, {0, 0, 0, 0}, {6, 9, 9, 12}, {5, 7, 10, 12}, {4, 5, 11, 12}},
};

// 0x006FAD4C
void Func6FAD4C(s32* x, s32* z)
{
    if (stage::GetField(FIELD_NAME_TOUR) == NULL) {
        return;
    }
    const FieldRect blocks(stage::GetField(FIELD_NAME_TOUR)->GetBlockBounds());
    const TourStartBlockFinder finder(stage::GetField(FIELD_NAME_TOUR));
    const FieldRect::iterator first = blocks.begin();
    const FieldRect::iterator last = blocks.end();
    const FieldRect::iterator found = FindBlock(first, last, finder);
    if (found != blocks.end()) {
        *x = (*found).x;
        *z = (*found).y;
    }
}

// 0x006FAF5C
u32 GetHouseOwner(stage::Name name)
{
    return GetHouseOwnerOf(name);
}

// 0x006FAF80 (name is ours)
void GetAutoCampPositionIfAny(nn::math::VEC3* out)
{
    if (out == NULL) {
        return;
    }
    if (HasAutoCampAcreInline()) {
        *out = *GetAutoCampPosition();
    }
}

// 0x006FB020 (name is ours)
FieldRect Func6FB020()
{
    return FieldRect(Vector2i(43, 10), Vector2i(43, 12));
}

// 0x006FB074
void Func6FB074(s32* blockX, s32* blockZ)
{
    if (stage::GetField(FIELD_NAME_TOWN) == NULL) {
        return;
    }
    const FieldRect blocks(stage::GetField(FIELD_NAME_TOWN)->GetBlockBounds());
    const TownBlockFinder finder(stage::GetField(FIELD_NAME_TOWN));
    const FieldRect::iterator first = blocks.begin();
    const FieldRect::iterator last = blocks.end();
    const FieldRect::iterator found = FindBlock(first, last, finder);
    if (found != blocks.end()) {
        *blockX = (*found).x;
        *blockZ = (*found).y;
    }
}

// 0x006FB278
s32 Func6FB278(u32 fieldName)
{
    return g_FieldHouses[fieldName];
}

// the eight blocks of Main Street by the side of the sea of the town (SvTownMap::oceanSide 0 / 1)
// 0x00860800
const u16 s_DowntownBgNames0[8] = {
    BG_NAME_GRD_DTN_NW_0, BG_NAME_GRD_DTN_NC_0, BG_NAME_GRD_DTN_NC_1, BG_NAME_GRD_DTN_NE_0,
    BG_NAME_GRD_DTN_SW_0, BG_NAME_GRD_DTN_SC_0, BG_NAME_GRD_DTN_SC_1, BG_NAME_GRD_DTN_SE_0,
};
// 0x00860810
const u16 s_DowntownBgNames1[8] = {
    BG_NAME_GRD_DTN_NW_1, BG_NAME_GRD_DTN_NC_0, BG_NAME_GRD_DTN_NC_1, BG_NAME_GRD_DTN_NE_1,
    BG_NAME_GRD_DTN_SW_1, BG_NAME_GRD_DTN_SC_0, BG_NAME_GRD_DTN_SC_1, BG_NAME_GRD_DTN_SE_1,
};

// 0x006FB288
void Func6FB288(u16* out, u32 size, u8 oceanSide)
{
    (void)size;
    if (oceanSide == 0) {
        nnnstdMemCpy(out, s_DowntownBgNames0, sizeof(s_DowntownBgNames0));
    } else if (oceanSide == 1) {
        nnnstdMemCpy(out, s_DowntownBgNames1, sizeof(s_DowntownBgNames1));
    }
}

// 0x006FB2BC
void Func6FB2BC(s32* x, s32* z)
{
    s32 blockX;
    s32 blockZ;
    Func6FB074(&blockX, &blockZ);
    FdInfo::ToUnit(*x, *z, blockX, blockZ, 8, 6);
}

// the grounds of the rooms of a player house by the size of the room (SvRoomState::roomSize; the main room of size 4
// by its neighbors, GetMainRoomBgName)
// 0x00860820
const u16 s_MainRoomBgNames[5] = {
    BG_NAME_IDR_ROOM_1_T_4_S, BG_NAME_IDR_ROOM_1_C_4_S, BG_NAME_IDR_ROOM_1_C_4_S, BG_NAME_IDR_ROOM_1_C_6_S,
    BG_NAME_IDR_ROOM_1_C_8_S,
};
// 0x0086082A
const u16 s_RightRoomBgNames[5] = {
    BG_NAME_IDR_ROOM_1_E_4_W, BG_NAME_IDR_ROOM_1_E_4_W, BG_NAME_IDR_ROOM_1_E_4_W, BG_NAME_IDR_ROOM_1_E_6_W,
    BG_NAME_IDR_ROOM_1_E_8_W,
};
// 0x00860834
const u16 s_LeftRoomBgNames[5] = {
    BG_NAME_IDR_ROOM_1_W_4_E, BG_NAME_IDR_ROOM_1_W_4_E, BG_NAME_IDR_ROOM_1_W_4_E, BG_NAME_IDR_ROOM_1_W_6_E,
    BG_NAME_IDR_ROOM_1_W_8_E,
};
// 0x0086083E
const u16 s_BackRoomBgNames[5] = {
    BG_NAME_IDR_ROOM_1_N_4_S, BG_NAME_IDR_ROOM_1_N_4_S, BG_NAME_IDR_ROOM_1_N_4_S, BG_NAME_IDR_ROOM_1_N_6_S,
    BG_NAME_IDR_ROOM_1_N_8_S,
};
// 0x00860848
const u16 s_BasementBgNames[5] = {
    BG_NAME_IDR_ROOM_B_C_4_U, BG_NAME_IDR_ROOM_B_C_4_U, BG_NAME_IDR_ROOM_B_C_4_U, BG_NAME_IDR_ROOM_B_C_6_U,
    BG_NAME_IDR_ROOM_B_C_8_U,
};
// 0x00860852
const u16 s_UpstairsBgNames[5] = {
    BG_NAME_IDR_ROOM_2_C_4_D, BG_NAME_IDR_ROOM_2_C_4_D, BG_NAME_IDR_ROOM_2_C_4_D, BG_NAME_IDR_ROOM_2_C_6_D,
    BG_NAME_IDR_ROOM_2_C_8_D,
};

// 0x006FB2FC (name is ours)
u16 GetMainRoomBgName(void* house)
{
    u16 name = BG_NAME_IDR_ROOM_1_C_8_NSWEUD;
    const u8 size = static_cast<SvPlayerHouse*>(house)->GetRoom(SV_ROOM_MAIN)->flags.roomSize;
    if (size < 4) {
        return s_MainRoomBgNames[size];
    }
    if (!Func305240(static_cast<SvPlayerHouse*>(house)->GetRoom(SV_ROOM_UPSTAIRS))) {
        return BG_NAME_IDR_ROOM_1_C_8_S;
    }
    // the doors to the other rooms: D basement, E right, W left, N back
    void* basement = static_cast<SvPlayerHouse*>(house)->GetRoom(SV_ROOM_BASEMENT);
    void* right = static_cast<SvPlayerHouse*>(house)->GetRoom(SV_ROOM_RIGHT);
    void* left = static_cast<SvPlayerHouse*>(house)->GetRoom(SV_ROOM_LEFT);
    void* back = static_cast<SvPlayerHouse*>(house)->GetRoom(SV_ROOM_BACK);
    u32 count = 0;
    if (Func305240(basement)) {
        count = 1;
    }
    if (Func305240(right)) {
        count++;
    }
    if (Func305240(left)) {
        count++;
    }
    if (Func305240(back)) {
        count++;
    }
    switch (count) {
    case 0:
        name = BG_NAME_IDR_ROOM_1_C_8_SU;
        break;
    case 1:
        if (Func305240(basement)) {
            name = BG_NAME_IDR_ROOM_1_C_8_SUD;
        } else if (Func305240(right)) {
            name = BG_NAME_IDR_ROOM_1_C_8_SEU;
        } else if (Func305240(left)) {
            name = BG_NAME_IDR_ROOM_1_C_8_SWU;
        } else if (Func305240(back)) {
            name = BG_NAME_IDR_ROOM_1_C_8_NSU;
        }
        break;
    case 2:
        if (Func305240(left) && Func305240(right)) {
            name = BG_NAME_IDR_ROOM_1_C_8_SWEU;
        } else if (Func305240(back) && Func305240(left)) {
            name = BG_NAME_IDR_ROOM_1_C_8_NSWU;
        } else if (Func305240(left) && Func305240(basement)) {
            name = BG_NAME_IDR_ROOM_1_C_8_SWUD;
        } else if (Func305240(back) && Func305240(right)) {
            name = BG_NAME_IDR_ROOM_1_C_8_NSEU;
        } else if (Func305240(right) && Func305240(basement)) {
            name = BG_NAME_IDR_ROOM_1_C_8_SEUD;
        } else if (Func305240(back) && Func305240(basement)) {
            name = BG_NAME_IDR_ROOM_1_C_8_NSUD;
        }
        break;
    case 3:
        if (!Func305240(basement)) {
            name = BG_NAME_IDR_ROOM_1_C_8_NSWEU;
        } else if (!Func305240(right)) {
            name = BG_NAME_IDR_ROOM_1_C_8_NSWUD;
        } else if (!Func305240(left)) {
            name = BG_NAME_IDR_ROOM_1_C_8_NSEUD;
        } else if (!Func305240(back)) {
            name = BG_NAME_IDR_ROOM_1_C_8_SWEUD;
        }
        break;
    }
    return name;
}

// 0x006FB5C0
void Func6FB5C0(FieldRect* rect)
{
    if (rect == NULL) {
        return;
    }
    s32 x = 0;
    s32 z = 0;
    FdInfo::ToUnit(x, z, *static_cast<const nn::math::VEC3*>(GetAutoCampPosition()));
    rect->Set(Vector2i(x - 3, z - 4), Vector2i(x + 3, z + 4));
}

// 0x006FB64C
f32 Func6FB64C()
{
    return 0.0f;
}

// 0x006FB658 (name is ours)
void AddJmpUnitHeights(const FieldRect* rect, s32 height, FieldName fieldName)
{
    Field* field = stage::GetField(fieldName);
    const FieldRect::iterator end = rect->end();
    for (FieldRect::iterator it = rect->begin(); it != end; ++it) {
        if (field == NULL) {
            continue;
        }
        const Vector2i block = FdInfo::ToBlock(*it);
        JmpBlock* jmpBlock = field->GetJmpBlock(block.x, block.y);
        if (jmpBlock == NULL) {
            continue;
        }
        const Vector2i unit = FdInfo::ToLocalUnit(*it);
        JmpUnit jmpUnit;
        jmpBlock->CopyUnit(&jmpUnit, unit.x, unit.y);
        jmpUnit.AddHeight(height);
        jmpBlock->SetUnit(unit.x, unit.y, jmpUnit);
    }
}

// 0x006FB77C
void Func6FB77C(const FieldRect* rect, FieldName fieldName)
{
    Field* field = stage::GetField(fieldName);
    if (field == NULL || field->GetGrassInUse() == NULL) {
        return;
    }
    TextureImage8 grass(field->GetGrassInUse()->data, 128, 128);
    const FieldRect::iterator end = rect->end();
    for (FieldRect::iterator it = rect->begin(); it != end; ++it) {
        s32 value = grass.GetPixel((*it).x, (*it).y);
        const s32 limit = GetAttribute89155C(FdInfo::GetAttribute((*it).x, (*it).y, fieldName));
        value = ClampValue(value, 0, limit);
        grass.SetPixel((*it).x, (*it).y, value);
    }
}

// 0x006FB8CC
SvPlayer* Func6FB8CC()
{
    const stage::Name stage = stage::GetCurrent();
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, static_cast<stage::Name>(stage))) {
        const u8 players[4] = {0, 1, 2, 3};
        u32 player = 0;
        const FieldName field = GetFieldName(stage);
        if (IsPlayerHouseField(field)) {
            const u32 house = g_FieldHouses[field];
            if (house < 4) {
                player = players[house];
            }
        }
        return GetGardenData()->players.Get(player);
    }
    if (stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, static_cast<stage::Name>(stage))) {
        const u8 index = stage - stage::NAME_MUSEUM_SHOWROOM_1;
        const s8 owner = GetGardenData()->townData.museum.GetExhibit(index)->playerIndex;
        if (owner >= 0) {
            return GetGardenData()->players.Get(static_cast<u8>(owner));
        }
    }
    if (stage::IsKind(stage::KIND_MODEL_HOUSE, static_cast<stage::Name>(stage))) {
        ModelHouseData* house = static_cast<ModelHouseData*>(Func6CC658(stage::GetLastStructure()));
        if (house != NULL) {
            return house->GetPlayer();
        }
    }
    return NULL;
}

// 0x006FB9E8
u16 Func6FB9E8(void* rooms, u32 room)
{
    const SvRoom* data = static_cast<const SvRoom*>(Func30521C(rooms, room));
    if (room == SV_ROOM_RIGHT) {
        return s_RightRoomBgNames[data->flags.roomSize];
    }
    if (room == SV_ROOM_LEFT) {
        return s_LeftRoomBgNames[data->flags.roomSize];
    }
    if (room == SV_ROOM_BACK) {
        return s_BackRoomBgNames[data->flags.roomSize];
    }
    if (room == SV_ROOM_BASEMENT) {
        return s_BasementBgNames[data->flags.roomSize];
    }
    if (room == SV_ROOM_UPSTAIRS) {
        return s_UpstairsBgNames[data->flags.roomSize];
    }
    return GetMainRoomBgName(rooms);
}

// 0x006FBAB8
bool Func6FBAB8(s32 x, s32 z)
{
    FieldRect rect;
    s32 unitX = 0;
    s32 unitZ = 0;
    FdInfo::ToUnit(unitX, unitZ, *static_cast<const nn::math::VEC3*>(GetAutoCampPosition()));
    rect.Set(Vector2i(unitX - 3, unitZ - 4), Vector2i(unitX + 3, unitZ + 4));
    return rect.Contains(Vector2i(x, z));
}

// 0x006FBB80
u32 Func6FBB80(u32 stage)
{
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, static_cast<stage::Name>(stage))) {
        return g_FieldRooms[GetFieldName(static_cast<stage::Name>(stage))];
    }
    if (stage::IsKind(stage::KIND_MODEL_HOUSE, static_cast<stage::Name>(stage))) {
        if (stage == stage::NAME_MODEL_HOUSE_1F) {
            return SV_ROOM_MAIN;
        }
        if (stage == stage::NAME_MODEL_HOUSE_2F) {
            return SV_ROOM_UPSTAIRS;
        }
        if (stage == stage::NAME_MODEL_HOUSE_BF) {
            return SV_ROOM_BASEMENT;
        }
        if (stage == stage::NAME_MODEL_HOUSE_LEFT) {
            return SV_ROOM_LEFT;
        }
        if (stage == stage::NAME_MODEL_HOUSE_RIGHT) {
            return SV_ROOM_RIGHT;
        }
        if (stage == stage::NAME_MODEL_HOUSE_BACK) {
            return SV_ROOM_BACK;
        }
    }
    return ROOM_NUM;
}

// 0x006FBC1C
u8 Func6FBC1C(u32 fieldName)
{
    return g_FieldRooms[fieldName];
}

// 0x006FBC2C (name is ours)
bool GetEastDoorUnitBounds(s32* minX, s32* minZ, s32* maxX, s32* maxZ, stage::Name stage)
{
    if (!stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent())) {
        return false;
    }
    const u32 room = Func6FBB80(stage);
    if (room == SV_ROOM_MAIN) {
        const u32 owner = GetHouseOwnerOf(stage);
        SvPlayerHouse* house = GetGardenData()->townData.playerHouses.Get(owner);
        if (!Func305240(house->GetRoom(SV_ROOM_RIGHT))) {
            return false;
        }
    } else if (room != SV_ROOM_LEFT) {
        return false;
    }
    *minX = 13;
    *minZ = 10;
    *maxX = 13;
    *maxZ = 11;
    return true;
}

// 0x006FBCFC (name is ours)
bool GetWestDoorUnitBounds(s32* minX, s32* minZ, s32* maxX, s32* maxZ, stage::Name stage)
{
    if (!stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent())) {
        return false;
    }
    const u32 room = Func6FBB80(stage);
    if (room == SV_ROOM_MAIN) {
        const u32 owner = GetHouseOwnerOf(stage);
        SvPlayerHouse* house = GetGardenData()->townData.playerHouses.Get(owner);
        if (!Func305240(house->GetRoom(SV_ROOM_LEFT))) {
            return false;
        }
    } else if (room != SV_ROOM_RIGHT) {
        return false;
    }
    *minX = 2;
    *minZ = 10;
    *maxX = 2;
    *maxZ = 11;
    return true;
}

// 0x006FBDCC
stage::Name ftr::GetPlayerHouseRoomStage(u32 player, u32 room)
{
    return static_cast<stage::Name>(g_FieldStages[GetPlayerHouseFieldName(player, room)]);
}

// 0x006FBE14 (name is ours)
bool GetNorthDoorUnitBounds(s32* minX, s32* minZ, s32* maxX, s32* maxZ, stage::Name stage)
{
    if (!stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent())) {
        return false;
    }
    if (Func6FBB80(stage) != SV_ROOM_MAIN) {
        return false;
    }
    const u32 owner = GetHouseOwnerOf(stage);
    SvPlayerHouse* house = GetGardenData()->townData.playerHouses.Get(owner);
    if (!Func305240(house->GetRoom(SV_ROOM_BACK))) {
        return false;
    }
    *minX = 7;
    *minZ = 3;
    *maxX = 8;
    *maxZ = 3;
    return true;
}

// 0x006FBEC8 (name is ours)
bool GetSouthDoorUnitBounds(s32* minX, s32* minZ, s32* maxX, s32* maxZ, stage::Name stage)
{
    if (!stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent())) {
        return false;
    }
    const u32 room = Func6FBB80(stage);
    if (room != SV_ROOM_MAIN && room != SV_ROOM_BASEMENT && room != SV_ROOM_BACK && room != SV_ROOM_UPSTAIRS) {
        return false;
    }
    *minX = 7;
    *minZ = 15;
    *maxX = 8;
    *maxZ = 15;
    return true;
}

// 0x006FBF44
FieldName ftr::GetPlayerHouseFieldName(u32 player, u32 room)
{
    u8 field = FIELD_NAME_PLAYER_HOUSE_0_1F;
    if (player == 0) {
        field = FIELD_NAME_PLAYER_HOUSE_0_1F;
    } else if (player == 1) {
        field = FIELD_NAME_PLAYER_HOUSE_0_1F + ROOM_NUM;
    } else if (player == 2) {
        field = FIELD_NAME_PLAYER_HOUSE_0_1F + ROOM_NUM * 2;
    } else if (player == 3) {
        field = FIELD_NAME_PLAYER_HOUSE_0_1F + ROOM_NUM * 3;
    }
    if (room < ROOM_NUM) {
        field = field + room;
    }
    return static_cast<FieldName>(field);
}

// 0x006FBF80
void Func6FBF80(FieldRect* rect)
{
    if (rect == NULL) {
        return;
    }
    s32 x = 0;
    s32 z = 0;
    FdInfo::ToUnit(x, z, *static_cast<const nn::math::VEC3*>(GetAutoCampPosition()));
    rect->Set(Vector2i(x - 1, z - 5), Vector2i(x + 1, z + 5));
}

// 0x006FC00C (name is ours)
void ClearFgObjectAt(s32 x, s32 z, Field* field)
{
    if (field == NULL) {
        return;
    }
    if (field->GetFg(x, z, 0) != NULL && fgobj::Proc::Exists()) {
        fgobj::ClearUnit(x, z);
    }
}

// 0x006FC05C
void Func6FC05C(s32 x, s32 z, Field* field)
{
    if (field == NULL) {
        return;
    }
    const SvFgName* item = field->GetFg(x, z, 0);
    if (item == NULL || item->IsEmpty()) {
        return;
    }
    if (item->GetKind() != item::KIND_TIME_CAPSULE) {
        GetGardenData()->townData.lostAndFound.Add(item, 1);
    } else {
        const u16 capsule = Func76BD80(item);
        Func5BAAFC(&GetGardenData()->GetNpcData()->villagers.unk_0x17448, capsule);
    }
    field->PlaceItem(SvFgName::s_Empty, x, z, 0);
    if (fgobj::Proc::Exists()) {
        fgobj::RefreshUnit(x, z, true);
    }
}

// 0x006FC154 (name is ours)
void RefreshFgObjectAt(s32 x, s32 z, Field* field)
{
    if (field == NULL) {
        return;
    }
    if (field->GetFg(x, z, 0) != NULL && fgobj::Proc::Exists()) {
        fgobj::RefreshUnit(x, z, true);
    }
}

// 0x006CC80C (name is ours)
bool IsDreamOrFirstDay()
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return true;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL || player->playerFlags.finishedFirstDay) {
        return false;
    }
    return true;
}

// the kind of an acre (Func6060E8; meaning unknown) and a kind of the ground of a block (Func6060F8; meaning unknown),
// indexed by the acre id / the bg name (361 entries each)
// 0x0094FA78
u8 g_AcreKinds[361] = {
    0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3,
    4, 4, 4, 8, 8, 8, 9, 9, 9, 10, 10, 10, 11, 12, 12, 12,
    13, 13, 13, 14, 14, 14, 15, 15, 15, 16, 16, 16, 17, 17, 17, 18,
    18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 24, 24, 25, 25, 26,
    26, 27, 27, 28, 28, 29, 29, 30, 30, 31, 32, 32, 32, 33, 33, 33,
    34, 34, 34, 34, 35, 35, 35, 36, 36, 36, 37, 37, 38, 38, 38, 39,
    39, 39, 40, 40, 40, 41, 41, 42, 42, 42, 43, 43, 43, 44, 44, 44,
    45, 45, 45, 46, 46, 46, 47, 47, 47, 48, 48, 48, 49, 49, 49, 50,
    50, 50, 51, 51, 51, 52, 52, 52, 53, 53, 53, 54, 54, 54, 55, 55,
    55, 56, 56, 56, 57, 57, 57, 58, 58, 58, 59, 60, 61, 62, 63, 64,
    65, 66, 67, 68, 69, 70, 71, 72, 78, 79, 80, 81, 82, 83, 84, 85,
    86, 73, 74, 75, 76, 77, 88, 88, 88, 89, 89, 89, 90, 90, 90, 91,
    91, 91, 92, 92, 92, 93, 93, 93, 94, 94, 94, 95, 95, 95, 96, 96,
    96, 96, 96, 96, 97, 97, 97, 5, 5, 5, 5, 6, 6, 6, 6, 6,
    6, 6, 6, 7, 87, 98, 98, 99, 99, 100, 100, 101, 101, 102, 102, 103,
    103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 117,
    117, 117, 117, 117, 117, 117, 117, 118, 118, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119,
};

// 0x0094FBE1
u8 g_BgGroundKinds[361] = {
    0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3,
    4, 4, 4, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
    9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 10, 10, 10, 10, 10, 10,
    11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    12, 12, 12, 12, 12, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,
    13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 14, 15, 14, 14, 14, 14,
    14, 14, 14, 14, 14, 15, 14, 14, 14, 16, 16, 16, 16, 16, 16, 16,
    16, 14, 14, 14, 14, 14, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17,
    17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17,
    17, 17, 17, 17, 17, 17, 17, 5, 5, 5, 5, 6, 6, 6, 6, 6,
    6, 6, 6, 7, 16, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18,
    18, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
    19, 19, 19, 19, 19, 19, 19, 15, 15, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20,
};

// 0x002FE848 (name is ours)
bool Func2FE848(s32 x, s32 z, FieldName field)
{
    if (FdInfo::GetAttribute(x, z - 1, field) == FIELD_ATTRIBUTE_UNKNOWN_03 ||
        FdInfo::GetAttribute(x, z - 2, field) == FIELD_ATTRIBUTE_UNKNOWN_03) {
        return false;
    }
    if (FdInfo::GetAttribute(x, z - 1, field) == FIELD_ATTRIBUTE_UNKNOWN_03 ||
        FdInfo::GetAttribute(x, z - 2, field) == FIELD_ATTRIBUTE_UNKNOWN_03) {
        return false;
    }
    return GetAttribute95EB3C(FdInfo::GetAttribute(x, z, field)) == 0;
}

// (two attributes north of the unit are tested first: the attribute 3 there gives GROUND_KIND_UNKNOWN_2)
// 0x00300B7C (name is ours)
GroundKind GetGroundKind(s32 x, s32 z, FieldName field)
{
    const FieldAttribute north = FdInfo::GetAttribute(x, z - 1, field);
    const FieldAttribute north2 = FdInfo::GetAttribute(x, z - 2, field);
    if (north == FIELD_ATTRIBUTE_UNKNOWN_03 || north2 == FIELD_ATTRIBUTE_UNKNOWN_03) {
        return GROUND_KIND_UNKNOWN_2;
    }
    return static_cast<GroundKind>(GetAttribute95EB3C(FdInfo::GetAttribute(x, z, field)));
}

// 0x006060E8
u8 Func6060E8(u16 acre)
{
    return g_AcreKinds[acre];
}

// 0x006060F8
DECOMP_NOINLINE u8 Func6060F8(u16 bgName)
{
    return g_BgGroundKinds[bgName];
}
