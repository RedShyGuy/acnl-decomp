#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector3.h"
#include "stage/stage_Api.h"

class AcFtr;
class SvFgName;
namespace nw {
namespace ut {
class FloatColor;
} // namespace ut
} // namespace nw
namespace bgcheck {
class MoveBg;
} // namespace bgcheck
namespace graphic {
struct Shadow;
} // namespace graphic
namespace item {
struct ParamItemEntry;
} // namespace item

// Functions of the game that AcFtr calls and that are not decompiled yet (names after the addresses until their owners
// are known; the names of the others are ours).

// --- the functions of ModuleFtr that AcFtr reaches through the import thunks of static.crs (meanings unknown)
void Func1501C8(AcFtr* ftr); // 0x001501C8 (ModuleFtr +0x01D0C4; StartInitialize in indoor stages)
// the place the furniture actor is moved to (the result of the module)
nn::math::VEC3 Func1501D0(AcFtr* ftr, u32 unknown); // 0x001501D0 (ModuleFtr +0x01B02C)
void Func1501D8(AcFtr* ftr, const nn::math::VEC3* position, u8 unknown, u32 unknown2); // 0x001501D8 (ModuleFtr +0x010200)
void Func1501E0(AcFtr* ftr); // 0x001501E0 (ModuleFtr +0x01D2CC; StartFinalize in indoor stages)
void Func1501E8(void* ftr, bool unknown); // 0x001501E8 (ModuleFtr +0x0108D0; the children of a furniture actor)
void Func1501F0(AcFtr* ftr); // 0x001501F0 (ModuleFtr +0x01AFE4; Calc in indoor stages)
// an object of the items on top of the furniture (meanings unknown)
struct FtrTopItemObject
{
    u8 _0[0xC];
    nn::math::VEC3 position; // 0x0C (the place of the item on the furniture)
    u8 _18[4];
    u8 isOnFtr;              // 0x1C (1 while it lies on a furniture actor)
};
FtrTopItemObject* Func1501F8(s32 index); // 0x001501F8 (ModuleFtr +0x01D0AC)
// the height of furniture on furniture (m_7FD 1)
f32 Func150448(); // 0x00150448 (ModuleFtr +0x008E10)

// --- the invisible bed and couch of the Dream Suite (ModuleDream; object = g_pUnknown94EDE8): the player lies down at
// position (isFromBack: ftr::Touch::SIDE_BACK)
void Func150298(void* object, const nn::math::VEC3* position, math::Angle16 angle, bool isFromBack); // 0x00150298 (ModuleDream +0x005E58)
void Func1502A0(void* object, const nn::math::VEC3* position, math::Angle16 angle, bool isFromBack); // 0x001502A0 (ModuleDream +0x004B78)
extern void* g_pUnknown94EDE8;

// --- the lamps of the houses (game code around 0x001E65D8, an object at 0x009530CC)
void Func1E65D8(u8 index, bool unknown, stage::Name stage, bool unknown2, bool unknown3); // 0x001E65D8
void Func1E7244(stage::Name stage); // 0x001E7244
void Func1E73B0(u8 index, bool unknown, stage::Name stage, bool unknown2); // 0x001E73B0

// --- the music box (AcFtrRemakeOrgel) of a stage: its data and its unit (NULL: none; Func203C18 is the nop entry of 0x00203C1C)
struct OrgelData
{
    u32 unknown0; // 0x0
    u32 unknown4; // 0x4
    f32 unknown8; // 0x8
};
struct OrgelSpot
{
    OrgelData data; // 0x0
    u8 x;           // 0xC
    u8 z;           // 0xD

    // everything becomes zero (UnknownA83000 at its start and in Func3043F4)
    void Clear(); // 0x004E2D28
};
const OrgelSpot* Func203C18(stage::Name stage); // 0x00203C18

// --- field and units
// the unit x, z can be entered (meaning unknown)
bool Func3000E8(s32 x, s32 z); // 0x003000E8
// the player can stand on the unit x, z of the current field: no attribute of 0x0095E740 (Get95E740 -1), and either
// no furniture (or one of AcFtr::IsRoomParamFlag2) and attribute flag 1 (HasAttributeFlag01At), or a wall item and
// FdInfo::IsAttributeIn891666 (name is ours)
bool IsUnitStandable(s32 x, s32 z); // 0x004E5084 (name is ours)
// the light of the unit is on (meaning unknown)
bool Func583604(s32 x, s32 z, u8 layer, stage::Name stage); // 0x00583604
// the sound of the floor under position (-1: none)
s32 Func6C7264(const nn::math::VEC3* position); // 0x006C7264
// the box of the furniture moves with it
void Func6F8814(bgcheck::MoveBg* bg, const nn::math::VEC3* base, const math::Angle16* angle, f32 scale); // 0x006F8814

// --- the blob shadows (a pool at 0x00958338)
graphic::Shadow* AllocShadow(); // 0x006EFFDC (name is ours)
void FreeShadow(graphic::Shadow* shadow); // 0x006F016C (name is ours)
void SetShadow(graphic::Shadow* shadow, const nn::math::VEC3* position, s16 angle, u32 unknown, u32 kind, f32 sizeX,
               f32 sizeZ, f32 height); // 0x006EFC58 (name is ours)

// --- items and their parameters
// the item is a hanging item (meaning unknown)
bool Func749260(const item::ParamItemEntry* entry); // 0x00749260
// the index of the lamp of the item
u8 Func769540(const SvFgName* item); // 0x00769540
// the remake bits (10..13) of the item are 1..13
bool Func769B88(const SvFgName* item); // 0x00769B88
// the fabric of the item (the low 10 bits) is 1..1023
bool Func76A4E0(const SvFgName* item); // 0x0076A4E0
// the item of the unit can be taken off the furniture
bool Func76B044(const SvFgName* item); // 0x0076B044
// the kind of the remake of an item (Func76C5F8; names are ours)
enum RemakeKind : u8
{
    REMAKE_KIND_UNKNOWN_1 = 1, // the remakes 1..7
    REMAKE_KIND_METAL = 2,     // gold or silver (Func76CF84)
    REMAKE_KIND_GEM = 4,       // the color of a gem (Func76CBAC)
};
// the kind of the remake of the item (RemakeKind)
u32 Func76C5F8(const SvFgName* item); // 0x0076C5F8
// the model name of the item (the table 0x00872ACC by the index of the item)
const char* Func53670C(const SvFgName* item); // 0x0053670C
// the color of the item (the balloons)
const nw::ut::FloatColor* Func536CFC(const SvFgName* item); // 0x00536CFC
// the color of the gem of the item
const nw::ut::FloatColor* Func76CBAC(const SvFgName* item); // 0x0076CBAC
// the metal of the item (bit 0: silver)
u32 Func76CF84(const SvFgName* item); // 0x0076CF84
// the fabric of the item is plain
bool Func76D250(const SvFgName* item); // 0x0076D250
// the item is a picture or sculpture of Redd (the art items with unique flags)
bool Func76D39C(const SvFgName* item); // 0x0076D39C
// the item stands one unit further back (meaning unknown)
bool Func76D5CC(const SvFgName* item); // 0x0076D5CC

// --- the music of the stereos (AcFtrAudio; meanings unknown unless noted)
// the light of the furniture actors of the stage that pass filter (NULL: all) is switched (AcFtr::SetLightOn)
void SetAllFtrLightsOn(bool isOn, bool (*filter)(AcFtr*), bool keepPrevious); // 0x004E175C (name is ours)

// --- the translation matrix of position (template area)
void MakeTranslation(nn::math::MTX34* out, nn::math::VEC3 position); // 0x00814440 (name is ours)

// a copy of FdInfo::UNIT_WORLD_SIZE_XF (src/Ac/dAcFtrConstants.cpp)
extern f32 g_FtrUnitWorldSizeX;
