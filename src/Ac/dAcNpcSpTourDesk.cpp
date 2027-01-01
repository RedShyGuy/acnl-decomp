// Leilani (AcNpcSpTourDesk): the steps of the initialization are Thumb code (at the end of the file), the talk is
// in dAcNpcSpTourDesk_TalkRecept.cpp. The functions of netgame::g_TourStatus are in this file too.
#include "Ac/dAcNpcSpTourDesk.h"
#include "field/dFdInfo.h"
#include "netgame/dGameGlobals.h"
#include "netgame/dPacketId.h"
#include "netgame/netgame_Api.h"
#include "Other/dDemoActor.h"
#include "Bs/dBsTourMgr.h"
#include "Other/dTourList.h"
#include "stage/stage_Api.h"
#include <string.h>

// 0x0094EDFC
AcNpcSpTourDesk* AcNpcSpTourDesk::s_pInstance;
// 0x0094EE00
AcNpcSpTourDesk::Params AcNpcSpTourDesk::s_Params = {
    FdInfo::UNIT_WORLD_SIZE_XF * 0.8f,
    FdInfo::UNIT_WORLD_SIZE_ZF * 2.5f,
};

namespace netgame {
// 0x0094EE08
TourStatus g_TourStatus;
} // namespace netgame

// 0x0094EE10
AcNpcSpTourDesk::StateFuncs AcNpcSpTourDesk::s_States[STATE_NUM] = {
    {&AcNpcSpTourDesk::BeginStateDesk, &AcNpcSpTourDesk::UpdateStateDesk},
};

// the parameters and the state of the tour desk
// 0x0079A874 (static initializer)

namespace {
// the angle within which the player has to be turned to her (60 degrees)
const s16 TALK_ANGLE = 0x2AAA;
} // namespace

// 0x00283444
AcNpcSpTourDesk::AcNpcSpTourDesk() : AcNpcSp(&m_Recept, &m_Model), m_Recept(this)
{
}

// 0x002835EC
// 0x002834F8 (deleting dtor)
AcNpcSpTourDesk::~AcNpcSpTourDesk()
{
    // (only the members are destroyed)
}

// 0x0071B5EC
bool AcNpcSpTourDesk::vf_0x4C(DemoActor* actor)
{
    if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH) {
        const netgame::PlayerNo myNo = netgame::GetMyPlayerNo();
        if (netgame::g_TourStatus.talkRequests != 0 && netgame::g_TourStatus.talker != myNo) {
            return false;
        }
    }
    const nn::math::VEC3_* other = actor->vf_0x58();
    const nn::math::VEC3_* self = vf_0x58();
    if (other == NULL || self == NULL) {
        return false;
    }
    // (the original addresses s_Params over s_pInstance, the variable in front of it)
    struct Statics
    {
        AcNpcSpTourDesk* pInstance;
        Params params;
    };
    if (__fabsf(other->x - self->x) > reinterpret_cast<const Statics*>(&s_pInstance)->params.maxDistanceX) {
        return false;
    }
    if (other->z - self->z > reinterpret_cast<const Statics*>(&s_pInstance)->params.maxDistanceZ) {
        return false;
    }
    if (!IsTurnedTo(actor, -TALK_ANGLE, TALK_ANGLE)) {
        return false;
    }
    return vf_0x48(actor);
}

// 0x0057ADC8 slot 0x30
oml::framework::Result AcNpcSpTourDesk::Draw()
{
    // (a nop that falls into the slot of AcNpc)
    return AcNpc::Draw();
}

// 0x00282F1C
void AcNpcSpTourDesk::vf_0x90(u8 message)
{
    if (message == 3) {
        m_Recept.m_IsMessage3 = true;
        m_Recept.m_TalkCtrl.m_IsCameraKept = true;
    }
    AcNpc::vf_0x90(message);
}

// 0x00282F44
bool AcNpcSpTourDesk::vf_0x144()
{
    (this->*s_States[m_State].update)();
    return true;
}

static inline void ChangeStateBegin(AcNpcSpTourDesk* self, u32& stateField, u32 state)
{
    stateField = state;
    (self->*AcNpcSpTourDesk::s_States[state].begin)();
}

// 0x00283144
void AcNpcSpTourDesk::vf_0x11C()
{
    AcNpc::vf_0x11C();
    TalkRecept& recept = m_Recept;
    recept.m_IsMessage3 = false;
    recept.m_Message3Count = 0;
    ChangeStateBegin(this, m_State, STATE_DESK);
}

// 0x002832B8
bool AcNpcSpTourDesk::vf_0x148()
{
    (this->*s_States[m_State].update)();
    return true;
}

// 0x00283300
void AcNpcSpTourDesk::vf_0x12C()
{
    if (netgame::g_TourStatus.talker < netgame::PLAYER_NO_MAX) {
        OnFlag(FLAG_UNKNOWN_39);
    }
    AcNpc::vf_0x12C();
}

// 0x00283358
void AcNpcSpTourDesk::BeginStateDesk()
{
    // empty (in the original too)
}

// 0x0028335C
void AcNpcSpTourDesk::UpdateStateDesk()
{
    if (netgame::GetNetgameType() != netgame::TYPE_RANDOM_MATCH) {
        return;
    }
    const u8 talker = netgame::g_TourStatus.talker;
    if (talker < netgame::PLAYER_NO_MAX) {
        // she talks to the talker
        if (netgame::GetMyPlayerNo() == talker && OrderTalk()) {
            SetFlag3();
            OnFlag(FLAG_UNKNOWN_5);
        }
        return;
    }
    if (!netgame::IsStageControl() || UpdateTalkPlayer()) {
        return;
    }
    // the first player who asked is the next one
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        const u8 player = i;
        if (netgame::g_TourStatus.talkRequests & (1 << player)) {
            netgame::g_TourStatus.talker = player;
            AssistPacketData data;
            data.kind = AssistPacketData::KIND_TALKER;
            data.player = player;
            SendAssistPacket(netgame::PLAYER_NO_TARGET_ALL, data);
            return;
        }
    }
}

// 0x007D1F24
__declspec(noinline) void AcNpcSpTourDesk::SendAssistPacket(netgame::PlayerNo target, const AssistPacketData& data)
{
    if (!netgame::IsMultiPlayer()) {
        return;
    }
    u8 packet[1 + sizeof(AssistPacketData)];
    packet[0] = netgame::NPC_PACKET_TOUR_DESK;
    memcpy(&packet[1], &data, sizeof(data));
    netgame::EnqueuePacket(netgame::PACKET_UNKNOWN_65, target, packet, sizeof(packet));
}

namespace netgame {
// 0x0071B5D8
__declspec(noinline) bool IsTalkRequestedCopy(const TourStatus* status, u32 player)
{
    return status->IsTalkRequested(player);
}
} // namespace netgame

// 0x00283124
void netgame::TourStatus::ClearChoice()
{
    state = STATE_NONE;
    tourName = -1;
    chooser = PLAYER_NO_INVALID;
    returnChoice = 0;
}

namespace netgame {
// (inline) the request of the player ends (through the helper, the store of talker stays before the load)
static inline void ClearTalkRequest(TourStatus& status, u32 player)
{
    status.talkRequests &= ~(1 << player);
}

static inline void SetTalkRequest(TourStatus& status, u32 player)
{
    status.talkRequests |= 1 << player;
}

// 0x00283100
void TourDeskOnPlayerLeft(PlayerNo player)
{
    g_TourStatus.talker = PLAYER_NO_INVALID;
    ClearTalkRequest(g_TourStatus, player);
}

// 0x002831A0
void TourDeskCancelTalkRequest()
{
    if (GetNetgameType() != TYPE_RANDOM_MATCH) {
        return;
    }
    g_TourStatus.talkRequests &= ~(1 << GetMyPlayerNo());
    AcNpcSpTourDesk::AssistPacketData data;
    data.kind = AcNpcSpTourDesk::AssistPacketData::KIND_CANCEL_TALK;
    AcNpcSpTourDesk::SendAssistPacket(PLAYER_NO_TARGET_ALL, data);
}

// 0x00283200
void TourDeskSetTalkRequest(u32 player, bool on)
{
    if (on) {
        SetTalkRequest(g_TourStatus, player);
    } else {
        ClearTalkRequest(g_TourStatus, player);
    }
}

// 0x00283234
void TourDeskClearChoice()
{
    g_TourStatus.ClearChoice();
    g_TourStatus.talker = PLAYER_NO_INVALID;
}

// 0x00283260
void TourDeskRequestTalk()
{
    if (GetNetgameType() != TYPE_RANDOM_MATCH) {
        return;
    }
    g_TourStatus.talkRequests |= 1 << GetMyPlayerNo();
    AcNpcSpTourDesk::AssistPacketData data;
    data.kind = AcNpcSpTourDesk::AssistPacketData::KIND_REQUEST_TALK;
    AcNpcSpTourDesk::SendAssistPacket(PLAYER_NO_TARGET_ALL, data);
}

// 0x00283328
void TourDeskReset()
{
    g_TourStatus.ClearChoice();
    g_TourStatus.talkRequests = 0;
    g_TourStatus.talker = PLAYER_NO_INVALID;
}
} // namespace netgame

// The Thumb part of AcNpcSpTourDesk (Leilani): the steps of the initialization and the finalization.
#pragma thumb

// 0x0010B195
bool AcNpcSpTourDesk::StartInitialize()
{
    BsTourMgr::SetState(BsTourMgr::STATE_UNKNOWN_1);
    if (!AcNpcSp::StartInitialize()) {
        return false;
    }
    return true;
}

// 0x0010B149
oml::framework::Result AcNpcSpTourDesk::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    const oml::framework::Result result = AcNpc::UpdateInitialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH) {
        // (the result is not used)
        netgame::IsTalkRequestedCopy(&netgame::g_TourStatus, netgame::GetMyPlayerNo());
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0010B0D9
bool AcNpcSpTourDesk::EndInitialize()
{
    if (!AcNpcSp::EndInitialize()) {
        return false;
    }
    m_BodyUnknown = 4;
    const stage::Name previous = stage::GetPrevious();
    if (!netgame::IsMultiPlayer() && previous != stage::NAME_LOBBY_ISLAND) {
        netgame::g_TourStatus.ClearChoice();
    }
    m_Flags.Set(30, true);
    m_Flags.Set(9, false);
    const Angle& angle = Angle(0);
    SetReturnAngle(&angle);
    TourList::createInstance(NULL);
    s_pInstance = this;
    return true;
}

// 0x0010B1AD
oml::framework::Result AcNpcSpTourDesk::UpdateFinalize()
{
    const oml::framework::Result result = AcNpc::UpdateFinalize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (!m_Model.vf_0x2C()) {
        return oml::framework::RESULT_RETRY;
    }
    TourList::deleteInstance();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

#pragma arm
