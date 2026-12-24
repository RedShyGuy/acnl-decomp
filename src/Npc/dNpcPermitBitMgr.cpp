#include "Npc/dNpcPermitBitMgr.h"
#include "Bs/dBsNpcMgr.h"
#include "net/dNet.h"
#include "netgame/dPacketId.h"
#include "netgame/netgame_Api.h"
#include "Npc/dNpcLockPlayerPermitBit.h"
#include "Npc/dNpcPermitBitMgr_SingletonDisposer_.h"
#include "sead/seadHeap.h"
#include "sead/seadNew.h"
#include <new>

// 0x00954894
NpcPermitBitMgr* NpcPermitBitMgr::s_pInstance;
// 0x00954898
NpcPermitBitMgr::SingletonDisposer_* NpcPermitBitMgr::s_pSingletonDisposer;

// 0x00206A58 (name is ours)
void NpcPermitBitMgr::AgreeOwner(NpcPlayerBits* bits, const NpcNetPacketMgr::Packet* packet, u32 player)
{
    bits->On(player);
    if (!bits->HasAllPlayers()) {
        return;
    }
    bits->bits = 0;
    const u8 index = packet->GetIndex();
    NpcNetPacketMgr* mgr = NpcNetPacketMgr::s_pInstance;
    if (mgr == NULL) {
        return;
    }
    NpcNetPacketMgr::Record* record = &mgr->GetRecord(index);
    ReceiveRecord(record, index);
    if (netgame::GetMyPlayerNo() == record->owner) {
        record->state = NpcNetPacketMgr::STATE_0;
        SendRecord(record, index, true);
    }
}

// 0x00206B50 (name is ours)
void NpcPermitBitMgr::AgreeHost(NpcPlayerBits* bits, const NpcNetPacketMgr::Packet* packet, u32 player)
{
    u8 index = packet->GetIndex();
    bits->On(player);
    if (!bits->HasAllPlayers()) {
        return;
    }
    NpcNetPacketMgr* mgr = NpcNetPacketMgr::s_pInstance;
    if (mgr == NULL) {
        return;
    }
    NpcNetPacketMgr::Record* record = &mgr->GetRecord(index);
    const u8 stateId = static_cast<u8>(packet->GetIndex() + NpcNetPacketMgr::STATE_ID_FIRST);
    *record = *static_cast<const NpcNetPacketMgr::Record*>(netgame::GetState(stateId));
    record->owner = netgame::PLAYER_NO_INVALID;
    record->state = NpcNetPacketMgr::STATE_3;
    record->counter++;
    netgame::UpdateState(stateId, record, false);
    NpcNetPacketMgr::Packet reply = {0};
    reply.command = NpcNetPacketMgr::COMMAND_STATE_3;
    reply.counter = record->counter;
    reply.SetIndex(packet->GetIndex());
    reply.player = packet->player;
    netgame::EnqueuePacket(netgame::PACKET_NPC_NET, netgame::PLAYER_NO_TARGET_ALL, &reply, sizeof(reply));
    bits->bits = 0;
}

// 0x00206CE4 (name is ours)
void NpcPermitBitMgr::AgreeReset(NpcPlayerBits* bits, const NpcNetPacketMgr::Packet* packet, u32 player)
{
    const u8 index = packet->GetIndex();
    bits->On(player);
    if (!bits->HasAllPlayers()) {
        return;
    }
    NpcNetPacketMgr* mgr = NpcNetPacketMgr::s_pInstance;
    if (mgr == NULL) {
        return;
    }
    NpcNetPacketMgr::Record* record = &mgr->GetRecord(index);
    const u8 stateId = static_cast<u8>(packet->GetIndex() + NpcNetPacketMgr::STATE_ID_FIRST);
    *record = *static_cast<const NpcNetPacketMgr::Record*>(netgame::GetState(stateId));
    record->owner = netgame::PLAYER_NO_INVALID;
    record->state = NpcNetPacketMgr::STATE_0;
    record->counter++;
    netgame::UpdateState(stateId, record, true);
    bits->bits = 0;
    mgr->m_Flags[index < NpcNetPacketMgr::RECORD_NUM ? index : 0].bits &= ~1;
    NpcNetPacketMgr::Packet reply = {0};
    reply.command = NpcNetPacketMgr::COMMAND_RESET_DONE;
    reply.SetIndex(index);
    reply.player = netgame::GetMyPlayerNo();
    netgame::EnqueuePacket(netgame::PACKET_NPC_NET, netgame::PLAYER_NO_TARGET_ALL, &reply, sizeof(reply));
}

// 0x00206E74 (name is ours)
void NpcPermitBitMgr::SendTime(NpcPlayerBits* /* bits */, const NpcNetPacketMgr::Packet* packet)
{
    const u8 index = packet->GetIndex();
    NpcNetPacketMgr::Packet reply = {0};
    reply.command = NpcNetPacketMgr::COMMAND_TIME;
    reply.SetIndex(index);
    reply.player = netgame::GetMyPlayerNo();
    u32 maxDelay = 0;
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        const netgame::PlayerNo no = static_cast<netgame::PlayerNo>(static_cast<u8>(i));
        if (netgame::ExistsPlayer(no)) {
            const u32 delay = netgame::GetLatency(no);
            if (delay > maxDelay) {
                maxDelay = delay;
            }
        }
    }
    const u32 time = static_cast<u32>(net::Net::s_Instance.GetSessionTime()) + maxDelay + 300;
    reply.time[0] = time;
    reply.time[1] = time >> 8;
    reply.time[2] = time >> 16;
    reply.time[3] = time >> 24;
    netgame::EnqueuePacket(netgame::PACKET_NPC_NET, netgame::PLAYER_NO_TARGET_ALL, &reply, sizeof(reply));
    if (BsNpcMgr::s_pInstance != NULL) {
        BsNpcMgr::s_pInstance->SetValueOfKind(index, time);
    }
}

// 0x0029D61C (name is ours)
NpcPermitBitMgr* NpcPermitBitMgr::createInstance(sead::Heap* heap)
{
    if (s_pInstance == NULL) {
        u8* buffer = new (heap, 4) u8[sizeof(NpcPermitBitMgr)];
        NpcPermitBitMgr* instance = NULL;
        if (buffer == NULL) {
            s_pSingletonDisposer = NULL;
        } else {
            s_pSingletonDisposer = new (buffer) SingletonDisposer_(heap);
            instance = new (buffer) NpcPermitBitMgr();
        }
        s_pInstance = instance;
    }
    return s_pInstance;
}

// 0x0029D6D8 slot 0x00
// 0x0029D694 (deleting dtor)
NpcPermitBitMgr::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pSingletonDisposer) {
        s_pSingletonDisposer = NULL;
        s_pInstance = NULL;
    }
}

// 0x0029D70C (name is ours)
void NpcPermitBitMgr::Clear()
{
    for (s32 i = 0; i < static_cast<s32>(ENTRY_NUM); i++) {
        m_Bits[i].bits = 0;
    }
}
