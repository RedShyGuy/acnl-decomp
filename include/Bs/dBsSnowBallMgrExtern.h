#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"

class Actor;
class Field;
struct SvFgNameSet;
struct SvPlayer;
struct SvTime;

namespace nn {
namespace fnd {
struct DateTimeParameters;
} // namespace fnd
} // namespace nn

// The functions of AcSnowBall (ModuleWinter) that BsSnowBallMgr calls through the import thunks of static.crs (names are
// ours). Func14FE98 is for a snowman: if the actor is the one of its index, the snowman gets bit 0 of topSnowBallSize
// cleared, its item is removed and the actor goes away. Func14FEA0 clears bit 0 of the flags +0x5AD of the actor (the
// meanings of the two flags are unknown).
void Func14FE98(Actor* snowBall); // 0x0014FE98 (ModuleWinter +0x00358C)
void Func14FEA0(Actor* snowBall, bool flag1, bool flag2); // 0x0014FEA0 (ModuleWinter +0x009840)
// the player at position, facing angleY with speed, presses the stick (inputAngle, inputMagnitude) against the snowball:
// if it is close and in front of the player, the ball gets a push along the input direction and position, angleY and
// speed of the player are set to follow it (true); false if the ball is not rolled (name is ours)
bool RollSnowBallByPlayer(Actor* snowBall, nn::math::VEC3* position, math::Angle16* angleY, f32* speed,
                          math::Angle16 inputAngle, f32 inputMagnitude); // 0x0014FD70 (ModuleWinter +0x009FC0)
// (the handler of netgame::PACKET_UNKNOWN_128, before it sets flags5AD bit 2 and unknown444 of a snowman)
void Func14FD60(Actor* snowBall); // 0x0014FD60 (ModuleWinter +0x003634)

// the flags of AcSnowBall that BsSnowBallMgr sets (the class is not in the main program)
struct SnowBallFields
{
    u8 _unk000[0x444];
    u32 unknown444; // 0x444 (a snowman: the value of netgame::PACKET_UNKNOWN_128)
    u8 _unk448[0x165];
    u8 flags5AD; // 0x5AD bit 2: (a snowman) netgame::PACKET_UNKNOWN_128 was received
    u8 _unk5AE;
    u8 flags5AF; // 0x5AF bit 4: a preview of something built covers it (BsSnowBallMgr::OnPreview)
};

// the unit test of the places of the snowballs (BkUnitSearchCandCb; arg: a SnowBallPlaceArg*; names are ours): the
// unit is not below the reference height (Func6FA0C4), FdInfo::IsAttribute02_03_04_A2_A5_F8 does not hold, the table
// 95EA3D of the current stage's field has 2 there and its item is empty (in the second round also not
// SvFgName::Func2FE8D8); with checksNextUnits the two units after it in z must not have the attribute and not hold a
// grown tree, palm or cedar either
struct SnowBallPlaceArg
{
    u8 checksNextUnits; // 1
    u8 isFirstRound;    // 1 in the first round over the blocks, 0 in the second
};
bool IsSnowBallPlace(s32 blockX, s32 blockZ, s32 unitX, s32 unitZ, u32 arg); // 0x001745CC

// (game code, not decompiled yet; names are ours)
// the item at the unit x, z of the field is removed (the empty item placed; meanings of the details unknown)
void Func6FC05C(s32 x, s32 z, Field* field); // 0x006FC05C
// an object of a table of four (0x00AB8DE4) and a test of the unit x, z of it (a byte map of 112 x 96 units, 255: no)
struct Unknown2405CC;
Unknown2405CC* Func2405CC(u32 index); // 0x002405CC
bool Func721370(const Unknown2405CC* map, s32 x, s32 z); // 0x00721370
// comparisons of a time of the save data with the current date / a date (BsSnowBallMgr: the age of a snowman, 4 and more
// melts it; the snowballs are not placed when a snowman fails the test with the current date)
u32 Func75A338(const SvTime* time); // 0x0075A338
bool Func303844(const SvTime* time, const nn::fnd::DateTimeParameters* date); // 0x00303844
