#pragma once

#include "decomp.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Insect/dInsectData.h"
#include "Item/item_InsectId.h"
#include "Other/dMuseumRoomList.h"
#include "field/dNeighborUnits.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"

// The functions of the insects (src/Insect/dInsect.cpp; all names are ours): their items, sizes and spawn tables, the
// Bug-Off, the encyclopedia and the unit tests of the insect actors on the field.

namespace nn {
namespace fnd {
struct DateTimeParameters;
} // namespace fnd
} // namespace nn

class SvFgName;

// the results of TraceUnitLine: the bits of a blocked first step tell its direction
enum UnitLineResult
{
    UNIT_LINE_REACHED = 1 << 0,          // all units up to the target pass
    UNIT_LINE_STOPPED = 1 << 1,          // the target is moved to where the line leaves the last passing unit
    UNIT_LINE_BLOCKED_Z_MINUS = 1 << 2,  // the first step is blocked (towards -z, +z, -x, +x)
    UNIT_LINE_BLOCKED_Z_PLUS = 1 << 3,
    UNIT_LINE_BLOCKED_X_MINUS = 1 << 4,
    UNIT_LINE_BLOCKED_X_PLUS = 1 << 5,
    UNIT_LINE_MOVED = UNIT_LINE_REACHED | UNIT_LINE_STOPPED,
    // all blocked bits (also the result without a field)
    UNIT_LINE_BLOCKED = UNIT_LINE_BLOCKED_Z_MINUS | UNIT_LINE_BLOCKED_Z_PLUS | UNIT_LINE_BLOCKED_X_MINUS |
                        UNIT_LINE_BLOCKED_X_PLUS,
};

// the period of the day of the date (the spawn tables)
u8 GetInsectPeriod(const nn::fnd::DateTimeParameters* date); // 0x007014C4
// the spawn table of the insects at the date: the island, the insect tour (by its kind) or the town (by the month)
const BsInsectFieldMgr::SpawnEntry* GetInsectSpawnTable(const nn::fnd::DateTimeParameters* date); // 0x00701AA8

// the insect id of an item (item::ToInsectFishID)
u8 GetInsectId(const SvFgName& item); // 0x0070162C
// the item of the insect with the unique value (0: a random size); an invalid insect makes the first insect
SvFgName MakeInsectItem(u8 insect, u16 unique); // 0x007021E4
// MakeInsectItem(item::INSECT_ID_FLEA, 0) (it falls into it)
SvFgName MakeFleaItem(); // 0x007021D8
// the item kind (item::Kind, as a word) and the index within it of the insect id (the kinds of MakeInsectItem; an invalid
// insect: the first insect)
void GetInsectItemKind(s32* index, s32* kind, s32 insect); // 0x00702540
// the three insects of the spawn table of the current date with the largest shares (ascending by share; a table with
// fewer insects leaves insect id 0 in the first places)
void GetFrequentInsects(u8* insects); // 0x00702450
// the item of one of the three insects of GetFrequentInsects, chosen at random, with a random size
SvFgName MakeFrequentInsectItem(); // 0x00702348
// a random size (SvFgName unique value) of the insect: normally distributed around its size, kept within three
// deviations
u16 MakeRandomInsectSize(u8 insect); // 0x00701CA0
// the scale of the model of the insect of that size (1 at its mean size, 0.7 .. 1.3)
f32 GetInsectSizeScale(u16 size, u8 insect); // 0x007010A8
// the item belongs to the group 1..13 of the insects of the tours (TourData::Func76F828)
bool IsInsectOfTourGroup(const SvFgName* item, u32 group); // 0x00702014
// the list of the insect rooms of a part of the museum (index 3 or more: part 0)
const MuseumRoomList* GetInsectMuseumRoomList(u32 index); // 0x007022F8

// the rank 0..5 of the contest points of the caught insect (steps of 20; ModuleFsInsAward), its points and the scale of
// its size; an item that is not an insect: 0 and nothing is written
u32 GetInsectContestRank(u8* points, f32* sizeScale, const SvFgName* item); // 0x00701008
// the insect of a villager in the Bug-Off: a random insect of the spawn table of the date that the contest may choose
// with points of the rank (rank 0..5), else the one with the fewest points; its points and the scale of its size
void ChooseContestInsect(SvFgName* item, u8* points, f32* sizeScale, u32 rank,
                         const nn::fnd::DateTimeParameters* date); // 0x00701518

// the texts of the season and the time of the insect in the encyclopedia (indices into SYS_Referencebook); false if the
// item is not an insect
bool GetInsectBookTexts(s32* season, s32* time, const SvFgName* item); // 0x00701C48
// the record size of the insect of the current player (0: not caught yet or not an insect)
u32 GetCaughtInsectSize(const SvFgName* item); // 0x00701D38

// walks the units on the line from from to *to while test passes at the height of from; moves *to to where the line
// leaves the last passing unit (UnitLineResult; no field: UNIT_LINE_BLOCKED)
u32 TraceUnitLine(nn::math::VEC3* to, const nn::math::VEC3* from, NeighborUnitTest test); // 0x00701144
// the line of distance from from in the direction angle does not reach its end with test (ModuleOutdoor)
bool IsLineBlocked(const nn::math::VEC3* from, math::Angle16 angle, f32 distance,
                   NeighborUnitTest test); // 0x007019DC
// a field object that passes test at one of the nine units around center: the center of its unit and (id) its item id
// (ModuleOutdoor)
bool FindFgAround(nn::math::VEC3* position, u32* id, const nn::math::VEC3* center,
                  bool (*test)(const SvFgName* fg)); // 0x0070190C
// the position is beyond the depth of the camera (camera::IsBeyondDepthRotated with 8; false without a camera;
// ModuleOutdoor)
bool IsInsectBeyondCamera(const nn::math::VEC3* position); // 0x00701A70

// an insect can fly over the unit at height: inside the field, no wall part (FdInfo::IsNorthPart0F,
// FdInfo::IsAttribute02_03_04_A2_A5_F8), the ground not above height, not near a waterfall, no grown tree
bool IsInsectFlyUnit(s32 x, s32 z, f32 height); // 0x0070163C
// an insect can swim at the unit at height: inside the field, no wall part, the ground not above height,
// FdInfo::IsAttributeIn89167A or IsAttribute10, no part of FdInfo::HasPartIn891697, not near a waterfall
// (AcInsectFieldSwim)
bool IsInsectSwimUnit(s32 x, s32 z, f32 height); // 0x00701724
// a free ground unit: inside the field, no wall part, a field object that is no grown tree, bush,
// SvFgName::Func769DE0, of fg kind 10 or NAME_HOLE
bool IsInsectGroundUnit(s32 x, s32 z); // 0x0070182C
// the scared unit test of AcIsFdLocust: a free ground unit off the units of FdInfo::HasPartIn891697 not more than 16
// above height; then HasAttributeFlag02At, a unit at x - 1 / x + 1 that is not IsAttribute02_03_04_A2_A5_F8, or
// FdInfo::HasPart95E93E
bool IsScaredLocustUnit(s32 x, s32 z, f32 height); // 0x00701DA8
// the unit test of AcIsFdLocust: a free ground unit off the units of FdInfo::HasPartIn891697 not more than
// FdInfo::UNIT_WORLD_SIZE_HALF_ZF above height, FdInfo::HasEqualHeights at the center of the unit, no
// FdInfo::HasPart95E93E; then HasAttributeFlag02At or a unit at x - 1 / x + 1 that is not IsAttribute02_03_04_A2_A5_F8, and the
// unit height plus FdInfo::UNIT_WORLD_SIZE_ZF not below height
bool IsLocustUnit(s32 x, s32 z, f32 height); // 0x00701EB0
// the unit test of the crawling insects (AcIsFdLeaf, AcIsFdScorpion; also the tests of PillBug/MoleCricket/
// TigerBeetle): a free ground unit off the units of FdInfo::HasPartIn891697 not more than 8 above height; one of
// HasAttributeFlag02At, a unit at x - 1 / x + 1 that is not IsAttribute02_03_04_A2_A5_F8, or FdInfo::HasPart95E93E; no
// FdInfo::IsStoneF9, and the unit height plus FdInfo::UNIT_WORLD_SIZE_ZF not below height
bool IsCrawlingInsectUnit(s32 x, s32 z, f32 height); // 0x00702088

// moves *value towards target by (distance * rate), at least 0.05 and at most maxStep (0.05 wins), never past target;
// true when it reaches target (ModuleMusIns, ModuleOutdoor)
bool ChaseValueByRate(f32* value, f32 target, f32 rate, f32 maxStep); // 0x00702598
// the curve (1 - cos(2 pi x)) / 2 for x in (0, 1) from a table of 21 points, linearly interpolated (0 at x <= 0; 1 at
// x >= 1; ModuleMusIns, ModuleOutdoor)
f32 CalcHumpCurve(f32 x); // 0x00702660

// (game code, not decompiled yet) a random value of a normal distribution around mean (Box-Muller, within three
// deviations, at most 0x3FFF; name is ours)
u16 GetRandomNormal(u16 mean, f32 deviation); // 0x005D2A84
