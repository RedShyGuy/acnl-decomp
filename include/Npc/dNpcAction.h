#pragma once

#include "decomp.h"
#include "ssys/ma/dVec3.h"
#include "Npc/dNpcMove.h"
#include "Other/dEmoticonActionEx.h"
#include "Other/dSeadParticleHandle.h"
#include "Sv/dSvFgName.h"
#include <string.h>

class AcNpc;
class AudioObjNpc;

// What a NPC does: a state machine of 29 actions (walking, turning, talking, emotions, holding items ...) that the
// game requests with a priority (SetRequest and its wrappers); the request is taken over in ApplyRequest when its
// priority is at least the one of the running action or the running action may be interrupted. The movement comes
// from the base NpcMove, the emotions from an EmoticonAction whose sounds play with the AudioObjNpc of the NPC (class
// name after the RTTI, all other names are ours; the states keep their numbers while their meaning is unknown).
// RTTI 9NpcAction @ 0x008CD7C0
// vtable 0x008FA744 (vptr 0x008FA74C), offset_to_top 0, 2 entries
class NpcAction : public ::NpcMove
{
public:
    // the number of the states (also "no request")
    static const u8 STATE_NUM = 29;

    // the arguments of a request (48 bytes)
    struct Args
    {
        // (inline)
        Args() : angle(0), turnStep(0) {}
        // all zero (the item too)
        void Clear()
        {
            std::memset(static_cast<void*>(this), 0, sizeof(*this));
            unknown2C = 2;
        }

        Param moveParam;         // 0x00
        f32 arriveDistance;      // 0x08 (at least 0.01; NpcMove::m_ArriveDistance)
        ssys::ma::Vec3 target;   // 0x0C
        f32 morphFrames;         // 0x18
        f32 frame;               // 0x1C the start frame of the animation
        math::Angle16 angle;     // 0x20 the angle to turn to
        math::Angle16 turnStep;  // 0x22 the turn per frame
        u8 turnDirection;        // 0x24
        u8 unknown25;            // 0x25 (state 12)
        u16 animId;              // 0x26 HumanAnimName
        SvFgName item;           // 0x28
        u8 unknown2C;            // 0x2C (2)
        u8 unknown2D;            // 0x2D
        s8 isOtherModel;         // 0x2E (state 19: the model "pkn", state 28: the guest model)
        s8 hasAccessory;         // 0x2F (state 21)
    };

    typedef bool (NpcAction::*BeginFunc)();
    typedef void (NpcAction::*UpdateFunc)();
    // a state: begin (true: it started), two updates and the end
    struct StateInfo
    {
        BeginFunc begin;     // 0x00
        UpdateFunc update;   // 0x08
        UpdateFunc update2;  // 0x10
        UpdateFunc end;      // 0x18
    };

    NpcAction(AudioObjNpc* audio); // 0x006EEDB4
    virtual ~NpcAction(); // 0x006EF008 slot 0x00
    // 0x006EEFC4 slot 0x04 (deleting dtor)

    // the request is taken over when it may be (and cleared)
    void ApplyRequest(); // 0x006E7914
    // the state changes (isInterruptible: a request of any priority may replace it)
    void ChangeState(u8 state, u8 priority); // 0x006E7C88
    // a request of a state (0: a request of a higher priority is waiting; an int, not a bool: RequestState11/22/23/24
    // normalize it, RequestState0-6/8/9 pass it on)
    s32 SetRequest(u8 state, u8 priority, const nn::math::VEC3& target, f32 arriveDistance, f32 morphFrames,
                   const math::Angle16& angle, const math::Angle16& turnStep, u8 turnDirection,
                       const Param& moveParam); // 0x006E7D54
    // the requests of the states 0 to 4 (states 1 to 3 move with the speed m_MoveSpeeds[0..2])
    s32 RequestState0(u8 priority, f32 morphFrames); // 0x006EA77C
    // a request waits / the request of state waits (inline functions of the original; copies in the shared code)
    bool HasRequest() const; // 0x00770C0C
    bool IsRequested(u8 state) const; // 0x00770BF8
    s32 RequestState1(u8 priority, const nn::math::VEC3* target, const math::Angle16& turnStep, u8 turnDirection,
                      f32 arriveDistance); // 0x006EA7D4
    s32 RequestState2(u8 priority, const nn::math::VEC3* target, const math::Angle16& turnStep, u8 turnDirection,
                      f32 arriveDistance); // 0x006EA198
    s32 RequestState3(u8 priority, const nn::math::VEC3* target, const math::Angle16& turnStep, u8 turnDirection,
                      f32 arriveDistance); // 0x006EA6CC
    s32 RequestState4(u8 priority, const math::Angle16& angle, const math::Angle16& turnStep, u8 turnDirection,
                      f32 morphFrames); // 0x006EA738
    // a request of the state 27 (the NPC waits)
    s32 RequestState27(u8 priority); // 0x003042C8
    // the angle of the running state (and of a waiting request)
    void SetAngle(const math::Angle16& angle); // 0x006EA840
    // the states (begin: true when it started)
    bool BeginState15(); // 0x006E7F74
    void UpdateState15(); // 0x006E800C
    bool BeginState16(); // 0x006E7E2C
    void UpdateState16(); // 0x006E7EE0
    // the NPC changes its clothes (the tops of m_StartArgs.item)
    bool BeginState17(); // 0x006E807C
    void UpdateState17(); // 0x006E827C
    // the NPC walks to a unit position packed into three bytes (x in 12 bits, z in 12 bits; true: it is there)
    bool MoveToPackedPosition(const u8* packed); // 0x006E8430
    // the NPC plays an animation (m_Args.animId from m_Args.frame)
    bool BeginState13(); // 0x006E85E0
    void UpdateState13(); // 0x006E8734
    // the NPC plays an animation backwards (m_Args.animId from m_Args.frame)
    bool BeginState14(); // 0x006EC5BC
    void UpdateState14(); // 0x006EC6F0
    // the angle of the state when it started (and of a waiting request)
    void SetStartAngle(const math::Angle16& angle) // 0x006E87DC
    {
        m_StartArgs.angle = angle;
        if (m_RequestState < STATE_NUM) {
            m_RequestArgs.angle = angle;
        }
    }
    // the NPC puts its accessory on or off (m_StartArgs.hasAccessory)
    bool BeginState21(); // 0x006E8C3C
    void UpdateState21(); // 0x006E8DE4
    void Update2State21(); // 0x006E8F7C
    void EndState21(); // 0x006E8808
    // the NPC goes into the door of the nearest structure
    bool BeginState25(); // 0x006EA294
    void UpdateState25(); // 0x006EA484
    // the NPC comes out of the door of the nearest structure
    bool BeginState26(); // 0x006E9B74
    void UpdateState26(); // 0x006E9DBC
    void EndState26(); // 0x006E8850
    // the NPC waits (the animation AcNpc::Anims::waitId)
    bool BeginState27(); // 0x006EA5C8
    void UpdateState27(); // 0x006EA6A4
    void EndState27(); // 0x006E9EE8
    // the states 5 to 7 run their sub states (s_SubStates)
    void UpdateState6(); // 0x006E88A4
    void UpdateState7(); // 0x006EA208
    void UpdateState5(); // 0x006EA250
    // (the sub states of the states 5 to 7)
    void SubState0(); // 0x006EE720 (the walk starts when the NPC is turned to the angle)
    void SubState1(); // 0x006EADD0 (a removed call, then it falls into UpdateWalk)
    // the walk to m_StartArgs.target (the other players: FollowNetPosition)
    void UpdateWalk(); // 0x006EADD4
    // the target of the state when it started (and of a waiting request); the other players learn it
    void SetStartTarget(const nn::math::VEC3* target); // 0x006E88E8
    // the NPC turns to m_Args.target, or func is called when it is turned to it already
    bool TurnOrCall(BeginFunc func); // 0x006E8A14
    // the NPC turns to m_StartArgs.angle (with the animation m_Unknown832), then func is called
    void TurnThenCall(BeginFunc func); // 0x006E8ACC
    void EndState25(); // 0x006E8BD0
    // the state of the NPC of another player in a network game (net: the packet of AcNpc::m_pUnknownAA0; a new
    // counter at +8 requests the state of +7, else the target or the angle of the running state is updated)
    void ApplyNetState(const u8* net); // 0x006E90B0
    // the movement animation of the speed starts (no hysteresis, from frame 0)
    void StartMoveAnim(); // 0x006EB52C
    // the movement animation of the speed (three animations of AcNpc::Anims::moveIds) and its speed
    void UpdateMoveAnim(); // 0x006E9EEC
    // the NPC shows an emotion (m_Args.unknown25)
    bool BeginState12(); // 0x006EA0AC
    void UpdateState12(); // 0x006EA16C
    void EndState12(); // 0x0026AB90
    // the action starts with the NPC (state 0)
    void Initialize(AcNpc* npc); // 0x00269248
    // the NPC eats what it holds (the tool shrinks, then it is gone)
    bool BeginState24(); // 0x006EA86C
    void UpdateState24(); // 0x006EA984
    // the NPC turns to the target and walks there (sub states s_SubStates11)
    bool BeginState11(); // 0x006EABF4
    void UpdateState11(); // 0x006EAC04
    void SubState11Turn(); // 0x006EAD50
    void SubState11Walk(); // 0x006EAC58
    // the walk to m_Args.target starts
    bool BeginWalk(); // 0x006EAD60
    // after the model: the effects of the emotions and the second update of the state
    void UpdateLate(); // 0x006EAE68
    // a request of the state 16 (the NPC walks to target with an animation)
    bool RequestState16(u8 priority, u16 animId, const nn::math::VEC3* target, f32 arriveDistance, f32 frame,
                        f32 morphFrames, const Param* moveParam, u8 unknown2C); // 0x006EAECC
    // the NPC turns to m_Args.angle (with a movement animation; at once interruptible when it is turned already)
    bool BeginTurn(); // 0x006EAF44
    // the NPC pulls a party popper (state 22)
    bool BeginState22(); // 0x006EB020
    void UpdateState22(); // 0x006EB11C
    // the NPC turns and walks (states 9 and 10; sub states s_SubStates9)
    bool BeginState9(); // 0x006EB2A8
    void UpdateState9(); // 0x006EB2B8
    bool BeginState10(); // 0x006EB460
    void UpdateState10(); // 0x006EB470
    void EndState28(); // 0x006EB418
    // a request of the state 17 (the NPC changes into item)
    bool RequestState17(u8 priority, const SvFgName* item); // 0x006EB2FC
    // a request of the state 13 (the NPC plays animId from frame)
    bool RequestState13(u8 priority, u16 animId, f32 frame, f32 morphFrames, u8 unknown2C, u8 unknown2D); // 0x006EB384
    // the walk to m_Args.target starts (with UpdateMoveAnim2)
    bool BeginWalk2(); // 0x006EB4B4
    // the sub states of the states 9 and 10: turn, then walk (turning again when the NPC is turned away)
    void SubState9Turn(); // 0x006EB7B4
    void SubState9Walk(); // 0x006EB698
    // the NPC of another player follows the position that its owner reports (net: AcNpc::m_pUnknownAA0, the packed
    // position in bytes 0..2 and the angle in byte 3)
    void FollowNetPosition(const u8* net); // 0x006EB7C4
    // the NPC throws beans (state 23; the particle follows the left hand)
    bool BeginState23(); // 0x006EBA64
    void UpdateState23(); // 0x006EBC30
    // a request of the state 6 (with the middle speed)
    s32 RequestState6(u8 priority, const nn::math::VEC3* target, const math::Angle16& angle,
                      const math::Angle16& turnStep, u8 turnDirection,
                       f32 arriveDistance); // 0x006EBCB4
    // like UpdateMoveAnim with the speeds of the object of NpcMove::m_pUnknown2C
    void UpdateMoveAnim2(); // 0x006EBD1C
    bool BeginState8(); // 0x006EBEE4
    void UpdateState8(); // 0x006EBEF4
    void EndState18(); // 0x006EBF38
    void EndState19(); // 0x006EBF3C
    // the NPC dances and changes (state 28)
    bool BeginState28(); // 0x006EBF84
    void UpdateState28(); // 0x006EC0D8
    void Update2State28(); // 0x006EC2B8
    // requests of the states 21 (the accessory on or off), 26 (out of the door with animId), 12 (an emotion) and 5
    bool RequestState21(u8 priority, s8 hasAccessory); // 0x006EC3E8
    bool RequestState26(u8 priority, u16 animId); // 0x006EC460
    bool RequestState12(u8 priority, u8 emoticon, f32 morphFrames); // 0x006EC4E0
    s32 RequestState5(u8 priority, const nn::math::VEC3* target, const math::Angle16& angle,
                      const math::Angle16& turnStep, u8 turnDirection,
                       f32 arriveDistance); // 0x006EC554
    // the NPC changes its tool to m_StartArgs.item (m_SubState: 0 the old tool is put away, 1 the new one is taken
    // out, 2 an umbrella is closed, 4 an umbrella is taken without animation, 5 set at first)
    bool BeginState18(); // 0x006EC798
    void UpdateState18(); // 0x006ECC04
    // the NPC changes into or out of the model "pkn" (m_StartArgs.isOtherModel)
    bool BeginState19(); // 0x006ED780
    void UpdateState19(); // 0x006ED8F8
    void Update2State19(); // 0x006EDA98
    // a request of the state 25 (into the door with animId)
    bool RequestState25(u8 priority, u16 animId); // 0x006EDBCC
    // the states 5 to 7: the NPC turns to m_Args.angle (sub state 0), then walks (sub state 1)
    bool BeginState6(); // 0x006EDC4C (a removed call, then it falls into BeginTurnOrWalk)
    bool BeginTurnOrWalk(); // 0x006EDC50
    bool BeginState7(); // 0x006EA204
    bool BeginState5(); // 0x006EA24C
    // the NPC dances and changes into or out of the model "mka" (m_StartArgs.isOtherModel)
    bool BeginState20(); // 0x006EE074
    void UpdateState20(); // 0x006EE1C4
    void Update2State20(); // 0x006EE3A8
    void EndState20(); // 0x006EDD08
    // more requests: 9 (the middle speed), 23 (beans), 8 (the slow speed), 28 (a dance into the guest model), 14 (an
    // animation backwards), 18 (a tool), 19 (into the model pkn), 20 (a dance into the model mka)
    s32 RequestState9(u8 priority, const nn::math::VEC3* target, const math::Angle16& turnStep, u8 turnDirection,
                       f32 arriveDistance); // 0x006EE4D8
    bool RequestState23(u8 priority); // 0x006EE544
    s32 RequestState8(u8 priority, const nn::math::VEC3* target, const math::Angle16& turnStep, u8 turnDirection,
                       f32 arriveDistance); // 0x006EE5A8
    bool RequestState28(u8 priority, s8 isGuest); // 0x006EE614
    bool RequestState14(u8 priority, u16 animId, u8 unknown2C, f32 frame, f32 morphFrames, u8 unknown2D); // 0x006EE68C
    bool RequestState18(u8 priority, const SvFgName* tool); // 0x006EE778
    bool RequestState19(u8 priority, s8 isPkn); // 0x006EE800
    bool RequestState20(u8 priority, s8 isMka); // 0x006EE878
    // the states 0 to 4: 0 the NPC waits (another player's NPC follows its owner), 1 to 3 it walks with the three
    // speeds, 4 it turns
    bool BeginState0(); // 0x006EEBA4
    void UpdateState0(); // 0x006EECC8
    bool BeginState1(); // 0x006EED90
    void UpdateState1(); // 0x006EEDB0
    bool BeginState2(); // 0x006EE994
    void UpdateState2(); // 0x006EE9B4
    bool BeginState3(); // 0x006EE9B8
    void UpdateState3(); // 0x006EE9D8
    bool BeginState4(); // 0x006EE9DC
    void UpdateState4(); // 0x006EEA80
    // the move parameters of the state when it started (and of a waiting request)
    void SetStartParam(const Param* param); // 0x006EEB7C
    // in every frame: the request, the state and the turn of the NPC
    void Update(); // 0x006EE8F0
    // the target of m_Args for the other players (the state, a new counter and the packed position)
    void SyncNetTarget(); // 0x006EDD50
    // requests of the states 24 (the NPC eats), 11 (with the speeds of an object) and 22 (a party popper)
    bool RequestState24(u8 priority); // 0x006EDE14
    bool RequestState11(u8 priority, const u8* speedObject, const nn::math::VEC3* target, f32 arriveDistance,
                        const math::Angle16& turnStep, const Param* moveParam); // 0x006EDE78
    bool RequestState22(u8 priority); // 0x006EDED8
    // the tool of the model changes at once (no animation of the NPC)
    void SetTool(const SvFgName* tool); // 0x006EDF3C
    // (the end of the state 17)
    void EndState17(); // 0x006E78CC

    // the move parameters of the requests of the states 1 to 3
    static Param s_RequestParam;
    // the arrive distances of the requests of the states 1 to 3 (rodata of this file)
    static const f32 ARRIVE_DISTANCES[3];
    // the states (0x0088174C)
    static const StateInfo s_States[STATE_NUM];
    // the sub states of the states 5 to 7 (0x00881AEC) and of the state 11 (0x00881B2C)
    static const UpdateFunc s_SubStates[2];
    static const UpdateFunc s_SubStates11[2];
    // the sub states of the states 8 (0x00881AFC), 9 (0x00881B0C) and 10 (0x00881B1C)
    static const UpdateFunc s_SubStates8[2];
    static const UpdateFunc s_SubStates9[2];
    static const UpdateFunc s_SubStates10[2];
    // (rodata of this file: arguments of TurnOrCall/TurnThenCall)
    static const BeginFunc s_BeginWalk;
    static const BeginFunc s_BeginWalk2;

    u8 m_State;                                // 0x030
    u8 m_Unknown31;                            // 0x031 (STATE_NUM)
    u8 m_Unknown32;                            // 0x032 (STATE_NUM)
    const StateInfo* m_pState;                 // 0x034
    EmoticonActionEx<AudioObjNpc> m_Emoticon;  // 0x038
    u8 m_Unknown444[0x30];                     // 0x444 (not initialized)
    u8 m_RequestState;                         // 0x474 (STATE_NUM: none)
    u8 m_RequestPriority;                      // 0x475
    Args m_RequestArgs;                        // 0x478
    u8 m_RequestUnknown4A8;                    // 0x4A8 (m_Unknown554 when the request was made)
    Args m_Args;                               // 0x4AC of the running state
    bool m_IsInterruptible;                    // 0x4DC
    u8 m_Priority;                             // 0x4DD of the running state
    u16 m_AnimId;                              // 0x4DE HumanAnimName (COUNT: none)
    Args m_StartArgs;                          // 0x4E0 the arguments when the state started
    f32 m_MoveSpeeds[5];                       // 0x510
    u8 m_Unknown524;                           // 0x524
    // the changes of the model that wait for the next state (NULL: none)
    const SvFgName* m_pPendingTops;            // 0x528 (not in the state 17)
    const SvFgName* m_pPendingTool;            // 0x52C (not in the state 18)
    const s8* m_pPendingPkn;                   // 0x530 (not in the state 19)
    const s8* m_pPendingAccessory;             // 0x534 (not in the state 21)
    SeadParticleHandle m_Particle;             // 0x538
    u8 m_SubState;                             // 0x550
    u8 m_Unknown551;                           // 0x551 (2)
    u8 m_Unknown552;                           // 0x552
    bool m_IsHeadPushed;                       // 0x553 (state 17) the head target was pushed (EndState17 removes it)
    u8 m_Unknown554;                           // 0x554
    u8 m_Unknown555;                           // 0x555
};
ASSERT_OFFSET(NpcAction, m_Emoticon, 0x38);
ASSERT_OFFSET(NpcAction, m_RequestState, 0x474);
ASSERT_OFFSET(NpcAction, m_Args, 0x4AC);
ASSERT_OFFSET(NpcAction, m_MoveSpeeds, 0x510);
ASSERT_OFFSET(NpcAction, m_Particle, 0x538);
ASSERT_SIZE(NpcAction::Args, 0x30);
ASSERT_SIZE(NpcAction, 0x558);

// (an angle of 0 in the data of the file of NpcAction; meaning unknown)
extern math::Angle16 g_Unknown9547DC;
// (the angle within which a NPC is turned to a target; a global of another file, meaning unknown)
extern math::Angle16 g_Unknown94E7AC;
// (angles of 0 in the data of the file of NpcAction for the requests of the states 2 and 3; meaning unknown)
extern math::Angle16 g_Unknown9547DE;
extern math::Angle16 g_Unknown9547E0;
// the morph frames of the animations of the NPCs (rodata of this file, read by many files; defined in dSeaDemoCamera.cpp)
extern const f32 g_Unknown8816A4;
// the speeds of the movement kinds of the NPCs (AcNpc::LoadUserData; names are ours)
struct NpcMoveSpeeds
{
    f32 speeds[3]; // 0x00 (NpcAction::m_MoveSpeeds 0..2)
    u32 _C[3];
};
extern NpcMoveSpeeds g_UnknownA843E4[4];
// the first and the last frame of the animation in which a player goes into the dark of a door of a kind (the
// brightness falls from 1 to 0) and comes out of it (it rises from 0 to 1; rodata of the player, read by
// GetDoorEnterFrames/GetDoorExitFrames; kind 3 is also the default of the entrance, kind 1 that of the exit; names are
// ours). The NPCs read kind 0 (NpcAction states 25/26) and the entrance of kind 1 (a building without a door,
// HumanAnimName::NODOOR_IN_1; also 0x6829B0).
extern const u32 PLAYER_DOOR_ENTER_FRAMES_0[2];
extern const u32 PLAYER_DOOR_EXIT_FRAMES_0[2];
extern const u32 PLAYER_DOOR_ENTER_FRAMES_1[2];
extern const u32 PLAYER_DOOR_EXIT_FRAMES_1[2];
extern const u32 PLAYER_DOOR_ENTER_FRAMES_2[2];
extern const u32 PLAYER_DOOR_EXIT_FRAMES_2[2];
extern const u32 PLAYER_DOOR_ENTER_FRAMES_3[2];
extern const u32 PLAYER_DOOR_EXIT_FRAMES_3[2];
extern const u32 PLAYER_DOOR_ENTER_FRAMES_4[2];
extern const u32 PLAYER_DOOR_EXIT_FRAMES_4[2];
extern const u32 PLAYER_DOOR_ENTER_FRAMES_5[2];
extern const u32 PLAYER_DOOR_EXIT_FRAMES_5[2];
