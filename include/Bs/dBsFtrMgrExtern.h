#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "math/dAngle16.h"

class Actor;
struct SvFgName;
class Field;
struct SvRoom;
namespace item {
struct ParamItemEntry;
}

// Functions of the game that BsFtrMgr calls and that are not decompiled yet (names after the addresses until their
// owners are known).

// the item has a furniture actor of its own
bool Func749394(const item::ParamItemEntry* entry); // 0x00749394
// the process class of the furniture actor kind (table 0x00A194E4; the default for 0 or kind >= 86)
u16 GetFtrProcName(u32 kind); // 0x005367BC (name is ours)
u16 GetFtrProcNameOfEntry(const item::ParamItemEntry* entry); // 0x0074922C (name is ours; inline copy)
// (the object of Func4EA6D0) all its furniture actors are on the screen? (meaning unknown)
bool Func746234(void* object); // 0x00746234
struct SvRoomActiveLayers;
struct SvRoomActiveFlags;
// the active flags of the room of the stage (NULL: none) / a layer (0, 1) of them is copied from source
SvRoomActiveLayers* Func5831D0(u32 stage); // 0x005831D0
void Func5831B8(SvRoomActiveLayers* layers, const SvRoomActiveFlags* source, u32 layer); // 0x005831B8
// tests of an item (meanings unknown; EndInitialize): Func76C828 is true for some custom design kinds,
// Func76910C for items with a ParamItemEntry and a furniture actor of their own
bool Func76C828(const SvFgName* item); // 0x0076C828
bool Func76910C(const SvFgName* item); // 0x0076910C
// a flag of the object 0x009539E4 (the search of the furniture is off)
bool Func4E2B6C(); // 0x004E2B6C
// (the object of Func4E1338) the field object at a unit (NULL: none) / at a position
void* Func4EA0B0(void* object, s32 x, s32 z, u32 unknown); // 0x004EA0B0
// (through the import thunk of static.crs) the unit x, z has a furniture that the player switches with
// FTR_SWITCH_HIGH (AcPlayer::FindFtrSwitchHigh; meaning unknown)
bool Func150458(s32 x, s32 z); // 0x00150458 (ModuleFtr +0x01ACDC)
// (the object of Func4EA6D0) the index of the furniture actor
s32 Func746284(void* object, void* actor); // 0x00746284
// the unit two in front can be reached from position (center: the center of the unit)
bool Func17C5C0(s32 x, s32 z, const nn::math::VEC3* center, const nn::math::VEC3* position); // 0x0017C5C0
namespace bgcheck {
// the movement test of the actors against the collision (not decompiled yet; names are ours)
struct MoveTest
{
    MoveTest(); // 0x006153BC
    ~MoveTest() {}
    // (the first three words become zero; name is ours)
    void Reset(); // 0x006153A4
    // the default mask of the test
    static u32 GetDefaultMask(); // 0x00615238
    // a body of radius moves from from to to (actor: the moving actor, NULL for none)
    void Test(const nn::math::VEC3* to, const nn::math::VEC3* from, void* actor, f32 radius, u32 unknown2, u32 mask,
              u32 unknown3); // 0x0061553C
    // the test hit something of mask
    bool IsHit(u32 mask) const; // 0x0075EC1C

    u8 _0[0x4C];
};
} // namespace bgcheck
// the units an item covers on the field: its shape and its rotation (game code; names are ours)
struct FtrUnits
{
    // rotation 4: the rotation of the item
    FtrUnits(const SvFgName* item, u32 rotation); // 0x004E9C3C
    // the number of units / the offset (x, z) of a unit from the unit of the item / the center of the item at x, z
    u32 GetNum() const; // 0x0074643C
    const s32* GetOffset(u32 index) const; // 0x0074645C
    void GetCenter(nn::math::VEC3* out, s32 x, s32 z) const; // 0x00746310

    u8 shape;    // 0x0
    u8 rotation; // 0x1
};
// the parameters of an item for the rooms (game code; byte 4 bit 2: the item can stand where the player is)
const u8* Func5360C8(const SvFgName* item); // 0x005360C8
// the type of the furniture of an item (2, 3: it can carry items on top; 5: special wall item)
u8 Func7493C4(const item::ParamItemEntry* entry); // 0x007493C4
// the furniture of the item hangs on the wall
bool Func7491EC(const item::ParamItemEntry* entry); // 0x007491EC
// the furniture of the item is a seat (ParamItemEntry::ftr: the desks, chairs, sofas, stools and cushions, not the
// space captain's seat; name is ours)
bool IsSeatFurniture(const item::ParamItemEntry* entry); // 0x00749194
// the bounds of the room (the units of the walls: minimum x/z, maximum x/z)
void Func2854A0(s32* minX, s32* minZ, s32* maxX, s32* maxZ); // 0x002854A0
// the item of a unit of a field (game code; meanings of the values unknown)
const SvFgName* Func4E1374(s32 x, s32 z, u32 unknown, Field* field, u32 unknown2); // 0x004E1374
// a test of the stage and the object 0x009539E4 before moving furniture (meaning unknown)
bool Func4E15F0(); // 0x004E15F0
// a flag of the object 0x009539E4 (meaning unknown)
bool Func4E7890(); // 0x004E7890
// the functions of AcFtrCloth (kind 30) and AcFtrStand (kind 31) in ModuleFtr, reached through the import thunks of
// static.crs (meanings unknown)
void* Func150308(void* actor); // 0x00150308 (ModuleFtr +0x0026A8)
void* Func150310(void* actor); // 0x00150310 (ModuleFtr +0x002C84)
void* Func150318(void* actor); // 0x00150318 (ModuleFtr +0x002674)
void* Func150320(void* actor); // 0x00150320 (ModuleFtr +0x002C50)
// a furniture actor can be made of the item (besides Func30B658; meaning unknown)
bool Func76D474(const SvFgName* item); // 0x0076D474
// the custom design of the item becomes design (false: none)
bool Func304E74(SvFgName* item, u32 design); // 0x00304E74
// the data of the custom design of the item (byte 105: the kind of the design; NULL: none)
const void* Func76AD48(const SvFgName* item); // 0x0076AD48
// the stage allows talking to furniture (meaning unknown)
bool Func4E79CC(u32 stage); // 0x004E79CC
