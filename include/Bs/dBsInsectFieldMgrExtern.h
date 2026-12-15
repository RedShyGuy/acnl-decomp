#pragma once

#include "decomp.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Item/item_InsectId.h"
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
// MakeInsectItem(item::INSECT_ID_FLEA, 0) (it falls into it; name is ours)
SvFgName MakeFleaItem(); // 0x007021D8

// the places of new insects: a position and rotation for the insect id; false: none
extern bool (*const g_InsectPlaceFuncs[item::INSECT_ID_NUM])(nn::math::VEC3* position, math::Angle16Vec3* rotation,
                                                             u8 id);
// the places of insects from the net states (the position is already set)
extern bool (*const g_InsectNetPlaceFuncs[item::INSECT_ID_NUM])(nn::math::VEC3* position,
                                                                math::Angle16Vec3* rotation, u8 id);

// a unit near the player with food for the ants (isAntFood) and, with isFlyFood, one for the flies (hasFly); false: no
// food for the ants
bool Func1F4C90(s32* antUnit, s32* flyUnit, bool* hasFly, bool (*isAntFood)(const SvFgName* item),
                bool (*isFlyFood)(const SvFgName* item), u8 antId, u8 flyId); // 0x001F4C90
// an insect of the id is at the unit (x, z) (meaning of flag unknown)
bool Func1F4F58(const s32* unit, u8 id, bool flag); // 0x001F4F58
// (Thumb table functions of the game, meanings unknown)
bool Func114C98(); // 0x00114C98 (Thumb)
bool Func114D08(); // 0x00114D08 (Thumb)

// (flags of the game, owners unknown) the insects go away while one is set: 0x951154 stops all, 0x951153 (and
// 0x951155) the mosquitos, tarantulas and scorpions
extern bool g_Byte0x951153;
extern bool g_Byte0x951154;
