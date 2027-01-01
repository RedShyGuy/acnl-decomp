#include "Npc/dNpcNetPacketMgr.h"
#include "Bs/dBsNpcMgr.h"
#include "netgame/dPacketId.h"
#include "netgame/netgame_Api.h"
#include "Npc/dNpcNetPacketMgr_SingletonDisposer_.h"
#include "Npc/dNpcPermitBitMgr.h"
#include "sead/seadHeap.h"
#include "sead/seadNew.h"
#include "stage/stage_Api.h"
#include <new>

// 0x00954884
NpcNetPacketMgr* NpcNetPacketMgr::s_pInstance;
// 0x00954888
NpcNetPacketMgr::SingletonDisposer_* NpcNetPacketMgr::s_pSingletonDisposer;

namespace {
// the netgame state of the record of index
inline const NpcNetPacketMgr::Record* GetStateRecord(u8 index)
{
    return static_cast<const NpcNetPacketMgr::Record*>(
        netgame::GetState(static_cast<u8>(index + NpcNetPacketMgr::STATE_ID_FIRST)));
}
} // namespace

// 0x0029D0E0 (name is ours)
void NpcNetPacketMgr::ReceiveAll()
{
    for (s32 i = 0; i < static_cast<s32>(RECORD_NUM); i++) {
        m_Records[i] = *GetStateRecord(i);
    }
}

// 0x0029D130 (name is ours)
NpcNetPacketMgr* NpcNetPacketMgr::createInstance(sead::Heap* heap)
{
    if (s_pInstance == NULL) {
        u8* buffer = new (heap, 4) u8[sizeof(NpcNetPacketMgr)];
        NpcNetPacketMgr* instance = NULL;
        if (buffer == NULL) {
            s_pSingletonDisposer = NULL;
        } else {
            s_pSingletonDisposer = new (buffer) SingletonDisposer_(heap);
            instance = new (buffer) NpcNetPacketMgr();
        }
        s_pInstance = instance;
    }
    return s_pInstance;
}

// 0x0029D204 slot 0x00
// 0x0029D1C0 (deleting dtor)
NpcNetPacketMgr::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pSingletonDisposer) {
        s_pSingletonDisposer = NULL;
        s_pInstance = NULL;
    }
}

// 0x0029D238 (name is ours)
void NpcNetPacketMgr::ClearRecords0To9()
{
    for (s32 i = 0; i < 10; i++) {
        m_Records[i].Clear();
    }
    for (s32 i = 0; i < 10; i++) {
        m_Flags[i].bits &= ~1;
    }
}

// 0x0029D2A8 (name is ours)
void NpcNetPacketMgr::ClearRecords22To24()
{
    for (s32 i = 22; i < 25; i++) {
        m_Records[i].Clear();
    }
    for (s32 i = 22; i < 25; i++) {
        m_Flags[i].bits &= ~1;
    }
}

// 0x0029D318 (name is ours)
void NpcNetPacketMgr::ReceiveAndResetAll()
{
    for (s32 i = 0; i < static_cast<s32>(RECORD_NUM); i++) {
        m_Records[i] = *GetStateRecord(i);
    }
    for (s32 i = 0; i < static_cast<s32>(RECORD_NUM); i++) {
        m_Records[i].Reset();
    }
    for (s32 i = 0; i < static_cast<s32>(RECORD_NUM); i++) {
        m_Flags[i].bits &= ~1;
    }
}

// 0x0029D3CC (name is ours)
// 0x00307F34 (copy)
void NpcNetPacketMgr::ClearAll()
{
    for (s32 i = 0; i < static_cast<s32>(RECORD_NUM); i++) {
        m_Records[i].Clear();
    }
    for (s32 i = 0; i < static_cast<s32>(RECORD_NUM); i++) {
        m_Flags[i].bits &= ~1;
    }
}

// 0x0029D43C (name is ours)
void NpcNetPacketMgr::ResetAll()
{
    const bool isHost = netgame::IsHost();
    for (s32 i = 0; i < static_cast<s32>(RECORD_NUM); i++) {
        m_Records[i].Reset();
        if (isHost) {
            netgame::UpdateState(static_cast<u8>(i + STATE_ID_FIRST), &m_Records[i], true);
        }
    }
    for (s32 i = 0; i < static_cast<s32>(RECORD_NUM); i++) {
        m_Flags[i].bits &= ~1;
    }
}

// 0x0029D4C8 (name is ours)
void Func29D4C8(NpcNetPacketMgr::Record* record, u8 index)
{
    record->state = NpcNetPacketMgr::STATE_2;
    record->counter++;
    SendRecord(record, index, true);
}

// 0x0029D4EC (name is ours)
void SendRecord(NpcNetPacketMgr::Record* record, u8 index, bool shouldSend)
{
    netgame::UpdateState(static_cast<u8>(index + NpcNetPacketMgr::STATE_ID_FIRST), record, shouldSend);
}

// 0x0029D500 (name is ours)
void ReceiveRecord(NpcNetPacketMgr::Record* record, u8 index)
{
    *record = *GetStateRecord(index);
}

// 0x0029D730 (name is ours)
void Func29D730(NpcNetPacketMgr::Record* record, u8 index)
{
    if (record->state == NpcNetPacketMgr::STATE_2 || netgame::GetMyPlayerNo() == record->owner) {
        return;
    }
    record->state = NpcNetPacketMgr::STATE_1;
    record->counter++;
    SendRecord(record, index, true);
    NpcNetPacketMgr::Packet packet = {0};
    packet.command = NpcNetPacketMgr::COMMAND_ASK_OWNER;
    packet.SetIndex(index);
    packet.player = record->owner;
    netgame::EnqueuePacket(netgame::PACKET_NPC_NET, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
}

// 0x0029D7E4 (name is ours)
void AskTime(u8 index)
{
    NpcNetPacketMgr::Packet packet = {0};
    packet.command = NpcNetPacketMgr::COMMAND_ASK_TIME;
    packet.SetIndex(index);
    packet.player = netgame::GetMyPlayerNo();
    if (!netgame::IsHost()) {
        netgame::EnqueuePacket(netgame::PACKET_NPC_NET, netgame::PLAYER_NO_HOST, &packet, sizeof(packet));
        return;
    }
    NpcPermitBitMgr* permits = NpcPermitBitMgr::s_pInstance;
    if (permits != NULL) {
        NpcPlayerBits* bits = permits->GetBits(packet.GetIndex());
        bits->On(netgame::GetMyPlayerNo());
        if (bits->HasAllPlayers()) {
            bits->bits = 0;
            NpcPermitBitMgr::SendTime(bits, &packet);
        }
    }
}

// 0x0029D910 (name is ours)
void AskReset(NpcNetPacketMgr::Record* /* record */, u8 index)
{
    NpcNetPacketMgr::Packet packet = {0};
    packet.command = NpcNetPacketMgr::COMMAND_ASK_RESET;
    packet.SetIndex(index);
    packet.player = netgame::GetMyPlayerNo();
    NpcNetPacketMgr* mgr = NpcNetPacketMgr::s_pInstance;
    if (mgr != NULL) {
        mgr->m_Flags[index < NpcNetPacketMgr::RECORD_NUM ? index : 0].bits |= 1;
    }
    if (netgame::GetMyPlayerNo() != netgame::PLAYER_NO_HOST) {
        netgame::EnqueuePacket(netgame::PACKET_NPC_NET, netgame::PLAYER_NO_HOST, &packet, sizeof(packet));
        return;
    }
    NpcPermitBitMgr* permits = NpcPermitBitMgr::s_pInstance;
    if (permits != NULL) {
        NpcPermitBitMgr::AgreeReset(permits->GetBits(packet.GetIndex()), &packet, netgame::GetMyPlayerNo());
    }
}

// 0x0029DA0C (name is ours)
void NpcNetPacketMgr::OnPacket(u32 player, const Packet* data, u32 /* size */, u32 /* target */, u32 /* stage */)
{
    Packet reply = {0};
    Packet packet = *data;
    NpcPermitBitMgr* permits = NpcPermitBitMgr::s_pInstance;
    switch (packet.command) {
    case COMMAND_ASK_OWNER: {
        const u8 owner = packet.player;
        if (netgame::GetMyPlayerNo() == owner) {
            if (permits != NULL) {
                NpcPlayerBits* bits = permits->GetBits(packet.GetIndex());
                NpcPermitBitMgr::AgreeOwner(bits, &packet, netgame::GetMyPlayerNo());
                NpcPermitBitMgr::AgreeOwner(bits, &packet, player);
            }
        } else {
            reply.command = COMMAND_AGREE_OWNER;
            reply.SetIndex(packet.GetIndex());
            reply.player = packet.player;
            netgame::EnqueuePacket(netgame::PACKET_NPC_NET, static_cast<netgame::PlayerNo>(owner), &reply,
                                   sizeof(reply));
        }
        break;
    }
    case COMMAND_AGREE_OWNER:
        if (permits != NULL) {
            NpcPermitBitMgr::AgreeOwner(permits->GetBits(packet.GetIndex()), &packet, player);
        }
        break;
    case COMMAND_ASK_HOST:
        if (netgame::GetMyPlayerNo() != netgame::PLAYER_NO_HOST) {
            reply.command = COMMAND_AGREE_HOST;
            reply.SetIndex(packet.GetIndex());
            reply.player = packet.player;
            netgame::EnqueuePacket(netgame::PACKET_NPC_NET, netgame::PLAYER_NO_HOST, &reply, sizeof(reply));
        } else if (permits != NULL) {
            NpcPlayerBits* bits = permits->GetBits(packet.GetIndex());
            NpcPermitBitMgr::AgreeHost(bits, &packet, netgame::GetMyPlayerNo());
            NpcPermitBitMgr::AgreeHost(bits, &packet, player);
        }
        break;
    case COMMAND_AGREE_HOST:
        if (permits != NULL) {
            NpcPermitBitMgr::AgreeHost(permits->GetBits(packet.GetIndex()), &packet, player);
        }
        break;
    case COMMAND_STATE_3: {
        NpcNetPacketMgr* mgr = s_pInstance;
        if (mgr != NULL) {
            const u8 index = packet.GetIndex();
            Record* record = &mgr->GetRecord(index);
            ReceiveRecord(record, index);
            if (static_cast<s8>(packet.counter - record->counter) > 0) {
                record->owner = netgame::PLAYER_NO_INVALID;
                record->state = STATE_3;
                record->counter = packet.counter;
                netgame::UpdateState(static_cast<u8>(index + STATE_ID_FIRST), record, false);
            }
        }
        break;
    }
    case COMMAND_READ: {
        NpcNetPacketMgr* mgr = s_pInstance;
        if (mgr != NULL) {
            const u8 index = packet.GetIndex();
            ReceiveRecord(&mgr->GetRecord(index), index);
        }
        break;
    }
    case COMMAND_ASK_RESET:
        if (permits != NULL) {
            NpcPermitBitMgr::AgreeReset(permits->GetBits(packet.GetIndex()), &packet, player);
        }
        break;
    case COMMAND_RESET_DONE: {
        NpcNetPacketMgr* mgr = s_pInstance;
        if (mgr != NULL) {
            const u8 index = packet.GetIndex();
            mgr->m_Flags[index < RECORD_NUM ? index : 0].bits &= ~1;
        }
        break;
    }
    case COMMAND_ASK_TIME:
        if (netgame::GetMyPlayerNo() == netgame::PLAYER_NO_HOST && permits != NULL) {
            NpcPlayerBits* bits = permits->GetBits(packet.GetIndex());
            bits->On(player);
            if (bits->HasAllPlayers()) {
                bits->bits = 0;
                NpcPermitBitMgr::SendTime(bits, &packet);
            }
        }
        break;
    case COMMAND_TIME:
        if (BsNpcMgr::s_pInstance != NULL) {
            const u32 time = packet.time[0] + (packet.time[1] << 8) + ((packet.time[2] << 16) + (packet.time[3] << 24));
            BsNpcMgr::s_pInstance->SetValueOfKind(packet.GetIndex(), time);
        }
        break;
    }
}

// 0x00307DB0 (name is ours)
void ReleaseRecord(NpcNetPacketMgr::Record* record, u8 index)
{
    if (record->state == NpcNetPacketMgr::STATE_2) {
        return;
    }
    const u8 stage = record->stage;
    if (!netgame::IsMultiPlayer() || (netgame::IsStageControl() && stage::GetCurrent() == stage)) {
        record->owner = netgame::PLAYER_NO_INVALID;
        record->counter++;
        SendRecord(record, index, true);
        return;
    }
    record->state = NpcNetPacketMgr::STATE_1;
    record->counter++;
    SendRecord(record, index, true);
    NpcNetPacketMgr::Packet packet = {0};
    packet.command = NpcNetPacketMgr::COMMAND_ASK_HOST;
    packet.SetIndex(index);
    packet.player = record->owner;
    netgame::EnqueuePacket(netgame::PACKET_NPC_NET, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
    if (netgame::GetMyPlayerNo() == netgame::PLAYER_NO_HOST) {
        NpcPermitBitMgr* permits = NpcPermitBitMgr::s_pInstance;
        if (permits != NULL) {
            NpcPermitBitMgr::AgreeOwner(permits->GetBits(packet.GetIndex()), &packet, netgame::PLAYER_NO_HOST);
        }
    }
}

// 0x0071317C (name is ours)
bool IsRecordControlledHere(const NpcNetPacketMgr::Record* record)
{
    const u8 my = netgame::GetMyPlayerNo();
    const u8 state = record->state;
    const u8 owner = record->owner;
    if (state == NpcNetPacketMgr::STATE_1 || state == NpcNetPacketMgr::STATE_3) {
        return false;
    }
    if (state == NpcNetPacketMgr::STATE_2 || owner == my) {
        return true;
    }
    if (owner == netgame::PLAYER_NO_INVALID) {
        return netgame::IsStageControl();
    }
    return false;
}

// 0x002069EC
void NpcNetPacketMgr::Record::Clear()
{
    owner = netgame::PLAYER_NO_INVALID;
    player = netgame::PLAYER_NO_INVALID;
    state = STATE_0;
    counter = 0;
    stage = ::stage::NAME_MAX;
}

// 0x00206A10
void NpcNetPacketMgr::Record::Reset()
{
    owner = netgame::PLAYER_NO_INVALID;
    player = netgame::PLAYER_NO_INVALID;
    state = STATE_0;
    counter = 0;
}
