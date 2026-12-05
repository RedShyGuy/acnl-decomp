#pragma once

#include "decomp.h"
#include "Other/dSeaDemoCamera.h"
#include "nn/math/math_Vector3.h"
#include "sead/seadDelegateR.h"

class Actor;
class AcNpcSp;

// The boat trip of Kapp'n (ModuleKappei; class name from sead::DelegateR<SeaDemoCtrl, bool>, everything else is ours):
// Kapp'n cranks the engine of the boat (m_pBoat, AcStrcBoat of ModuleOutdoor) until it starts, the boat rocks at the
// dock, leaves and sails, Kapp'n steering (the frame of KPP_DRIVE_1 follows the turn of the boat), and the camera of the
// boat demo follows it. The work is done in steps (s_Steps) inside the one state of s_States; Calc is the delegate that
// the owner calls every frame.
class SeaDemoCtrl
{
public:
    // the owner (ModuleKappei; its class is not known yet): Kapp'n at +0xF0
    struct Owner
    {
        u8 _unk0[0xF0];
        AcNpcSp* m_pNpc; // 0xF0
    };

    // the steps of the trip (names after what they do)
    enum Step
    {
        STEP_CRANK = 0,   // Kapp'n cranks the engine (3..5 times by a seed from the date), then it runs
        STEP_UNMOOR = 1,  // the boat is untied
        STEP_DEPART = 2,  // the boat sets off (a half swing of speed)
        STEP_SAIL = 3,    // the boat sails, then the camera slows down
        STEP_ARRIVE = 4,  // the boat sails on for 600 frames
        STEP_NUM = 5,
    };

    struct StepFuncs
    {
        void (SeaDemoCtrl::*begin)();
        void (SeaDemoCtrl::*update)();
    };

    struct StateFuncs
    {
        void (SeaDemoCtrl::*begin)();
        bool (SeaDemoCtrl::*update)();
    };

    explicit SeaDemoCtrl(Owner* owner); // 0x001D581C
    ~SeaDemoCtrl(); // 0x001D58AC

    // (the delegate) the update of the state; false
    bool Calc(); // 0x001D5784
    void ChangeState(s32 state); // 0x001D57D8
    // the boat knows this controller
    void RegisterToBoat(); // 0x001D4B00

    // the boat rocks; turn: the turn of the boat this frame (the steering animation of Kapp'n follows it)
    void Rock(s32 turn); // 0x001D49F4
    // the boat floats and (isMoving) sails towards m_Target
    void Move(bool isMoving); // 0x001D4B14
    // the start of the trip: the target in front of the boat, the camera of the boat (setting 29)
    void Start(); // 0x001D4D64

    void BeginStateRun(); // 0x001D4E84
    bool UpdateStateRun(); // 0x001D4FBC
    // (m_pSubUpdate) the boat bobs at the dock
    void UpdateBob(); // 0x001D4EF8

    void BeginStepCrank(); // 0x001D54B0
    void UpdateStepCrank(); // 0x001D55E0
    void BeginStepUnmoor(); // 0x0068F9E0
    void UpdateStepUnmoor(); // 0x001D50C0
    void BeginStepDepart(); // 0x001D51D4
    void UpdateStepDepart(); // 0x001D5288
    void BeginStepSail(); // 0x001D4FB0
    void UpdateStepSail(); // 0x001D5050
    void BeginStepArrive(); // 0x001D51C8
    void UpdateStepArrive(); // 0x001D5264

    static StateFuncs s_States[1];
    static StepFuncs s_Steps[STEP_NUM];

    sead::DelegateR<SeaDemoCtrl, bool> m_Delegate; // 0x00 (Calc)
    SeaDemoCamera m_Camera;                         // 0x10
    Owner* m_pOwner;                                // 0x58
    s32 m_State;                                    // 0x5C (1: none)
    s16 m_Step;                                     // 0x60
    s16 m_Timer;                                    // 0x62 (STEP_CRANK: the cranks left)
    s16 m_BobTimer;                                 // 0x64
    s16 m_Unknown66;                                // 0x66 (only cleared)
    Actor* m_pBoat;                                 // 0x68
    void (SeaDemoCtrl::*m_pSubUpdate)();            // 0x6C
    nn::math::VEC3 m_Velocity;                      // 0x74
    f32 m_Speed;                                    // 0x80
    nn::math::VEC3 m_Target;                        // 0x84 the point the boat steers to
    u16 m_FloatAngle;                               // 0x90
    u16 m_FloatAngle2;                              // 0x92
    u16 m_Unknown94;                                // 0x94
    s16 m_Unknown96;                                // 0x96 (only cleared)
    s16 m_Unknown98;                                // 0x98 (only cleared)
    s16 m_Unknown9A;                                // 0x9A (only cleared)
    s16 m_Unknown9C;                                // 0x9C (only cleared)
    u8 _pad9E[2];
    f32 m_FloatRate;                                // 0xA0
    f32 m_SwingRatio;                               // 0xA4 (bob height / departure speed)
    u16 m_SwingAngle;                               // 0xA8
    u16 m_WaveAngle;                                // 0xAA
    f32 m_Lift;                                     // 0xAC the height of the float above the ground
    f32 m_DriveFrame;                               // 0xB0 the frame of KPP_DRIVE_1
    nn::math::VEC3 m_DockPosition;                  // 0xB4
    nn::math::VEC3 m_StartPosition;                 // 0xC0
};
ASSERT_OFFSET(SeaDemoCtrl, m_Camera, 0x10);
ASSERT_OFFSET(SeaDemoCtrl, m_pBoat, 0x68);
ASSERT_OFFSET(SeaDemoCtrl, m_FloatRate, 0xA0);
ASSERT_SIZE(SeaDemoCtrl, 0xCC);

class NpcBoardingSimpleModel;

// (game globals of other files, meaning unknown)
extern s16 g_Unknown9547E2;
extern const f32 g_Unknown8816A4;

// (CRO imports of ModuleOutdoor: functions of the boat AcStrcBoat, names after the thunk addresses)
void Func14FE18(Actor* boat); // 0x0014FE18 (ModuleOutdoor +0x5E28)
void Func14FE20(Actor* boat, u32 arg); // 0x0014FE20 (ModuleOutdoor +0x63C8)
void Func150300(Actor* boat); // 0x00150300 (ModuleOutdoor +0x55F8)

// (game code of NpcBoardingSimpleModel, not decompiled yet; the model takes the turn of the actor it sits on: +0x4EC
// = the rotation in y of the actor at +0x4E4, +0x4EE = 1; ARMCC inlines it)
void Func331D64(NpcBoardingSimpleModel* model); // 0x00331D64
