#include "Npc/npc_Extern.h"
#include "Npc/dNpcAction.h"
#include "Npc/dNpcMove.h"

// (the constants of the file of NpcAction that the game reads from memory; in a file of their own so that GCC does not
// fold them)

// 0x008816A8
const f32 NpcAction::ARRIVE_DISTANCES[3] = {0.75f, 1.25f, 2.2f};
// 0x008816B4
const NpcAction::BeginFunc NpcAction::s_BeginWalk = &NpcAction::BeginWalk;
// 0x008816BC
const NpcAction::BeginFunc NpcAction::s_BeginWalk2 = &NpcAction::BeginWalk2;
// 0x008816C4
const NpcMove::Param NpcMove::PARAM_STOP = {0.0f, 0.0f};
// 0x008816CC
const NpcMove::Param NpcMove::PARAM_UNKNOWN_CC = {0.8f, 0.08f};
// 0x008816D4
const NpcMove::Param NpcMove::PARAM_UNKNOWN_D4 = {1.2f, 0.28f};
// 0x008816DC
const NpcMove::Param NpcMove::PARAM_UNKNOWN_DC = {0.0f, 1.6f};
// 0x008816E4
const NpcMove::Param NpcMove::PARAM_UNKNOWN_E4 = {0.0f, 1.6f};

// (rodata of another file that the NPCs and the player read)
// 0x008879C8
extern const u32 PLAYER_DOOR_ENTER_FRAMES_0[2] = {29, 47};
// 0x008879D0
extern const u32 PLAYER_DOOR_EXIT_FRAMES_0[2] = {2, 20};
// 0x008879D8
extern const u32 PLAYER_DOOR_ENTER_FRAMES_1[2] = {13, 30};
// 0x008879E0
extern const u32 PLAYER_DOOR_EXIT_FRAMES_1[2] = {4, 15};
// 0x008879E8
extern const u32 PLAYER_DOOR_ENTER_FRAMES_2[2] = {25, 55};
// 0x008879F0
extern const u32 PLAYER_DOOR_EXIT_FRAMES_2[2] = {10, 34};
// 0x008879F8
extern const u32 PLAYER_DOOR_ENTER_FRAMES_3[2] = {25, 55};
// 0x00887A00
extern const u32 PLAYER_DOOR_EXIT_FRAMES_3[2] = {10, 34};
// 0x00887A08
extern const u32 PLAYER_DOOR_ENTER_FRAMES_4[2] = {25, 55};
// 0x00887A10
extern const u32 PLAYER_DOOR_EXIT_FRAMES_4[2] = {10, 34};
// 0x00887A18
extern const u32 PLAYER_DOOR_ENTER_FRAMES_5[2] = {63, 80};
// 0x00887A20
extern const u32 PLAYER_DOOR_EXIT_FRAMES_5[2] = {10, 30};

// 0x0088174C
const NpcAction::StateInfo NpcAction::s_States[STATE_NUM] = {
    {&NpcAction::BeginState0, &NpcAction::UpdateState0, NULL, NULL}, // 0
    {&NpcAction::BeginState1, &NpcAction::UpdateState1, NULL, NULL}, // 1
    {&NpcAction::BeginState2, &NpcAction::UpdateState2, NULL, NULL}, // 2
    {&NpcAction::BeginState3, &NpcAction::UpdateState3, NULL, NULL}, // 3
    {&NpcAction::BeginState4, &NpcAction::UpdateState4, NULL, NULL}, // 4
    {&NpcAction::BeginState5, &NpcAction::UpdateState5, NULL, NULL}, // 5
    {&NpcAction::BeginState6, &NpcAction::UpdateState6, NULL, NULL}, // 6
    {&NpcAction::BeginState7, &NpcAction::UpdateState7, NULL, NULL}, // 7
    {&NpcAction::BeginState8, &NpcAction::UpdateState8, NULL, NULL}, // 8
    {&NpcAction::BeginState9, &NpcAction::UpdateState9, NULL, NULL}, // 9
    {&NpcAction::BeginState10, &NpcAction::UpdateState10, NULL, NULL}, // 10
    {&NpcAction::BeginState11, &NpcAction::UpdateState11, NULL, NULL}, // 11
    {&NpcAction::BeginState12, &NpcAction::UpdateState12, NULL, &NpcAction::EndState12}, // 12
    {&NpcAction::BeginState13, NULL, &NpcAction::UpdateState13, NULL}, // 13
    {&NpcAction::BeginState14, NULL, &NpcAction::UpdateState14, NULL}, // 14
    {&NpcAction::BeginState15, NULL, &NpcAction::UpdateState15, NULL}, // 15
    {&NpcAction::BeginState16, &NpcAction::UpdateState16, NULL, NULL}, // 16
    {&NpcAction::BeginState17, NULL, &NpcAction::UpdateState17, &NpcAction::EndState17}, // 17
    {&NpcAction::BeginState18, NULL, &NpcAction::UpdateState18, &NpcAction::EndState18}, // 18
    {&NpcAction::BeginState19, &NpcAction::UpdateState19, &NpcAction::Update2State19, &NpcAction::EndState19}, // 19
    {&NpcAction::BeginState20, &NpcAction::UpdateState20, &NpcAction::Update2State20, &NpcAction::EndState20}, // 20
    {&NpcAction::BeginState21, &NpcAction::UpdateState21, &NpcAction::Update2State21, &NpcAction::EndState21}, // 21
    {&NpcAction::BeginState22, &NpcAction::UpdateState22, NULL, NULL}, // 22
    {&NpcAction::BeginState23, &NpcAction::UpdateState23, NULL, NULL}, // 23
    {&NpcAction::BeginState24, &NpcAction::UpdateState24, NULL, NULL}, // 24
    {&NpcAction::BeginState25, &NpcAction::UpdateState25, NULL, &NpcAction::EndState25}, // 25
    {&NpcAction::BeginState26, &NpcAction::UpdateState26, NULL, &NpcAction::EndState26}, // 26
    {&NpcAction::BeginState27, &NpcAction::UpdateState27, NULL, &NpcAction::EndState27}, // 27
    {&NpcAction::BeginState28, &NpcAction::UpdateState28, &NpcAction::Update2State28, &NpcAction::EndState28}, // 28
};
// 0x00881AEC
const NpcAction::UpdateFunc NpcAction::s_SubStates[2] = {&NpcAction::SubState0, &NpcAction::SubState1};
// 0x00881AFC
const NpcAction::UpdateFunc NpcAction::s_SubStates8[2] = {&NpcAction::SubState9Turn, &NpcAction::SubState9Walk};
// 0x00881B0C
const NpcAction::UpdateFunc NpcAction::s_SubStates9[2] = {&NpcAction::SubState9Turn, &NpcAction::SubState9Walk};
// 0x00881B1C
const NpcAction::UpdateFunc NpcAction::s_SubStates10[2] = {&NpcAction::SubState9Turn, &NpcAction::SubState9Walk};
// 0x00881B2C
const NpcAction::UpdateFunc NpcAction::s_SubStates11[2] = {&NpcAction::SubState11Turn, &NpcAction::SubState11Walk};

// (the speeds 4 and 5 of the movement of the NPCs, read by AcNpc::LoadUserData; defined here so that AcNpc does not fold them)
// 0x00881B40
extern const f32 g_Unknown881B40 = 1.25f;
// (read by the static initializer of NpcTalkRecept)
// 0x00881B3C
extern const f32 g_Unknown881B3C = 2.0f;
// 0x00881B44
extern const f32 g_Unknown881B44 = 0.8f;
// (a constant of another file read by the shadow of the NPCs; defined here so that AcNpc does not fold it)
// 0x00887D20
extern const f32 g_Unknown887D20 = 0.1f;
