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
// (the own player; kind 0..3)
void Func5C0A48(u8 kind); // 0x005C0A48
void Func5C274C(bool flag); // 0x005C274C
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
// a request to the own player with an angle (false: a demo runs or the player cannot; meanings unknown)
bool Func5C1C68(const s16* angle, bool flag, u32 a, u32 b, u32 c); // 0x005C1C68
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
// holds item out (action 116) / two flags of that action: the item appears, the item can be taken
void Func5C7174(u32 kind, const SvFgName* item); // 0x005C7174
bool Func5C8A20(); // 0x005C8A20
bool Func5C7F80(); // 0x005C7F80
// goes to target (NULL: stays) and stretches the hands out (action 117) / its animation is finished
void Func5C7E58(u32 kind, const nn::math::VEC3* target); // 0x005C7E58
bool Func5C87F4(); // 0x005C87F4
// takes the item (action 118) / a flag of that action: done
void Func5C8430(u32 kind); // 0x005C8430
bool Func5C8A5C(); // 0x005C8A5C
// puts the item away
void Func5C7E24(u32 kind, bool flag); // 0x005C7E24
// the player stands (the action 15 if flag is set)
void Func5C7124(bool flag); // 0x005C7124
// the player stands (the actions 15 to 18)
bool Func5C1A70(u8 player); // 0x005C1A70
// takes an item that was put down (action 120)
void Func5C2D68(); // 0x005C2D68
// plants the tree of the prologue
void Func5C4D0C(u32 unknown0, u32 unknown1, u32 unknown2); // 0x005C4D0C
// (meaning unknown; the tag 2 of a talk with the emoticon 54)
void Func5C1870(u32 unknown); // 0x005C1870
// the player actions of the games of a talk: 203 (rock-paper-scissors starts), 204 (the hands), 205 (the look-away game)
void Func5C2CF4(); // 0x005C2CF4
void Func5C206C(); // 0x005C206C
void Func5C1CEC(); // 0x005C1CEC
// the player leaves the action of a game
void Func5C3A40(bool flag); // 0x005C3A40
// (called in every frame while a talk waits for a save; meaning unknown)
void Func1E639C(u32 unknown); // 0x001E639C
