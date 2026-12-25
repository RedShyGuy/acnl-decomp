#pragma once

#include "decomp.h"
#include "isfactory/dTourType.h"
#include "field/dFdInfo.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector2.h"
#include "nn/math/math_Vector3.h"
#include "netgame/netgame_Api.h"
#include "Player/dPlayerApi.h"
#include "Sv/dSvApi.h"
#include "stage/stage_Api.h"

// The functions and objects of the game that the stage code uses, as far as it needs them. Their classes are not
// decompiled yet; all names are ours unless noted, the declarations move to their classes later.

// the field of a stage (the town 1, player houses 2.., ...)
FieldName GetFieldName(stage::Name name); // 0x006FA188

// the house save of a player house stage, or of the model house (NULL for another stage)
SvPlayerHouse* GetHouseOfStage(stage::Name name); // 0x006F9774
// the owner (village player 0..3) of a player house stage; 4 for another stage
u32 GetHouseOwner(stage::Name name); // 0x006FAF5C

// the players
// whether the player can take a return point at the entrance (the own player actor exists and agrees)
// two positions in the campground stages (meaning unknown; near one of them the entrance becomes the return point)
void GetAutoCampPoints(nn::math::VEC3_* pPoint0, nn::math::VEC3_* pPoint1); // 0x00150258

// the actions of the player on arrival (values of libgarden's PlayerAction::Name, as constants of another file)
extern const u32 PLAYER_ACTION_HIDE;
// (the values 191, 2 and 3 have no name yet)
extern const u32 PLAYER_ACTION_191;
extern const u32 PLAYER_ACTION_GREET;
extern const u32 PLAYER_ACTION_2;
extern const u32 PLAYER_ACTION_3;
extern const u32 PLAYER_ACTION_IDLE;
extern const u32 PLAYER_ACTION_EXIT_CONNECTION_WALK;
extern const u32 PLAYER_ACTION_EXIT_CONNECTION_WALK_SLOW;
extern const u32 PLAYER_ACTION_EXIT_CONNECTION_RUN;
extern const u32 PLAYER_ACTION_EXIT_AUTOCAMP;
extern const u32 PLAYER_ACTION_EXIT_CONNECTION_STAIR_UP;
extern const u32 PLAYER_ACTION_EXIT_CONNECTION_STAIR_DOWN;
extern const u32 PLAYER_ACTION_DOOR_EXIT_WAIT;
extern const u32 PLAYER_ACTION_DOOR_EXIT_BEGIN;
extern const u32 PLAYER_ACTION_FTR_BED_SLEEP;
extern const f32 PLAYER_BED_SLEEP_OFFSET;
// the start and entrance position of the player in CampingCarA/B
extern const nn::math::VEC3 CAMPING_CAR_ENTRANCE_POSITION;

extern const nn::math::VEC3 VEC3_ZERO;
extern const nn::math::VEC3 VEC3_ONE;
extern const nn::math::VEC2 VEC2_ZERO;
extern const math::Angle16Vec3 ANGLE16_VEC3_ZERO;
// rotates the vector around the Y axis
void RotateY(nn::math::VEC3_* v, math::Angle16 angle); // 0x0056AD0C
// a random value in [0, max)
// a random value in [0, 1) (name is ours)
f32 GetRandomF01(); // 0x005666E8
f32 GetRandomF(f32 max); // 0x005666F8
// steps value towards target in x and z by scale of the distance, at most maxStep (y stays; name is ours)
void ChaseXZ(nn::math::VEC3* value, const nn::math::VEC3* target, f32 scale, f32 maxStep); // 0x00566550
void SetupField(); // 0x006A6AFC
void DestroyField(); // 0x006A7424
void ResetStageList(); // 0x006E4FE0
// the position and rotation of the way to the campground in the village
const nn::math::VEC3_* GetAutoCampPosition(); // 0x006A76A0
const u16* GetAutoCampRotationY(); // 0x006A7744
// the stage of the campground (AutoCampL: west, AutoCampR: east)
stage::Name GetAutoCampStage(); // 0x006FA0A0

// the structures of the field: the building IDs of the building ID list https://redshyguy.github.io/ACNL_ID_Lists/
// (0..3 the player houses, 8..0x11 the villager houses, 0x42..0x4B "Invalid Villager House" in the list, which are
// also the structures of Island_Hut0..9 (stage - 63, TransitionFromTourHut), 0x4C.. the special PWPs, 0x81..0x8F the
// buildings of Main Street; 0xFC "Empty Space")
enum StructureId
{
    // the houses of the players 1..4 (Building ID list of the user)
    STRUCTURE_PLAYER_1_HOUSE = 0x00,
    STRUCTURE_PLAYER_2_HOUSE = 0x01,
    STRUCTURE_PLAYER_3_HOUSE = 0x02,
    STRUCTURE_PLAYER_4_HOUSE = 0x03,
    STRUCTURE_VILLAGER_1_HOUSE = 0x08,
    STRUCTURE_VILLAGER_2_HOUSE = 0x09,
    STRUCTURE_VILLAGER_3_HOUSE = 0x0A,
    STRUCTURE_VILLAGER_4_HOUSE = 0x0B,
    STRUCTURE_VILLAGER_5_HOUSE = 0x0C,
    STRUCTURE_VILLAGER_6_HOUSE = 0x0D,
    STRUCTURE_VILLAGER_7_HOUSE = 0x0E,
    STRUCTURE_VILLAGER_8_HOUSE = 0x0F,
    STRUCTURE_VILLAGER_9_HOUSE = 0x10,
    STRUCTURE_VILLAGER_10_HOUSE = 0x11,
    // the 48 structures of the sections of the Happy Home Showcase (not in the building ID list; the fixed tables of
    // ExhibitionEastBook 0x12..0x21, ExhibitionWestBook 0x22..0x31, ExhibitionNorthBook 0x32..0x41)
    STRUCTURE_EXHIBITION_EAST_FIRST = 0x12,
    STRUCTURE_EXHIBITION_WEST_FIRST = 0x22,
    STRUCTURE_EXHIBITION_NORTH_FIRST = 0x32,
    // the huts of the island tours (the structures of the stages Island_Hut0..9 = stage - 63; "Invalid Villager House"
    // in the Building ID list; the Fossil Finder's Tour and the Scavenger Tour use them)
    STRUCTURE_TOUR_HUT_0 = 0x42,
    STRUCTURE_TOUR_HUT_1 = 0x43,
    STRUCTURE_TOUR_HUT_2 = 0x44,
    STRUCTURE_TOUR_HUT_3 = 0x45,
    STRUCTURE_TOUR_HUT_4 = 0x46,
    STRUCTURE_TOUR_HUT_5 = 0x47,
    STRUCTURE_TOUR_HUT_6 = 0x48,
    STRUCTURE_TOUR_HUT_7 = 0x49,
    STRUCTURE_TOUR_HUT_8 = 0x4A,
    STRUCTURE_TOUR_HUT_9 = 0x4B,
    STRUCTURE_POLICE_STATION_MODERN = 0x4C,
    STRUCTURE_POLICE_STATION_CLASSIC = 0x4D,
    STRUCTURE_CAFE = 0x4E,
    STRUCTURE_RESET_CENTER = 0x4F,
    STRUCTURE_TOWN_HALL_CLASSIC = 0x50,
    STRUCTURE_TOWN_HALL_ZEN = 0x51,
    STRUCTURE_TOWN_HALL_FAIRY_TALE = 0x52,
    STRUCTURE_TOWN_HALL_MODERN = 0x53,
    STRUCTURE_STATION_CLASSIC = 0x54,
    STRUCTURE_STATION_ZEN = 0x55,
    STRUCTURE_STATION_FAIRY_TALE = 0x56,
    STRUCTURE_STATION_MODERN = 0x57,
    STRUCTURE_RECYCLE_SHOP = 0x58,
    STRUCTURE_TOWN_PLAZA = 0x59,
    STRUCTURE_RAILROAD_CROSSING_ARMS = 0x5A,
    STRUCTURE_ISLAND_STORAGE_BIN = 0x5C,
    STRUCTURE_KAPPNS_BOAT = 0x5D,
    STRUCTURE_KATRINAS_TENT = 0x5E,
    STRUCTURE_CAMPERS_TENT = 0x5F,
    STRUCTURE_REDDS_TENT = 0x60,
    STRUCTURE_CHIPS_TENT = 0x61,
    STRUCTURE_NATS_TENT = 0x62,
    STRUCTURE_FRANKLINS_TABLE = 0x63,
    STRUCTURE_PAVES_DANCE_STAGE = 0x64,
    STRUCTURE_COUNTDOWN_BOARD = 0x65,
    STRUCTURE_REDDS_STAND = 0x66,
    STRUCTURE_DREAM_WORLD_BED = 0x67,
    STRUCTURE_DOCK = 0x68,
    STRUCTURE_ISLAND_HUT = 0x69,
    STRUCTURE_LLOID = 0x6A,
    STRUCTURE_CAMPING_CAR_1 = 0x7F,
    STRUCTURE_CAMPING_CAR_2 = 0x80,
    STRUCTURE_FORTUNE_SHOP = 0x81,
    STRUCTURE_DREAM_SUITE = 0x82,
    STRUCTURE_CLUB_LOL = 0x83,
    STRUCTURE_MUSEUM = 0x84,
    STRUCTURE_NOOKLING_STORES = 0x85,
    STRUCTURE_GARDENING_STORE = 0x86,
    STRUCTURE_KICKS = 0x87,
    STRUCTURE_SHAMPOODLE = 0x88,
    STRUCTURE_ABLE_SISTERS_MABEL_SABLE = 0x89,
    STRUCTURE_ABLE_SISTERS_LABELLE = 0x8A,
    STRUCTURE_NOOKS_HOMES = 0x8B,
    STRUCTURE_POST_OFFICE = 0x8C,
    STRUCTURE_PHOTO_BOOTH = 0x8D,
    STRUCTURE_MAIN_STREET_LAMP = 0x8E,
    // the 24 bridges 0x90..0xA7: six designs (cobblestone, suspension, brick, modern, zen, fairy-tale) with the
    // directions N-S, SW-NE, NW-SE, W-E each
    STRUCTURE_BRIDGE_FIRST = 0x90,
    STRUCTURE_COBBLESTONE_BRIDGE_N_S = 0x90,
    STRUCTURE_COBBLESTONE_BRIDGE_SW_NE = 0x91,
    STRUCTURE_COBBLESTONE_BRIDGE_NW_SE = 0x92,
    STRUCTURE_COBBLESTONE_BRIDGE_W_E = 0x93,
    STRUCTURE_BRIDGE_LAST = 0xA7,
    STRUCTURE_CAMPSITE = 0xC6,
    STRUCTURE_PICNIC_BLANKET = 0xC7,
    STRUCTURE_HAMMOCK = 0xC8,
    STRUCTURE_FIRE_PIT = 0xC9,
    STRUCTURE_WATER_PUMP = 0xD2,
    STRUCTURE_BUS_STOP = 0xD9,
    STRUCTURE_CUSTOM_DESIGN_SIGN = 0xDC,
    STRUCTURE_FACE_CUTOUT_STANDEE = 0xDD,
    STRUCTURE_ILLUMINATED_TREE = 0xE7,
    STRUCTURE_WINDMILL = 0xEE,
    STRUCTURE_LIGHTHOUSE = 0xEF,
    STRUCTURE_TOWER = 0xF0,
    STRUCTURE_FLOWER_CLOCK = 0xF9,
    STRUCTURE_CAMPGROUND_FENCE_LOCK_1 = 0xFA,
    STRUCTURE_CAMPGROUND_FENCE_LOCK_2 = 0xFB,
    STRUCTURE_EMPTY_SPACE = 0xFC,
};
bool IsStructurePlaced(u8 structure); // 0x0030940C
// the position in front of the structure; false if it is not on the field
bool GetStructurePosition(nn::math::VEC3_* pPosition, u8 structure); // 0x003071EC
// the stage a structure stands on (table 0x88C852: stage::NAME_VILLAGE for the houses; NAME_NONE for 252 or more)
stage::Name GetStageOfStructure(u8 structure); // 0x005CAE68
// the stage inside a structure (table 0x88C754: the first room of a house, e.g. NAME_PLAYER_HOUSE_0_1F for the house of
// player 1; NAME_NONE for none and for 252 or more)
stage::Name GetInsideStageOfStructure(u8 structure); // 0x005CADF8 (name is ours)
// the number of the name of a structure / of a public works project in STR_Fobj_name (-1: none)
s32 GetStructureNameNumber(u8 structure); // 0x005CAE80 (name is ours)
s32 GetPublicWorkNameNumber(u8 publicWork); // 0x005CAE98 (name is ours)
// the structure is a bridge (its category in the table 0x88CD40 is 15: exactly STRUCTURE_BRIDGE_FIRST..LAST)
bool IsBridgeStructure(u32 structure); // 0x006CD484 (name is ours)
// the structures with variants: 0x50..0x53 the town hall, 0x54..0x57 the train station (classic, zen, fairy-tale, modern)
bool IsTownHallStructure(u8 structure); // 0x006CD4A8
bool IsStationStructure(u8 structure); // 0x006CD4CC
// (name is ours) an empty function behind IsStationStructure (no reference)
void Func6CD4F0(); // 0x006CD4F0
u8 GetTownHallStructure(); // 0x006CC580
// out to the town in front of the town hall / to Main Street in front of the post office (names are ours)
void TransitionToTownHall(); // 0x00695138
void TransitionToPostOffice(); // 0x006951F4
u8 GetStationStructure(); // 0x006CC734
bool IsPlayerHouseStructure(u8 structure); // 0x006CB82C
// the structure is the house of the player in the town slot (table 0x88F4DC: 0..3; name is ours)
bool IsPlayerHouseStructureOf(u8 structure, u32 townSlot); // 0x006CB854
// the structure is a villager house (table 0x88F4F4: STRUCTURE_VILLAGER_1_HOUSE..10; name is ours)
bool IsVillagerHouseStructure(u8 structure); // 0x006CB77C
// a villager house whose villager exists and has Func11B244 (name after the address)
bool Func6CCABC(u8 structure); // 0x006CCABC
// the model name of the Nookling General Stores on Main Street ("shop" .. "depart")
const char* GetShopName(); // 0x006DD8A0
// the name of the building of Shampoodle ("cut" or the renovation "rebuilding_01"; in the file of BsStrcMgr)
const char* GetShampoodleName(); // 0x006DE304
// the names of the buildings of Leif ("garden" ..) and Kicks ("shoeshop" ..) by their states (in the file of BsStrcMgr)
const char* GetLeifName(); // 0x006DDDE4
const char* GetKicksName(); // 0x006DDE48
// the suffix of the region of the town for file names ("_JP", "_US_ENG" .. "_KR"; in the file of BsStrcMgr)
const char* GetRegionSuffix(); // 0x006DD41C

// the world position of a unit
void UnitToWorld(nn::math::VEC3_* pPosition, s32 unitX, s32 unitZ); // 0x006A69E4

// the type of a tour of the island (TransitionFromTourHut: the huts lead back to Island_FossilDig for 9 and to
// Island_BorrowingRace for 11)
isfactory::TourType GetTourType(s8 tour); // 0x006C4DD0
// whether the current stage is a tour or a hut of the island
bool IsTourStage(); // 0x006E167C
bool IsHutOfFossilTour(stage::Name name); // 0x004E750C
// whether no one else is in the room of the current stage
bool IsAloneInRoom(); // 0x006E0960

