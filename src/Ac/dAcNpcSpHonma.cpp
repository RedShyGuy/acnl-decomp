// Lyle (AcNpcSpHonma): the steps of the initialization are Thumb code (at the end of the file), the talk is in
// dAcNpcSpHonma_TalkRecept.cpp.
#include "Ac/dAcNpcSpHonma.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsNpcMgr.h"
#include "field/dFdInfo.h"
#include "honma/dAcNpcSpHonmaHioNode.h"
#include "honma/dGetTanukichiFunction.h"
#include "netgame/netgame_Api.h"
#include "Other/dDemoActor.h"
#include "stage/stage_Api.h"
#include "Ac/dAcNpcSpHonmaExtern.h"
#include "Ac/dAcNpcSpShop.h"
#include "Ac/dAcNpcSpShopExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"

// 0x0094EAEC
AcNpcSpHonma::StateFuncs AcNpcSpHonma::s_States[STATE_NUM] = {
    {&AcNpcSpHonma::BeginStateDesk, &AcNpcSpHonma::UpdateStateDesk},
    {&AcNpcSpHonma::BeginStateWander, &AcNpcSpHonma::UpdateStateWander},
    {&AcNpcSpHonma::BeginStateVisit, &AcNpcSpHonma::UpdateStateVisit},
    {&AcNpcSpHonma::RequestState27, &AcNpcSpHonma::UpdateStateUnknown3},
};

namespace {
// 0x00986454
honma::AcNpcSpHonmaHioNode s_HonmaHioNode;
} // namespace

// the node of the host I/O
// 0x00796D9C (static initializer)

namespace {
// the angle within which the player has to be turned to him (60 degrees)
const s16 TALK_ANGLE = 0x2AAA;
} // namespace

// 0x001F1EF4
AcNpcSpHonma::AcNpcSpHonma() : AcNpcSp(&m_Recept, &m_Model), m_Recept(this), m_pTanukichi(NULL)
{
}

// 0x001F20B8
// 0x001F1FA8 (deleting dtor)
AcNpcSpHonma::~AcNpcSpHonma()
{
    // (only the members are destroyed)
}

// 0x007125A4
bool AcNpcSpHonma::vf_0x4C(DemoActor* actor)
{
    if (IsInReach(actor) && IsTurnedTo(actor, -TALK_ANGLE, TALK_ANGLE)) {
        return vf_0x48(actor);
    }
    if (stage::GetCurrent() == stage::NAME_VILLAGE) {
        return false;
    }
    const nn::math::VEC3_* other = actor->vf_0x58();
    const nn::math::VEC3_* self = vf_0x58();
    if (other == NULL || self == NULL) {
        return false;
    }
    // (in front of his desk)
    if (__fabsf(other->x - self->x) > FdInfo::UNIT_WORLD_SIZE_ZF * 1.5f) {
        return false;
    }
    const f32 dz = other->z - self->z;
    if (!(dz >= FdInfo::UNIT_WORLD_SIZE_XF) || dz > FdInfo::UNIT_WORLD_SIZE_XF * 2.5f) {
        return false;
    }
    if (!IsTurnedTo(actor, -TALK_ANGLE, TALK_ANGLE)) {
        return false;
    }
    return vf_0x48(actor);
}

// 0x001F1E20
void AcNpcSpHonma::vf_0x11C()
{
    AcNpc::vf_0x11C();
    m_Recept.m_Unknown275 = false;
    // (ChangeState, inlined)
    const u32 state = stage::GetCurrent() != stage::NAME_VILLAGE ? STATE_DESK : STATE_WANDER;
    m_State = state;
    (this->*s_States[state].begin)();
}

// 0x001F1CDC
void AcNpcSpHonma::vf_0x120()
{
    AcNpc::vf_0x120();
    if (netgame::IsMultiplePlayer()) {
        return;
    }
    if (m_pTanukichi == NULL) {
        honma::GetTanukichiFunction func(this);
        BsNpcMgr::s_pInstance->Foreach(func);
    }
    if (m_pTanukichi != NULL) {
        m_pTanukichi->m_Action.RequestState0(0, g_Unknown8816A4);
        m_pRecept->m_Partners.PushBack(m_pTanukichi->m_pRecept);
    }
}

// 0x001F1DD8
bool AcNpcSpHonma::vf_0x144()
{
    (this->*s_States[m_State].update)();
    return true;
}

// 0x00304028
void AcNpcSpHonma::ChangeState(u32 state)
{
    m_State = state;
    (this->*s_States[state].begin)();
}

// 0x001F1CC8
void AcNpcSpHonma::BeginStateVisit()
{
    m_Recept.m_Unknown275 = false;
}

// 0x001F1EB8
void AcNpcSpHonma::UpdateStateUnknown3()
{
    // empty (in the original too)
}

// 0x001F1EBC
void AcNpcSpHonma::BeginStateDesk()
{
    m_Action.RequestState0(0, g_Unknown8816A4);
    m_Recept.m_Unknown275 = false;
}

// 0x001F1EF0
void AcNpcSpHonma::UpdateStateDesk()
{
    // empty (in the original too)
}

// 0x00605478
void AcNpcSpHonma::BeginStateWander()
{
    StartWander();
}

// 0x00605518
void AcNpcSpHonma::UpdateStateWander()
{
    UpdateWander();
}

// 0x00578B38
void AcNpcSpHonma::UpdateStateVisit()
{
    OrderTalk();
}

// The Thumb part of AcNpcSpHonma (Lyle): the steps of the initialization and the finalization.
#pragma thumb

// 0x00109719
bool AcNpcSpHonma::StartInitialize()
{
    if (!AcNpcSp::StartInitialize()) {
        return false;
    }
    s32 x;
    s32 z;
    if (Func3007BC(&x, &z, AcNpcSpShop::UNIT_KIND_HOME_2, 0)) {
        ssys::ma::Vec3 position;
        FdInfo::ToCenterWorld(&position, x, z);
        const Angle angle(0);
        const math::Angle16 angle16 = {static_cast<u16>(angle.value)};
        vf_0xB8(0, &position, angle16);
    }
    return true;
}

// 0x001096ED
oml::framework::Result AcNpcSpHonma::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    return AcNpc::UpdateInitialize();
}

// 0x00109645
bool AcNpcSpHonma::EndInitialize()
{
    if (!AcNpcSp::EndInitialize()) {
        return false;
    }
    if (stage::GetCurrent() == stage::NAME_VILLAGE) {
        ChangeState(STATE_VISIT);
    } else {
        const SvFgName* items = GetGardenPlus()->data.townData.shops.nooksHomes.items;
        if (items != NULL && Func71F360(items)) {
            m_BodyUnknown = 4;
            const Angle angle(0);
            SetReturnAngle(&angle);
            ChangeState(STATE_DESK);
        } else {
            m_Flags.Set(2, false);
            m_Flags.Set(1, false);
            ChangeState(STATE_UNKNOWN_3);
        }
    }
    Func3040C0(true);
    m_Flags.Set(28, true);
    m_Flags.Set(30, true);
    return true;
}

// 0x0010976D
oml::framework::Result AcNpcSpHonma::UpdateFinalize()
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
