#include "demo/demo_Api.h"
#include "Ac/dAcPlayer.h"
#include "Other/dDemoActor.h"
#include "Player/dPlayerApi.h"
#include "demo/demo_Extern.h"
#include "netgame/dPacketId.h"
#include "netgame/netgame_Api.h"

#include <string.h>

// The locks of the actors in a network game: the host knows which player holds which actor, the guests ask it.
namespace demo {
// 0x009526C8
u8 s_NetResult;

namespace {
// the kinds of the packet (the first byte)
enum PacketKind
{
    PACKET_LOCK = 0,          // lock the actor (guest -> host)
    PACKET_UNLOCK = 1,
    PACKET_REQUEST = 2,       // ask the actor (SendRequest)
    PACKET_ANSWER = 3,        // the answer to the actor
    PACKET_ACCEPTED = 4,
    PACKET_REFUSED = 5,
};
} // namespace

// an actor and a value (names are ours)
struct Entry
{
    u32 actorId; // 0: free
    u32 value;
};
// the actors held by the players of the host and the requests to them
struct HolderTable
{
    static const u32 ENTRY_NUM = 6;

    void ProcessRequests(); // 0x0052DC5C

    // (inline)
    void ClearRequests()
    {
        for (u32 i = 0; i < ENTRY_NUM; i++) {
            RemoveRequest(i);
        }
    }
    void RemoveRequest(u32 index)
    {
        Entry& entry = requests[index];
        entry.actorId = 0;
        entry.value = 0;
    }
    // (-1: none)
    s32 FindFreeHolder() const
    {
        for (u32 i = 0; i < ENTRY_NUM; i++) {
            if (holders[i].actorId != 0) {
                continue;
            }
            return i;
        }
        return -1;
    }
    s32 FindFreeRequest() const
    {
        for (u32 i = 0; i < ENTRY_NUM; i++) {
            if (requests[i].actorId != 0) {
                continue;
            }
            return i;
        }
        return -1;
    }
    s32 FindHolderByValue(u32 value) const
    {
        for (s32 i = 0; i < 6; i++) {
            if (holders[i].value == value) {
                return i;
            }
        }
        return -1;
    }
    // false: full
    bool AddHolder(u32 actorId, u32 value)
    {
        const s32 index = FindFreeHolder();
        if (index == -1) {
            return false;
        }
        holders[index].actorId = actorId;
        holders[index].value = value;
        return true;
    }
    bool AddRequest(u32 actorId, u32 value)
    {
        const s32 index = FindFreeRequest();
        if (index == -1) {
            return false;
        }
        requests[index].actorId = actorId;
        requests[index].value = value;
        return true;
    }

    Entry holders[ENTRY_NUM];  // 0x00
    Entry requests[ENTRY_NUM]; // 0x30
};
// the packets that arrived for actors that were not there yet
struct PacketBuffer
{
    struct Packet
    {
        u8 data[6];
        u8 isSet;
    };

    void Process(); // 0x0052DE08

    Packet packets[netgame::PLAYER_NO_MAX];
};

// the actor each player has locked
// 0x009AC588
u32 s_LockedIds[netgame::PLAYER_NO_MAX];
namespace {
// 0x009AC598
HolderTable s_HolderTable;
// 0x009AC5F8
PacketBuffer s_PacketBuffer;

inline bool IsHostSide()
{
    return !netgame::IsMultiplePlayer() || netgame::IsHost();
}

inline bool IsGuestSide()
{
    return netgame::IsMultiplePlayer() && !netgame::IsHost();
}

// a player has locked the actor or it is the value of a holder
inline bool IsHeld(u32 actorId)
{
    for (s32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        if (s_LockedIds[i] == actorId) {
            return true;
        }
    }
    return s_HolderTable.FindHolderByValue(actorId) != -1;
}

// 1: actorId holds value now, 2: it is held already or this is not the host
inline s32 HoldActor(u32 actorId, u32 value)
{
    if (!IsHostSide() || IsHeld(value)) {
        return 2;
    }
    s_HolderTable.AddHolder(actorId, value);
    return 1;
}

inline u32 ReadId(const u8* data)
{
    return data[0] | (data[1] << 8) | (data[2] << 16) | (data[3] << 24);
}

inline void WriteId(u8* data, u32 id)
{
    data[0] = id;
    data[1] = id >> 8;
    data[2] = id >> 16;
    data[3] = id >> 24;
}

inline void SendAnswer(u32 player, u8 kind)
{
    u8 data = kind;
    netgame::PlayerNo target = static_cast<netgame::PlayerNo>(player);
    netgame::EnqueuePacket(netgame::PACKET_DEMO, target, &data, 1);
}

inline void RefuseRequest(netgame::PlayerNo player)
{
    if (netgame::GetMyPlayerNo() == player) {
        s_NetResult = 2;
    } else {
        SendAnswer(player, PACKET_REFUSED);
    }
}
} // namespace

// 0x0052D4B4 (name is ours)
u8 GetNetResult()
{
    return s_NetResult;
}

// 0x0052D4C4 (name is ours)
void ResetLocks()
{
    s_HolderTable.ClearRequests();
    if (IsHostSide()) {
        s_LockedIds[0] = 0;
    } else if (IsGuestSide()) {
        SendAnswer(netgame::PLAYER_NO_0, PACKET_UNLOCK);
    }
}

// 0x0052D564 (name is ours)
u8 RequestLock(u32 actorId)
{
    if (IsHostSide()) {
        return Lock(netgame::PLAYER_NO_0, actorId) ? 1 : 2;
    }
    if (IsGuestSide()) {
        s_NetResult = 0;
        u8 data[5];
        data[0] = PACKET_LOCK;
        WriteId(&data[1], actorId);
        netgame::EnqueuePacket(netgame::PACKET_DEMO, netgame::PLAYER_NO_0, data, sizeof(data));
    }
    return 0;
}

// 0x0052D61C (name is ours)
void ProcessAnswerRequest(netgame::PlayerNo player, const u8* packet)
{
    u32 actorId = ReadId(&packet[1]);
    u8 kind = packet[5];
    AcPlayer* playerActor = PlayerGetActorEntry(player, false);
    DemoActor* actor = FindDemoActor(actorId);
    if (playerActor == NULL || actor == NULL) {
        RefuseRequest(player);
        return;
    }
    bool isAccepted = false;
    if (kind == 2) {
        isAccepted = actor->vf_0x48(static_cast<DemoActor*>(playerActor));
    } else if (kind == 4) {
        isAccepted = actor->vf_0x70(static_cast<DemoActor*>(playerActor));
    }
    if (!isAccepted) {
        RefuseRequest(player);
        return;
    }
    u8 answer = GetAnswer(kind);
    if (netgame::GetMyPlayerNo() == player) {
        s_NetResult = 1;
    } else {
        actor->vf_0x50(answer, player);
        SendAnswer(player, PACKET_ACCEPTED);
    }
}

// 0x0052D764 (name is ours)
bool IsGuestOutsideStage()
{
    if (!netgame::IsMultiplePlayer()) {
        return false;
    }
    if (netgame::IsStageControl()) {
        return false;
    }
    return true;
}

// 0x0052D788 (name is ours)
void Unlock()
{
    if (IsHostSide()) {
        s_LockedIds[0] = 0;
    } else if (IsGuestSide()) {
        SendAnswer(netgame::PLAYER_NO_0, PACKET_UNLOCK);
    }
}

// 0x0052D7FC (name is ours)
void SendRequest(u32 actorId, u8 kind, u8 type)
{
    if (netgame::IsMultiplePlayer()) {
        s_NetResult = 0;
        u8 data[6];
        data[0] = type;
        WriteId(&data[1], actorId);
        data[5] = kind;
        netgame::EnqueuePacket(netgame::PACKET_DEMO, static_cast<netgame::PlayerNo>(5), data, sizeof(data));
    }
}

// 0x0052D86C (name is ours)
bool AddRequest(u32 actorId, u32 value)
{
    return s_HolderTable.AddRequest(actorId, value);
}

// 0x0052D8CC (name is ours)
u32 FindHolder(u32 actorId)
{
    for (s32 i = 0; i < 6; i++) {
        if (s_HolderTable.holders[i].actorId == actorId) {
            return s_HolderTable.holders[i].value;
        }
    }
    return 0;
}

// 0x0052D920 (name is ours)
void RemoveHolder(u32 actorId)
{
    if (!IsHostSide()) {
        return;
    }
    for (u32 i = 0; i < 6; i++) {
        if (s_HolderTable.holders[i].actorId == actorId) {
            s_HolderTable.holders[i].actorId = 0;
            s_HolderTable.holders[i].value = 0;
            return;
        }
    }
}

namespace {
// (inline in PacketBuffer::Process)
inline void ProcessPacketImpl(netgame::PlayerNo player, const u8* packet)
{
    switch (packet[0]) {
    case PACKET_LOCK:
        SendAnswer(player, Lock(player, ReadId(&packet[1])) ? PACKET_ACCEPTED : PACKET_REFUSED);
        break;
    case PACKET_UNLOCK:
        s_LockedIds[player] = 0;
        break;
    case PACKET_REQUEST:
        ProcessAnswerRequest(player, packet);
        break;
    case PACKET_ANSWER: {
        DemoActor* actor = FindDemoActor(ReadId(&packet[1]));
        if (actor != NULL) {
            actor->vf_0x50(packet[5], player);
            break;
        }
        PacketBuffer::Packet& stored = s_PacketBuffer.packets[player];
        std::memset(stored.data, 0, sizeof(stored.data));
        stored.isSet = true;
        std::memcpy(stored.data, packet, sizeof(stored.data));
        break;
    }
    case PACKET_ACCEPTED:
        s_NetResult = 1;
        break;
    case PACKET_REFUSED:
        s_NetResult = 2;
        break;
    }
}
} // namespace

// 0x0052D97C (name is ours)
void ProcessPacket(netgame::PlayerNo player, const u8* packet, u32 /* size */, u32 /* target */, u32 /* stage */)
{
    ProcessPacketImpl(player, packet);
}

// 0x0052DACC (name is ours)
bool Lock(netgame::PlayerNo player, u32 actorId)
{
    if (s_LockedIds[player] != 0) {
        return false;
    }
    if (IsHeld(actorId)) {
        return false;
    }
    s_LockedIds[player] = actorId;
    return true;
}

// 0x0052DB6C (name is ours)
void ProcessNet()
{
    s_HolderTable.ProcessRequests();
    s_PacketBuffer.Process();
}

// 0x0052DC5C (name is ours)
void HolderTable::ProcessRequests()
{
    for (u32 i = 0; i < 6; i++) {
        if (requests[i].actorId == 0) {
            continue;
        }
        DemoActor* actor = FindDemoActor(requests[i].actorId);
        if (actor != NULL && actor->vf_0x68(requests[i].value)) {
            // 1: held now, 2: refused
            const s32 result = HoldActor(requests[i].actorId, requests[i].value);
            actor->vf_0x50(10, netgame::PLAYER_NO_MAX);
            if (result == 1) {
                actor->vf_0x50(11, netgame::PLAYER_NO_MAX);
            } else if (result == 2) {
                actor->vf_0x50(12, netgame::PLAYER_NO_MAX);
            }
        }
        RemoveRequest(i);
    }
}

// 0x0052DE08 (name is ours)
void PacketBuffer::Process()
{
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        Packet& stored = packets[i];
        if (!stored.isSet) {
            continue;
        }
        u8 packet[6];
        std::memcpy(packet, stored.data, sizeof(packet));
        stored.isSet = false;
        std::memset(stored.data, 0, sizeof(stored.data));
        if (netgame::IsStageControl()) {
            ProcessPacketImpl(static_cast<netgame::PlayerNo>(i), packet);
        } else {
            netgame::EnqueuePacket(netgame::PACKET_DEMO, static_cast<netgame::PlayerNo>(5), packet, sizeof(packet));
        }
    }
}
} // namespace demo
