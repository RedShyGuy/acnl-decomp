#pragma once

#include "decomp.h"
#include "field/dFieldRect.h"
#include "field/dFieldTypes.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"
#include "stage/stage_Api.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvPlayer.h"

class Field;
struct SvRoom;
namespace g3d {
class ResourceLoader;
}

// The queries of the fields and stages of the game file at 0x006F9090..0x006FC1BC (helpers of many classes; all names
// are ours). The functions that other headers declare already keep their declaration there.

// the acres of the town with the way to the campground (the campground PWP; BsNpcMgr::SetupVillageGuards puts its second
// guard box there, the map marks it): the acre on the west and on the east border (see FindAutoCampAcrePosition)
enum AutoCampAcre : u16
{
    AUTO_CAMP_ACRE_WEST = 155,
    AUTO_CAMP_ACRE_EAST = 165,
};

// the data of a house of the model houses (Func6CC658 of the structure of the house; the first 0x10 bytes are not used here)
struct ModelHouseData {
    // the owner of the house as an SvPlayer (only its first 0x6B9E bytes are stored; name is ours)
    SvPlayer* GetPlayer() { return reinterpret_cast<SvPlayer*>(player); }

    /* 0x0000 */ u8 unk_0x0[0x10];
    /* 0x0010 */ SvPlayerHouse house;
    /* 0x1238 */ u8 player[0x6B9E]; // the first part of an SvPlayer
    /* 0x7DD6 */ u8 flags;          // bit 0: the slot has a house (else the model house uses dummy data, see strcdata)
    /* 0x7DD7 */ u8 unk_0x7DD7;     // 0x2BED9C tests for 4
};
ASSERT_SIZE(ModelHouseData, 0x7DD8);

// the stage, the room (SvRoomIndex) and the house (the player 0..3) of a field (FieldName; the code never writes them)
extern u8 g_FieldStages[42];
extern u8 g_FieldRooms[42];
extern u8 g_FieldHouses[42];

// the bounds of the field units of a room of a house stage by the size of the room (SvRoomState::roomSize 0..4; all
// zero: no room), per room of the house (Func6FBB80); out with min x, min z, max x, max z
extern const s32 s_RoomUnitBounds[6][5][4];

// (ModuleOutdoor) the units of the rectangle of field get the default units of their ground again
void RestoreDefaultJmpUnits(const FieldRect* rect, FieldName field); // 0x006F90AC
// (ModuleRealVillage) a triangle part of a unit within unitRadius units of position has the value 1 of the table
// GetAttribute95E93E (meaning unknown)
bool IsNearPart95E93EValue1(const nn::math::VEC3* position, s32 unitRadius); // 0x006F9384
// (0x006C76D4) a rectangle of units (18, 10)..(18, 11) (meaning unknown)
FieldRect Func6F9A08(); // 0x006F9A08
// (0x002425D8, 0x00242A28) the unit (x, z) of the town is raised by 32 and gets the attribute FLOOR_02
void Func6F9E80(s32 x, s32 z); // 0x006F9E80
// (0x006C76D4) a rectangle of units of the town on the side away from the sea (meaning unknown)
FieldRect Func6FA0D0(); // 0x006FA0D0
// the position of the way to the campground at the border of its acre (out unchanged without such an acre)
void FindAutoCampAcrePosition(nn::math::VEC3* out); // 0x006FA28C
// (ModuleIndoor) a fixed rectangle of room units (5, 8)..(10, 13); always true
bool GetFixedRoomUnitBounds(s32* minX, s32* minZ, s32* maxX, s32* maxZ); // 0x006FA420
// (0x006CBFB8) the object of the item at the unit is removed when the item is an object of the field (bit 3 of byte
// 0xF of its parameters; fgobj::ClearUnit)
void Func6FA450(s32 x, s32 z, Field* field); // 0x006FA450
// (0x0024167C) the grass of field is limited to the maximum of the attribute of each unit (GetAttribute89155C)
void ClampFieldGrass(Field* field); // 0x006FA4C8
// (0x005282E0) like Func6FC05C, but the object refreshed (fgobj::RefreshUnit)
void Func6FA944(s32 x, s32 z, Field* field); // 0x006FA944
// (ModuleIndoor) the bounds of the units of the room of a house stage (s_RoomUnitBounds); false for no room
bool GetRoomUnitBounds(s32* minX, s32* minZ, s32* maxX, s32* maxZ, stage::Name stage); // 0x006FACB8
// (0x0024F3D0) the position of the way to the campground (GetAutoCampPosition) when the town has its acre
void GetAutoCampPositionIfAny(nn::math::VEC3* out); // 0x006FAF80
// (VillageSpBook::UpdateFenceLock) true in a dream town and on the first day of the current player (not finished; false
// without a current player)
bool IsDreamOrFirstDay(); // 0x006CC80C
// (ModuleOutdoor) a rectangle of units (43, 10)..(43, 12) (meaning unknown)
FieldRect Func6FB020(); // 0x006FB020
// the position of the way to the campground (FindAutoCampAcrePosition) when the town has its acre (out unchanged else)
void GetAutoCampAcrePositionIfAny(nn::math::VEC3* position); // 0x006F9FF4
// the ground of the main room of a player house by its size and the other rooms (its doors)
u16 GetMainRoomBgName(void* house); // 0x006FB2FC
// (NpcSpTalkRecept::GetVoice) the rectangle of units 3 x 4 around GetAutoCampPosition
void Func6FB5C0(FieldRect* rect); // 0x006FB5C0
// (ModuleClub/Indoor/Museum/Outdoor/Shop) the units of the rectangle of field are raised by height
void AddJmpUnitHeights(const FieldRect* rect, s32 height, FieldName field); // 0x006FB658
// (0x0062E448) the unit lies in the rectangle of Func6FB5C0
bool Func6FBAB8(s32 x, s32 z); // 0x006FBAB8
// (ModuleIndoor) the units of the doors of the room of a player house stage to the other rooms (east: the right room
// from the main room, the main room from the left room; west the other way round; north: the back room from the main
// room; south: the main room, the basement, the back room and the upstairs room); false: no such door
bool GetEastDoorUnitBounds(s32* minX, s32* minZ, s32* maxX, s32* maxZ, stage::Name stage); // 0x006FBC2C
bool GetWestDoorUnitBounds(s32* minX, s32* minZ, s32* maxX, s32* maxZ, stage::Name stage); // 0x006FBCFC
bool GetNorthDoorUnitBounds(s32* minX, s32* minZ, s32* maxX, s32* maxZ, stage::Name stage); // 0x006FBE14
bool GetSouthDoorUnitBounds(s32* minX, s32* minZ, s32* maxX, s32* maxZ, stage::Name stage); // 0x006FBEC8
// (0x006CBFB8) the object of the item at the unit is removed / refreshed (fgobj::ClearUnit / RefreshUnit)
void ClearFgObjectAt(s32 x, s32 z, Field* field);   // 0x006FC00C
void RefreshFgObjectAt(s32 x, s32 z, Field* field); // 0x006FC154
