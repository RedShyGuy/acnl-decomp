#pragma once

#include "decomp.h"
#include "Ac/dAcFishFieldBase.h"
#include "Object/dObjectState.h"
#include "Other/dSeadParticleHandle.h"

// The shadow of a fish in the field (class name after the RTTI, the rest is ours): the only fish class of the main
// program. It swims in a river (fast to a target, then drifts with the current) or in the sea (slower, around its start
// position), nibbles at a float that comes close enough for the rod of the player (Pick), bites and is hooked (Hit) or
// lets go (Pass / Leave), and flees from players that come close and from the marked units around it (Escape).
// RTTI 12AcFsFdShadow @ 0x008CB388
// vtable 0x008ECE4C (vptr 0x008ECE54), offset_to_top 0, 50 entries
// vtable 0x008ECF20 (vptr 0x008ECF28), offset_to_top -208, 9 entries
// vtable 0x008ECF4C (vptr 0x008ECF54), offset_to_top -396, 2 entries
// vtable 0x008ECF84 (vptr 0x008ECF8C), offset_to_top -524, 11 entries
class AcFsFdShadow : public ::AcFishFieldBase, public ::ObjectState<AcFsFdShadow>
{
public:
    // the states (the index of s_States; also NetFishState::state)
    enum StateId
    {
        STATE_SPEED_UP = 0,   // speeds up toward the target
        STATE_MOVE_S = 1,     // swims to the target in the sea
        STATE_MOVE_R = 2,     // swims to the target in a river
        STATE_SPEED_DOWN = 3, // slows down
        STATE_DRIFT_S = 4,    // drifts in the sea
        STATE_DRIFT_R = 5,    // drifts with the current of a river
        STATE_ESCAPE = 6,     // flees and fades out
        STATE_PICK = 7,       // nibbles at the float of m_HolderPlayer
        STATE_HIT = 8,        // hooked: it pulls the float around the player
        STATE_PASS = 9,       // gone after the bite was missed (fades out)
        STATE_LEAVE = 10,     // leaves the float
        STATE_DELETE = 11,    // fades out and ends
        STATE_CREATE = 12,    // fades in
        STATE_NUM = 13,
    };

    // the steps of STATE_PICK
    enum PickStep
    {
        PICK_STEP_APPROACH = 0, // swims to the float and nibbles when it is close
        PICK_STEP_WAIT = 1,     // pushed back, until it stops
        PICK_STEP_BACK = 2,     // waits, then swims at the float again
        PICK_STEP_BITE = 10,    // bites for m_BiteFrames frames
    };

    // a count of frames up to an end
    struct Timer
    {
        Timer() : count(0), end(0) {}
        void Set(s32 frames)
        {
            count = 0;
            end = frames;
        }
        // counts up to the end; true when it is reached
        bool Update()
        {
            if (count < end) {
                count++;
            }
            return count >= end;
        }
        bool IsDone() const { return count >= end; }

        s32 count; // 0x0
        s32 end;   // 0x4
    };

    AcFsFdShadow(); // 0x001ED99C
    virtual ~AcFsFdShadow(); // 0x001EDA58 slot 0x00
    // 0x001EDA44 slot 0x04 (deleting dtor)
    // the name of the state
    const char* vf_0x48() override; // 0x00712574 slot 0x48
    // the state, the end after the fish was out of view (or far from all players) for a while, the escape from the
    // marked units around it; the fish of another console follows its net state; the speed of the animation, the
    // sounds and the fin wave
    void PreMove() override; // 0x001ECD08 slot 0x60
    // the move (the fish of another console chases its net position), the fade by the distance from the camera
    void Move() override; // 0x001EC740 slot 0x64
    void OnModelCreated() override; // 0x002FDF5C slot 0x6C
    // the first state: STATE_CREATE
    void SetupModel() override; // 0x001EC008 slot 0x70
    // the bite: hooked (STATE_HIT) when it bites in STATE_PICK and the fish can be landed
    bool Hook() override; // 0x001EBC8C slot 0x9C
    // hooked long enough: the item is shown and the fish ends
    bool Land() override; // 0x001EB41C slot 0xA0
    SvFgName GetCaughtItem() const override; // 0x00712598 slot 0xA4
    // STATE_PICK, STATE_HIT, STATE_PASS or STATE_LEAVE
    bool IsAtFloat() override; // 0x001EB3F4 slot 0xA8
    // the own float takes it (STATE_PICK) when it is free, else the fish leaves it
    void TakeOver() override; // 0x001EC200 slot 0xAC
    void GiveBack(u8 player) override; // 0x001EC370 slot 0xB0
    // the timers, the river or sea values, the angle of the current and the fin wave
    void SetupShadow() override; // 0x001EA180 slot 0xBC
    void CleanupShadow() override; // 0x001EA3D4 slot 0xC0
    // the state and the target of the net state
    void SyncNetState() override; // 0x001EBBCC slot 0xC4

    // the fish flees from player when it is closer than 2.5 units (BsFishFieldMgr::Calc)
    void FleeFromPlayer(u8 player); // 0x001EAAFC

    // the place of a fish of the field (g_FishPlaceFuncs): a unit of IsFishUnit, facing against the current
    static bool Place(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id, bool isRiver); // 0x001EB380
    // a fish of category can swim in the unit (AcObjectBase::FishUnitTest)
    static bool IsFishUnit(const s32* units, u8 id, u8 category); // 0x001E96EC

    typedef ObjectState<AcFsFdShadow>::State State;
    using ObjectState<AcFsFdShadow>::m_State;

    // the states (ObjectState)
    static const State s_States[STATE_NUM];

    void EnterSpeedUp();    // 0x001EC2CC
    void UpdateSpeedUp();   // 0x001EBDBC
    void ExitSpeedUp();     // 0x001EBF38
    void EnterMoveS();      // 0x001EBFD0
    void UpdateMoveS();     // 0x001EB0EC
    void ExitMoveS();       // 0x001EBB74
    void EnterMoveR();      // 0x0027DD14
    void UpdateMoveR();     // 0x001EADDC
    void ExitMoveR();       // 0x001EBB70
    void EnterSpeedDown();  // 0x001EC3AC
    void UpdateSpeedDown(); // 0x001EC01C
    void ExitSpeedDown();   // 0x001EC2C8
    void EnterDriftS();     // 0x001EC14C
    void UpdateDriftS();    // 0x001EB900
    void ExitDriftS();      // 0x001EBE74
    void EnterDriftR();     // 0x001EC0FC
    void UpdateDriftR();    // 0x001EB6A8
    void ExitDriftR();      // 0x001EBE70
    void EnterEscape();     // 0x001EC19C
    void UpdateEscape();    // 0x001EBAC0
    void ExitEscape();      // 0x001EBE78
    void EnterPick();       // 0x001EBEB4
    void UpdatePick();      // 0x001EA5A4
    void ExitPick();        // 0x001EB36C
    void EnterHit();        // 0x001EBB78
    void UpdateHit();       // 0x001EA3FC
    void ExitHit();         // 0x001EAAEC
    void EnterPass();       // 0x001EBE7C
    void UpdatePass();      // 0x001EA530
    void ExitPass();        // 0x001EB368
    void EnterLeave();      // 0x001EBF3C
    void UpdateLeave();     // 0x001EAC80
    void ExitLeave();       // 0x0027DA34
    void EnterDelete();     // 0x0027E110
    void UpdateDelete();    // 0x001EB658
    void ExitDelete();      // 0x001EBE6C
    void EnterCreate();     // 0x001EC0CC
    void UpdateCreate();    // 0x001EB4A8
    void ExitCreate();      // 0x001EBE68

    // a free float of a player in the range of its rod: the fish takes it (STATE_PICK)
    bool TryTakeFloat(); // 0x001ED654
    // the next target: back to the start position when it is too far away, else ahead (in a river with the current)
    void ChooseTarget(); // 0x001EC3CC
    // a ripple on the surface at position (unless one is running)
    void SpawnRipple(const nn::math::VEC3* position); // 0x001EBD10
    // (inline) only the console that moves the fish changes its state
    void ChangeStateIfMine(s32 state)
    {
        if (IsMyFish()) {
            ChangeState(state);
        }
    }
    // (inline) turns the rotation y toward target by at most step
    void ChaseRotation(s16 target, s16 step)
    {
        ssys::ma::ChaseAngle(reinterpret_cast<s16*>(&m_PrevRotation.y.value), target, step);
    }
    // (inline) the fin wave ends
    void KillFinWave()
    {
        if (m_FinWave.GetEmitterSet() != NULL) {
            m_FinWave.Kill();
        }
    }

    Timer m_Timer;            // 0x198 of the state
    Timer m_LifeTimer;        // 0x1A0 out of view after it was seen: the fish ends
    Timer m_PlayerCheckTimer; // 0x1A8 the fish ends when all players are far away
    f32 m_TargetSpeed;        // 0x1B0
    f32 m_SpeedStep;          // 0x1B4
    f32 m_DriftStep;          // 0x1B8 the move of a drift each frame (backwards)
    f32 m_LookAhead;          // 0x1BC the distance of the water test ahead in STATE_MOVE_R
    f32 m_SideOffset;         // 0x1C0 the distance of the water tests to the sides in STATE_MOVE_R
    s32 m_FadeAlpha;          // 0x1C4 of the buffer (by the distance from the camera) and the fade out
    s16 m_Alpha;              // 0x1C8 of the fade in
    s16 m_TargetAngle;        // 0x1CA
    s16 m_TurnStep;           // 0x1CC
    u8 m_NibbleCount;         // 0x1CE the nibbles at the float in STATE_PICK
    bool m_IsSeaFish;         // 0x1CF counted as a sea fish of BsFishFieldMgr (else as a river fish)
    SeadParticleHandle m_FinWave; // 0x1D0 the wave of a fin on the surface (FishParam::shadowResource 1)
    SeadParticleHandle m_Ripple;  // 0x1E8
    union
    {
        u16 m_BiteFrames; // 0x200 STATE_PICK: the frames of the bite (by the rod)
        s16 m_HitAngle;   // 0x200 STATE_HIT: the angle around the player
    };
    u8 m_PickStep;     // 0x202 PickStep
    u8 m_SpeedUpCount; // 0x203 the speed ups left until ChooseTarget
    bool m_WasVisible; // 0x204
    bool m_HasFinWave; // 0x205
    bool m_IsSplashed; // 0x206 the splash at the float was played
    bool m_IsBlocked;  // 0x207 the water test failed: the next target is the start position (sea)
    s16 m_NetAngle;    // 0x208 the rotation y of the net state
};
ASSERT_OFFSET(AcFsFdShadow, m_Timer, 0x198);
ASSERT_OFFSET(AcFsFdShadow, m_TargetSpeed, 0x1B0);
ASSERT_OFFSET(AcFsFdShadow, m_FadeAlpha, 0x1C4);
ASSERT_OFFSET(AcFsFdShadow, m_IsSeaFish, 0x1CF);
ASSERT_OFFSET(AcFsFdShadow, m_FinWave, 0x1D0);
ASSERT_OFFSET(AcFsFdShadow, m_Ripple, 0x1E8);
ASSERT_OFFSET(AcFsFdShadow, m_BiteFrames, 0x200);
ASSERT_OFFSET(AcFsFdShadow, m_PickStep, 0x202);
ASSERT_OFFSET(AcFsFdShadow, m_IsBlocked, 0x207);
ASSERT_OFFSET(AcFsFdShadow, m_NetAngle, 0x208);
