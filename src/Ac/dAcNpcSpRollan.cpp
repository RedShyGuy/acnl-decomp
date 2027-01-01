// Saharah (AcNpcSpRollan): the steps of the initialization are Thumb code (at the end of the file), the talk is in
// dAcNpcSpRollan_TalkRecept.cpp.
#include "Ac/dAcNpcSpRollan.h"
#include "ssys/ma/dVec3.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcNpcSpMaikoExtern.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "demo/demo_Api.h"
#include "demo/demo_Extern.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "fgobj/fgobj_Api.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "Npc/dNpcAction.h"
#include "Other/dDemoActor.h"
#include "Other/dProcMgr.h"
#include "rolan/dAcNpcSpRollanHioNode.h"
#include "script/dScriptExtern.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "stage/dTransitionMgr.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvProcExtern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "field/dStrcMap.h"
#include "Bs/dBsCockroachMgr.h"

// 0x0094ED08
AcNpcSpRollan::Params AcNpcSpRollan::s_Params = {
    10,
    static_cast<f32>(static_cast<u16>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f)),
    FdInfo::UNIT_WORLD_SIZE_XF * 5.0f,
};

// 0x0094ED1C
AcNpcSpRollan::StateFuncs AcNpcSpRollan::s_States[STATE_NUM] = {
    {&AcNpcSpRollan::BeginStateWait, &AcNpcSpRollan::UpdateStateWait},
    {&AcNpcSpRollan::BeginStateTimeout, &AcNpcSpRollan::UpdateStateTimeout},
    {&AcNpcSpRollan::BeginStateTooFar, &AcNpcSpRollan::UpdateStateTooFar},
    {&AcNpcSpRollan::BeginStateUnknown3, &AcNpcSpRollan::UpdateStateUnknown3},
    {&AcNpcSpRollan::BeginStateIdle, &AcNpcSpRollan::UpdateStateIdle},
    {&AcNpcSpRollan::BeginStateWander, &AcNpcSpRollan::UpdateStateWander},
    {&AcNpcSpRollan::BeginStateHouse, &AcNpcSpRollan::UpdateStateHouse},
    {&AcNpcSpRollan::BeginStateUnknown7, &AcNpcSpRollan::UpdateStateUnknown7},
    {&AcNpcSpRollan::BeginStateUnknown8, &AcNpcSpRollan::UpdateStateUnknown8},
};

// 0x0094EDAC
stage::NpcEntry AcNpcSpRollan::s_HouseNpcEntry = {
    PROC_AC_NPC_SP_ROLLAN,
    {FdInfo::UNIT_WORLD_SIZE_XF * 7.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_ZF * 18.0f},
    {{0}, {0x8000}, {0}},
    stage::NpcInfo(1, 0, "cml"),
};

namespace {
// 0x0094ED14
rolan::AcNpcSpRollanHioNode s_RollanHioNode;
} // namespace

// the parameters, the entry of the house and the node of the host I/O
// 0x00797F34 (static initializer)

// 0x00210DDC
AcNpcSpRollan::AcNpcSpRollan() : AcNpcSp(&m_Recept, &m_Model), m_Recept(this)
{
    time::SvTimeClear(&m_WaitStart);
}

// 0x00210FD4
// 0x00210EE0 (deleting dtor)
AcNpcSpRollan::~AcNpcSpRollan()
{
    // (only the members are destroyed)
}

// 0x00713F20
bool AcNpcSpRollan::vf_0x48(DemoActor* actor)
{
    BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
    if (mgr != NULL && (mgr->IsPlayerInUnknownRects() || BsNpcMgr::Func69BA70())) {
        return false;
    }
    return AcNpcSp::vf_0x48(actor);
}

// 0x00210C04
bool AcNpcSpRollan::vf_0x64(u32 id)
{
    if (!Func2FC0D0()->isSaharahWaiting) {
        return false;
    }
    DemoActor* actor = FindDemoActor(id);
    if (actor == NULL) {
        return false;
    }
    const u8 structure = GetStructureOfActorId(actor->GetId(), STRC_UNIT_MAP_STAGE);
    switch (structure) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (structure == SvGetPlayerSaveNo()) {
            // the house of the own player: she goes into its main room
            u8 stage;
            switch (structure) {
            case 0:
                stage = stage::NAME_PLAYER_HOUSE_0_1F;
                break;
            case 1:
                stage = stage::NAME_PLAYER_HOUSE_1_1F;
                break;
            case 2:
                stage = stage::NAME_PLAYER_HOUSE_2_1F;
                break;
            case 3:
                stage = stage::NAME_PLAYER_HOUSE_3_1F;
                break;
            default:
                return true;
            }
            if (m_State != STATE_WAIT) {
                ReleaseGuard();
                return false;
            }
            Func2FC0D0()->isSaharahInHouse = true;
            SetNpcMgrState(stage, &s_HouseNpcEntry);
            return false;
        }
        break;
    case STRUCTURE_EMPTY_SPACE:
        return false;
    default:
        if (GetInsideStageOfStructure(structure) == stage::NAME_MAX) {
            return false;
        }
        break;
    }
    if (m_State != STATE_WAIT) {
        ReleaseGuard();
        return false;
    }
    m_Recept.m_Mode = TalkRecept::MODE_UNKNOWN_2;
    return true;
}

// 0x00210434
bool AcNpcSpRollan::EndInitialize()
{
    if (!AcNpcSp::EndInitialize()) {
        return false;
    }
    time::SvTimeClear(&m_WaitStart);
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        if (Func2FC0D0()->isSaharahInHouse) {
            // she comes out of the house of the player
            ssys::ma::Vec3 house;
            GetStructureUnitPosition(&house, SvGetPlayerSaveNo());
            Field* field = FdInfo::GetCurrentField();
            if (field != NULL) {
                // the holes in front of the house are filled
                ssys::ma::Vec3 position(house.x - FdInfo::UNIT_WORLD_SIZE_XF * 2.0f, house.y,
                                        house.z + FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f);
                for (s32 i = 0; i < 5; i++) {
                    const SvFgName* fg = field->GetFg(position, 0);
                    if (fg != NULL && fg->IsName(SvFgName::NAME_HOLE)) {
                        s32 x;
                        s32 z;
                        FdInfo::ToUnit(x, z, position);
                        field->PlaceItem(SvFgName::s_Empty, x, z, 0);
                        fgobj::RefreshUnit(x, z, true);
                    }
                    position.x += FdInfo::UNIT_WORLD_SIZE_XF;
                }
            }
            if (Func2FC0D0()->isSaharahRedecorating) {
                // the house shakes, then the redecoration (MODE_REDECORATE)
                SoundMgr::SPrepareSoundInFreeHandle(STRM_BGM_FLD_CML);
                Func5C3998();
                m_pRecept->m_TalkCtrl.m_IsCameraKept = true;
                m_pRecept->m_TalkCtrl.m_IsCameraKeptAtEnd = false;
                Func5C933C();
                ssys::ma::Vec3 position;
                GetStructureUnitPosition(&position, SvGetPlayerSaveNo());
                const math::Angle16 angle = {0x8000};
                vf_0xB8(0, &position, angle);
                m_Recept.m_Mode = TalkRecept::MODE_REDECORATE;
                m_Flags.Set(9, false);
                m_Flags.Set(2, false);
                m_Flags.Set(1, false);
                m_Flags.Set(0, false);
                m_Action.RequestState0(0, g_Unknown8816A4);
                ChangeState(STATE_HOUSE);
            } else {
                ssys::ma::Vec3 position;
                GetStructureUnitPosition(&position, SvGetPlayerSaveNo());
                position.x -= FdInfo::UNIT_WORLD_SIZE_XF * 1.5f;
                position.z += FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f;
                const math::Angle16 angle = {0x4000};
                vf_0xB8(0, &position, angle);
                Func2FC0D0()->isSaharahWaiting = false;
                Func2FC0D0()->isSaharahInHouse = false;
                BsNpcMgr::s_Unknown951155 = 0;
                m_Action.RequestState0(0, g_Unknown8816A4);
                m_Recept.m_Mode = TalkRecept::MODE_FIRST;
                ChangeState(STATE_UNKNOWN_8);
            }
        } else {
            m_Recept.m_Mode = TalkRecept::MODE_FIRST;
            if (time::IsDateChanged() || time::GetCurrentDate()->hour < 6) {
                ChangeState(STATE_UNKNOWN_7);
            } else {
                ChangeState(STATE_WANDER);
            }
        }
    } else {
        // in the house of the player
        stage::GetTransitionMgr()->AddHandle(0);
        m_Recept.m_Mode = TalkRecept::MODE_HOUSE;
        m_pRecept->m_TalkCtrl.m_IsCameraKept = true;
        m_pRecept->m_TalkCtrl.m_IsCameraKeptAtEnd = false;
        m_Flags.Set(9, false);
        m_Flags.Set(2, false);
        m_Flags.Set(1, false);
        m_Action.RequestState27(0);
        ChangeState(STATE_HOUSE);
    }
    m_Flags.Set(25, true);
    m_Flags.Set(27, true);
    m_Flags.Set(28, true);
    m_Flags.Set(30, true);
    m_EmoticonKind = 1;
    return true;
}

// 0x00210860
void AcNpcSpRollan::vf_0x90(u8 /* message */)
{
    if (m_Recept.m_Mode == TalkRecept::MODE_HOUSE || m_Recept.m_Mode == TalkRecept::MODE_REDECORATE) {
        m_Recept.m_TalkCtrl.m_IsCameraKept = true;
        SetFlag3();
    } else {
        ClearFlag3();
    }
}

// 0x00210BB0
s32 AcNpcSpRollan::SetFollowGoal(const ssys::ma::Vec3* goal, u32 /* doorKind */)
{
    if (m_State != STATE_WAIT) {
        return 0;
    }
    m_Follower.SetGoal(goal);
    return 1;
}

// 0x00210BF4
void AcNpcSpRollan::vf_0x114()
{
    ChangeState(STATE_UNKNOWN_3);
}

// 0x00210AC4
void AcNpcSpRollan::vf_0x11C()
{
    AcNpcSp::vf_0x11C();
    switch (m_Recept.m_Mode) {
    case TalkRecept::MODE_TOO_FAR:
        ChangeState(STATE_IDLE);
        break;
    case TalkRecept::MODE_FIRST:
    case TalkRecept::MODE_WAIT:
    case TalkRecept::MODE_UNKNOWN_2:
    case TalkRecept::MODE_IDLE:
        if (Func2FC0D0()->isSaharahWaiting) {
            ChangeState(STATE_WAIT);
        } else {
            ChangeState(STATE_WANDER);
        }
        break;
    case TalkRecept::MODE_HOUSE:
        ChangeState(STATE_HOUSE);
        break;
    case TalkRecept::MODE_TIMEOUT:
    case TalkRecept::MODE_REDECORATE:
        ChangeState(STATE_WANDER);
        Func2FC0D0()->isSaharahWaiting = false;
        Func2FC0D0()->isSaharahInHouse = false;
        BsNpcMgr::s_Unknown951155 = 0;
        break;
    }
}

// 0x00210890
void AcNpcSpRollan::vf_0x120()
{
    // (a b into the slot of AcNpc)
    AcNpcSp::vf_0x120();
}

// 0x00210894
bool AcNpcSpRollan::vf_0x144()
{
    (this->*s_States[m_State].update)();
    return true;
}

// 0x002109FC
void AcNpcSpRollan::ChangeState(u32 state)
{
    m_State = state;
    (this->*s_States[state].begin)();
}

// 0x00210858
void AcNpcSpRollan::BeginStateHouse()
{
    // empty (in the original too)
}

// 0x0021085C
void AcNpcSpRollan::UpdateStateHouse()
{
    OrderTalk();
}

// 0x002108DC
void AcNpcSpRollan::BeginStateWander()
{
    m_Recept.m_Mode = TalkRecept::MODE_FIRST;
    StartWander();
}

// 0x002108F0
void AcNpcSpRollan::BeginStateWait()
{
    m_Recept.m_Mode = TalkRecept::MODE_WAIT;
    m_Follower.Stop();
}

// 0x00210908
void AcNpcSpRollan::UpdateStateWander()
{
    UpdateWander();
}

// 0x0021090C
void AcNpcSpRollan::UpdateStateWait()
{
    m_Follower.Update();
    if (m_Follower.m_State == nnmfolw::Follower::STATE_GO_TO_GOAL) {
        return;
    }
    if (GetDistanceToPlayer(netgame::PLAYER_NO_MY_NO, NULL, true) >= s_Params.maxDistance) {
        ChangeState(STATE_TOO_FAR);
        return;
    }
    if (time::SvTimeIsValid(&m_WaitStart)) {
        // she waits for an hour
        nn::fnd::DateTimeParameters end = time::SvTimeToParameters(&m_WaitStart);
        time::AddHours(&end, 1);
        if (Func2FB6DC(*time::GetCurrentDate(), end)) {
            ChangeState(STATE_TIMEOUT);
        }
    }
}

// 0x00210A3C
void AcNpcSpRollan::BeginStateIdle()
{
    m_Recept.m_Mode = TalkRecept::MODE_IDLE;
    m_Action.RequestState0(0, g_Unknown8816A4);
}

// 0x00210A64
void AcNpcSpRollan::UpdateStateIdle()
{
    // empty (in the original too)
}

// 0x00210A68
void AcNpcSpRollan::BeginStateUnknown8()
{
    m_Action.RequestState0(0, g_Unknown8816A4);
}

// 0x00210A80
void AcNpcSpRollan::BeginStateTooFar()
{
    m_Recept.m_Mode = TalkRecept::MODE_TOO_FAR;
}

// 0x00210A94
void AcNpcSpRollan::UpdateStateUnknown8()
{
    if (!demo::CheckOrder(demo::ORDER_3, false)) {
        ChangeState(STATE_WANDER);
    }
}

// 0x00210AC0
void AcNpcSpRollan::UpdateStateTooFar()
{
    OrderTalk();
}

// 0x00210B98
void AcNpcSpRollan::BeginStateTimeout()
{
    m_Recept.m_Mode = TalkRecept::MODE_TIMEOUT;
}

// 0x00210BAC
void AcNpcSpRollan::UpdateStateTimeout()
{
    OrderTalk();
}

// 0x00210BDC
void AcNpcSpRollan::BeginStateUnknown3()
{
    m_Recept.m_Mode = TalkRecept::MODE_UNKNOWN_2;
}

// 0x00210BF0
void AcNpcSpRollan::UpdateStateUnknown3()
{
    OrderTalk();
}

// 0x00210DCC
void AcNpcSpRollan::BeginStateUnknown7()
{
    m_Action.RequestState27(0);
}

// 0x00210DD8
void AcNpcSpRollan::UpdateStateUnknown7()
{
    // empty (in the original too)
}

// The Thumb part of AcNpcSpRollan (Saharah): the steps of the initialization and the finalization.
#pragma thumb

// 0x0010A045
bool AcNpcSpRollan::StartInitialize()
{
    if (!AcNpcSp::StartInitialize()) {
        return false;
    }
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        // (no cockroaches in the house of the player while she is there)
        BsCockroachMgr::s_Unknown94FE3C = 1;
    }
    return true;
}

// 0x0010A019
oml::framework::Result AcNpcSpRollan::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    return AcNpc::UpdateInitialize();
}

// 0x0010A06D
oml::framework::Result AcNpcSpRollan::UpdateFinalize()
{
    const oml::framework::Result result = AcNpc::UpdateFinalize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (!m_Model.vf_0x2C()) {
        return oml::framework::RESULT_RETRY;
    }
    if (!Func2FC0D0()->isSaharahRedecorating) {
        Func2FC0D0()->isSaharahWaiting = false;
        BsNpcMgr::s_Unknown951155 = 0;
    }
    if (BsNpcMgr::s_pInstance->m_GuardOwner == this) {
        BsNpcMgr::s_pInstance->ReleaseGuardOwner(this);
    }
    return oml::framework::RESULT_SUCCESS;
}

#pragma arm
