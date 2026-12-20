#pragma once

#include "decomp.h"
#include "Item/item_FishId.h"
#include "Other/dMuseumRoomList.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"

// Game functions and data that BsFishFieldMgr uses but that are not decompiled yet (names are ours, FuncXXXXXX while
// their purpose is unknown).

namespace nn {
namespace fnd {
struct DateTimeParameters;
} // namespace fnd
} // namespace nn

class AcFsFdShadow;
namespace g3d {
class Model;
} // namespace g3d
class SvFgName;
enum ProcName : u16;

// the shadow of a fish in the water (FishParam::shadowSize; names after the shadow sizes of the wikis; the sea creatures
// use 0..4 for their shadows when diving)
enum FishShadowSize : u8
{
    FISH_SHADOW_TINY = 0,
    FISH_SHADOW_SMALL = 1,
    FISH_SHADOW_MEDIUM = 2,
    FISH_SHADOW_LARGE = 3,
    FISH_SHADOW_VERY_LARGE = 4,
    FISH_SHADOW_HUGE = 5,
    FISH_SHADOW_NARROW = 6, // the eels
    FISH_SHADOW_FIN = 7,    // the sharks and the ocean sunfish
};

// the parameters of a fish or sea creature (76 bytes, the table of the fish actors)
struct FishParam
{
    u32 _unk00;
    const char* name;      // 0x04 the internal name ("Tanago")
    const char* nameJp;    // 0x08 the Japanese name (Shift-JIS)
    const char* modelPath; // 0x0C "Fish/fsh_<name>.bcres"
    u8 _unk10[0x18 - 0x10];
    u8 category;      // 0x18 < 5: a river fish, < 8: a sea fish (BsFishFieldMgr counts them); 6: (sea) only in rain
    u8 shadowSize;    // 0x19 FishShadowSize
    u8 shadowResource; // 0x1A the shadow resource of BsFishFieldMgr (0/1; AcFishFieldBase::LoadFile)
    u8 _unk1B;
    s32 hookLevel;    // 0x1C 1..5 the rod range and angle in which the fish takes a float (AcFishFieldBase::s_RodParams)
    s32 biteLevel;    // 0x20 0..4 the frames of the bite (AcFishFieldBase::s_RodParams)
    u8 _unk24[0x30 - 0x24];
    f32 releaseScale; // 0x30 the scale of the model when it is let go (AcObjectShow::ReleaseFish)
    s32 moveType;     // 0x34 the movement of a sea creature (2: a dash with a fading speed, else a steady swim)
    f32 speed;        // 0x38 of a sea creature
    f32 maxSpeed;     // 0x3C of a sea creature (the dash: its length in seconds)
    s32 seconds;      // 0x40 of a sea creature: how long it stays once the player came near
    u8 _unk44[0x4C - 0x44];
};
ASSERT_SIZE(FishParam, 0x4C);
extern const FishParam g_FishParams[item::FISH_ID_NUM];

// the process of each fish (108 entries, the last for FISH_ID_INVALID; set by the static initializer 0x786770 of the game)
extern ProcName g_FishProcNames[item::FISH_ID_NUM + 1];

// an entry of a spawn table of the fish / sea creatures: the cumulative chance in percent (the last entry has 100)
struct FishSpawnEntry
{
    u8 id;       // 0x0 item::FishID
    u16 percent; // 0x2
};
// the spawn table of the river (else the sea) fish at the date
const FishSpawnEntry* Func6166A4(bool isRiver, const nn::fnd::DateTimeParameters& date); // 0x006166A4
// the spawn table of the sea creatures at the date
const FishSpawnEntry* Func616B30(const nn::fnd::DateTimeParameters& date); // 0x00616B30
// (not decompiled yet; the fish counterpart of MakeFrequentInsectItem) a fish of the three largest shares of the spawn
// table of the river or the sea (half each) at the current date, at random
SvFgName MakeFrequentFishItem(); // 0x00616C98
// the three ids of a spawn table into list (meaning unknown)
void Func6171B4(u8* list, const FishSpawnEntry* table); // 0x006171B4
// a value of the date (compared with the ids of BsFishFieldMgr::m_RiverSeason etc.; meaning unknown)
u8 Func61640C(const nn::fnd::DateTimeParameters* date); // 0x0061640C
// the item of the fish id
SvFgName Func616DB8(u8 id, s32 value); // 0x00616DB8
// the list of the fish rooms of a part of the museum (index 3 or more: part 0; the table 0x00953890; name is ours)
const MuseumRoomList* GetFishMuseumRoomList(u32 index); // 0x0061709C
// value limited to [-limit, limit]; true if it was inside already (name is ours)
bool ClampAngle(s16* value, s16 limit); // 0x00617948
// a random size of a new fish of the id (its item unique; from FishParam +0x24 and +0x28) / the scale of a size for its
// sound (0.7..1.3; names are ours)
u16 MakeFishSize(u8 id); // 0x00616964
f32 GetFishSizeScale(u16 size, u8 id); // 0x00616604

// the place of a new fish: a position and rotation for the fish id (isRiver: in the river, else in the sea); false: none
typedef bool FishPlaceFunc(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id, bool isRiver);
// the place of a fish from the net states (the position is already set; like InsectNetPlaceFunc)
typedef void FishNetPlaceFunc(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id);
// the place of a fish in the museum (the functions of the AcFsMu classes; false: none)
typedef bool FishMuseumPlaceFunc(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id);
// (by item::FishId, the last entry for FISH_ID_INVALID; dFishPlaceTables.cpp) the places of new fish of the field
extern FishPlaceFunc* const g_FishPlaceFuncs[item::FISH_ID_NUM + 1];
// the places of fish from the net states
extern FishNetPlaceFunc* const g_FishPlaceFuncs2[item::FISH_ID_NUM + 1];
// the places of the fish in the museum (the functions of the AcFsMu classes in ModuleMusFish; only the module reads it)
extern FishMuseumPlaceFunc* const g_FishMuseumPlaceFuncs[item::FISH_ID_NUM + 1];

// (for each fish of the player)
// the alpha of a model
void Func2FD6A8(g3d::Model* model, u8 alpha); // 0x002FD6A8
// the position is near a water fall of BsBgSeMgr (closer than 4 units in x and z to the nearest one; false without the
// manager; name is ours)
bool IsNearWaterFall(const nn::math::VEC3* position); // 0x006F92D4
// the bounds of the field
void Func6F97EC(nn::math::VEC3* min, nn::math::VEC3* max); // 0x006F97EC

