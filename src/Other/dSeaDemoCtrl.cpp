#include "Other/dSeaDemoCtrl.h"
#include "Npc/dNpcBoardingSimpleModel.h"
#include "Ac/dAcNpc.h"
#include "Ac/dAcNpcSp.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "Audio/dAudioObj1.h"
#include "Bs/dBsStrcMgr.h"
#include "Camera/camera_Api.h"
#include "Human/dHumanAnimName.h"
#include "Human/dHumanModel.h"
#include "Npc/dNpcBoardingSimpleModel.h"
#include "Other/dActor.h"
#include "Sound/dSoundMgr.h"
#include "field/dFdInfo.h"
#include "math/dRandom.h"
#include "nn/math/math_Api.h"
#include "sead/seadMathCalcCommon.h"
#include "stage/stage_Extern.h"
#include "ssys/ma/ma_Math.h"
#include "time/time_Api.h"

// (a game global of another file, meaning unknown; defined here until its owner is written)
// 0x009547E2
s16 g_Unknown9547E2;

// 0x009582C8
SeaDemoCtrl::StateFuncs SeaDemoCtrl::s_States[1] = {
    {&SeaDemoCtrl::BeginStateRun, &SeaDemoCtrl::UpdateStateRun},
};
// 0x009582D8
SeaDemoCtrl::StepFuncs SeaDemoCtrl::s_Steps[STEP_NUM] = {
    {&SeaDemoCtrl::BeginStepCrank, &SeaDemoCtrl::UpdateStepCrank},
    {&SeaDemoCtrl::BeginStepUnmoor, &SeaDemoCtrl::UpdateStepUnmoor},
    {&SeaDemoCtrl::BeginStepDepart, &SeaDemoCtrl::UpdateStepDepart},
    {&SeaDemoCtrl::BeginStepSail, &SeaDemoCtrl::UpdateStepSail},
    {&SeaDemoCtrl::BeginStepArrive, &SeaDemoCtrl::UpdateStepArrive},
};

namespace {
// the members of the boat (AcStrcBoat of ModuleOutdoor) that the controller uses, from +0x2EB0 (names are ours)
struct BoatPart
{
    SeaDemoCtrl* ctrl;       // 0x00 (0x2EB0)
    u8 _unk4[0x70];
    u8 sound[0x60];          // 0x74 (0x2F24) an AudioObj1
    u32 soundId;             // 0xD4 (0x2F84)
    u8 _unkD8[4];
    bool isEngineSound;      // 0xDC (0x2F8C) (cleared at a crank and at the departure, set when the engine runs)
};

inline BoatPart* GetBoatPart(Actor* boat)
{
    return reinterpret_cast<BoatPart*>(reinterpret_cast<u8*>(boat) + 0x2EB0);
}

inline AcNpc* GetNpc(const SeaDemoCtrl* ctrl)
{
    return reinterpret_cast<AcNpc*>(ctrl->m_pOwner->m_pNpc);
}

// the model of the special NPC at +0x1DD4 (Kapp'n: an NpcBoardingSimpleModel; the layout of AcNpcSp is not written yet)
inline NpcBoardingSimpleModel* GetBoardingModel(AcNpc* npc)
{
    return reinterpret_cast<NpcBoardingSimpleModel*>(reinterpret_cast<u8*>(npc) + 0x1DD4);
}


// the target 8 units in front of the boat
inline void SetTargetAhead(SeaDemoCtrl* ctrl, Actor* boat)
{
    ctrl->m_Target = boat->m_Position;
    nn::math::VEC3 ahead(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_XF * 8.0f);
    ssys::ma::RotateY(&ahead, boat->m_Rotation.y.value);
    sead::Vector3CalcCtr<f32>::add(ctrl->m_Target, ctrl->m_Target, ahead);
}

inline void ChangeStep(SeaDemoCtrl* ctrl, s16 step)
{
    (ctrl->*SeaDemoCtrl::s_Steps[step].begin)();
    ctrl->m_Step = step;
}
} // namespace

// 0x001D49F4 (name is ours)
void SeaDemoCtrl::Rock(s32 turn)
{
    if (turn < -512) {
        turn = -512;
    } else if (turn > 512) {
        turn = 512;
    }
    f32 base = 4.0f + static_cast<f32>(512 - turn) * (1.0f / 1024.0f) * 31.0f;
    m_WaveAngle += 2048;
    ssys::ma::Chase(&m_DriveFrame, base + nn::math::SinIdx(m_WaveAngle) * 4.0f, 1.0f);
    HumanModel* model = GetNpc(this)->m_pModel;
    if (model->m_AnimIds[0] == HumanAnimName::KPP_DRIVE_1) {
        model->SetAnimFrame(0, m_DriveFrame);
    } else {
        model->PlayAnim(HumanAnimName::KPP_DRIVE_1, 2, 2, 20.0f, 0.0f, 16.0f, NULL, 0);
    }
}

// 0x001D4B00 (name is ours)
void SeaDemoCtrl::RegisterToBoat()
{
    GetBoatPart(m_pBoat)->ctrl = this;
}

// 0x001D4B14 (name is ours)
void SeaDemoCtrl::Move(bool isMoving)
{
    Actor* boat = m_pBoat;
    nn::math::VEC3_* position = &boat->m_Position;
    math::Angle16Vec3* rotation = &boat->m_Rotation;
    f32 lift = 3.0f + (0.5f + nn::math::SinIdx(m_FloatAngle2) * 0.5f) * 3.0f;
    f32 target = 28.0f + lift * (0.5f + nn::math::CosIdx(m_FloatAngle) * 0.5f) + m_Lift;
    ssys::ma::ChaseScale(&position->y, target, m_FloatRate, 2.0f);
    m_FloatAngle += 1300;
    s32 turn = 0;
    if (isMoving) {
        ssys::ma::ChaseScale(&m_FloatRate, 1.0f, 0.1f, 0.03f);
        ssys::ma::Chase(&m_Speed, 0.125f, 0.05f);
        nn::math::VEC3 push(0.0f, 0.0f, m_Speed);
        ssys::ma::RotateY(&push, rotation->y.value);
        m_Velocity.x += push.x;
        m_Velocity.y += push.y;
        m_Velocity.z += push.z;
        m_Velocity.x *= 0.925f;
        m_Velocity.y *= 0.925f;
        m_Velocity.z *= 0.925f;
        math::Angle16 angle = Actor::CalcAngleY(position, &m_Target);
        turn = static_cast<s16>(angle.value - rotation->y.value);
        ssys::ma::ChaseDivide(reinterpret_cast<s16*>(&rotation->y.value), angle.value, 8, 512);
        m_Target = *position;
        nn::math::VEC3 ahead(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_XF * 8.0f);
        ssys::ma::RotateY(&ahead, rotation->y.value);
        sead::Vector3CalcCtr<f32>::add(m_Target, m_Target, ahead);
        ssys::ma::ChaseScale(&m_Target.x, position->x, 0.2f, 8.0f);
        position->x += m_Velocity.x;
        position->y += m_Velocity.y;
        position->z += m_Velocity.z;
    }
    Rock(turn);
}

// 0x001D4D64 (name is ours)
void SeaDemoCtrl::Start()
{
    Actor* boat = m_pBoat;
    SetTargetAhead(this, boat);
    m_FloatAngle = 0;
    m_FloatAngle2 = 0;
    m_Unknown96 = 0;
    m_Unknown98 = 0;
    m_Speed = 0.0f;
    m_FloatRate = 0.25f;
    m_Unknown9A = 0;
    m_Unknown9C = 0;
    m_SwingRatio = 0.0f;
    m_SwingAngle = 0;
    m_DockPosition = boat->m_Position;
    m_StartPosition = boat->m_Position;
    m_BobTimer = 100;
    m_Camera.Initialize(m_pBoat, 29, &VEC3_ZERO, SeaDemoCamera::STATE_FOLLOW_LIMITED);
    Func14FE18(boat);
}

// 0x001D4E84 (name is ours)
void SeaDemoCtrl::BeginStateRun()
{
    if (BsStrcMgr::s_InitState == BsStrcMgr::INIT_STATE_READY && BsStrcMgr::s_pInstance != NULL) {
        m_pBoat = BsStrcMgr::s_pInstance->GetBoat();
        ChangeStep(this, STEP_CRANK);
    }
}

// 0x001D4EF8 (name is ours)
void SeaDemoCtrl::UpdateBob()
{
    if (m_BobTimer > 0) {
        m_BobTimer--;
    }
    if (m_BobTimer <= 70) {
        if (m_BobTimer > 45) {
            ssys::ma::ChaseScale(&m_SwingRatio, 0.3f, 0.5f, 1.0f);
        } else {
            ssys::ma::ChaseScale(&m_SwingRatio, 0.0f, 0.125f, 0.5f);
        }
        Actor* boat = m_pBoat;
        m_SwingAngle += 0x5DB0;
        boat->m_Position = m_DockPosition;
        boat->m_Position.y += m_SwingRatio * nn::math::SinIdx(m_SwingAngle);
    }
}

// 0x001D4FB0 (name is ours)
void SeaDemoCtrl::BeginStepSail()
{
    m_Timer = 45;
}

// 0x001D4FBC (name is ours)
bool SeaDemoCtrl::UpdateStateRun()
{
    if (m_Step < STEP_NUM) {
        (this->*s_Steps[m_Step].update)();
        if (m_pSubUpdate != NULL) {
            (this->*m_pSubUpdate)();
        }
    }
    return false;
}

// 0x001D5050 (name is ours)
void SeaDemoCtrl::UpdateStepSail()
{
    Move(true);
    if (--m_Timer == 0) {
        m_Camera.ChangeState(SeaDemoCamera::STATE_FOLLOW_LIMITED_SLOW);
        ChangeStep(this, STEP_ARRIVE);
    }
}

// 0x001D50C0 (name is ours)
void SeaDemoCtrl::UpdateStepUnmoor()
{
    s16 timer = --m_Timer;
    if (timer > 70) {
        return;
    }
    if (timer == 70) {
        GetNpc(this)->m_Action.RequestState4(0, reinterpret_cast<const s16*>(&m_pBoat->m_Rotation.y.value),
                                              &g_Unknown9547E2, 0, g_Unknown8816A4);
    }
    NpcAction& action = GetNpc(this)->m_Action;
    if (action.m_State == 4) {
        if (action.m_IsInterruptible) {
            action.RequestState13(0, HumanAnimName::KPP_DRIVE_1, 2, 20.0f, 16.0f, 0);
        }
    } else {
        Rock(0);
    }
    if (m_Timer <= 0) {
        ChangeStep(this, STEP_DEPART);
    }
}

// 0x001D51C8 (name is ours)
void SeaDemoCtrl::BeginStepArrive()
{
    m_Timer = 600;
}

// 0x001D51D4 (name is ours)
void SeaDemoCtrl::BeginStepDepart()
{
    m_pSubUpdate = NULL;
    m_SwingRatio = 0.0f;
    m_SwingAngle = 0;
    m_Lift = 0.0f;
    m_Velocity = VEC3_ZERO;
    m_FloatAngle = 600;
    Func14FE20(m_pBoat, 1);
    GetBoatPart(m_pBoat)->isEngineSound = false;
    SoundMgr::PlaySound(SE_OBJ_SHIP_LEAVE, 0.0f);
}

// 0x001D5264 (name is ours)
void SeaDemoCtrl::UpdateStepArrive()
{
    if (--m_Timer > 0) {
        Move(true);
    }
}

// 0x001D5288 (name is ours)
void SeaDemoCtrl::UpdateStepDepart()
{
    Move(false);
    Actor* boat = m_pBoat;
    nn::math::VEC3_* position = &boat->m_Position;
    math::Angle16Vec3* rotation = &boat->m_Rotation;
    SetTargetAhead(this, boat);
    s16 oldAngle = static_cast<s16>(m_SwingAngle);
    m_SwingAngle += 1024;
    m_SwingRatio = 0.5f - nn::math::CosIdx(m_SwingAngle) * 0.5f;
    nn::math::VEC3 push(0.0f, 0.0f, m_SwingRatio * 1.5f);
    ssys::ma::RotateY(&push, rotation->y.value);
    if (std::sqrt(push.x * push.x + push.z * push.z) >
        std::sqrt(m_Velocity.x * m_Velocity.x + m_Velocity.z * m_Velocity.z)) {
        m_Velocity = push;
    } else {
        m_Velocity.x = m_Velocity.x * 0.95f + push.x * 0.05f;
        m_Velocity.y = m_Velocity.y * 0.95f + push.y * 0.05f;
        m_Velocity.z = m_Velocity.z * 0.95f + push.z * 0.05f;
    }
    position->x += m_Velocity.x;
    position->y += m_Velocity.y;
    position->z += m_Velocity.z;
    m_Lift = m_SwingRatio * 4.0f;
    rotation->x.value = static_cast<u16>(static_cast<s32>(m_SwingRatio * -800.0f));
    // the half swing is done when the angle comes back to the positive half
    if (oldAngle < 0 && static_cast<s16>(m_SwingAngle) >= 0) {
        ChangeStep(this, STEP_SAIL);
    }
}

// 0x001D54B0 (name is ours)
void SeaDemoCtrl::BeginStepCrank()
{
    AcNpc* npc = GetNpc(this);
    s16 angle = static_cast<s16>(m_pBoat->m_Rotation.y.value - 0x7107);
    GetBoardingModel(npc)->StartTurning();
    npc->m_Action.RequestState4(0, &angle, &g_Unknown9547E2, 0, g_Unknown8816A4);
    npc->m_HeadCtrl.LookAtNothing(1);
    nn::fnd::DateTimeParameters now = time::GetSavedTime();
    m_DriveFrame = 20.0f;
    m_WaveAngle = 0;
    m_Unknown66 = 0;
    // a seed from the date and the time of the save
    math::Random random(now.year + now.month * 10 + now.day * 100 + now.hour * 10000 + now.minute * 1000000);
    m_Timer = static_cast<s16>(static_cast<s32>(random.GetF32() * 3.0f) + 3);
    if (audio::bgm::GetTrackMixer()->IsMixActive(audio::bgm::TrackMixer::MIX_UNKNOWN_34)) {
        audio::bgm::GetTrackMixer()->RemoveMix(audio::bgm::TrackMixer::MIX_UNKNOWN_34);
    }
}

// 0x001D55E0 (name is ours)
void SeaDemoCtrl::UpdateStepCrank()
{
    Actor* boat = m_pBoat;
    AcNpc* npc = GetNpc(this);
    NpcAction& action = npc->m_Action;
    HumanModel* model = npc->m_pModel;
    if (action.m_State == 4) {
        if (action.m_IsInterruptible) {
            GetBoatPart(boat)->isEngineSound = false;
            action.RequestState13(0, HumanAnimName::KPP_SET_1, 2, 27.0f, g_Unknown8816A4, 0);
        }
        return;
    }
    if (action.m_State != 13 || model->m_AnimIds[0] != HumanAnimName::KPP_SET_1 || !model->IsAnimFinished(0) ||
        model->IsAnimMorphing(0)) {
        return;
    }
    if (--m_Timer > 0) {
        if (m_Timer > 1) {
            GetBoatPart(boat)->isEngineSound = false;
            reinterpret_cast<AudioObj1*>(GetBoatPart(boat)->sound)->StartSound(SE_OBJ_SHIP_ENGINE_CRANK);
        } else {
            GetBoatPart(boat)->isEngineSound = true;
            GetBoatPart(boat)->soundId = SE_OBJ_SHIP_ENGINE_START;
            Start();
            m_pSubUpdate = &SeaDemoCtrl::UpdateBob;
        }
        action.RequestState13(0, HumanAnimName::KPP_SET_1, 2, 0.0f, g_Unknown8816A4, 1);
    } else {
        ChangeStep(this, STEP_UNMOOR);
    }
}

// 0x0068F9E0 (name is ours; in the area of the camera functions)
void SeaDemoCtrl::BeginStepUnmoor()
{
    m_Timer = 100;
    Func150300(m_pBoat);
    // (the original falls into camera::SetTargetInterface: the game camera follows the camera of the boat)
    camera::SetTargetInterface(&m_Camera, 0, 0);
}

// 0x001D5784 (name is ours)
bool SeaDemoCtrl::Calc()
{
    if (m_State >= 1) {
        return false;
    }
    (this->*s_States[m_State].update)();
    return false;
}

// 0x001D57D8 (name is ours)
void SeaDemoCtrl::ChangeState(s32 state)
{
    (this->*s_States[state].begin)();
    m_State = state;
}

// 0x001D581C (name is ours)
SeaDemoCtrl::SeaDemoCtrl(Owner* owner)
    : m_Delegate(this, &SeaDemoCtrl::Calc), m_Camera(), m_pOwner(owner), m_State(1), m_pBoat(NULL),
      m_pSubUpdate(NULL)
{
}

// 0x001D58AC (name is ours)
SeaDemoCtrl::~SeaDemoCtrl()
{
    // empty (in the original too)
}
