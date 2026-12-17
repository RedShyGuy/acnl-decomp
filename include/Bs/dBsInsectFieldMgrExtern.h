#pragma once

#include "decomp.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Insect/dInsect.h"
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

// the three ids of the spawn table of today into list (meaning unknown)
void Func702450(u8* list); // 0x00702450
// (an item with id up to 253 whose fg parameters have kind 4, 6, 8 or 25 and a value of at least 4 at byte 13;
// meaning unknown)
bool Func76A8D8(const SvFgName* item); // 0x0076A8D8
// the insect enters the collision world of the insects for this frame (BsObjCheckMgr; at most 20; name is ours)
void EnterInsectCollision(const nn::math::VEC3* center, AcInsectFieldBase* insect, f32 radius); // 0x006C9F30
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
