#pragma once

#include "decomp.h"
#include "Road/dRoadSearchCand.h"
#include "Ac/dAcNpc.h"

class HumanModel;

// The following of the player by a special NPC (Katie and Saharah; the namespace after the RTTI of its callbacks
// FollowerAStarForeachCB and FollowerRoadSearchAgent, all other names are ours). The NPC walks straight to the player
// when nothing blocks the way, else along a path of a road search in a window of 15 x 15 units around it. At the end it
// walks to a goal (a door) and goes in.
namespace nnmfolw {

// the way from from to to is free: in steps of one unit along the line, the unit and the units beside it (half a unit
// to the left and to the right) are neither blocked by a field object (SvFgName::Func2FE8D8), nor by Func51FDB8, nor by
// the rectangles BsNpcMgr::m_UnknownF0F4, nor by an actor of BsNpcMgr::m_ActorUnits
bool IsStraightWayFree(const nn::math::VEC3* from, const nn::math::VEC3* to); // 0x006A7F64
// the same walk: out is the last free position of the way (false: none, or out is NULL)
bool FindStraightWayEnd(nn::math::VEC3* out, const nn::math::VEC3* from, const nn::math::VEC3* to); // 0x006A839C

// the search of the next position towards the player
class FollowerSearch : public RoadSearchCand<15, 15, IRootLocateRelative>
{
public:
    // the search frames after which UpdateTarget gives up
    static const s32 MAX_FRAMES = 600;
    // from that many frames on, the direct way is checked again in every frame
    static const s32 DIRECT_CHECK_FRAMES = 4;
    // the root of the window lies that many units before the start
    static const s32 ROOT_OFFSET = 7;

    FollowerSearch(); // 0x006A8D58

    // the next position on the way from position to goal (false: none, or the target is reached)
    bool UpdateTarget(nn::math::VEC3* out, const nn::math::VEC3* position, const nn::math::VEC3* goal); // 0x006A87EC
    // a new target: goal itself when the way is free, else the second unit of the path of the road search (false: none)
    bool SearchTarget(const nn::math::VEC3* position, const nn::math::VEC3* goal); // 0x006A8924

    // (inline) the next node of the path that was found (NULL: none)
    RoadSearchNode* PopPathNode()
    {
        RoadSearchNode* node = m_pResult;
        if (node != NULL) {
            m_pResult = node->next;
        }
        return node;
    }

    nn::math::VEC3 m_Target; // 0x1208 the position the NPC walks to
    bool m_HasTarget;        // 0x1214 m_Target is a unit of the path
    bool m_IsDirect;         // 0x1215 m_Target is the goal (the way was free)
    u8 _1216[2];
    s32 m_Frames;            // 0x1218 the frames since SearchTarget
};
ASSERT_OFFSET(FollowerSearch, m_Target, 0x1208);
ASSERT_SIZE(FollowerSearch, 0x121C);

// the follower of a NPC
class Follower : public FollowerSearch
{
public:
    // the speeds and distances of the following (by the user data "move" of the model)
    struct Param
    {
        f32 slowSpeed;       // 0x00 the speeds of the movement animations (NpcAction::UpdateMoveAnim2)
        f32 middleSpeed;     // 0x04
        f32 fastSpeed;       // 0x08
        f32 middleStartRate; // 0x0C the animation speed of the middle movement at slowSpeed
        f32 fastMaxRate;     // 0x10 the highest animation speed of the fast movement
        f32 nearDistance;    // 0x14 nearer to the player, the NPC stops
        f32 startDistance;   // 0x18 farther from the player, the NPC starts to follow
        f32 farDistance;     // 0x1C from it on, the NPC walks with maxSpeed
        f32 maxSpeed;        // 0x20
    };
    ASSERT_SIZE(Param, 0x24);

    // m_State (s_StateFuncs)
    enum State
    {
        STATE_WAIT = 0,       // the NPC looks at the player until it is too far away
        STATE_TURN = 1,       // the NPC turns to the player
        STATE_FOLLOW = 2,     // the NPC walks to the player
        STATE_GO_TO_GOAL = 3, // the NPC walks to m_Goal and goes in (m_Step)
        STATE_NUM = 4,
    };
    // m_Step (STATE_GO_TO_GOAL)
    enum Step
    {
        STEP_WALK = 0,     // along the path
        STEP_NO_PATH = 1,  // there is no path (the NPC stays)
        STEP_APPROACH = 2, // to the goal itself
        STEP_WAIT = 3,     // the path ended early: the NPC waits for WAIT_FRAMES
        STEP_TURN = 4,     // the NPC turns to the door
        STEP_ENTER = 5,    // the NPC goes in and fades out
        STEP_BLOCKED = 6,  // another NPC stands behind the door
    };
    // the kinds of the user data "move" (the index of s_Params is kind + 1)
    static const u8 KIND_DEFAULT = 1;
    static const u8 KIND_NUM = 4;
    // the frames of STATE_GO_TO_GOAL before the NPC walks to the goal itself
    static const u16 WAIT_FRAMES = 40;

    explicit Follower(AcNpc* npc); // 0x0026B89C

    // the speed and the kind of the following by the model (always 0)
    s32 Setup(HumanModel* model); // 0x0026AC74
    // the NPC walks to goal and goes in (STATE_GO_TO_GOAL)
    void SetGoal(const nn::math::VEC3* goal); // 0x0026B3B4
    // the NPC stops (STATE_WAIT)
    void Stop(); // 0x0026B414
    // the state of the frame (false: STATE_WAIT)
    bool Update(); // 0x0026B444

    // the states
    void UpdateWait(); // 0x0026B790
    void UpdateTurn(); // 0x0026B6E8
    void UpdateFollow(); // 0x0026AD90
    void UpdateGoToGoal(); // 0x0026B080
    // the path to the goal is searched (STATE_GO_TO_GOAL)
    void StartGoToGoal(); // 0x0026ADE0
    // the NPC walks towards the player (canSearch: a new target may be searched at once; false: too near, or no way)
    bool Follow(bool canSearch); // 0x0026B4A0
    // no NPC stands one unit behind the goal (the functor CheckEnterStrc; the copy of an inline function)
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool CanEnterStrc(); // 0x007196A0

    // the parameters: [0] at construction, [kind + 1] after Setup
    static Param s_Params[KIND_NUM + 1];
    // the distance in x and z at which a target counts as reached
    static f32 s_ArriveDistance;
    // the steps of the animation NODOOR_IN_1 (STEP_ENTER)
    static AcNpc::AnimData s_EnterAnim;
    static const f32 ENTER_STEP_FRAMES[4];
    // the states
    static void (Follower::*s_StateFuncs[STATE_NUM])();

    AcNpc* m_pNpc;         // 0x121C
    s32 m_State;           // 0x1220 State
    f32 m_Speed;           // 0x1224 (HumanModel::Func70B860)
    u8 m_Kind;             // 0x1228 (user data "move", KIND_DEFAULT)
    Param m_Param;         // 0x122C
    nn::math::VEC3 m_Goal; // 0x1250
    u16 m_Timer;           // 0x125C the frames of STATE_GO_TO_GOAL
    u8 m_Step;             // 0x125E Step
    u8 _125F;
};
ASSERT_OFFSET(Follower, m_pNpc, 0x121C);
ASSERT_OFFSET(Follower, m_Param, 0x122C);
ASSERT_OFFSET(Follower, m_Goal, 0x1250);
ASSERT_SIZE(Follower, 0x1260);

} // namespace nnmfolw
