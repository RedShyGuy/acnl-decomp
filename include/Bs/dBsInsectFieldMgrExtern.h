#pragma once

#include "decomp.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Item/item_InsectId.h"
#include "Other/dMuseumRoomList.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"

// Game functions and data that BsInsectFieldMgr uses but that are not decompiled yet (names are ours, FuncXXXXXX while
// their purpose is unknown).

namespace nn {
namespace fnd {
struct DateTimeParameters;
} // namespace fnd
} // namespace nn

class Actor;
class SvFgName;
enum ProcName : u16;

// the parameters of the insects (the table of the insect actors)
extern const BsInsectFieldMgr::InsectParam g_InsectParams[item::INSECT_ID_NUM];

// the process of each insect (set by a static initializer of the game code)
extern ProcName g_InsectProcNames[item::INSECT_ID_NUM];

// the spawn table of the insects at the date
const BsInsectFieldMgr::SpawnEntry* Func701AA8(const nn::fnd::DateTimeParameters* date); // 0x00701AA8
// a value of the date (compared with BsInsectFieldMgr::m_DreamListSeason; meaning unknown)
u8 Func7014C4(const nn::fnd::DateTimeParameters* date); // 0x007014C4
// the three ids of the spawn table of today into list (meaning unknown)
void Func702450(u8* list); // 0x00702450
// the item of insect with the unique value (0: a random size after the insect table 0x869890) (name is ours)
SvFgName MakeInsectItem(u8 insect, u16 unique); // 0x007021E4
// the list of the insect rooms of a part of the museum (index 3 or more: part 0; the table 0x0095422C; name is ours)
const MuseumRoomList* GetInsectMuseumRoomList(u32 index); // 0x007022F8
// a random size (SvFgName unique value) of the insect (name is ours)
u16 MakeRandomInsectSize(u8 insect); // 0x00701CA0
// the scale of the insect of that size (0.7 .. 1.3; name is ours)
f32 GetInsectSizeScale(u16 size, u8 insect); // 0x007010A8
// (an item with id up to 253 whose fg parameters have kind 4, 6, 8 or 25 and a value of at least 4 at byte 13;
// meaning unknown)
bool Func76A8D8(const SvFgName* item); // 0x0076A8D8
// the insect enters the collision world of the insects for this frame (BsObjCheckMgr; at most 20; name is ours)
void EnterInsectCollision(const nn::math::VEC3* center, AcInsectFieldBase* insect, f32 radius); // 0x006C9F30
// MakeInsectItem(item::INSECT_ID_FLEA, 0) (it falls into it; name is ours)
SvFgName MakeFleaItem(); // 0x007021D8
// an insect can fly over the unit at height: inside the field, no wall/water part (0x6C90B0, the attributes of
// FdInfo::IsAttribute02_03_04_A2_A5_F8), the ground not above height, no waterfall, no grown tree
bool Func70163C(s32 x, s32 z, f32 height); // 0x0070163C
// an insect can swim at the unit at height: inside the field, no wall part (0x6C90B0, the attributes of
// FdInfo::IsAttribute02_03_04_A2_A5_F8), the ground not above height, FdInfo::IsAttributeIn89167A or IsAttribute10,
// no part of FdInfo::HasPartIn891697, not near a waterfall (the test of AcInsectFieldSwim)
bool Func701724(s32 x, s32 z, f32 height); // 0x00701724
// the unit test of AcIsFdLeaf and AcIsFdScorpion (also used by the tests of PillBug/MoleCricket/TigerBeetle): a free
// ground unit (0x70182C: inside the field, no wall part 0x6C90B0, not IsAttribute02_03_04_A2_A5_F8, no grown tree, bush,
// SvFgName::Func769DE0, field object of kind 10 or NAME_HOLE), off the units of FdInfo::HasPartIn891697 not more than 8
// above height; one of Func3000F0, a unit at x - 1 / x + 1 that is not IsAttribute02_03_04_A2_A5_F8, or
// FdInfo::HasPart95E93E; no FdInfo::IsStoneF9, and the unit height plus FdInfo::UNIT_WORLD_SIZE_ZF not below height
bool Func702088(s32 x, s32 z, f32 height); // 0x00702088
// the scared unit test of AcIsFdLocust: a free ground unit (0x70182C), off the units of FdInfo::HasPartIn891697 not
// more than 16 above height; then Func3000F0, a unit at x - 1 / x + 1 that is not IsAttribute02_03_04_A2_A5_F8 or
// FdInfo::HasPart95E93E
bool Func701DA8(s32 x, s32 z, f32 height); // 0x00701DA8
// the unit test of AcIsFdLocust: a free ground unit (0x70182C), off the units of FdInfo::HasPartIn891697 not more than
// FdInfo::UNIT_WORLD_SIZE_HALF_ZF above height, FdInfo::HasEqualHeights at the center of the unit, no
// FdInfo::HasPart95E93E; then Func3000F0 or a unit at x - 1 / x + 1 that is not IsAttribute02_03_04_A2_A5_F8, and the
// unit height plus FdInfo::UNIT_WORLD_SIZE_ZF not below height
bool Func701EB0(s32 x, s32 z, f32 height); // 0x00701EB0
// walks the units on the line from from to *to with test and moves *to to where it stops (60: no field; the bits of the
// result are not analysed yet, AcInsectFieldFlyPursue tests & 3)
u32 Func701144(nn::math::VEC3* to, const nn::math::VEC3* from, bool (*test)(s32 x, s32 z, f32 height)); // 0x00701144

// the place of a new insect: a position and rotation for the insect id; false: none
typedef bool InsectPlaceFunc(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id);
// the place of an insect from the net states (the position x / z is already set)
typedef void InsectNetPlaceFunc(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id);
// (by item::InsectId, the last entry for INSECT_ID_INVALID; dInsectPlaceTables.cpp) the places of new insects of the
// field (the functions of the AcIsFd classes in ModuleOutdoor)
extern InsectPlaceFunc* const g_InsectPlaceFuncs[item::INSECT_ID_NUM + 1];
// the places of insects from the net states
extern InsectNetPlaceFunc* const g_InsectNetPlaceFuncs[item::INSECT_ID_NUM + 1];
// the places of the insects in the museum (the functions of the AcIsMu classes in ModuleMusIns; only the module reads it)
extern InsectPlaceFunc* const g_InsectMuseumPlaceFuncs[item::INSECT_ID_NUM + 1];

// (Thumb table functions of the game, meanings unknown)
bool Func114C98(); // 0x00114C98 (Thumb)
bool Func114D08(); // 0x00114D08 (Thumb)

// (flags of the game, owners unknown) the insects go away while one is set: 0x951154 stops all, 0x951153 (and
// 0x951155) the mosquitos, tarantulas and scorpions
extern bool g_Byte0x951153;
extern bool g_Byte0x951154;
