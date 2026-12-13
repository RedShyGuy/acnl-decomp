#pragma once

#include "decomp.h"
#include "Item/item_FishId.h"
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

// the parameters of a fish or sea creature (76 bytes, the table of the fish actors)
struct FishParam
{
    u8 _unk00[0x18];
    u8 category;      // 0x18 < 5: a river fish, < 8: a sea fish (BsFishFieldMgr counts them); 6: (sea) only in rain
    u8 _unk19[0x34 - 0x19];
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
// the three ids of a spawn table into list (meaning unknown)
void Func6171B4(u8* list, const FishSpawnEntry* table); // 0x006171B4
// a value of the date (compared with the ids of BsFishFieldMgr::m_RiverSeason etc.; meaning unknown)
u8 Func61640C(const nn::fnd::DateTimeParameters* date); // 0x0061640C
// the item of the fish id
SvFgName Func616DB8(u8 id, s32 value); // 0x00616DB8

// the places of new fish: a position and rotation for the fish id (isRiver: in the river, else in the sea); false: none
extern bool (*const g_FishPlaceFuncs[item::FISH_ID_NUM])(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id,
                                                        bool isRiver);
// the places of fish from the net states (the position is already set)
extern bool (*const g_FishPlaceFuncs2[item::FISH_ID_NUM])(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id);

// the argument of the process of a fish
u32 Func1F491C(u8 id, u8 serial, u8 index, s32 value3, s32 value4); // 0x001F491C
// a unit of the field (blockX, blockZ, unitX, unitZ) that isUnit accepts (tries tries times); false: none
bool Func1F493C(s32* unit, bool (*isUnit)(const s32* unit), u8 id, s32 tries); // 0x001F493C
// a kind of the fish id and its scale
u8 Func1E9678(u8 id); // 0x001E9678
f32 Func27DEF8(u8 kind); // 0x0027DEF8
// (for each fish of the player)
void Func1EAAFC(AcFsFdShadow* fish, u8 player); // 0x001EAAFC
// the alpha of a model
void Func2FD6A8(g3d::Model* model, u8 alpha); // 0x002FD6A8
// the position of the player (position may be NULL); false: no such player
bool Func5C1760(nn::math::VEC3* position, u8 player); // 0x005C1760
// the model of the player (AcPlayer + 0x1B4; NULL: no actor)
class HumanModel* Func5C1A2C(u8 player); // 0x005C1A2C
// the position and the angle of the player; false: none
bool Func5C87AC(nn::math::VEC3* position, math::Angle16* angle, u8 player, bool flag); // 0x005C87AC
// a speed of the game (the constant of Func651E54/Func651E90 times 4.0; the fish manager discards it)
f32 Func6508A0(); // 0x006508A0
// the bounds of the field
void Func6F97EC(nn::math::VEC3* min, nn::math::VEC3* max); // 0x006F97EC

// the area in front of the player in which a sea creature starts its time (0 in .data, never written)
extern f32 g_WaterItemStartMinZ;
extern f32 g_WaterItemStartMaxZ;
extern f32 g_WaterItemStartMaxX;

namespace fgobj {
// the size of a unit of the field
extern const f32 s_AreaUnitSizeX;
extern const f32 s_AreaUnitSizeZ;
} // namespace fgobj
