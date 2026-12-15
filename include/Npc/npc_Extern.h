#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"

struct SvNpc;

// (game code, not decompiled yet; names after the addresses) helpers for the ids of the characters: the villagers are
// 0..398, the special characters 0x1000..0x100F and 0x2000..0x2010
// a valid id
bool Func1B6350(u16 npcId); // 0x001B6350
// the model name of the character ("wol04" etc.; NULL without one)
const char* Func1B6330(u16 npcId); // 0x001B6330
// a villager (id below 399)
bool Func1B5A18(u16 npcId); // 0x001B5A18
// (reads the id as a word; ScStage keeps a camping car when it is false)
bool Func1B5CEC(const u32* npcId); // 0x001B5CEC
// applies the loaded camping car info data to the villager npc (Thumb)
void Func1134AC(SvNpc* npc, const void* data); // 0x001134AC

// (game code that AcNpc calls, not decompiled yet; names after the addresses, meanings unknown)
namespace stage {
struct NpcInfo;
} // namespace stage
// (Thumb) info is copied to out (NULL: a static info of kind 3); the copy
stage::NpcInfo* Func10C71C(const stage::NpcInfo* info, stage::NpcInfo* out); // 0x0010C71D (Thumb)
// the answer of a NPC to the emoticon of the player (AcNpc::m_EmoticonKind and the two words behind it; 0 or 1:
// the NPC answers, else not)
s32 Func2F95C0(u16* reaction, u8 emoticon); // 0x002F95C0
// the sound values of the ground at a position / at a unit (AudioObjNpc::Walk)
u32 Func6C7B38(const nn::math::VEC3_* position); // 0x006C7B38
u32 Func6C92FC(s32 x, s32 z); // 0x006C92FC
// (a test of a unit; flag 1)
bool Func4E9A60(s32 x, s32 z, u32 flag); // 0x004E9A60
// a shadow at position (falls into 0x006EFAF4 with the floats in another order)
void Func6EFAD8(const nn::math::VEC3* position, u32 unknown1, u32 unknown2, u32 unknown3, f32 unknown5, f32 scaleX,
                f32 scaleZ, f32 unknown4, f32 alpha); // 0x006EFAD8
// (a constant of the file of HumanModel: the angle of the view of a NPC for AcNpc::FindNearestPlayer)
extern const s16 g_Unknown869488;
// (globals of other files)
extern s16 g_Unknown9547E2;
// (the file of NpcTalkRecept: steps of turns)
extern s16 g_Unknown9548A4;
extern s16 g_Unknown9548A6;
// (constants of other files, defined in dNpcActionConstants.cpp: the speeds 4 and 5 of the movement of the NPCs and a value
// of the shadow)
extern const f32 g_Unknown881B3C;
extern const f32 g_Unknown881B40;
extern const f32 g_Unknown881B44;
extern const f32 g_Unknown887D20;

class SvFgName;
// the own player hands an item over (game code of AcPlayer, not decompiled yet; names after the addresses)
// what the player holds
enum PlayerTransKind
{
    PLAYER_TRANS_KIND_ITEM = 0,
    PLAYER_TRANS_KIND_FISH = 1,
    PLAYER_TRANS_KIND_MAIL = 2,
};
// (called in every frame while a talk waits for a save; meaning unknown)
void Func1E639C(u32 unknown); // 0x001E639C
