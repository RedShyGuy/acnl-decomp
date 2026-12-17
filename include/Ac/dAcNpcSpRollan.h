#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Ac/dAcNpcSp.h"
#include "Bs/dBsNpcMgr.h"
#include "Npc/dNpcSpTalkRecept.h"
#include "Npc/dNpcSimpleModel.h"
#include "Other/dRollanDemoCamera.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvProcExtern.h"

// Saharah (STR_SPNpc_name; model "cml"): she wanders in the town. After a talk she waits for the player (as the guard
// owner of BsNpcMgr) until the player enters the own house; then she appears in its main room (s_HouseNpcEntry), the
// player pays 3,000 bells, and after leaving the house the house shakes (m_Camera) and she puts new wallpaper and carpet
// into the main room (TalkRecept::Redecorate). The states are a table of begin and update functions (s_States). Class
// name after the RTTI, all other names are ours.
// RTTI 13AcNpcSpRollan @ 0x008CB868
// vtable 0x008EEAB0 (vptr 0x008EEAB8), offset_to_top 0, 89 entries
class AcNpcSpRollan : public ::AcNpcSp
{
public:
    // the talk of Saharah: the flows NPC_Rollan, NPC_Rollan2 (modes 1 to 5), NPC_Rollan3 (in the house) and NPC_Rollan4
    // (the redecoration), the event 7 and the branch 96
    // RTTI N13AcNpcSpRollan10TalkReceptE @ 0x008CD95C
    // vtable 0x008FB204 (vptr 0x008FB20C), offset_to_top 0, 91 entries
    // vtable 0x008FB378 (vptr 0x008FB380), offset_to_top -124, 14 entries
    class TalkRecept : public ::NpcSpTalkRecept
    {
    public:
        // m_Mode: the flow of the next talk, set by the states of AcNpcSpRollan (names after what sets them)
        enum Mode
        {
            MODE_FIRST = 0,         // STATE_WANDER (NPC_Rollan)
            MODE_WAIT = 1,          // STATE_WAIT: she waits for the player
            MODE_UNKNOWN_2 = 2,     // STATE_UNKNOWN_3, AcNpcSpRollan::vf_0x64 (another structure)
            MODE_TOO_FAR = 3,       // STATE_TOO_FAR
            MODE_IDLE = 4,          // STATE_IDLE
            MODE_TIMEOUT = 5,       // STATE_TIMEOUT
            MODE_HOUSE = 6,         // in the house of the player (NPC_Rollan3)
            MODE_REDECORATE = 7,    // in front of the house after it (NPC_Rollan4)
        };

        explicit TalkRecept(AcNpc* npc)
            : NpcSpTalkRecept(npc, -1), m_Mode(MODE_FIRST), m_IsWallpaperUnknown(false), m_IsFlooringUnknown(false),
              m_Timer(0)
        {
        }
        // (the destructor is the one of NpcTalkRecept)
        // 0x00210420 slot 0x04 (deleting dtor)
        ~TalkRecept() override;
        // the name, the flow of m_Mode and the two flags of the main room of the house of the current player
        void vf_0x104() override; // 0x0020EDF4 slot 0x104
        // the item event with the target 1: the 3,000 bells
        void vf_0x108(const Event* event) override; // 0x002103CC slot 0x108
        // the event 7 by m_Mode and the parameter (steps over several frames with GetEventState)
        s32 vf_0x140(u16 param0, u16 param1) override; // 0x0020EF18 slot 0x140
        // the branch 96 by m_Mode and the parameter
        s32 vf_0x144(u32* index, u32 param) override; // 0x0020FEF0 slot 0x144

        // the main room of the house of the current player gets a new wallpaper and carpet (GROUP_SAHARAH at random,
        // the more likely the higher the feng shui counts 1 and 2 of the player, hha::GetFengShuiCounts); the old ones go into the pocket
        void Redecorate(); // 0x002100CC

        AcNpcSpRollan* GetRollan() const { return static_cast<AcNpcSpRollan*>(m_pNpc); }

        u8 m_Mode;                  // 0x275 Mode
        bool m_IsWallpaperUnknown;  // 0x276 Func30F704 of the wallpaper of the main room
        bool m_IsFlooringUnknown;   // 0x277 Func30F704 of its carpet
        s32 m_Timer;                // 0x278 the frames of a walk (90)
        s16 m_PlayerAngle;          // 0x27C the angle the player turns to (in the house)
    };

    // the states (s_States; the names say what a state does where it is clear)
    enum State
    {
        STATE_WAIT = 0,         // she waits for the player (m_Follower); too far: STATE_TOO_FAR, after an hour: STATE_TIMEOUT
        STATE_TIMEOUT = 1,      // the talk with MODE_TIMEOUT
        STATE_TOO_FAR = 2,      // the talk with MODE_TOO_FAR
        STATE_UNKNOWN_3 = 3,    // the talk with MODE_UNKNOWN_2 (vf_0x114)
        STATE_IDLE = 4,         // NpcAction state 0
        STATE_WANDER = 5,       // AcNpcSp::StartWander / UpdateWander
        STATE_HOUSE = 6,        // the talk in the house or after the redecoration
        STATE_UNKNOWN_7 = 7,    // NpcAction state 27 (after a change of the date or before 6:00)
        STATE_UNKNOWN_8 = 8,    // NpcAction state 0 until the demo order 3 ends, then STATE_WANDER
        STATE_NUM = 9,
    };

    // the bytes of Func2FC0D0 that Saharah uses (names are ours)
    enum Flag
    {
        FLAG_WAITING = 1,       // she waits for the player (the event 7 sets it)
        FLAG_REDECORATE = 2,    // the player leaves the house after paying (the event 7 in the house)
        FLAG_IN_HOUSE = 3,      // she goes into the house of the player (vf_0x64)
    };

    // the begin and update function of a state
    struct StateFuncs
    {
        void (AcNpcSpRollan::*begin)();
        void (AcNpcSpRollan::*update)();
    };

    // the parameters (s_Params; the static initializer sets the floats)
    struct Params
    {
        u32 unknown0;       // 0x0 (10; Func5C4E10 after the redecoration)
        f32 unknown4;       // 0x4 (the unit size * 0.2 as a whole number: 6; not read)
        f32 maxDistance;    // 0x8 STATE_WAIT ends when the player is farther away (the unit size * 5)
    };

    AcNpcSpRollan(); // 0x00210DDC
    virtual ~AcNpcSpRollan(); // 0x00210FD4 slot 0x00
    // 0x00210EE0 slot 0x04 (deleting dtor)
    // (not while BsNpcMgr has a player in its rectangles or Func69BA70 holds)
    bool vf_0x48(DemoActor* actor) override; // 0x00713F20 slot 0x48
    // the actor id: only while FLAG_WAITING is set; the house of the own player: she goes into its main room
    // (s_HouseNpcEntry); another structure (not 252, not one whose inside is the stage 165): MODE_UNKNOWN_2
    bool vf_0x64(u32 id) override; // 0x00210C04 slot 0x64
    // (no cockroaches in the house)
    bool StartInitialize() override; // 0x0010A045 slot 0x78
    oml::framework::Result UpdateInitialize() override; // 0x0010A019 slot 0x7C
    // outside: in front of the house after it (FLAG_IN_HOUSE), else wandering; in the house: STATE_HOUSE
    bool EndInitialize() override; // 0x00210434 slot 0x80
    oml::framework::Result UpdateFinalize() override; // 0x0010A06D slot 0x88
    // the talk keeps the camera in MODE_HOUSE and MODE_REDECORATE
    void vf_0x90(u8 message) override; // 0x00210860 slot 0x90
    // a goal of the follower (a: a const nn::math::VEC3*; only in STATE_WAIT)
    s32 SetFollowGoal(const nn::math::VEC3* goal, u32 doorKind) override; // 0x00210BB0 slot 0xC8
    void vf_0x114() override; // 0x00210BF4 slot 0x114
    // the state after a talk
    void vf_0x11C() override; // 0x00210AC4 slot 0x11C
    void vf_0x120() override; // 0x00210890 slot 0x120
    // the update of the state
    bool vf_0x144() override; // 0x00210894 slot 0x144

    // the state: its begin function
    DECOMP_NOINLINE void ChangeState(u32 state); // 0x002109FC

    // the begin and update functions of the states (s_States)
    void BeginStateHouse(); // 0x00210858
    void UpdateStateHouse(); // 0x0021085C
    void BeginStateWander(); // 0x002108DC
    void BeginStateWait(); // 0x002108F0
    void UpdateStateWander(); // 0x00210908
    void UpdateStateWait(); // 0x0021090C
    void BeginStateIdle(); // 0x00210A3C
    void UpdateStateIdle(); // 0x00210A64
    void BeginStateUnknown8(); // 0x00210A68
    void BeginStateTooFar(); // 0x00210A80
    void UpdateStateUnknown8(); // 0x00210A94
    void UpdateStateTooFar(); // 0x00210AC0
    void BeginStateTimeout(); // 0x00210B98
    void UpdateStateTimeout(); // 0x00210BAC
    void BeginStateUnknown3(); // 0x00210BDC
    void UpdateStateUnknown3(); // 0x00210BF0
    void BeginStateUnknown7(); // 0x00210DCC
    void UpdateStateUnknown7(); // 0x00210DD8

    // FLAG_WAITING ends, and the guard of BsNpcMgr if she has it (an inline function of the original)
    void ReleaseGuard()
    {
        Func2FC0D0()[FLAG_WAITING] = false;
        if (BsNpcMgr::s_pInstance->m_GuardOwner == this) {
            BsNpcMgr::s_pInstance->ReleaseGuardOwner(this);
        }
        g_Byte0x951155 = 0;
    }

    static Params s_Params;
    static StateFuncs s_States[STATE_NUM];
    // the entry with which BsNpcMgr creates her in the main room of the house (vf_0x64)
    static stage::NpcEntry s_HouseNpcEntry;

    NpcSimpleModel m_Model;     // 0x1DD4
    TalkRecept m_Recept;        // 0x22A8
    RollanDemoCamera m_Camera;  // 0x2528 the house shakes before the redecoration
    SvTime m_WaitStart;         // 0x2554 STATE_WAIT ends an hour after it (the event 7 sets it)
    u32 m_State;                // 0x255C State
};
ASSERT_OFFSET(AcNpcSpRollan, m_Model, 0x1DD4);
ASSERT_OFFSET(AcNpcSpRollan, m_Recept, 0x22A8);
ASSERT_OFFSET(AcNpcSpRollan::TalkRecept, m_Mode, 0x275);
ASSERT_OFFSET(AcNpcSpRollan::TalkRecept, m_Timer, 0x278);
ASSERT_OFFSET(AcNpcSpRollan::TalkRecept, m_PlayerAngle, 0x27C);
ASSERT_OFFSET(AcNpcSpRollan, m_Camera, 0x2528);
ASSERT_OFFSET(AcNpcSpRollan, m_WaitStart, 0x2554);
ASSERT_OFFSET(AcNpcSpRollan, m_State, 0x255C);
ASSERT_SIZE(AcNpcSpRollan, 0x2560);
