#include "Npc/dNpcLockPlayerPermitBit.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsNpcMgr.h"
#include "Npc/dNpcLockPlayerPermitBit_SingletonDisposer_.h"
#include "Other/dTryLockPlayerSyncSpeak.h"
#include "Other/dTryLockPlayerSyncSpeakOnBoat.h"
#include "sead/seadHeap.h"
#include "sead/seadNew.h"
#include "stage/stage_Api.h"
#include <new>

// 0x0095487C
NpcLockPlayerPermitBit* NpcLockPlayerPermitBit::s_pInstance;
// 0x00954880
NpcLockPlayerPermitBit::SingletonDisposer_* NpcLockPlayerPermitBit::s_pSingletonDisposer;

// 0x002F9BE4 (name is ours)
void NpcLockPlayerPermitBit::Release(u8 index)
{
    NpcLockPlayerPermitBit* lock = s_pInstance;
    Func5C7A4C();
    LockPacket packet = {0};
    if (BsNpcMgr::s_pInstance != NULL) {
        BsNpcMgr::s_pInstance->PassToNpcOfKindF0(index);
    }
    packet.kind = KIND_RELEASE;
    packet.SetIndex(index);
    packet.player = netgame::GetMyPlayerNo();
    lock->Reset();
    Func7D1E5C(netgame::PLAYER_NO_TARGET_ALL, &packet);
}

// 0x002F9CA0 (name is ours)
void NpcLockPlayerPermitBit::Cancel(u8 index)
{
    NpcLockPlayerPermitBit* lock = s_pInstance;
    Func5C7A4C();
    LockPacket packet = {0};
    packet.kind = KIND_CANCEL;
    packet.SetIndex(index);
    packet.player = netgame::GetMyPlayerNo();
    lock->Reset();
    Func7D1E5C(netgame::PLAYER_NO_TARGET_ALL, &packet);
}

// 0x002F9D18 (name is ours)
void NpcLockPlayerPermitBit::OnPacket(const LockPacket* packet, u32 player, u32 /* unknown */, u32 stage)
{
    LockPacket reply = {0};
    NpcLockPlayerPermitBit* lock = s_pInstance;
    const u8 kind = packet->kind;
    switch (kind) {
    case KIND_ASK: {
        bool isAllowed;
        switch (packet->check) {
        case CHECK_NONE:
            isAllowed = true;
            break;
        case CHECK_SYNC_SPEAK: {
            TryLockPlayerSyncSpeak test(packet);
            isAllowed = test.Check(player, stage);
            break;
        }
        case CHECK_SYNC_SPEAK_ON_BOAT: {
            TryLockPlayerSyncSpeakOnBoat test(packet);
            isAllowed = test.Check(player, stage);
            break;
        }
        default:
            isAllowed = true;
            break;
        }
        u8 result = KIND_DENY;
        if (isAllowed && Func5C83F0()) {
            if (lock != NULL) {
                lock->m_State = STATE_ASKED;
                lock->m_Player = packet->player;
                lock->m_Index = packet->GetIndex();
            }
            result = KIND_ACCEPT;
        }
        reply.kind = result;
        reply.SetIndex(packet->GetIndex());
        reply.player = packet->player;
        reply.check = packet->check;
        reply.value = packet->value;
        Func7D1E5C(static_cast<netgame::PlayerNo>(player), &reply);
        if (BsNpcMgr::s_pInstance != NULL) {
            BsNpcMgr::s_pInstance->PassToNpcOfKind57A600(packet->GetIndex(), &reply);
        }
        break;
    }
    case KIND_ACCEPT:
    case KIND_DENY:
        if (netgame::GetMyPlayerNo() == packet->player && lock == NULL) {
            break;
        }
        lock->Answer(packet, player, kind == KIND_ACCEPT);
        break;
    case KIND_RELEASE:
    case KIND_CANCEL: {
        const bool isRelease = kind == KIND_RELEASE;
        if (Func5C7704()) {
            Func5C7A4C();
        }
        BsNpcMgr* npcs = BsNpcMgr::s_pInstance;
        if (lock == NULL) {
            break;
        }
        if (isRelease) {
            if (npcs != NULL) {
                npcs->PassToNpcOfKindF0(packet->GetIndex());
            }
        } else if (npcs != NULL) {
            npcs->PassToNpcOfKind57A8FC(packet->GetIndex());
        }
        lock->Reset();
        break;
    }
    }
}

// 0x00331DA0 (name is ours)
NpcLockPlayerPermitBit* NpcLockPlayerPermitBit::createInstance(sead::Heap* heap)
{
    if (s_pInstance == NULL) {
        u8* buffer = new (heap, 4) u8[sizeof(NpcLockPlayerPermitBit)];
        NpcLockPlayerPermitBit* instance = NULL;
        if (buffer == NULL) {
            s_pSingletonDisposer = NULL;
        } else {
            s_pSingletonDisposer = new (buffer) SingletonDisposer_(heap);
            instance = new (buffer) NpcLockPlayerPermitBit();
        }
        s_pInstance = instance;
    }
    return s_pInstance;
}

// 0x00331E20 (name is ours)
void NpcLockPlayerPermitBit::Answer(const LockPacket* packet, u32 player, bool isAccepted)
{
    const u8 index = packet->GetIndex();
    m_Answered.On(player);
    if (isAccepted) {
        m_Accepted.On(player);
    } else {
        m_Accepted.Off(player);
    }
    bool isAllAccepted = true;
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        const u8 no = i;
        if (netgame::ExistsPlayer(static_cast<netgame::PlayerNo>(no))) {
            if (!m_Answered.Test(no)) {
                return;
            }
            if (!m_Accepted.Test(no)) {
                isAllAccepted = false;
            }
        }
    }
    m_State = STATE_ANSWERED;
    m_Player = packet->player;
    m_Index = index;
    if (!isAllAccepted) {
        Cancel(index);
        return;
    }
    if (BsNpcMgr::s_pInstance != NULL) {
        BsNpcMgr::s_pInstance->PassToNpcOfKind(index, packet);
    }
}

template <typename T>
void NpcLockPlayerPermitBit::Ask(u8 index, u8 value)
{
    NpcLockPlayerPermitBit* lock = s_pInstance;
    if (lock == NULL || lock->m_State != STATE_NONE) {
        return;
    }
    LockPacket packet = {0};
    T test(&packet);
    packet.SetIndex(index);
    packet.player = netgame::GetMyPlayerNo();
    packet.check = T::CHECK;
    packet.value = value;
    if (test.T::Check(netgame::GetMyPlayerNo(), stage::GetCurrent()) && Func5C83F0()) {
        lock->Answer(&packet, netgame::GetMyPlayerNo(), true);
        Func7D1E5C(netgame::PLAYER_NO_TARGET_ALL, &packet);
        lock->m_Index = index;
        lock->m_State = STATE_ASKING;
        lock->m_Player = packet.player;
    }
}

// 0x007D2D44 (name is ours)
template void NpcLockPlayerPermitBit::Ask<TryLockPlayerSyncSpeak>(u8 index, u8 value);
// 0x007D2E54 (name is ours)
template void NpcLockPlayerPermitBit::Ask<TryLockPlayerSyncSpeakOnBoat>(u8 index, u8 value);

// 0x00331FA0 slot 0x00
// 0x00331F5C (deleting dtor)
NpcLockPlayerPermitBit::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pSingletonDisposer) {
        s_pSingletonDisposer = NULL;
        s_pInstance = NULL;
    }
}

// 0x00331FD4
void NpcLockPlayerPermitBit::Reset()
{
    m_Answered.bits = 0;
    m_Accepted.bits = 0;
    m_Player = netgame::PLAYER_NO_INVALID;
    m_Index = NpcNetPacketMgr::INDEX_NONE;
    m_State = STATE_NONE;
}
