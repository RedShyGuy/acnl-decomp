// Shrunk before Club LOL (AcNpcSpPreSisyo): the steps of the initialization are Thumb code
// (at the end of the file), the talk is in dAcNpcSpPreSisyo_TalkRecept.cpp.
#include "Ac/dAcNpcSpPreSisyo.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "demo/demo_Api.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "Npc/dNpcAction.h"
#include "Other/dAStarForeachPreSisyoCB.h"
#include "Other/dDemoActor.h"
#include "presisyo/dAcNpcSpPreSisyoHioNode.h"
#include "Road/dRoadSearchDefaultAgent.h"
#include "Sound/sound_Extern.h"
#include "stage/stage_Api.h"

// 0x0094EC94
AcNpcSpPreSisyo::StateFuncs AcNpcSpPreSisyo::s_States[STATE_NUM] = {
    {&AcNpcSpPreSisyo::BeginStateWaitDemo, &AcNpcSpPreSisyo::UpdateStateWaitDemo},
    {&AcNpcSpPreSisyo::BeginStateWander, &AcNpcSpPreSisyo::UpdateStateWander},
    {&AcNpcSpPreSisyo::BeginStateStand, &AcNpcSpPreSisyo::UpdateStateStand},
};

namespace {
// 0x0094EC90
presisyo::AcNpcSpPreSisyoHioNode s_PreSisyoHioNode;
} // namespace

// the node of the host I/O
// 0x0079A748 (static initializer)

// 0x0027F548 (name is ours)
AcNpcSpPreSisyo::AcNpcSpPreSisyo() : AcNpcSp(&m_Recept, &m_Model), m_Recept(this)
{
}

// 0x0027F7D4
// 0x0027F6E0 (deleting dtor)
AcNpcSpPreSisyo::~AcNpcSpPreSisyo()
{
    // (only the members are destroyed)
}

// 0x00770574
bool AcNpcSpPreSisyo::vf_0x4C(DemoActor* actor)
{
    return DemoActor::vf_0x4C(actor);
}

// 0x0027F184
void AcNpcSpPreSisyo::vf_0x11C()
{
    AcNpc::vf_0x11C();
    if (m_State == STATE_WAIT_DEMO) {
        ChangeState(STATE_WANDER);
    }
    m_Recept.m_Unknown275 = false;
}

// 0x0027EEEC
void AcNpcSpPreSisyo::vf_0x120()
{
    AcNpc::vf_0x120();
}

// 0x0027EEF0
bool AcNpcSpPreSisyo::vf_0x144()
{
    (this->*s_States[m_State].update)();
    return true;
}

// 0x0027F138 (name is ours)
void AcNpcSpPreSisyo::BeginStateWaitDemo()
{
    m_DemoCount = 0;
}

// 0x0027F14C (name is ours)
void AcNpcSpPreSisyo::UpdateStateWaitDemo()
{
    if (m_DemoCount == 0 && demo::SetPendingActor(GetId())) {
        m_DemoCount++;
    }
}

// 0x0027EF38 (name is ours)
void AcNpcSpPreSisyo::BeginStateWander()
{
    StartWander();
    StartSearch();
    OnFlag(FLAG_UNKNOWN_28);
    OnFlag(FLAG_UNKNOWN_30);
}

// 0x0027EF60 (name is ours)
void AcNpcSpPreSisyo::UpdateStateWander()
{
    if (m_WaitTimer.value != 0) {
        m_WaitTimer.value--;
    }
    if (m_Speed != 0.0f && (m_Body.IsTouching(1) || m_Body.IsTouching(2) || m_MoveTest.IsHit(bgcheck::MoveTest::HIT_SIDES))) {
        if (m_StuckFrames.value != static_cast<u32>(-1)) {
            m_StuckFrames.value++;
        }
    } else {
        m_StuckFrames.value = 0;
    }

    if (m_StuckFrames.value > WANDER_STUCK_FRAMES || static_cast<u32>(m_MoveFrames) > WANDER_MOVE_FRAMES) {
        m_MoveFrames = 0;
        m_StuckFrames.value = 0;
        m_Action.RequestState0(0, g_Unknown8816A4);
        m_WaitTimer.value = WANDER_WAIT_FRAMES;
        return;
    }

    if (m_Action.m_IsInterruptible && (m_Action.m_State != 0 || m_WaitTimer.value == 0)) {
        // the next unit of the path
        RoadSearchNode* node = m_Search.m_pResult;
        if (node != NULL) {
            m_Search.m_pResult = node->next;
        }
        if (static_cast<s32>(Func2FF638(WANDER_GO_ON_RANGE)) < WANDER_GO_ON && node != NULL) {
            const u8 x = node->pos.x;
            const u8 z = node->pos.z;
            if (Func51D0FC(x, z)) {
                ssys::ma::Vec3 goal;
                FdInfo::ToCenterWorld(&goal, x, z);
                m_Action.RequestState1(0, &goal, &g_Unknown9547DC, 0, NpcAction::ARRIVE_DISTANCES[0]);
                return;
            }
            m_Action.RequestState0(0, g_Unknown8816A4);
            m_WaitTimer.value = WANDER_WAIT_FRAMES;
        } else {
            // a wait, then a new path at the end of the last one
            m_Action.RequestState0(0, g_Unknown8816A4);
            m_WaitTimer.value = WANDER_WAIT_FRAMES;
            if (node == NULL) {
                StartSearch();
            }
        }
    }
}

// 0x0027F538 (name is ours)
void AcNpcSpPreSisyo::BeginStateStand()
{
    m_BodyUnknown = 4;
}

// 0x0027F544 (name is ours)
void AcNpcSpPreSisyo::UpdateStateStand()
{
    // empty (in the original too)
}

// 0x0027F1F0 (name is ours)
void AcNpcSpPreSisyo::SetupSearchRoot()
{
    s32 rootX;
    s32 rootZ;
    Field* field = FdInfo::GetCurrentField();
    if (field != NULL) {
        s32 x;
        s32 z;
        FdInfo::ToUnit(x, z, m_Position);
        rootX = x - SEARCH_ROOT_OFFSET;
        rootZ = z - SEARCH_ROOT_OFFSET;
        if (!field->IsInside(rootX, rootZ)) {
            // the window starts at the first unit of the block in the direction that leaves the field
            u32 outside = 0;
            if (!field->IsInside(rootX, z)) {
                outside = 1;
            }
            if (!field->IsInside(x, rootZ)) {
                outside |= 2;
            }
            switch (outside) {
            case 1: {
                s32 unused = -1;
                s32 blockZ = -1;
                s32 blockX = -1;
                FdInfo::ToBlock(blockX, blockZ, x, rootZ);
                FdInfo::ToUnit(rootX, unused, blockX, blockZ, 0, 0);
                break;
            }
            case 2: {
                s32 unused = -1;
                s32 blockX = -1;
                s32 blockZ = -1;
                FdInfo::ToBlock(blockX, blockZ, rootX, z);
                FdInfo::ToUnit(unused, rootZ, blockX, blockZ, 0, 0);
                break;
            }
            case 3: {
                s32 blockX = -1;
                s32 blockZ = -1;
                FdInfo::ToBlock(blockX, blockZ, x, z);
                FdInfo::ToUnit(rootX, rootZ, blockX, blockZ, 0, 0);
                break;
            }
            }
        }
    } else {
        s32 blockX;
        s32 blockZ;
        Func307340(&blockX, &blockZ, reinterpret_cast<const ssys::ma::Vec3*>(&m_Position));
        FdInfo::ToUnit(rootX, rootZ, blockX, blockZ, 0, 0);
    }
    m_Search.SetRoot(rootX, rootZ);
    m_Search.Initialize();
    AStarForeachPreSisyoCB callback(&m_Search);
    m_Search.ForEachNode(&callback);
}

// 0x0027F468 (name is ours)
void AcNpcSpPreSisyo::StartSearch()
{
    SetupSearchRoot();
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, m_Position);
    m_Search.SetupCandidates(x, z, NULL);
    RoadSearchCandCore* candidates = m_Search.m_pCandidates;
    const s32 index = candidates->Pick();
    if (index < 0) {
        return;
    }
    RoadSearchPos start;
    start.x = x;
    start.z = z;
    RoadSearchPos goal;
    goal.x = index % candidates->m_Width + m_Search.GetRootX();
    goal.z = index / candidates->m_Width + m_Search.GetRootZ();
    RoadSearchDefaultAgent agent;
    m_Search.Search<ROAD_SEARCH_DIR_NUM>(start, goal, &agent);
}

// The Thumb part of AcNpcSpPreSisyo (Shrunk before Club LOL): the steps of the initialization and the finalization.
#pragma thumb

// 0x0010AF91
bool AcNpcSpPreSisyo::EndInitialize()
{
    if (!AcNpcSp::EndInitialize()) {
        return false;
    }
    m_Flags.Set(FLAG_UNKNOWN_30, false);
    if (stage::GetCurrent() != stage::NAME_VILLAGE) {
        ChangeState(STATE_STAND);
        const Angle angle(0);
        SetReturnAngle(&angle);
    } else {
        ChangeState(STATE_WAIT_DEMO);
    }
    Func3040C0(true);
    return true;
}

// 0x0010AFE5
oml::framework::Result AcNpcSpPreSisyo::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    return AcNpc::UpdateInitialize();
}

// 0x0010B011
bool AcNpcSpPreSisyo::StartInitialize()
{
    return AcNpcSp::StartInitialize();
}

// 0x0010B021
oml::framework::Result AcNpcSpPreSisyo::UpdateFinalize()
{
    const oml::framework::Result result = AcNpc::UpdateFinalize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (!m_Model.vf_0x2C()) {
        return oml::framework::RESULT_RETRY;
    }
    return oml::framework::RESULT_SUCCESS;
}

#pragma arm
